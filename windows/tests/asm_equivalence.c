/* Native Windows ABI assembly equivalence test, run on Linux x86-64.
 * Link original and converted (new_ prefix) GNU assembly objects.
 * Does not execute MASM itself; see README-NATIVE.md. LGPL-2.1.
 */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define ABI __attribute__((ms_abi))
#define D36(n) extern void ABI n(float*,float*,float*,const float*,float*); extern void ABI new_##n(float*,float*,float*,const float*,float*);
#define D64(n) extern void ABI n(float*,float*,float*); extern void ABI new_##n(float*,float*,float*);
#define MONO(n,T) extern int ABI n(float*,float*,T*,int); extern int ABI new_##n(float*,float*,T*,int);
#define STEREO(n,T) extern int ABI n(float*,float*,float*,T*,int); extern int ABI new_##n(float*,float*,float*,T*,int);
D36(INT123_dct36_avx) D36(INT123_dct36_x86_64)
D64(INT123_dct64_real_avx) D64(INT123_dct64_real_x86_64)
MONO(INT123_synth_1to1_x86_64_accurate_asm,short)
MONO(INT123_synth_1to1_s32_x86_64_asm,int32_t)
MONO(INT123_synth_1to1_real_x86_64_asm,float)
STEREO(INT123_synth_1to1_s_x86_64_accurate_asm,short)
STEREO(INT123_synth_1to1_s32_s_x86_64_asm,int32_t)
STEREO(INT123_synth_1to1_real_s_x86_64_asm,float)
STEREO(INT123_synth_1to1_s_avx_accurate_asm,short)
STEREO(INT123_synth_1to1_s32_s_avx_asm,int32_t)
STEREO(INT123_synth_1to1_real_s_avx_asm,float)
extern unsigned ABI INT123_getcpuflags(uint32_t*);
extern unsigned ABI new_INT123_getcpuflags(uint32_t*);
static uint32_t seed=0x12345678;
static unsigned count=0;
static uint32_t rnd(void) { seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;return seed; }
static void fill(float *p, unsigned n, float scale) { for(unsigned i=0;i<n;++i) p[i]=((int32_t)(rnd()&0xffff)-32768)*(scale/32768.f); }
#define AL _Alignas(64)
#define CHECK(x,n) do { if(!(x)) { fprintf(stderr,"FAIL %s at trial %u\n",#n,t); return 1; } } while(0)
#define RUN36(n) do { AL float a[64],b[64],o1[64],o2[64],p1[64],p2[64],w[64],s1[640],s2[640];fill(a,64,scale);memcpy(b,a,sizeof a);fill(o1,64,scale);memcpy(p1,o1,sizeof o1);fill(o2,64,scale);memcpy(p2,o2,sizeof o2);fill(w,64,1);memset(s1,0x55,sizeof s1);memcpy(s2,s1,sizeof s1);n(a,o1,o2,w,s1);new_##n(b,p1,p2,w,s2);CHECK(!memcmp(a,b,sizeof a)&&!memcmp(o1,p1,sizeof o1)&&!memcmp(o2,p2,sizeof o2)&&!memcmp(s1,s2,sizeof s1),n);++count; }while(0)
#define RUN64(n) do { AL float a[64],b[64],o1[512],o2[512],p1[512],p2[512];fill(a,64,scale);memcpy(b,a,sizeof a);memset(o1,0x55,sizeof o1);memset(o2,0x55,sizeof o2);memcpy(p1,o1,sizeof o1);memcpy(p2,o2,sizeof o2);n(o1+(t%16),o2+(t%16),a);new_##n(p1+(t%16),p2+(t%16),b);CHECK(!memcmp(a,b,sizeof a)&&!memcmp(o1,p1,sizeof o1)&&!memcmp(o2,p2,sizeof o2),n);++count;}while(0)
#define RUNMONO(n,T) do { AL T a[128],b[128];memset(a,0x55,sizeof a);memcpy(b,a,sizeof a);int r=n(win,left,a,t%16),s=new_##n(win,left,b,t%16);CHECK(r==s&&!memcmp(a,b,sizeof a),n);++count;}while(0)
#define RUNST(n,T) do { AL T a[128],b[128];memset(a,0x55,sizeof a);memcpy(b,a,sizeof a);int r=n(win,left,right,a,t%16),s=new_##n(win,left,right,b,t%16);CHECK(r==s&&!memcmp(a,b,sizeof a),n);++count;}while(0)
int main(void) {
    unsigned t=0;uint32_t a[5],b[5];int avx=__builtin_cpu_supports("avx")!=0;
    CHECK(INT123_getcpuflags(a)==new_INT123_getcpuflags(b)&&!memcmp(a,b,sizeof a),INT123_getcpuflags);++count;
    for(t=0;t<1000;++t){
        float scale=(t%4==0)?0.f:(t%4==1)?1.f:(t%4==2)?32768.f:0.00001f;
        AL float win[1088],left[512],right[512];fill(win,1088,scale);fill(left,512,1);fill(right,512,1);
        RUN36(INT123_dct36_x86_64);RUN64(INT123_dct64_real_x86_64);
        RUNMONO(INT123_synth_1to1_x86_64_accurate_asm,short);RUNMONO(INT123_synth_1to1_s32_x86_64_asm,int32_t);RUNMONO(INT123_synth_1to1_real_x86_64_asm,float);
        RUNST(INT123_synth_1to1_s_x86_64_accurate_asm,short);RUNST(INT123_synth_1to1_s32_s_x86_64_asm,int32_t);RUNST(INT123_synth_1to1_real_s_x86_64_asm,float);
        if(avx){RUN36(INT123_dct36_avx);RUN64(INT123_dct64_real_avx);RUNST(INT123_synth_1to1_s_avx_accurate_asm,short);RUNST(INT123_synth_1to1_s32_s_avx_asm,int32_t);RUNST(INT123_synth_1to1_real_s_avx_asm,float);}
    }
    printf("PASS: %u exact comparisons; AVX %s\n",count,avx?"executed":"skipped");return 0;
}
