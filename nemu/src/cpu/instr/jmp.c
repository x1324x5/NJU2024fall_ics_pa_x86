#include "cpu/instr.h"

make_instr_func(jmp_near)
{
        OPERAND rel;
        rel.type = OPR_IMM;
        rel.sreg = SREG_CS;
        rel.data_size = data_size;
        rel.addr = eip + 1;

        operand_read(&rel);

        int offset = sign_ext(rel.val, data_size);
        // thank Ting Xu from CS'17 for finding this bug
        print_asm_1("jmp", "", 1 + data_size / 8, &rel);

        cpu.eip += offset;

        return 1 + data_size / 8;
}
make_instr_func(jmp_short){
    OPERAND rel;
    rel.type=OPR_IMM;
    rel.data_size=8;
    rel.sreg=SREG_CS;
    rel.addr=eip+1;
    operand_read(&rel);
    int8_t offset=rel.val;
    print_asm_1("jmp","",2,&rel);
    cpu.eip+=offset;
    return 0;
}
make_instr_func(jmp_far_imm){
    OPERAND seg,offset;
    
    offset.type=OPR_IMM;
    offset.data_size=32;
    offset.sreg=SREG_CS;
    offset.addr=eip+1;
    operand_read(&offset);
    print_asm_1("jmp","",7,&offset);
    seg.type=OPR_IMM;
    seg.addr=eip+5;
    seg.data_size=16;
    seg.sreg=SREG_CS;
    operand_read(&seg);
    cpu.eip=offset.val;
    
    
    return 0;
}
make_instr_func(jmp_near_indirect){
   int len=1;
   OPERAND rel;
   rel.data_size=data_size;
   len+=modrm_rm(eip+1,&rel);
   operand_read(&rel);
   print_asm_1("jmp","",len,&rel);
   if(data_size==16)
        cpu.eip=rel.val & 0xFFFF;
   else
        cpu.eip=rel.val;
   return 0;
}