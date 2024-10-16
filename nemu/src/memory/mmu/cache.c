#include "memory/mmu/cache.h"
#include "memory/memory.h"
#include <stdlib.h>

uint32_t hw_mem_read(paddr_t paddr, size_t len);
void hw_mem_write(paddr_t paddr, size_t len, uint32_t data);

struct {
    struct{
        struct{
            bool valid;
            uint32_t tag:19;
            union{
                uint8_t data[64];
                uint16_t data2[32];
                uint32_t data4[16];
            };
        }block[8];
    }group[128];
}cache;
union mypaddr_t{
    struct{
        uint32_t data_id:6; 
        uint32_t group_id:7; 
        uint32_t tag:19;
    };
    paddr_t paddr;
};

union mydata_t{
    uint8_t __data__[4];
    uint32_t data;
};

// init the cache
void init_cache()
{
    // implement me in PA 3-1
    for (uint32_t i = 0; i < 128; i++) {
        for (uint32_t j = 0; j < 8; j++) {
            cache.group[i].block[j].valid = false;
        }
    }
}

// write data to cache
void cache_write(paddr_t paddr, size_t len, uint32_t data)
{
    // implement me in PA 3-1
    hw_mem_write(paddr, len, data);
    
    union mypaddr_t mypaddr;
    union mydata_t mydata;
    
    mydata.data = data;
    
    for (size_t i = 0; i < len;) {
        mypaddr.paddr = paddr + i;
        bool success = false;
        for (uint32_t j = 0; j < 8; j++) {
            if (cache.group[mypaddr.group_id].block[j].valid && cache.group[mypaddr.group_id].block[j].tag == mypaddr.tag) {
                success = true;
                uint32_t k;
                for (k = 0; (i + k < len) && (mypaddr.data_id + k < 64); k++) {
                    cache.group[mypaddr.group_id].block[j].data[mypaddr.data_id + k] = mydata.__data__[i + k];
                }
                i += k;
                break;
            }
        }
        if (!success) {
            i += (len - i < 64 - mypaddr.data_id) ? (len - i) : (64 - mypaddr.data_id);
        }
    }
}

// read data from cache
uint32_t cache_read(paddr_t paddr, size_t len)
{
    // implement me in PA 3-1
    union mypaddr_t mypaddr;
    union mydata_t mydata;
    mydata.data = 0;
    
    for (size_t i = 0; i < len;) {
        mypaddr.paddr = paddr + i;
        bool success = false;
        uint32_t pos;
        for (uint32_t j = 0; j < 8; j++) {
            if (cache.group[mypaddr.group_id].block[j].valid && cache.group[mypaddr.group_id].block[j].tag == mypaddr.tag) {
                success = true;
                uint32_t k;
                for (k = 0; (i + k < len) && (mypaddr.data_id + k < 64); k++) {
                    mydata.__data__[i + k] = cache.group[mypaddr.group_id].block[j].data[mypaddr.data_id + k];
                }
                i += k;
                break;
            }
            /*if (!cache.group[mypaddr.group_id].block[j].valid) 
                pos = j;*/
        }
        if (!success) {
            /*if (pos == 8)*/ 
            pos = rand() % 8;
            cache.group[mypaddr.group_id].block[pos].valid = true;
            cache.group[mypaddr.group_id].block[pos].tag = mypaddr.tag;
            
            union mypaddr_t temp = mypaddr;
            for (uint32_t j = 0; j < 16; j++) {
                temp.data_id = 4 * j;
                cache.group[temp.group_id].block[pos].data4[j] = hw_mem_read(temp.paddr, 4);
            }
            
            uint32_t k;
            for (k = 0; (i + k < len) && (mypaddr.data_id + k < 64); k++) {
                mydata.__data__[i + k] = cache.group[mypaddr.group_id].block[pos].data[mypaddr.data_id + k];
            }
            i += k;
        }
    }
    return mydata.data;
}