#include <hash.h>

int hash(int base, uint32_t key) {
    uint32_t new = key ^ hasher[key & 0x3f];
    int ret = (new % base) + base % base;
    return ret;
}