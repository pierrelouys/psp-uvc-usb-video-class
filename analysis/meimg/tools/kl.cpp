#include <cstdio>
#include <cstdlib>
#include <cstring>
typedef unsigned char u8;
extern "C" int decompress_kle(u8 *outBuf, int outSize, u8 *inBuf, void **end, int isKl4e);
int main(int c,char**v){FILE*f=fopen(v[1],"rb");fseek(f,0,SEEK_END);long n=ftell(f);fseek(f,0,SEEK_SET);u8*in=(u8*)malloc(n);fread(in,1,n,f);fclose(f);
int cap=4*1024*1024;u8*out=(u8*)calloc(1,cap);void*e=0;int r=decompress_kle(out,cap,in+4,&e,1);printf("ret=%d\n",r);
if(r>0){f=fopen(v[2],"wb");fwrite(out,1,r,f);fclose(f);}return 0;}
