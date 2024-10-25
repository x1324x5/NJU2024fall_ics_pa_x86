#include "cpu/cpu.h"
#include "memory/memory.h"

// translate from linear address to physical address
paddr_t page_translate(laddr_t laddr)
{
#ifndef TLB_ENABLED
	PDE* pde=(PDE*)(hw_mem+(cpu.cr3.pdtr<<12)+4*((laddr>>22)&0x000003ff));
	PTE* pte=(PTE*)(hw_mem+(pde->page_frame<<12)+4*((laddr>>12)&0x000003ff));
	uint32_t padd=(pte->page_frame<<12)+(laddr&0x00000fff);
// 	if(pde->present!=1){
// 	    printf("\n%x------------%d-----------------------------------------\n",cpu.eip,pde->present);
// 	    for(int i=-10;i<=10;++i)
// 	    {
// 	        printf("%02x ",cpu.eip+i);
// 	    }
// 	    printf("\n");
// 	}
    printf(" %02x ",cpu.eip);
	assert(pde->present==1);
	assert(pte->present==1);
	return padd;
#else
	return tlb_read(laddr) | (laddr & PAGE_MASK);
#endif
}
