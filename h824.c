// Exact h'(X): pairs a<b<=X, a,b squarefree, sigma(a)=sigma(b). Erdős #824 squarefree variant.
// Segmented multiplicative sieve: rem division by primes <=sqrt(X); sigma=prod(p+1).
// Sigma values hashed into 256 bucket files per 1e8 chunk (checkpoint marker per chunk),
// then each bucket sorted in RAM and equal runs counted. Equal sigma -> same bucket.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
#include <sys/stat.h>
static uint64_t splitmix64(uint64_t x){x+=0x9e3779b97f4a7c15ULL;x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;x=(x^(x>>27))*0x94d049bb133111ebULL;return x^(x>>31);}
static int cmpu32(const void*a,const void*b){uint32_t x=*(uint32_t*)a,y=*(uint32_t*)b;return (x>y)-(x<y);}
int main(int argc,char**argv){
 if(argc<3){fprintf(stderr,"usage: %s X workdir [count_upto_chunks]\n",argv[0]);return 2;}
 uint64_t X=strtoull(argv[1],0,10); const char*wd=argv[2];
 mkdir(wd,0777);
 uint64_t CH=100000000ULL; if(X<CH)CH=X;
 int nch=(int)((X+CH-1)/CH);
 // primes to sqrt(X)
 uint32_t lim=(uint32_t)sqrt((double)X)+1;
 char*comp=calloc(lim+1,1); uint32_t*primes=malloc((lim+1)*4); int np=0;
 for(uint32_t i=2;i<=lim;i++)if(!comp[i]){primes[np++]=i;if((uint64_t)i*i<=lim)for(uint64_t j=(uint64_t)i*i;j<=lim;j+=i)comp[j]=1;}
 const uint32_t SEG=1<<20;
 uint32_t*rem=malloc(SEG*4); uint64_t*sig=malloc(SEG*8); unsigned char*bad=malloc(SEG);
 uint32_t*buf[256]; int bufn[256]={0};
 for(int b=0;b<256;b++)buf[b]=malloc(8192*4);
 uint64_t totalQ=0; uint64_t maxsig=0; uint64_t chunkmax[10000]={0};
 for(int c=0;c<nch;c++){
   uint64_t lo=c*CH+1, hi=(c+1)*CH; if(hi>X)hi=X;
   char marker[1024]; snprintf(marker,sizeof marker,"%s/chunk%d.done",wd,c);
   FILE*mf=fopen(marker,"r");
   if(mf){uint64_t q,ms; if(fscanf(mf,"%llu %llu",(unsigned long long*)&q,(unsigned long long*)&ms)==2){totalQ+=q; if(ms>maxsig)maxsig=ms; chunkmax[c]=maxsig;} fclose(mf); fprintf(stderr,"chunk %d cached Q=%llu\n",c,(unsigned long long)q); continue;}
   FILE*bf[256];
   for(int b=0;b<256;b++){char fn[1024];snprintf(fn,sizeof fn,"%s/c%d_b%03d.bin",wd,c,b);bf[b]=fopen(fn,"wb");bufn[b]=0;}
   uint64_t Q=0;
   for(uint64_t slo=lo;slo<=hi;slo+=SEG){
     uint64_t shi=slo+SEG-1; if(shi>hi)shi=hi; uint32_t sz=shi-slo+1;
     for(uint32_t i=0;i<sz;i++){rem[i]=(uint32_t)(slo+i);sig[i]=1;bad[i]=0;}
     if(slo==1){ /* n=1: squarefree, sigma=1, rem=1 handled */ }
     for(int pi=0;pi<np;pi++){uint32_t p=primes[pi]; if((uint64_t)p*p>hi && p>hi)break;
       uint64_t start=((slo+p-1)/p)*(uint64_t)p;
       for(uint64_t m=start;m<=shi;m+=p){uint32_t i=m-slo; if(bad[i])continue;
         // p divides original n; rem still divisible by p (smaller primes removed only)
         rem[i]/=p; if(rem[i]%p==0)bad[i]=1; else sig[i]*=(uint64_t)(p+1);
       }
     }
     for(uint32_t i=0;i<sz;i++){if(bad[i])continue; uint64_t s=sig[i]; if(rem[i]>1)s*= (uint64_t)rem[i]+1;
       if(s>0xffffffffULL){fprintf(stderr,"sigma overflow at %llu\n",(unsigned long long)(slo+i));return 3;}
       if(s>maxsig)maxsig=s; Q++;
       int b=splitmix64(s)&255; buf[b][bufn[b]++]=(uint32_t)s;
       if(bufn[b]==8192){fwrite(buf[b],4,8192,bf[b]);bufn[b]=0;}
     }
   }
   for(int b=0;b<256;b++){if(bufn[b])fwrite(buf[b],4,bufn[b],bf[b]);fclose(bf[b]);}
   mf=fopen(marker,"w");fprintf(mf,"%llu %llu\n",(unsigned long long)Q,(unsigned long long)maxsig);fclose(mf);
   totalQ+=Q; chunkmax[c]=maxsig; fprintf(stderr,"chunk %d [%llu,%llu] Q=%llu cumQ=%llu maxsig=%llu\n",c,(unsigned long long)lo,(unsigned long long)hi,(unsigned long long)Q,(unsigned long long)totalQ,(unsigned long long)maxsig); fflush(stderr);
 }
 // count prefixes requested: argv[3] comma list of chunk counts, default all
 int counts[64]; int nc=0;
 if(argc>3){char*s=strdup(argv[3]),*tok=strtok(s,",");while(tok){counts[nc++]=atoi(tok);tok=strtok(0,",");}}
 else counts[nc++]=nch;
 for(int ci=0;ci<nc;ci++){int k=counts[ci]; uint64_t pairs=0,distinct=0,maxfiber=0,Q=0;
   for(int b=0;b<256;b++){
     size_t cap=1<<20,len=0; uint32_t*a=malloc(cap*4);
     for(int c=0;c<k;c++){char fn[1024];snprintf(fn,sizeof fn,"%s/c%d_b%03d.bin",wd,c,b);FILE*f=fopen(fn,"rb");if(!f){perror(fn);return 4;}
       while(1){if(len==cap){cap*=2;a=realloc(a,cap*4);} size_t r=fread(a+len,4,cap-len,f); len+=r; if(r==0)break;} fclose(f);}
     qsort(a,len,4,cmpu32); Q+=len;
     for(size_t i=0;i<len;){size_t j=i+1;while(j<len&&a[j]==a[i])j++;uint64_t run=j-i;pairs+=run*(run-1)/2;distinct++;if(run>maxfiber)maxfiber=run;i=j;}
     free(a);
   }
   uint64_t upto=k*CH; if(upto>X)upto=X;
   printf("X=%llu Q=%llu hprime=%llu distinct_sigma=%llu max_fiber=%llu max_sigma=%llu\n",(unsigned long long)upto,(unsigned long long)Q,(unsigned long long)pairs,(unsigned long long)distinct,(unsigned long long)maxfiber,(unsigned long long)chunkmax[k-1]);
   fflush(stdout);
 }
 return 0;
}
