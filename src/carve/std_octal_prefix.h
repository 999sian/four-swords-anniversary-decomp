#ifndef STD_OCTAL_PREFIX_H
#define STD_OCTAL_PREFIX_H
static inline void STD_AppendOctalPrefix(signed char* digits, int& count, int& prefixCount, const signed char* prefix)
{
    signed char* digitBuf = digits;
    if (prefixCount > 0 && prefix[0] == '0') {
        digitBuf += count;
        *digitBuf = '0';
        ++count;
        prefixCount = 0;
    }
}
#endif
