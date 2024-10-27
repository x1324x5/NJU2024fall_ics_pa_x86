#include "common.h"
#include "memory.h"
#include "string.h"
#include<stdio.h>
#include <elf.h>

#ifdef HAS_DEVICE_IDE
#define ELF_OFFSET_IN_DISK 0
#endif

#define STACK_SIZE (1 << 20)

void ide_read(uint8_t *, uint32_t, uint32_t);
void create_video_mapping();
uint32_t get_ucr3();

uint32_t loader()
{
	Elf32_Ehdr *elf;
	Elf32_Phdr *ph, *eph;
#ifdef HAS_DEVICE_IDE
	uint8_t buf[4096];
	ide_read(buf, ELF_OFFSET_IN_DISK, 4096);
	elf = (void *)buf;
	Log("ELF loading from hard disk.");
#else
    // BREAK_POINT
    // BREAK_POINT
	elf = (void *)0x0;

// 	Log("ELF loading from ram disk.");
	BREAK_POINT 
#endif
	/* Load each program segment */
    
	ph = (void *)elf + elf->e_phoff;
	eph = ph + elf->e_phnum;
// 	BREAK_POINT
    printf("%d------------------------------------------------------------\n",eph-ph);
	for (; ph < eph; ph++)
	{
		if (ph->p_type == PT_LOAD)
		{

			// remove this panic!!!
// 			panic("Please implement the loader");
            uint8_t *st=(uint8_t *)mm_malloc(ph->p_vaddr,ph->p_memsz); //page
            // uint8_t *st=(uint8_t *)ph->p_vaddr;
            memcpy(st,(uint8_t *)elf+ph->p_offset,ph->p_filesz);
            memset(st+ph->p_filesz,0,ph->p_memsz-ph->p_filesz);

/* TODO: copy the segment from the ELF file to its proper memory area */

/* TODO: zeror the memory area [vaddr + file_sz, vaddr + mem_sz) */

#ifdef IA32_PAGE
			/* Record the program break for future use */
			extern uint32_t brk;
			uint32_t new_brk = ph->p_vaddr + ph->p_memsz - 1;
			if (brk < new_brk)
			{
				brk = new_brk;
			}
#endif
		}
	}
    // BREAK_POINT
	volatile uint32_t entry = elf->e_entry;
// BREAK_POINT
#ifdef IA32_PAGE
	mm_malloc(KOFFSET - STACK_SIZE, STACK_SIZE);
#ifdef HAS_DEVICE_VGA
	create_video_mapping();
#endif
	write_cr3(get_ucr3());
#endif
    // BREAK_POINT
	return entry;
}
