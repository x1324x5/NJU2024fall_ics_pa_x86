#include "cpu/instr.h"
/*
Put the implementations of `push' instructions here.
*/

static void instr_execute_1op(){
    operand_read(&opr_src);
    if(opr_src.data_size==8 && (opr_src.val&0x80))
        opr_src.val|=0xffffff00;
    cpu.esp-=data_size/8;
    vaddr_write(cpu.esp,SREG_SS,opr_src.data_size/8,opr_src.val);
}
make_instr_impl_1op(push,r,v)
make_instr_impl_1op(push,rm,v)
make_instr_impl_1op(push,i,v)
make_instr_impl_1op(push,i,b)
make_instr_func(pusha){
    int datasize=cpu.eflags.DF?16:32;
    int len=1;
    uint32_t tmp=cpu.esp;
    uint32_t regs[8]={cpu.eax,cpu.ecx,cpu.edx,cpu.ebx,tmp,cpu.ebp,cpu.esi,cpu.edi};
    for(int i=0;i<8;++i)   {
        cpu.esp-=datasize/8;
        OPERAND pu;
        pu.type=OPR_MEM;
        pu.data_size=datasize;
        pu.addr=cpu.esp;
        pu.sreg=SREG_SS;
        pu.val=regs[i];
        operand_write(&pu);
    }
    return len;
}