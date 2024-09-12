#include "cpu/cpu.h"

void _ZF(uint32_t ans){
    if(ans==0)
        cpu.eflags.ZF=1;
    else
        cpu.eflags.ZF=0;
}

void _32PF(uint32_t ans){
    int cnt=0;
    for(int i=0;i<8;++i){
        if((ans>>i)&1)
            cnt++;
    }
    if(cnt%2==1)
        cpu.eflags.PF=0;
    else
        cpu.eflags.PF=1;
}
void _CF_add(uint32_t src,uint32_t dest,size_t data_size){
    uint32_t x=(src&0xFFFFFFFF>>(32-data_size));
    uint32_t y=(dest&0xFFFFFFFF>>(32-data_size));
    uint32_t z=((x+y)&0xFFFFFFFF>>(32-data_size));
    if((z&0xFFFFFFFF>>(32-data_size))<x)
        cpu.eflags.CF=1;
    else
        cpu.eflags.CF=0;
}
void _SF(uint32_t ans,size_t data_size){
    ans=ans & (0xFFFFFFFF >> (32 - data_size));
    ans=ans >> (data_size-1);
    cpu.eflags.SF=ans;
}
void _OF_add(uint32_t src,uint32_t dest,size_t data_size){
    uint32_t ans=src+dest;
    uint32_t src_=(src>>(data_size-1))&1;
    uint32_t des_=(dest>>(data_size-1))&1;
    uint32_t ans_=(ans>>(data_size-1))&1;
    if((src_ ==des_)&& (ans_ != src_))
        cpu.eflags.OF=1;
    else
        cpu.eflags.OF=0;
}

uint32_t alu_add(uint32_t src, uint32_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_add(src, dest, data_size);
#else
    uint32_t ans=src+dest;
    _OF_add(src,dest,data_size);
    _CF_add(src,dest,data_size);
    ans=ans & (0xFFFFFFFF >> (32 - data_size));
    _ZF(ans);
    _32PF(ans);
    _SF(src+dest,data_size);
    return ans;
#endif
}
void _OF_adc(uint32_t src,uint32_t dest,size_t data_size){
    uint32_t ans=src+dest+cpu.eflags.CF;
    uint32_t src_=(src>>(data_size-1))&1;
    uint32_t des_=(dest>>(data_size-1))&1;
    uint32_t ans_=(ans>>(data_size-1))&1;
    if((src_ ==des_)&& (ans_ != src_))
        cpu.eflags.OF=1;
    else
        cpu.eflags.OF=0;
}
void _CF_adc(uint32_t src,uint32_t dest,size_t data_size){
    uint32_t x=(src&0xFFFFFFFF>>(32-data_size));
    uint32_t y=(dest&0xFFFFFFFF>>(32-data_size));
    uint32_t z=((x+y+cpu.eflags.CF)&(0xFFFFFFFF>>(32-data_size)));
    if(z==x && cpu.eflags.CF==1)
        cpu.eflags.CF=1;
    else if (z==x && cpu.eflags.CF==0)
        cpu.eflags.CF=0;
    else if (z<x)
        cpu.eflags.CF=1;
    else
        cpu.eflags.CF=0;
}
uint32_t alu_adc(uint32_t src, uint32_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_adc(src, dest, data_size);
#else
	uint32_t ans=src+dest+cpu.eflags.CF;
	ans&=(0xFFFFFFFF>>(32-data_size));
	_ZF(ans);
	_SF(ans,data_size);
	_32PF(ans);
	_OF_adc(src,dest,data_size);
	_CF_adc(src,dest,data_size);
	return ans;
#endif
}
void _OF_sub(uint32_t src,uint32_t dest,size_t data_size){
    uint32_t _dest=(dest>>(data_size-1))&1;
    uint32_t _src=(src>>(data_size-1))&1;
    uint32_t _ans=((dest-src)>>(data_size-1))&1;
    if(_dest==_src){
        cpu.eflags.OF=0;
    }
    else{
        if(_dest!= _ans){
            cpu.eflags.OF=1;
        }
        else{
            cpu.eflags.OF=0;
        }
    }
}
void _CF_sub(uint32_t src,uint32_t dest,size_t data_size){
    uint32_t x=(src&0xFFFFFFFF>>(32-data_size));
    uint32_t y=(dest&0xFFFFFFFF>>(32-data_size));
    if(y<x)
        cpu.eflags.CF=1;
    else
        cpu.eflags.CF=0;
}
uint32_t alu_sub(uint32_t src, uint32_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_sub(src, dest, data_size);
#else
	uint32_t ans=dest-src;
	ans&=(0xFFFFFFFF>>(32-data_size));
	_ZF(ans);
	_SF(ans,data_size);
	_32PF(ans);
	_OF_sub(src,dest,data_size);
	_CF_sub(src,dest,data_size);
	return ans;
#endif
}

