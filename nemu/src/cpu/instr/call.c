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
    OPERAND ret_;
    ret_.type=OPR_MEM;
    ret_.data_size=data_size;
    ret_.addr=cpu.esp;
    ret_.val=r;
    operand_write(&ret_);
    cpu.eip+=sign_ext(rel.val,data_size);
    print_asm_1("call", "",1+rel.data_size/8,&rel);
    return 1+rel.data_size/8;
}
make_instr_func(call_near_indirect){
    OPERAND rm;
    int len=1;
    rm.data_size=data_size;
    len+=modrm_rm(eip+1,&rm);
    operand_read(&rm);
    print_asm_1("call","",len,&rm);
    uint32_t r=eip+len;
    cpu.esp-=data_size/8;
    OPERAND ret_;
    ret_.type=OPR_MEM;
    ret_.addr=cpu.esp;
    ret_.sreg=SREG_SS;
    ret_.data_size=data_size;
    ret_.val=r;
    operand_write(&ret_);
    if (data_size==16)
        cpu.eip=rm.val & 0xffff;
    else 
        cpu.eip=rm.val;
    return 0;
}