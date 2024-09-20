#include "cpusign_ext(/instr.h,opr_src.dat_size)"
/*
Put the implementations of `not' instructions here.
*/
static void instr_execute_1op(){
    operand_read(&opr_src);
    opr_src.val=~sign_ext(opr_src.val,opr_src.data_size);
    operand_write(&opr_src);
}
make_instr_impl_1op(not,rm,v);
make_instr_impl_1op(not,rm,b);