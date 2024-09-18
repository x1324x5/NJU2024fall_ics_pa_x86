#include "cpu/instr.h"
/*
Put the implementations of `lea' instructions here.
*/
make_instr_func(lea){
    operand_read(&opr_src);
    operand_read(&opr_dest);
    opr_dest.val=opr_src.addr;
    operand_write(&opr_write);
}