void _OF_sbb(uint32_t src,uint32_t dest,size_t data_size){
    uint32_t _dest=(dest>>(data_size-1))&1;
    uint32_t _src=(src>>(data_size-1))&1;
    uint32_t _ans=((dest-src-cpu.eflags.CF)>>(data_size-1))&1;
    if(_dest==_src){
        cpu.eflags.OF=0;
    }
    else{
        if(_dest!=_ans){
            cpu.eflags.OF=1;
        }
        else{
            cpu.eflags.OF=0;
        }
    }
}
void _CF_sbb(uint32_t src,uint32_t dest,size_t data_size){
    uint32_t x=(src&0xFFFFFFFF>>(32-data_size));
    uint32_t y=(dest&0xFFFFFFFF>>(32-data_size));
    uint32_t z=((y-x-cpu.eflags.CF)&(0xFFFFFFFF>>(32-data_size)));
    if(z==y && cpu.eflags.CF==1)
        cpu.eflags.CF=1;
    else if (z==y && cpu.eflags.CF==0)
        cpu.eflags.CF=0;
    else if (z>y)
        cpu.eflags.CF=1;
    else
        cpu.eflags.CF=0;
}
uint32_t alu_sbb(uint32_t src, uint32_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_sbb(src, dest, data_size);
#else
	uint64_t ans=dest-src-cpu.eflags.CF;
	ans&=(0xFFFFFFFF>>(32-data_size));
	_ZF(ans);
	_SF(ans,data_size);
	_32PF(ans);
    _OF_sbb(src,dest,data_size);
    _CF_sbb(src,dest,data_size);
	return ans;
#endif
}

void _64ZF(uint64_t ans){
    if(ans==0)
	    cpu.eflags.ZF=1;
	else
	    cpu.eflags.ZF=0;
}
void _64SF(uint64_t ans,size_t data_size){
    ans=ans&(0xFFFFFFFF>>(64-data_size));
    ans=ans>>(data_size-1);
    cpu.eflags.SF=ans;
}
void _64PF(uint64_t ans){
    int cnt=0;
    for(int i=0;i<8;++i){
        if((ans>>i)&1)
            cnt++;
    }
    if(cnt%2==1)
        cpu.eflags.PF=0;
    else
        cpu.eflags.PF=1;
}
uint64_t alu_mul(uint32_t src, uint32_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_mul(src, dest, data_size);
#else
	uint64_t _src=src,_dest=dest;
	uint64_t ans=_src*_dest;
	if((ans>>data_size)!=0){
	    cpu.eflags.OF=1;
	    cpu.eflags.CF=1;
	}
	else{
	    cpu.eflags.CF=0;
	    cpu.eflags.OF=0;
	}
	_64ZF(ans);
	_64SF(ans,data_size);
	_64PF(ans);
	return ans;
#endif
}

int64_t alu_imul(int32_t src, int32_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_imul(src, dest, data_size);
#else
	int64_t _src=src,_dest=dest;
	int64_t ans=_src*_dest;
	_64PF(ans);
	_64ZF(ans);
	_64SF(ans,data_size);
	uint64_t sig=(ans>>(data_size-1))&(0xFFFFFFFFFFFFFFFF>>(64-data_size));
	if ((sig==1 && ((ans>>data_size)==0xFFFFFFFFFFFFFFFF)>>(64-data_size))||(sig==0 && (ans>>data_size==0))){
	    cpu.eflags.OF=0;
	    cpu.eflags.CF=0;
	}
	else{
	    cpu.eflags.CF=1;
	    cpu.eflags.OF=1;
	}
	return ans;
#endif
}

// need to implement alu_mod before testing
uint32_t alu_div(uint64_t src, uint64_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_div(src, dest, data_size);
#else
	printf("\e[0;31mPlease implement me at alu.c\e[0m\n");
	fflush(stdout);
	assert(0);
	return 0;
#endif
}

