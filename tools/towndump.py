# towndump.py: from the running game (tools/game.py started it), every town's pictures -> work/towns/T.bin. Poke the first town's type, open it, dump
import sys,time,os,h3
os.makedirs(h3.ROOT+'/work/towns',exist_ok=True)
p=h3.Pipe(5); u=lambda a,n=1:[int(x,16) for x in p('u32 %x %d'%(a,n)).split()]
t=0
def town(): return u(0x69954c)[0]
def is_open():
    d=p('dialog'); return d.startswith('open')
def enter():
    for _ in range(4):
        for i in range(2): p('click 1740 212'); time.sleep(.15)
        for _ in range(15):
            time.sleep(.1)
            if is_open(): time.sleep(.3); return True
def alone(): # no message over the town
    for _ in range(8):
        w=u(u(0x6992d0)[0]+0x54)[0]
        if w==u(u(0x69954c)[0]+0x118)[0]: return True
        p('key 0x0d'); time.sleep(.25)
def leave():
    for _ in range(5):
        p('key 0x1b')
        for _ in range(12):
            time.sleep(.1)
            if not is_open(): return True
def set_town(k,built=None):
    v=u(t+4)[0]; p('poke %x %d'%(t+4,v&~0xff|k))
    if built is not None:
        for o in (0x150,0x158): p('poke %x %d'%(t+o,built&0xffffffff)); p('poke %x %d'%(t+o+4,built>>32))
if not is_open(): enter()
t=u(town()+0x38)[0]
if __name__=='__main__':
    print('at %x type %d built %s'%(t,u(t+4)[0]&255,[hex(x) for x in u(t+0x150,4)]))
    for k in [int(x) for x in sys.argv[1:]] or range(12):
        if is_open(): leave()
        set_town(k)
        if not enter(): print('did not open',k); break
        print(k,p('towndump %s/work/towns/%d.bin'%(h3.ROOT,k)),flush=True)
