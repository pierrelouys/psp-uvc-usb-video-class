#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "allegrex.h"
/* usage: dis file.prx fileoffset_of_text vaddr_start vaddr_end ; text vaddr 0 maps to file offset 0xA0 */
int main(int argc,char**argv){
  FILE*f=fopen(argv[1],"rb"); long base=strtol(argv[2],0,0);
  unsigned s=strtoul(argv[3],0,0), e=strtoul(argv[4],0,0), a;
  for(a=s;a<e;a+=4){unsigned w; fseek(f,base+a,SEEK_SET); fread(&w,4,1,f);
    printf("%05X: %08X  %s\n",a,w,allegrex_disassemble(w,a,1));}
  return 0;}
