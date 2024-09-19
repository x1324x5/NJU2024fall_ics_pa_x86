#include "cpu/instr.h"
/*
Put the implementations of `pop' instructions here.
*/
make_instr_func(pop_r_v){
    OPERAND re,sta;
    int len=1;
    
    len+=modrm_r_rm(eip+1,%re,NULL);
    sta.type=OPR_MEM;
    sta.addr=cpu.esp;
    sta.data_size=reg.data_size;
    sta.sreg=SREG_SS;
    
    operand_read(&sta);
    re.val=sta.val;
    operand_write(&re);
    cpu.esp+=re.data_size/8;
    return len;
}
make_instr_func(pop_i_v){
    OPERAND imm,sta;
    imm.type=OPR_IMM;
    imm.addr=eip+1;
    imm.data_size=data_size;
    operand_read(&imm);
    sta.type=OPR_MEM;
    sta.addr=cpu.esp;
    sta.data_size=data_size;
    sta.sreg=SREG_SS;
    
    operand_read(&sta);
    imm.val=sta.val;
    operand_write(&imm);
    cpu.esp+=data_size/8;
    return len+data_size/8;
}
make_instr_func(popa){
    OPERAND po;
    int len=1,size=data_size/8;
    po.type=OPR_MEM;
    po.data_size=size*8;
    po.sreg=SREG_SS;
    po.addr = cpu.esp;
    operand_read(&po); cpu.edi = po.val; cpu.esp += size;

    po.addr = cpu.esp;
    operand_read(&po); cpu.esi = po.val; cpu.esp += size;

    po.addr = cpu.esp;
    operand_read(&po); cpu.ebp = po.val; cpu.esp += size; 
    po.addr = cpu.esp;  
    operand_read(&po);
    cpu.esp += size;

    po.addr = cpu.esp;
    operand_read(&po); cpu.ebx = po.val; cpu.esp += size; 

    po.addr = cpu.esp;
    operand_read(&po); cpu.edx = po.val; cpu.esp += size; 

    po.addr = cpu.esp;
    operand_read(&po); cpu.ecx = po.val; cpu.esp += size;

    po.addr = cpu.esp;
    operand_read(&po); cpu.eax = po.val; cpu.esp += size;
    return len;
}