#include "cpu/instr.h"
/*
Put the implementations of `lea' instructions here.
*/
make_instr_func(lea)
{
    printf("-----------------1\n");
    int len=modrm_r_rm(eip+1,&opr_dest,&opr_src);
    printf("-----------------2\n");
    opr_dest.val=opr_src.addr;
    operand_write(&opr_dest);
    return len +1;
}