// need to implement alu_imod before testing
int32_t alu_idiv(int64_t src, int64_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_idiv(src, dest, data_size);
#else
	printf("\e[0;31mPlease implement me at alu.c\e[0m\n");
	fflush(stdout);
	assert(0);
	return 0;
#endif
}

uint32_t alu_mod(uint64_t src, uint64_t dest)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_mod(src, dest);
#else
	printf("\e[0;31mPlease implement me at alu.c\e[0m\n");
	fflush(stdout);
	assert(0);
	return 0;
#endif
}

int32_t alu_imod(int64_t src, int64_t dest)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_imod(src, dest);
#else
	printf("\e[0;31mPlease implement me at alu.c\e[0m\n");
	fflush(stdout);
	assert(0);
	return 0;
#endif
}

uint32_t alu_and(uint32_t src, uint32_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_and(src, dest, data_size);
#else
    uint32_t ans=(src&dest)&(0xFFFFFFFF>>(32-data_size));
    _ZF(ans);
    _32PF(ans);
    _SF(ans,data_size);
    cpu.eflags.OF=0;
    cpu.eflags.CF=0;
	return (src&dest)&(0xFFFFFFFF>>(32-data_size));
#endif
}

uint32_t alu_xor(uint32_t src, uint32_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_xor(src, dest, data_size);
#else
	uint32_t ans=(src^dest)&(0xFFFFFFFF>>(32-data_size));
    _ZF(ans);
    _32PF(ans);
    _SF(ans,data_size);
    cpu.eflags.OF=0;
    cpu.eflags.CF=0;
	return (src^dest)&(0xFFFFFFFF>>(32-data_size));
#endif
}

uint32_t alu_or(uint32_t src, uint32_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_or(src, dest, data_size);
#else
	uint32_t ans=(src|dest)&(0xFFFFFFFF>>(32-data_size));
    _ZF(ans);
    _32PF(ans);
    _SF(ans,data_size);
    cpu.eflags.OF=0;
    cpu.eflags.CF=0;
	return (src|dest)&(0xFFFFFFFF>>(32-data_size));
#endif
}

uint32_t alu_shl(uint32_t src, uint32_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_shl(src, dest, data_size);
#else
	uint32_t base=dest&(0xFFFFFFFF>>(32-data_size));
	uint32_t pre_ans=base<<src;
	pre_ans&=(0xFFFFFFFF>>(32-data_size));
	_ZF(pre_ans);
	_SF(pre_ans,data_size);
	_32PF(pre_ans);
	cpu.eflags.CF=((base>>(data_size-src))&1);
	return pre_ans;
#endif
}

uint32_t alu_shr(uint32_t src, uint32_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_shr(src, dest, data_size);
#else
	uint32_t base=dest&(0xFFFFFFFF>>(32-data_size));
	uint32_t pre_ans=base>>src;
	pre_ans&=(0xFFFFFFFF>>(32-data_size));
	_ZF(pre_ans);
	_SF(pre_ans,data_size);
	_32PF(pre_ans);
	cpu.eflags.CF=(base>>(src-1))&1;
	return pre_ans;
#endif
}

uint32_t alu_sar(uint32_t src, uint32_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_sar(src, dest, data_size);
#else
	uint32_t sig=(dest>>(data_size-1))&1;
	uint32_t base=(dest&(0xFFFFFFFF>>(32-data_size)));
	uint32_t pre_ans=(base>>src);
	uint32_t ans=pre_ans;
	if(sig==1){
	    uint32_t tmp=(0xFFFFFFFF<<(data_size-src));
	    tmp&=(0xFFFFFFFF>>(32-data_size));
	    ans=pre_ans|tmp;
	}
	_ZF(ans);
	_SF(ans,data_size);
	_32PF(ans);
	cpu.eflags.CF=(base>>(src-1))&1;
	return ans;
#endif
}

uint32_t alu_sal(uint32_t src, uint32_t dest, size_t data_size)
{
#ifdef NEMU_REF_ALU
	return __ref_alu_sal(src, dest, data_size);
#else
	uint32_t base=(dest&(0xFFFFFFFF>>(32-data_size)));
	uint32_t pre_ans=(base<<src)&(0xFFFFFFFF>>(32-data_size));
	uint32_t ans=pre_ans;
	_ZF(ans);
	_SF(ans,data_size);
	_32PF(ans);
	cpu.eflags.CF=(dest>>(data_size-src))&1;
	return ans;
#endif
}
