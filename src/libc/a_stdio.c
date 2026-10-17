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


size_t __fwrite(const void* ptr, size_t memb_size, size_t num_memb, FILE* file) {
    const unsigned char* p = (const unsigned char*)ptr;
    size_t nbytes;
    size_t written;
    size_t chunk;
    int buffered;

    if (fwide(file, 0) == 0)
        fwide(file, -1);

    nbytes = memb_size * num_memb;
    if (nbytes == 0 || file->state.error || file->mode.file_kind == __closed_file)
        return 0;

    buffered = (!file->mode.binary_io || file->mode.buffer_mode == _IOFBF || file->mode.buffer_mode == _IOLBF);

    if (file->state.io_state == __neutral && (file->mode.io_mode & __write_only)) {
        file->state.io_state = __writing;
        __prep_buffer(file);
    }
    if (file->state.io_state != __writing) {
        file->state.error = 1;
        file->buffer_len = 0;
        return 0;
    }

    written = 0;
    if (nbytes) {
        if (file->buffer_ptr != file->buffer || buffered) {
            file->buffer_len = file->buffer_size - (file->buffer_ptr - file->buffer);
            do {
                const unsigned char* nl = 0;
                chunk = file->buffer_len;
                if (chunk > nbytes)
                    chunk = nbytes;
                if (file->mode.buffer_mode == _IOLBF && chunk) {
                    nl = (const unsigned char*)__memrchr(p, '\n', chunk);
                    if (nl)
                        chunk = nl + 1 - p;
                }
                if (chunk) {
                    memcpy(file->buffer_ptr, p, chunk);
                    p += chunk;
                    nbytes -= chunk;
                    file->buffer_ptr += chunk;
                    file->buffer_len -= chunk;
                }
                if (file->buffer_len == 0 || nl || file->mode.buffer_mode == _IONBF) {
                    if (__flush_buffer(file, 0)) {
                        file->state.error = 1;
                        file->buffer_len = 0;
                        nbytes = 0;
                        break;
                    }
                }
                written += chunk;
            } while (nbytes && buffered);
        }
    }

    if (nbytes && !buffered) {
        unsigned char* saved_buf = file->buffer;
        size_t saved_size = file->buffer_size;
        file->buffer = (unsigned char*)p;
        file->buffer_size = nbytes;
        file->buffer_ptr = (unsigned char*)p + nbytes;
        if (__flush_buffer(file, &chunk)) {
            file->state.error = 1;
            file->buffer_len = 0;
        } else {
            written += chunk;
        }
        file->buffer = saved_buf;
        file->buffer_size = saved_size;
        __prep_buffer(file);
        file->buffer_len = 0;
    }

    if (file->mode.buffer_mode != _IOFBF)
        file->buffer_len = 0;
    return written / memb_size;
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
