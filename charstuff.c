#include <stdio.h>
#include <wchar.h>


int main(void) {
    __uint16_t c = 'ب';

    printf("%x", (unsigned char)c);
    c = ((c & 0x003F) | (((c >> 8) & 0x001F) << 6));

    printf("%u", c);


}