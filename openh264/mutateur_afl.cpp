// enveloppe AFL++ du mutateur grammatical H.264 de harness.cpp
#include "codec_api.h"
long WelsCreateDecoder(ISVCDecoder**){return 1;} void WelsDestroyDecoder(ISVCDecoder*){}
#include <cstdint>
#include <cstring>
#include <cstdlib>
extern "C" size_t LLVMFuzzerCustomMutator(uint8_t*,size_t,size_t,unsigned);
static uint32_t s=2463534242u; static uint32_t r(){s^=s<<13;s^=s>>17;s^=s<<5;return s;}
extern "C" size_t LLVMFuzzerMutate(uint8_t*d,size_t n,size_t max){ int k=1+r()%4; while(k--){ if(!n){if(max){d[0]=r();n=1;}continue;} size_t p=r()%n; switch(r()%5){case 0:d[p]^=1<<(r()&7);break;case 1:d[p]=r();break;case 2:d[p]+=r()%35-17;break;case 3:if(n<max){memmove(d+p+1,d+p,n-p);d[p]=r();n++;}break;default:if(n>1){memmove(d+p,d+p+1,n-p-1);n--;}}} return n; }
struct M{uint8_t*b;size_t c;};
extern "C" void*afl_custom_init(void*,unsigned seed){ s=seed|1; M*m=new M; m->c=1<<20; m->b=(uint8_t*)malloc(m->c); return m; }
extern "C" size_t afl_custom_fuzz(void*v,uint8_t*d,size_t n,uint8_t**o,uint8_t*,size_t,size_t max){ M*m=(M*)v; if(max>m->c)max=m->c; if(n>max)n=max; memcpy(m->b,d,n); size_t x=LLVMFuzzerCustomMutator(m->b,n,max,r()); *o=m->b; return x?x:n; }
extern "C" void afl_custom_deinit(void*v){ free(((M*)v)->b); delete (M*)v; }
