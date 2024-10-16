#include "memory/mmu/cache.h"
#include <stdlib.h>
#include <string.h>

extern void hw_mem_write(paddr_t paddr, size_t len, uint32_t data);
extern uint32_t hw_mem_read(paddr_t paddr, size_t len);
extern uint8_t hw_mem[];

struct CacheLine {
    bool valid_bit;
    uint32_t mark;
    uint8_t data[64];
};

struct CacheLine cache[1024];

// 初始化缓存，将所有有效位设为无效
void init_cache() {
    for (int i = 0; i < 1024; ++i) {
        cache[i].valid_bit = 0;
    }
}

// 缓存写入操作
void cache_write(paddr_t paddr, size_t len, uint32_t data) {
    uint32_t group = (paddr >> 6) & 0x7F;
    uint32_t mark = paddr >> 13;
    uint32_t offset = paddr & 0x3F;
    int index = -1;

    // 寻找是否命中
    for (int i = 0; i < 8; i++) {
        if (cache[group * 8 + i].valid_bit && cache[group * 8 + i].mark == mark) {
            index = i;
            break;
        }
    }

    // 未命中则直接写入内存（not write-allocate），不写入缓存
    if (index == -1) {
        hw_mem_write(paddr, len, data);
        return;
    }

    // 命中，更新缓存并写入内存（write-through）
    if (offset + len <= 64) {
        memcpy(&(cache[group * 8 + index].data[offset]), &data, len);
        hw_mem_write(paddr, len, data);  // write-through to memory
    } else {
        memcpy(&(cache[group * 8 + index].data[offset]), &data, 64 - offset);
        hw_mem_write(paddr, 64 - offset, data);
        cache_write((((paddr >> 6) + 1) << 6), len - (64 - offset), data >> (8 * (64 - offset)));
    }
}

// 缓存读取操作
uint32_t cache_read(paddr_t paddr, size_t len) {
    uint32_t group = (paddr >> 6) & 0x7F;
    uint32_t mark = paddr >> 13;
    uint32_t offset = paddr & 0x3F;
    int index = -1;
    uint32_t result;

    // 查找缓存是否命中
    for (int i = 0; i < 8; i++) {
        if (cache[group * 8 + i].valid_bit && cache[group * 8 + i].mark == mark) {
            index = i;
            break;
        }
    }

    // 缓存未命中，替换一个随机缓存行，并从内存读取
    if (index == -1) {
        int random_index = rand() % 8;
        memcpy(cache[group * 8 + random_index].data, hw_mem + ((paddr >> 6) << 6), 64);
        cache[group * 8 + random_index].mark = mark;
        cache[group * 8 + random_index].valid_bit = 1;
        index = random_index;
    }

    // 从缓存中读取数据
    if (offset + len <= 64) {
        memcpy(&result, &(cache[group * 8 + index].data[offset]), len);
    } else {
        uint32_t part1, part2;
        memcpy(&part1, &(cache[group * 8 + index].data[offset]), 64 - offset);
        part2 = cache_read((((paddr >> 6) + 1) << 6), len - (64 - offset));
        result = part1 | (part2 << (8 * (64 - offset)));
    }

    return result & (0xFFFFFFFF >> (32 - len * 8));
}
