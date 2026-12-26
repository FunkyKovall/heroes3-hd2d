# With the game at a map: the hero walks into the nearest creature it can reach -> the battle (work\fight.png)
import sys,struct,time,re,h3
p=h3.Pipe(3); u=lambda a,n=1:[int(x,16) for x in p('u32 %x %d'%(a&0xffffffff,n)).split()]
O=h3.ROOT+r'\work\t.bin'; s16=lambda v:(v&0xffff^0x8000)-0x8000
def dump(a,n): p('dump %x %d %s'%(a,n,O)); return open(O,'rb').read()
adv=u(0x6992b8)[0]; m=u(adv+0x5c)[0]; o0,o1=u(m+0x14,2); t0,t1=u(m+4,2); T=dump(t0,t1-t0); kind=[struct.unpack_from('<i',T,i+0x38)[0] for i in range(0,len(T),0x44)]
i=u(u(0x69ccfc)[0]+4)[0]; H=u(0x699538)[0]+u(0x4317ee)[0]+i*0x492; a,b=u(H,2); hx,hy,hz=s16(a),s16(a>>16),s16(b)
b=dump(o0,o1-o0); M=[]
for i in range(0,len(b),12):
    x,y,z,_,t=struct.unpack_from('<4xBBBBH',b,i)
    if kind[t]==54 and z==hz: M.append(((x-hx)**2+(y-hy)**2,x,y))
M.sort(); print('hero',hx,hy,hz,'creatures',len(M),M[:3])
for d,x,y in M[:14]:
    p('poke %x 9000'%(H+0x4d&0xffffffff)); c=[int(v) for v in p('spot %d %d'%(x,y)).split()]
    if c[3:5]!=[x,y] or not(14<c[0]<1564 and 14<c[1]<942): continue
    p('click %d %d'%tuple(c[:2])); time.sleep(.5)
    if p('dialog').startswith('open'): p('key 0x1b'); time.sleep(.4); continue
    k=int(re.search(r'(\d+) path',p('stats')).group(1)); print('creature at',x,y,'path',k)
    if not k: continue
    p('click %d %d'%tuple(c[:2])); e=time.time()+15
    while time.time()<e:
        if p('dialog').startswith('open'): # a question (Esc: no) or the battle, which stays
            p('key 0x1b'); time.sleep(.6)
            if p('dialog').startswith('open'): break
        time.sleep(.3)
    else: print('no battle'); continue
    print(h3.hd(p,'fight')[:20],p('dialog')); break
