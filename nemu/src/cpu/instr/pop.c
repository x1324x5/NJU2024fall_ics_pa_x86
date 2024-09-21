#include "cpu/instr.h"
/*
Put the implementations of `pop' instructions here.
*/
make_instr_func(pop_r_v){
    int len=1;
    
    OPERAND mem;
    
    
    mem.type = OPR_REG;
    mem.addr = opcode & 0x7;
    mem.data_size = data_size;
    
    opr_src.type=OPR_MEM;
    opr_src.addr=cpu.esp;
    opr_src.sreg=SREG_SS;
    opr_src.data_size=data_size;
    
    operand_read(&opr_src);
    mem.val=opr_src.val;
    operand_write(&mem);
    
    cpu.esp += data_size / 8;
    print_asm_1("pop", opr_src.data_size == 8 ? "b" : (opr_src.data_size == 16 ? "w" : "l"), len, &opr_src);
    return len;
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