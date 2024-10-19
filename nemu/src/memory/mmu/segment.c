#include "cpu/cpu.h"
#include "memory/memory.h"

extern uint8_t hw_mem[];
// return the linear address from the virtual address and segment selector
uint32_t segment_translate(uint32_t offset, uint8_t sreg)
{
	/* TODO: perform segment translation from virtual address to linear address
	 * by reading the invisible part of the segment register 'sreg'
	 */
	return cpu.segReg[sreg].base+offset;
}

// load the invisible part of a segment register
void load_sreg(uint8_t sreg)
{
	/* TODO: load the invisibile part of the segment register 'sreg' by reading the GDT.
	 * The visible part of 'sreg' should be assigned by mov or ljmp already.
	 */
	 SegDesc *SegD=(SegDesc *)(hw_mem+cpu.gdtr.base+8*cpu.segReg[sreg].index);
	 uint32_t base_=SegD->base_15_0+(SegD->base_23_16<<16)+(SegD->base_31_24<<24);
	 uint32_t pre_=SegD->privilege_level;
	 uint32_t limit_=SegD->limit_15_0+(SegD->limit_19_16<<16);
	 cpu.segReg[sreg].base=base_;
	 cpu.segReg[sreg].limit=limit_;
	 cpu.segReg[sreg].privilege_level=pre_;
	 assert(base_==0);
	 assert(limit_==0xFFFFF);
	 assert(SegD->granularity==1);
	 assert(SegD->present==1);
}
