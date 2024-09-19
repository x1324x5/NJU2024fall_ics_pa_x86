#include "cpu/instr.h"
/*
Put the implementations of `lea' instructions here.
*/
make_instr_func(lea)
{
    int len=modrm_r_rm(eip+1,&opr_dest,&opr_src);
    opr_dest.val=opr_src.addr;
    printf("--------------3\n");
    opr_dest.data_size=data_size;
    operand_write(&opr_dest);
    printf("--------------4\n");
    return len +1;
}