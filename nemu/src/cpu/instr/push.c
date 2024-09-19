#include "cpu/instr.h"
/*
Put the implementations of `push' instructions here.
*/

make_instr_func(push_r_v){
    // printf("--------------------------------------------------------------------\n");
    OPERAND re,sta;
    // printf("data_size:%d\n",data_size);
    int len=1;
    re.type=OPR_REG;
    re.addr=opcode&0x7;
    re.data_size=32;
    re.sreg=SREG_SS;
    operand_read(&re);
    cpu.esp-=data_size/8;
    sta.type=OPR_MEM;
    sta.addr=cpu.esp;
    sta.data_size=data_size;
    sta.sreg=SREG_SS;
    sta.val=re.val;
    operand_write(&sta);
    // printf(",,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,\n");
    return len;
}
make_instr_func(push_i_v){
    OPERAND imm,sta;
    int len=1;
    imm.type=OPR_IMM;
    imm.addr=eip+1;
    imm.data_size=data_size;
    operand_read(&imm);
    
    cpu.esp-=data_size/8;
    
    sta.type=OPR_MEM;
    sta.addr=cpu.esp;
    sta.data_size=data_size;
    sta.sreg=SREG_SS;
    sta.val=imm.val;
    
    operand_write(&sta);
    
    
    return len+data_size/8;
}
make_instr_func(push_rm_v){
    OPERAND rm,sta;
    int len=1;
    len+=modrm_rm(eip+1,&rm);
    rm.data_size=data_size;
    operand_read(&rm);
    
    cpu.esp-=data_size/8;
    
    sta.type=OPR_MEM;
    sta.addr=cpu.esp;
    sta.data_size=data_size;
    sta.sreg=SREG_SS;
    sta.val=rm.val;
    operand_write(&sta);
    
    return len;
}
make_instr_func(push_i_b){
    OPERAND imm,sta;
    
    int len=1;
    imm.type=OPR_IMM;
    imm.addr=eip+1;
    imm.data_size=8;
    operand_read(&imm);
    uint32_t ans=sign_ext(imm.val,data_size);
    cpu.esp-=data_size/8;
    
    sta.type=OPR_MEM;
    sta.addr=cpu.esp;
    sta.data_size=data_size;
    sta.sreg=SREG_SS;
    sta.val=ans;
    operand_write(&sta);
    return len+1;
    
}
make_instr_func(pusha){
    int datasize=cpu.eflags.DF?16:32;
    int len=1;
    uint32_t tmp=cpu.esp;
    uint32_t regs[8]={cpu.eax,cpu.ecx,cpu.edx,cpu.ebx,tmp,cpu.ebp,cpu.esi,cpu.edi};
    for(int i=0;i<8;++i)   {
        cpu.esp-=datasize/8;
        OPERAND pu;
        pu.type=OPR_MEM;
        pu.data_size=datasize;
        pu.addr=cpu.esp;
        pu.sreg=SREG_SS;
        pu.val=regs[i];
        operand_write(&pu);
    }
    return len;
}