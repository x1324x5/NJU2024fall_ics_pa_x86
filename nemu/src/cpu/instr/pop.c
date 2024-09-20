#include "cpu/instr.h"
/*
Put the implementations of `pop' instructions here.
*/
make_instr_func(pop_r_v){
    OPERAND reg, mem;
    int len = 1; // 指令长度

    // 设置寄存器操作数
    reg.type = OPR_REG;
    reg.addr = opcode & 0x7; // 获取目的寄存器
    reg.data_size = data_size;

    // 设置内存操作数（栈顶）
    mem.type = OPR_MEM;
    mem.addr = cpu.esp; // 栈顶地址
    mem.sreg = SREG_SS; // 段寄存器
    mem.data_size = data_size;

    // 从栈顶读取值到寄存器
    operand_read(&mem);
    reg.val = mem.val;

    // 写入寄存器
    operand_write(&reg);

    // 更新栈指针
    cpu.esp += data_size / 8;

    return len;
}

make_instr_func(pop_rm_v){
    OPERAND rm, mem;
    int len = 1;

    // 解析 ModR/M 字节，获取 rm 操作数
    len += modrm_rm(eip + 1, &rm);
    rm.data_size = data_size;

    // 设置内存操作数（栈顶）
    mem.type = OPR_MEM;
    mem.addr = cpu.esp;
    mem.sreg = SREG_SS;
    mem.data_size = data_size;

    // 从栈顶读取值到 rm
    operand_read(&mem);
    rm.val = mem.val;

    // 写入内存/寄存器（基于 rm 的 type）
    operand_write(&rm);

    // 更新栈指针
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