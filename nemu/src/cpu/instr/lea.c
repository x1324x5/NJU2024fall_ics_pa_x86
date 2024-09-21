#include "cpu/instr.h"
/*
Put the implementations of `lea' instructions here.
*/
make_instr_func(lea)
{
    int len=modrm_r_rm(eip+1,&opr_dest,&opr_src);
    print_asm_1("lea", opr_src.data_size == 8 ? "b" : (opr_src.data_size == 16 ? "w" : "l"), len, &opr_src);
    opr_dest.val=opr_src.addr;
    opr_dest.data_size=data_size;
    operand_write(&opr_dest);
    return len +1;
}(&opr_dest);
    return len +1;
}