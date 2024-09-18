#include "cpu/instr.h"
/*
Put the implementations of `leave' instructions here.
*/
make_instr_func(leave){
    cpu.esp=cpu.ebp;
    OPERAND pop_ebp;
    pop_ebp.type=OPR_MEM;
    pop_ebp.addr=cpu.esp;
    pop_ebp.data_size=data_size;
    operand_read(&pop_ebp);
    cpu.ebp=pop_ebp.val;
    cpu.esp+=data_size/8;
    return 1;
}