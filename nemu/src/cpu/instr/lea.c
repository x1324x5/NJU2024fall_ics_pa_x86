#include "cpu/instr.h"
/*
Put the implementations of `lea' instructions here.
*/
make_instr_func(lea){
    int len=modrm_r_rm(eip+1,&opr_src,&opr_dest);
    opr_dest.val=opr_src.addr;
    operand_write(&opr_dest);
    printf("len: %d\n",len);
    return len+1;
}