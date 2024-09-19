#include "cpu/instr.h"
/*
Put the implementations of `call' instructions here.
*/
make_instr_func(call_near){
    OPERAND rel;
    rel.type=OPR_IMM;
    rel.data_size=32;
    rel.sreg=SREG_CS;
    rel.addr=eip+1;
    operand_read(&rel);
    uint32_t r=eip+1+data_size/8;
    cpu.esp-=4;
    // printf("----1-----\n");
    OPERAND ret_;
    ret_.type=OPR_MEM;
    ret_.data_size=data_size;
    ret_.addr=cpu.esp;
    ret_.val=r;
    // printf("----2-----\n");
    operand_write(&ret_);
    cpu.eip+=sign_ext(rel.val,data_size);
    // printf("----3-----\n");
    print_asm_1("call", "",1+rel.data_size/8,&rel);
    // printf("----4-----\n");
    return 1+rel.data_size/8;
}
make_instr_func(call_near_indirect){
    OPERAND rm;
    int len=modrm_rm(eip+1,&rm);
    operand_read(&rm);
    uint32_t r=eip+1+len;
    cpu.esp-=4;
    OPERAND ret_;
    ret_.type=OPR_MEM;
    ret_.addr=cpu.esp;
    ret_.sreg=SREG_SS;
    ret_.data_size=32;
    ret_.val=r;
    operand_write(&ret_);
    cpu.eip=rm.val;
    return len+1;
}