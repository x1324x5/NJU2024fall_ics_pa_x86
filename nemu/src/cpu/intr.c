#include "cpu/intr.h"
#include "cpu/instr.h"
#include "memory/memory.h"

void raise_intr(uint8_t intr_no)
{
#ifdef IA32_INTR
// 	printf("Please implement raise_intr()");
// 	fflush(stdout);
// 	assert(0);
    OPERAND tmp;
    tmp.sreg=SREG_SS;
    tmp.type=OPR_MEM;
    cpu.esp-=4;
    tmp.addr=cpu.esp;
    tmp.data_size=32;
    tmp.val=cpu.eflags.val;
    operand_write(&tmp);
    
    cpu.esp-=4;
    tmp.data_size=32;
    tmp.addr=cpu.esp;
    tmp.val=cpu.segReg[1].val;
    operand_write(&tmp);
    
    cpu.esp-=4;
    tmp.data_size=32;
    tmp.addr=cpu.esp;
    tmp.val=cpu.eip;
    operand_write(&tmp);
    
    GateDesc* gds=(GateDesc*)(hw_mem+page_translate(segment_translate(cpu.idtr.base+8*intr_no,SREG_DS)));
    if(gds->type==INTERRUPT_GATE_32){
        cpu.eflags.IF=0;
    }
    
    cpu.eip=((gds->offset_31_16)<<16)+gds->offset_15_0;
    
#endif
}

void raise_sw_intr(uint8_t intr_no)
{
	// return address is the next instruction
	cpu.eip += 2;
	raise_intr(intr_no);
}
