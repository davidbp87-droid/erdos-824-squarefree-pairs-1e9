// Second implementation: no rem-division. Segmented: sig=1,bad=0; for each prime p<=X,
// multiples of p get sig*=p+1, multiples of p^2 (p<=sqrt X) marked bad. Collect, qsort, count runs.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
static int cmpu32(const void*a,const void*b){uint32_t x=*(uint32_t*)a,y=*(uint32_t*)b;return (x>y)-(x<y);}
int main(int argc,char**argv){
 uint64_t X=strtoull(argv[1],0,10);
 char*comp=calloc(X+1,1); uint32_t*primes=malloc((X/10+100)*4); int np=0;
 for(uint64_t i=2;i<=X;i++)if(!comp[i]){primes[np++]=(uint32_t)i; if(i*i<=X)for(uint64_t j=i*i;j<=X;j+=i)comp[j]=1;}
 free(comp);
 const uint32_t SEG=1<<20; uint64_t*sig=malloc(SEG*8); unsigned char*bad=malloc(SEG);
 size_t cap=1<<20,len=0; uint32_t*a=malloc(cap*4); uint64_t maxsig=0;
 for(uint64_t slo=1;slo<=X;slo+=SEG){uint64_t shi=slo+SEG-1;if(shi>X)shi=X;uint32_t sz=shi-slo+1;
  for(uint32_t i=0;i<sz;i++){sig[i]=1;bad[i]=0;}
  for(int pi=0;pi<np;pi++){uint64_t p=primes[pi]; uint64_t start=((slo+p-1)/p)*p;
    for(uint64_t m=start;m<=shi;m+=p)sig[m-slo]*=(p+1);
    if(p*p<=X){uint64_t q=p*p; uint64_t s2=((slo+q-1)/q)*q; for(uint64_t m=s2;m<=shi;m+=q)bad[m-slo]=1;}
  }
  for(uint32_t i=0;i<sz;i++)if(!bad[i]){if(sig[i]>0xffffffffULL){fprintf(stderr,"overflow\n");return 3;} if(sig[i]>maxsig)maxsig=sig[i];
    if(len==cap){cap*=2;a=realloc(a,cap*4);} a[len++]=(uint32_t)sig[i];}
  fprintf(stderr,"seg to %llu len=%zu\n",(unsigned long long)shi,len);
 }
 qsort(a,len,4,cmpu32); uint64_t pairs=0,distinct=0,maxfiber=0;
 for(size_t i=0;i<len;){size_t j=i+1;while(j<len&&a[j]==a[i])j++;uint64_t r=j-i;pairs+=r*(r-1)/2;distinct++;if(r>maxfiber)maxfiber=r;i=j;}
 printf("X=%llu Q=%zu hprime=%llu distinct_sigma=%llu max_fiber=%llu max_sigma=%llu\n",(unsigned long long)X,len,(unsigned long long)pairs,(unsigned long long)distinct,(unsigned long long)maxfiber,(unsigned long long)maxsig);
 return 0;
}
