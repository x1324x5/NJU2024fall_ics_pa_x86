#include "cpu/instr.h"
/*
Put the implementations of `lidt' instructions here.
*/
make_instr_func(lidt){
    OPERAND m;
    m.data_size=16;
    int len=1;
    len+=modrm_rm(eip+1,&m);
    operand_read(&m);
    cpu.idtr.limit=m.val;

    if(data_size==32){
        m.data_size=32;
    }
    else{
        m.data_size=24;
    }
    m.addr+=2;
    operand_read(&m);
    cpu.idtr.base=m.val;
    print_asm_1("lidt","",len,&m);
    // printf("\n");
    // for(int i=-2;i<=20;++i)
    //     printf("%02x ",hw_mem[eip+i]);
    return len;
}