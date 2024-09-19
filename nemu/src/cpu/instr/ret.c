#include "cpu/instr.h"
/*
Put the implementations of `ret' instructions here.
*/
make_instr_func(ret_near_imm16){
    OPERAND re;
    re.type=OPR_MEM;
    re.addr=cpu.esp;
    re.sreg=SREG_SS;
    re.data_size=data_size;
    operand_read(&re);
    cpu.eip=re.val;
    cpu.esp+=data_size/8;
    
    OPERAND imm;
    imm.type=OPR_IMM;
    imm.data_size=16;
    imm.addr=cpu.eip;
    operand_read(&imm);
    
    cpu.esp+=imm.val;
    return 0;
}
make_instr_func(ret_near){
    OPERAND re;
    re.type=OPR_IMM;
    re.addr=cpu.esp;
    re.sreg=SREG_SS;
    re.data_size=data_size;
    operand_read(&re);
    cpu.eip=re.val;
    cpu.esp+=data_size/8;
    return 0;
}