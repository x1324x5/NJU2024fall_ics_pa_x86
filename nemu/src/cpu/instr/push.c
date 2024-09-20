#include "cpu/instr.h"
/*
Put the implementations of `push' instructions here.
*/

static void instr_execute_1op(){

    operand_read(&opr_src);

    if (opr_src.data_size == 8 && (opr_src.val & 0x80)) {
        opr_src.val |= 0xFFFFFF00; // 扩展为 32 位
    }

    cpu.esp -= opr_src.data_size / 8;

    OPERAND opr_dest;
    opr_dest.type = OPR_MEM;
    opr_dest.data_size = opr_src.data_size; 
    opr_dest.addr = cpu.esp;
    opr_dest.sreg = SREG_SS;
    opr_dest.val = opr_src.val;
    operand_write(&opr_dest);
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