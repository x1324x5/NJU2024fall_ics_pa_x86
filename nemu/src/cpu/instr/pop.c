#include "cpu/instr.h"
/*
Put the implementations of `pop' instructions here.
*/
make_instr_func(pop_r_v){
    int len=1;
    print_asm_1("pop", opr_src.data_size == 8 ? "b" : (opr_src.data_size == 16 ? "w" : "l"), len, &opr_src);
    OPERAND reg, mem;

    
    reg.type = OPR_REG;
    reg.addr = opcode & 0x7; 
    reg.data_size = data_size;

    
    mem.type = OPR_MEM;
    mem.addr = cpu.esp;
    mem.sreg = SREG_SS;
    mem.data_size = data_size;

    
    operand_read(&mem);
    reg.val = mem.val;

    
    operand_write(&reg);

    
    cpu.esp += data_size / 8;

    return len;
}

make_instr_func(pop_rm_v){
    OPERAND rm, mem;
    int len = 1;

    
    len += modrm_rm(eip + 1, &rm);
    rm.data_size = data_size;

    
    mem.type = OPR_MEM;
    mem.addr = cpu.esp;
    mem.sreg = SREG_SS;
    mem.data_size = data_size;

    
    operand_read(&mem);
    rm.val = mem.val;

    
    operand_write(&rm);

    cpu.esp += data_size / 8;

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