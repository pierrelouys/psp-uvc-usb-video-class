import random, sys
def lat(p_small=0.90, p_mid=0.09):
    r=random.random()
    if r<p_small: return random.uniform(3,25)
    if r<p_small+p_mid: return random.uniform(50,140)
    return random.uniform(200,1500)     # interrupts off (video submit, memcpy, log)
def run(UF=5, phi=3, ms=200000, seed=1, jitter=True, start_wait=0):
    random.seed(seed)
    L=(lambda: lat()) if jitter else (lambda: 8.0)
    UFR=125.0
    mf=lambda t:int(t//UFR)                # frame counter (microframe) at time t
    # state
    queued=None          # time ReqSend happened
    armed=None           # target microframe number (absolute) once armed
    armed_fn=None
    sof_unmasked=False
    served=0; polls=0; isr=0; declines=0; accepts=0; lost=0; wrongarm=0
    events=[]            # (time, kind)
    import heapq
    ev=[]
    def push(t,k,*a): heapq.heappush(ev,(t,len(ev),k,a))
    # polls: every 8 microframes at microframe == phi mod 8, token at +10us
    T=0.0
    for n in range(ms):
        push((8*n+phi)*UFR+10,'token')
    # SOF: every microframe start, ISR latency
    nmf=ms*8
    for m in range(nmf):
        push(m*UFR,'sof',m)
    # first request
    push(8*UFR*5+3,'send')
    completed_prev=None
    pending_alarm=False
    busy=False
    while ev:
        t,_,k,a=heapq.heappop(ev)
        if k=='send':
            if busy: continue
            busy=True; queued=t; armed=None; sof_unmasked=True
        elif k=='sof':
            m=a[0]
            if not (queued is not None and armed is None and sof_unmasked and t>=queued): continue
            # ISR runs at t+latency; FN read is the microframe containing that moment
            tt=t+L()
            if tt<queued: continue
            isr+=1
            fn=mf(tt)
            if ((fn+1)&7)==phi:
                armed=fn+1; sof_unmasked=False; accepts+=1
            else:
                declines+=1
        elif k=='token':
            polls+=1
            fn=mf(t)
            if busy and armed is not None and armed==fn:
                # sent
                served+=1
                tc=t+L()                          # completion interrupt latency
                busy=False; queued=None; armed=None
                el=(mf(tc)-phi)&7
                left=UF-el
                if left<=0:
                    push(tc+2,'send')
                else:
                    d=max(100,left*125-60)
                    push(tc+d+L(),'send')         # alarm latency
            elif busy and armed is not None and armed!=fn:
                # armed for a microframe that already passed or is not this one: stays armed, wait
                pass
    return dict(polls=polls,served=served,rate=served/polls,isr_per_ms=isr/ms,declines_per_ms=declines/ms)
for UF in (4,5,6):
    print('UF',UF,'ideal',run(UF=UF,jitter=False,ms=20000))
    print('UF',UF,'jitter',run(UF=UF,jitter=True,ms=50000))
