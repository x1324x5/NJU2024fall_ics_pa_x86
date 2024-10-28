#include "cpu/cpu.h"
#include "memory/memory.h"

// translate from linear address to physical address
paddr_t page_translate(laddr_t laddr)
{
#ifndef TLB_ENABLED
	PDE* pde=(PDE*)(hw_mem+(cpu.cr3.pdtr<<12)+4*((laddr>>22)&0x000003ff));
	PTE* pte=(PTE*)(hw_mem+(pde->page_frame<<12)+4*((laddr>>12)&0x000003ff));
	uint32_t padd=(pte->page_frame<<12)+(laddr&0xfff);
// 	if(cpu.eip==0xc0030b99){
// 	    printf("\n%x------------%d-------------------------%x--------%x-\n",laddr,pde->present,cpu.eip,padd);
// 	}
	if(!(pde->present==1)){
	    printf("\n%x------------%d--------------------------------%x--------%x-\n",laddr,pde->present,cpu.eip,padd);
	   // for(int i=0;i<=10;++i)
	   // {
	   //     printf("%02x ",hw_mem[cpu.eip+i]);
	   // }
	   // printf("\n");
	}
	assert(pde->present==1);
	assert(pte->present==1);
	return padd;
#else
	return tlb_read(laddr) | (laddr & PAGE_MASK);
#endif
}
