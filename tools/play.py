# With the game at a map (game.py): is the tile under the mouse the one we show there, does a hero walk where it's told?
import sys,time,re,h3
p=h3.Pipe(3); u=lambda a,n=1:[int(x,16) for x in p('u32 %x %d'%(a&0xffffffff,n)).split()]
s16=lambda v:(v&0xffff^0x8000)-0x8000
def hero():
    i=u(u(0x69ccfc)[0]+4)[0]; a,b=u(u(0x699538)[0]+u(0x4317ee)[0]+i*0x492,2); return s16(a),s16(a>>16),s16(b)
bad=n=things=0
def at(x,y):
    r=[int(v) for v in p('spot %d %d'%(x,y)).split()]; return r if 14<r[0]<1564 and 14<r[1]<942 else None # x, y, a thing in front, whose tile
hx,hy,hz=hero(); print('hero at',hx,hy,hz)
for dy in (-12,-6,-2,0,1,4,8):
    for dx in (-17,-11,-6,-3,0,3,5,10,15):
        if not (0<=hx+dx<144 and 0<=hy+dy<144): continue
        c=at(hx+dx,hy+dy)
        if not c or c[5]: continue
        p('move %d %d'%tuple(c[:2])); time.sleep(.06); m=p('mouse'); n+=1; things+=c[2]
        if m!='tile %d,%d'%tuple(c[3:5]): bad+=1; print('  tile %d,%d at %s: the game sees %s'%(hx+dx,hy+dy,c,m))
print('mouse: %d of %d right, %d on things'%(n-bad,n,things))
goal=None
for r in (4,3,2,5): # somewhere it can go
    for dx,dy in ((r,0),(-r,0),(0,r),(r,r),(-r,r),(0,-r),(r,-r),(-r,-r)):
        c=at(hx+dx,hy+dy)
        if not c or c[2]: continue
        p('click %d %d'%tuple(c[:2])); time.sleep(.45)
        if p('dialog').startswith('open'): p('key 0x1b'); time.sleep(.4); continue
        k=int(re.search(r'(\d+) path',p('stats')).group(1))
        if k: goal=(hx+dx,hy+dy); break
    if goal: break
print('goal',goal,'path of',goal and k)
if goal:
    print(h3.hd(p,'path')); p('click %d %d'%tuple(at(*goal)[:2])); time.sleep(.25); print(h3.hd(p,'walk1')); print(h3.hd(p,'walk2')); time.sleep(2.5)
    print('hero at',hero(),p('dialog')); print(h3.hd(p,'walk3'))
sys.exit(bool(bad or not goal or hero()[:2]==(hx,hy)))
