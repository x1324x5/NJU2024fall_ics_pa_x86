#include "cpu/instr.h"
/*
Put the implementations of `pop' instructions here.
*/
static void instr_execute_1op(){
    OPERAND pop_opr;
    operand_read(&opr_dest);
    pop_opr.type=OPR_MEM;
    pop_opr.addr=cpu.esp;
    pop_opr.data_size=opr_dest.data_size;
    pop_opr.sreg=SREG_SS;
    operand_read(&pop_opr);
    opr_dest.val=pop_opr.val;
    operand_write(&opr_dest);
    cpu.esp+=opr_dest.data_size/8;
}
make_instr_impl_1op(pop,r,v);
make_instr_func(popa){
    OPERAND po;
    int len=1,size=data_size/8;
    po.type=OPR_MEM;
    po.data_size=size*8;
    po.sreg=SREG_SS;
    po.addr = cpu.esp;
    operand_read(&po); cpu.edi = po.val; cpu.esp += size;

    po.addr = cpu.esp;
    operand_read(&po); cpu.esi = po.val; cpu.esp += size;

    po.addr = cpu.esp;
    operand_read(&po); cpu.ebp = po.val; cpu.esp += size; 
    po.addr = cpu.esp;  
    operand_read(&po);
    cpu.esp += size;

    po.addr = cpu.esp;
    operand_read(&po); cpu.ebx = po.val; cpu.esp += size; 

    po.addr = cpu.esp;
    operand_read(&po); cpu.edx = po.val; cpu.esp += size; 

    po.addr = cpu.esp;
    operand_read(&po); cpu.ecx = po.val; cpu.esp += size;

    po.addr = cpu.esp;
    operand_read(&po); cpu.eax = po.val; cpu.esp += size;
    return len;
}