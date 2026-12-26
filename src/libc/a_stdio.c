#include "msl_stdio.h"

extern void __convert_from_newlines(unsigned char* buf, size_t* n); /* 0x020056e8, empty on this target */

void __prep_buffer(FILE* file) {
    file->buffer_ptr = file->buffer;
    file->buffer_len = file->buffer_size - (file->position & file->buffer_alignment);
    file->buffer_pos = file->position;
}

int __flush_buffer(FILE* file, size_t* bytes_flushed) {
    size_t buffer_len = file->buffer_ptr - file->buffer;
    if (buffer_len) {
        int ioresult;
        file->buffer_len = buffer_len;
        if (!file->mode.binary_io)
            __convert_from_newlines(file->buffer, &file->buffer_len);
        ioresult = file->write_proc(file->handle, file->buffer, &file->buffer_len, file->ref_con);
        if (bytes_flushed)
            *bytes_flushed = file->buffer_len;
        if (ioresult)
            return ioresult;
        file->position += file->buffer_len;
    }
    __prep_buffer(file);
    return 0;
}


// fwrite without the stream's lock: writes num_memb items of memb_size bytes, through the stream's buffer or,
// when a binary stream has none, straight from ptr. Returns how many whole items were written.
size_t __fwrite(const void* ptr, size_t memb_size, size_t num_memb, FILE* file) {
    const unsigned char* src = (const unsigned char*)ptr;
    size_t bytes_left;
    size_t bytes_written;
    size_t chunk;
    int always_buffer;

    // A stream without an orientation becomes a byte stream
    if (fwide(file, 0) == 0)
        fwide(file, -1);

    bytes_left = memb_size * num_memb;
    if (bytes_left == 0 || file->state.error || file->mode.file_kind == __closed_file)
        return 0;

    always_buffer = (!file->mode.binary_io || file->mode.buffer_mode == _IOFBF || file->mode.buffer_mode == _IOLBF);

    if (file->state.io_state == __neutral && (file->mode.io_mode & __write_only)) {
        file->state.io_state = __writing;
        __prep_buffer(file);
    }
    if (file->state.io_state != __writing) {
        file->state.error = 1;
        file->buffer_len = 0;
        return 0;
    }

    bytes_written = 0;
    if (bytes_left) {
        // Unbuffered: one pass at most, to empty what the buffer still holds
        if (file->buffer_ptr != file->buffer || always_buffer) {
            file->buffer_len = file->buffer_size - (file->buffer_ptr - file->buffer);
            do {
                const unsigned char* newline = 0;
                chunk = file->buffer_len;
                if (chunk > bytes_left)
                    chunk = bytes_left;
                // Line buffered: stop after the last newline, and flush there
                if (file->mode.buffer_mode == _IOLBF && chunk) {
                    newline = (const unsigned char*)__memrchr(src, '\n', chunk);
                    if (newline)
                        chunk = newline + 1 - src;
                }
                if (chunk) {
                    memcpy(file->buffer_ptr, src, chunk);
                    src += chunk;
                    bytes_left -= chunk;
                    file->buffer_ptr += chunk;
                    file->buffer_len -= chunk;
                }
                if (file->buffer_len == 0 || newline || file->mode.buffer_mode == _IONBF) {
                    if (__flush_buffer(file, 0)) {
                        file->state.error = 1;
                        file->buffer_len = 0;
                        bytes_left = 0;
                        break;
                    }
                }
                bytes_written += chunk;
            } while (bytes_left && always_buffer);
        }
    }

    // Unbuffered: the caller's memory stands in for the buffer while the rest is written
    if (bytes_left && !always_buffer) {
        unsigned char* saved_buffer = file->buffer;
        size_t saved_size = file->buffer_size;
        file->buffer = (unsigned char*)src;
        file->buffer_size = bytes_left;
        file->buffer_ptr = (unsigned char*)src + bytes_left;
        if (__flush_buffer(file, &chunk)) {
            file->state.error = 1;
            file->buffer_len = 0;
        } else {
            bytes_written += chunk;
        }
        file->buffer = saved_buffer;
        file->buffer_size = saved_size;
        __prep_buffer(file);
        file->buffer_len = 0;
    }

    if (file->mode.buffer_mode != _IOFBF)
        file->buffer_len = 0;
    return bytes_written / memb_size;
}

int fflush(FILE* file) {
    if (file == 0)
        return __flush_all();
    if (file->state.error || file->mode.file_kind == __closed_file)
        return -1;
    if (file->mode.io_mode == __read_only)
        return 0;
    if (file->state.io_state >= __rereading)
        file->state.io_state = __reading;
    if (file->state.io_state == __reading)
        file->buffer_len = 0;
    if (file->state.io_state != __writing) {
        file->state.io_state = __neutral;
        return 0;
    }
    if (__flush_buffer(file, 0)) {
        file->state.error = 1;
        file->buffer_len = 0;
        return -1;
    }
    file->state.io_state = __neutral;
    file->position = 0;
    file->buffer_len = 0;
    return 0;
}
