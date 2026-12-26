; Maintained ADS instructions and data inventory for non-registry extents.
; @code/@data ranges are image file offsets, end exclusive.
; Wrapper generation copies these instructions; only inventoried data comes from ROM.

; @data 0x00000 0x00004 zero loader prefix and 32-byte reserved payload prefix
; @data 0x00004 0x00024 zero loader prefix and 32-byte reserved payload prefix
; @data 0x006c0 0x006c4 literal pointer loaded by cache helper at 0x02187720
; @data 0x02548 0x0256c nine callback pointers selected by register dispatch
; @data 0x0394c 0x03954 two callback pointers selected by dispatch
; @data 0x03b08 0x03b48 64-byte HMAC key, referenced by HMAC setup
; @data 0x04770 0x04784 20 zero bytes of readonly storage
; @data 0x04784 0x04794 LTD descriptor: runtime base, payload size, static-init, BSS size
