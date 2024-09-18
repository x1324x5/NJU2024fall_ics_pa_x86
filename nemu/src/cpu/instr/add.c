#include "cpu/instr.h"
/*
Put the implementations of `add' instructions here.
*/
static void instr_execute_2op()
{
     
    operand_read(&opr_src);
    operand_read(&opr_dest);
    opr_dest.val=alu_add(opr_src.val,opr_dest.val,opr_dest.data_size);
    operand_write(&opr_dest);
}
make_instr_impl_2op(add,r,rm,b);
make_instr_impl_2op(add,r,rm,v);
make_instr_impl_2op(add,rm,r2,b);
make_instr_impl_2op(add,rm,r2,v);
make_instr_impl_2op(add,i,a,b);
make_instr_impl_2op(add,i,a,v);