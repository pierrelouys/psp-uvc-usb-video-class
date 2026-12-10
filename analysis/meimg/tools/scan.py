import struct,sys
d=open('me_out.bin','rb').read()
base=0x88300000
n=len(d)//4
W=struct.unpack('<%dI'%n,d[:n*4])
regs={}
hits=[]
targets={0xBFC0:'BFC0',0xBC10:'BC10'}
lui={}  # reg -> (val, idx)
for i,w in enumerate(W):
    op=w>>26; rs=(w>>21)&31; rt=(w>>16)&31; imm=w&0xFFFF
    if op==0x0f:  # lui
        lui[rt]=(imm<<16,i)
    elif op in (0x23,0x2b,0x21,0x25,0x20,0x24,0x29,0x28,0x0d,0x09):  # lw sw lh lhu lb lbu sh sb ori addiu
        if rs in lui and i-lui[rs][1]<40:
            hi=lui[rs][0]>>16
            if hi in (0xBFC0,0xBC10,0xBC10):
                off=imm if imm<0x8000 else imm-0x10000
                name={0x23:'lw',0x2b:'sw',0x21:'lh',0x25:'lhu',0x20:'lb',0x24:'lbu',0x29:'sh',0x28:'sb',0x0d:'ori',0x09:'addiu'}[op]
                hits.append((base+i*4,name,rt,hex(hi<<16),hex(off),hex((hi<<16)+off)))
        if op in (0x0d,0x09) and rs==rt and rs in lui: pass
    # redefinition: any write to reg clears? skip (approx)
for h in hits:
    a=int(h[5],16)
    if h[0]>=0 and (0xBFC00700<=a<=0xBFC00730 or 0xBC100000<=a<=0xBC1000FF):
        print(hex(h[0]),h[1],'r%d'%h[2],h[5])
