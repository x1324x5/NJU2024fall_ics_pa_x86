#include "memory/mmu/cache.h"
#include<stdlib.h>
extern void hw_mem_write(paddr_t paddr, size_t len, uint32_t data);
extern uint32_t hw_mem_read(paddr_t paddr,size_t len);
extern uint8_t hw_mem[];
struct CacheLine{
    bool valid_bit;
    uint32_t mark;
    uint8_t data[64];
};
struct CacheLine cache[1024];

// init the cache
void init_cache()
{
    for(int i=0;i<1024;++i)
        cache[i].valid_bit=0;
}

// write data to cache
void cache_write(paddr_t paddr, size_t len, uint32_t data)
{
    uint32_t groups=(paddr>>6)&0x7F;
    uint32_t mrk=paddr>>13;
    uint32_t addr64=paddr&0x3F;
    data=data&(0xFFFFFFFF>>(32-8*len));
    int index=-1;
    for(int i=0;i<8;i++){
        if(!cache[groups*8+i].valid_bit|| cache[groups*8+i].mark!=mrk)
            continue;
        index=i;
        break;
    }
    if(index==-1){
        if(addr64+len<=64)
            hw_mem_write(paddr,len,data);        
        else{
            hw_mem_write(paddr,64-addr64,data);
            cache_write((((paddr>>6)+1)<<6),len-(64-addr64),data>>(8*(64-addr64)));
        }
    }
    else{//命中
        if(addr64+len<=64){
            memcpy(&(cache[groups*8+index].data[addr64]),&data,len);
            hw_mem_write(paddr,len,data);
        }
        else{
            memcpy(&(cache[groups*8+index].data[addr64]),&data,64-addr64);
            hw_mem_write(paddr,64-addr64,data);
            cache_write((((paddr>>6)+1)<<6),len-(64-addr64),data>>(8*(64-addr64)));
        }
        
    }
    // implement me in PA 3-1
}

// read data from cache
uint32_t cache_read(paddr_t paddr, size_t len)
{
    uint32_t groups=(paddr>>6)&0x7F;
    uint32_t mrk=paddr>>13;
    uint32_t addr64=paddr&0x3F;
    int index=-1;
    uint32_t ans;
    for(int i=0;i<8;++i){
        if(!cache[groups*8+i].valid_bit ||cache[groups*8+i].mark!=mrk)
            continue;
        index=i;
        break;
    }
    // if(paddr==0x3017f){
    //     printf("%d----------------------------------------\n",index);
    //     printf("%x----------------------------------------\n",hw_mem_read(0x3017f,4));
    // }
    if(index==-1){
        int random_index=rand()%8;
        memcpy(cache[groups*8+random_index].data,hw_mem+(paddr_t)((paddr>>6)<<6),64);
        cache[groups*8+random_index].mark=mrk;
        cache[groups*8+random_index].valid_bit=1;
        if(addr64+len<=64){
            memcpy(&ans,&(cache[groups*8+random_index].data[addr64]),len);
        }
        else{
            uint32_t tmp1,tmp2;
            memcpy(&tmp1,&(cache[groups*8+random_index].data[addr64]),64-addr64);
            tmp2=cache_read((((paddr>>6)+1)<<6),len-(64-addr64));
            tmp2=tmp2<<(8*(64-addr64));
            ans=tmp1|tmp2;
        }
        
    }
    else{
        if(addr64+len<=64){
            memcpy(&ans,cache[groups*8+index].data+addr64,len);
        }
        else{
            uint32_t tmp1,tmp2;
            memcpy(&tmp1,&(cache[groups*8+index].data[addr64]),64-addr64);
            tmp2=cache_read((((paddr>>6)+1)<<6),len-(64-addr64));
            // printf("\n          tmp1 before :%x-------------------  addr64::%u----------------\n",tmp1,addr64);
            tmp1=tmp1&(0xffffffff>>(32-8*(64-addr64)));
            // printf("\ntmp1:%x                    tmp2:%x----------------------------------------\n",tmp1,tmp2);
            tmp2=tmp2<<(8*(64-addr64));
            ans=tmp2|tmp1;
        }
    }
    // implement me in PA 3-1
    return ans&(0xFFFFFFFF>>(32-len*8));
}