#include "cpu/instr.h"
/*
Put the implementations of `lea' instructions here.
*/
make_instr_func(lea)
{
    OPERAND r,m;
    int len=1;
    len+=modrm_r_rm(eip+1,&r,&m);
    r.data_size=data_size;
    m.data_size=data_size;
    r.val=m.addr;
    operand_write(&r);
    print_asm_1("lea", opr_src.data_size == 8 ? "b" : (opr_src.data_size == 16 ? "w" : "l"), len, &opr_src);
    return len;
}