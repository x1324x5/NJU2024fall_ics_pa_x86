#include "cpu/instr.h"
/*
Put the implementations of `pop' instructions here.
*/
static void instr_execute_1op(){
    
    opr_src.data_size=data_size;
    opr_src.addr=cpu.esp;
    cpu.esp+=data_size/8;
    operand_read(&opr_src);
    
    
    opr_dest.type=OPR_MEM;
    opr_dest.data_size=data_size;
    opr_dest.addr=opcode&0x7;
    opr_dest.val=opr_src.val;
    operand_write(&opr_dest);
}
make_instr_impl_1op(pop,r,v)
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