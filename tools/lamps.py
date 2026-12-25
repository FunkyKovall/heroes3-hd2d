# lamps.py [T..]: where someone lights a lamp in the evening, marked by hand on every building of the sunny towns (the others are painted lit).
# lamps(T): the records for towns.bin; run alone: work/towns/lamps<T>.png to look at. Needs work/towns/<T>.bin (the game's pictures).
import sys,os
import numpy as np,cv2
# (buildings, kind, places x y w h in the town's 800 x 374) kinds: r all of it; h what's dark in it (k: black; o: black, of any size); d single dark holes in it; b blue panes; g glass, dark or blue; p pale paper panes; y painted yellow
def pag(*rows): return [q for r in rows for q in {0:[(523,132,12,10),(544,132,13,10)],1:[(521,158,14,12),(544,158,15,12)],2:[(520,187,15,15),(544,187,16,15)],3:[(519,217,15,14),(543,217,17,14)],4:[(519,250,15,14),(544,250,16,14)]}[r]]
L={
0:[('bg','b',[(0,225,310,65),(320,290,160,40),(520,235,280,110)]),((2,3,4),'h',[(755,115,6,8),(755,130,6,11),(769,130,7,11),(754,151,8,8),(768,151,8,8)]),((0,1),'d',[(755,185,27,45)]),((7,8,9),'r',[(664,107,9,12),(664,125,9,12)]),((8,9),'d',[(632,60,14,90),(726,60,14,115)]),
   ((30,37),'r',[(337,110,9,12),(337,130,9,12)]),((11,12,13),'r',[(107,296,9,15),(122,292,9,16),(161,285,8,14),(175,281,9,14),(106,249,10,16)]),((13,),'r',[(84,206,9,11)]),((10,),'d',[(15,275,90,40)]),((22,),'r',[(23,283,8,14),(54,278,8,13),(30,309,20,11)]),((5,),'r',[(30,318,26,12)]),
   ((16,),'r',[(296,313,7,17),(314,313,6,17)]),((16,),'h',[(253,334,15,14),(287,347,14,12)]),((34,41),'d',[(560,228,135,24)]),((21,),'d',[(432,218,66,24)]),((18,19,32,39),'d',[(125,98,28,14)])],
1:[((0,),'r',pag(4)),((1,),'r',pag(3,4)),((2,),'r',pag(2,3,4)),((3,),'r',pag(1,2,3,4)),((4,),'r',pag(0,1,2,3,4)),
   ((10,),'p',[(663,265,12,14),(650,276,12,15),(675,280,14,18),(692,282,31,17)]),((11,12,13),'p',[(643,265,16,12),(624,275,19,17),(657,281,24,19),(684,284,48,17),(702,271,12,11)]),((12,13),'p',[(588,263,24,13),(597,256,11,7),(756,281,18,14),(738,295,19,17),(761,299,11,8),(775,302,19,18)]),
   ((30,37),'r',[(87,287,19,9),(75,325,5,7),(112,317,4,6)]),((16,),'r',[(645,166,14,11)]),((5,),'h',[(256,273,8,22)]),((23,),'d',[(395,265,80,40),(490,310,80,40)]),((27,),'d',[(318,280,60,55)]),((28,),'d',[(345,210,140,40)]),((29,),'d',[(268,200,85,50)]),((32,39),'d',[(695,178,75,16)]),((7,8,9),'d',[(215,76,70,14)])],
2:[('bg','d',[(20,185,160,75),(165,290,60,45),(415,300,100,40),(570,255,100,85),(665,200,110,130),(750,285,50,50)]),((7,8,9),'d',[(300,30,160,190)]),((13,),'o',[(52,192,60,30)]),((12,13),'o',[(39,260,42,27),(131,258,34,25),(93,258,35,24)]),((10,11,12,13),'o',[(44,300,28,28),(148,292,23,26),(78,298,60,25)]),
   ((0,1,2,3,4),'d',[(660,80,40,95)]),((16,),'y',[(500,230,100,120)]),((5,),'y',[(380,290,120,75)]),((34,41),'h',[(540,84,15,23)]),((34,41),'d',[(512,75,85,85)]),((33,40),'d',[(615,105,30,60)]),((36,43),'h',[(97,167,122,34)]),((35,42),'d',[(720,165,65,95)]),((22,),'d',[(700,118,28,35)]),((21,),'d',[(428,150,40,20)]),((30,37),'d',[(450,240,50,40)]),((19,),'d',[(5,40,50,90)])],
6:[('bg','d',[(0,240,110,75),(115,240,90,40),(160,215,340,60),(485,270,90,40),(635,270,75,50),(755,300,45,65)]),((13,),'d',[(95,205,42,105),(40,240,32,55)]),((12,),'d',[(75,200,60,110),(130,240,40,30),(18,245,60,30)]),((11,),'d',[(20,240,62,70),(110,230,62,70)]),((10,),'d',[(0,270,110,60)]),((32,39),'h',[(592,281,12,18),(578,249,76,22)]),
   ((0,1,2,3),'d',[(500,0,50,115)]),((33,40),'d',[(240,170,32,45)]),((8,9),'k',[(450,118,12,14),(538,118,12,14)]),((7,8,9),'k',[(490,186,20,24)]),((31,38),'d',[(322,253,32,13)]),((31,38),'h',[(331,283,11,13)]),((30,37,18,19),'d',[(385,246,105,30)]),((30,37,18,19),'h',[(429,276,11,12)]),((21,),'d',[(475,300,60,40)])],
8:[((1,2,3,4),'k',[(244,190,28,12)]),((1,2,3,4),'b',[(240,172,36,8)]),((3,4),'d',[(243,112,28,30)]),((0,),'k',[(244,214,26,13)]),((10,11,12,13),'h',[(97,286,10,15),(143,284,11,15)]),((12,13),'d',[(45,290,40,25),(170,280,28,25)]),((13,),'d',[(203,270,32,45),(0,285,28,25)]),((7,8,9),'d',[(535,125,130,90)]),
   ((23,),'k',[(340,225,110,30),(640,228,45,20)]),((27,),'k',[(240,225,30,18),(440,250,50,22)]),((28,),'k',[(505,228,18,12),(538,258,18,22),(596,232,50,24),(702,255,22,24)]),((16,),'d',[(440,220,60,30)]),((16,),'h',[(499,232,12,18)]),((15,),'d',[(412,205,60,66)]),((21,),'d',[(130,200,145,60)]),((17,),'r',[(317,273,9,9)]),((30,37),'d',[(752,272,34,32)])],
10:[('bg','b',[(170,240,80,40),(305,255,265,40),(165,320,200,35),(715,310,85,50)]),((28,),'b',[(520,300,150,70)]),((11,12,13),'g',[(64,280,16,50),(107,271,16,50),(148,267,14,46)]),((11,12,13),'d',[(12,285,50,20)]),((10,),'h',[(82,302,18,22),(122,298,18,20)]),((0,1,2,3,4),'b',[(160,170,72,105)]),
   ((33,40),'h',[(559,300,24,32)]),((31,38),'d',[(300,113,24,18)]),((31,38),'h',[(306,137,11,18)]),((5,),'r',[(733,306,26,10),(766,326,28,20)]),((16,),'h',[(365,284,24,18)]),((16,),'b',[(380,235,45,40)]),((43,),'g',[(16,78,84,28)]),((36,43),'b',[(65,105,50,45)]),((35,42),'r',[(747,17,24,6)]),((30,37),'d',[(690,185,90,20)]),((21,),'r',[(38,346,12,13)]),((17,),'h',[(300,330,22,24)])]}
def load(k):
    import tsheet; return tsheet.load(k)
def find(kind,rgb,a,x,y,w,h): # the windows' masks in one place of a picture
    H,W=a.shape; x0,y0,x1,y1=max(x,0),max(y,0),min(x+w,W),min(y+h,H)
    if x1<=x0 or y1<=y0: return []
    X0,Y0,X1,Y1=max(x0-9,0),max(y0-9,0),min(x1+9,W),min(y1+9,H); f=rgb[Y0:Y1,X0:X1].astype(np.float32); s=(a[Y0:Y1,X0:X1]>190); l=f@np.array([.3,.6,.1],np.float32); r,g,b=f[...,0],f[...,1],f[...,2]; sat=f.max(2)-f.min(2)
    cnt=np.maximum(cv2.boxFilter(s.astype(np.float32),-1,(13,13),normalize=False),1); avg=cv2.boxFilter(np.where(s,l,0),-1,(13,13),normalize=False)/cnt
    M={'r':l>=0,'h':l<82,'o':cv2.GaussianBlur(l,(0,0),.7)<46,'k':l<40,'d':(l<avg*.62)&(l<78),'b':(b>r*1.12)&(b>g*.95)&(b>38)&(l<185),'g':(l<100)|(b>r*1.1),'p':(l>88)&(sat<60),'y':(r>140)&(g>95)&(b<105)&(r-b>70)}[kind]&s
    m=np.zeros_like(M); m[y0-Y0:y1-Y0,x0-X0:x1-X0]=M[y0-Y0:y1-Y0,x0-X0:x1-X0]; m=m.astype(np.uint8)
    if kind=='o': m=cv2.morphologyEx(cv2.morphologyEx(m,cv2.MORPH_CLOSE,np.ones((3,3))),cv2.MORPH_OPEN,np.ones((3,3)))*s.astype(np.uint8)
    if kind in 'bpghk': m=cv2.morphologyEx(m,cv2.MORPH_CLOSE,np.ones((3,3)))*s.astype(np.uint8)
    n,lab,st,_=cv2.connectedComponentsWithStats(m,connectivity=4); o=[]
    for i in range(1,n):
        cx,cy,cw,ch,c=st[i]
        if c<(4 if kind=='d' else 6): continue
        if kind=='k' and (cw>12 or ch>24): continue
        if kind=='d' and W==800 and (c<8 or ch<cw*1.2): continue # (between houses there's more to mistake)
        if kind in 'db' and not(2<=cw<=13 and 2<=ch<=20 and ch>=cw*.6 and ch<=cw*6 and c>=.5*cw*ch): continue
        if kind=='d' and l[lab==i].mean()*1.25+5>np.percentile(l[max(cy-2,0):cy+ch+2,max(cx-2,0):cx+cw+2],60): continue
        q=np.zeros((H,W),bool); q[Y0:Y1,X0:X1]=lab==i; o.append(q)
    return o
def lamps(k,show=False):
    if k not in L: return (b'',None) if show else b''
    t,bg,B=load(k); pics={b['id']:(b['frames'][0][...,:3],b['frames'][0][...,3],b['x'],b['y']) for b in B if b['frames']}; pics['bg']=(bg,np.full(bg.shape[:2],255,np.uint8),0,0)
    out=[]; n=0; seen={}
    for ids,kind,places in L[k]:
        for i in (['bg'] if ids=='bg' else ids):
            if i not in pics: continue
            rgb,a,ox,oy=pics[i]; done=seen.setdefault(i,np.zeros(a.shape,bool))
            for x,y,w,h in places:
                for m in find(kind,rgb,a,x-ox,y-oy,w,h):
                    if (m&done).any(): continue
                    done|=m; n+=1; ys=np.where(m.any(1))[0]; who=(int(np.where(m)[1].mean()+ox)*7919+int(ys.mean()+oy)*104729)%256 # (the same house keeps its people when it grows)
                    for yy in ys:
                        xs=np.where(m[yy])[0]; e=np.split(xs,np.where(np.diff(xs)>1)[0]+1)
                        for r in e: out.append((255 if i=='bg' else i,len(r),who,n%256,int(r[0]),int(yy)))
    b=np.array(out,dtype=[('id','u1'),('len','u1'),('who','u1'),('n','u1'),('x','<i2'),('y','<i2')]).tobytes()
    if not show: return b
    W=2560; im=np.full((3200,W,3),40,np.uint8); x=y=row=0
    for i in sorted(seen,key=lambda i:0 if i=='bg' else -pics[i][0].shape[0]*1000-pics[i][0].shape[1]):
        rgb,a,ox,oy=pics[i]; f=rgb.astype(np.float32)*.55; f[a<30]=(35,30,38); q=seen[i]; f[q]=np.array([255,185,70])*(.55+.45*np.minimum(rgb[q].max(1,keepdims=True)/90,1)); c0=170 if i=='bg' else 0
        s=cv2.resize(f[c0:].clip(0,255).astype(np.uint8),None,fx=2,fy=2,interpolation=cv2.INTER_NEAREST); h,w=s.shape[:2]
        if x+w>W: x,y,row=0,y+row+2,0
        if y+h>3200: break
        im[y:y+h,x:x+w]=s; cv2.putText(im,'#'+str(i),(x+2,y+14),0,.5,(0,255,0),1); x+=w+2; row=max(row,h)
    return b,im[:y+row]
if __name__=='__main__':
    from concurrent.futures import ThreadPoolExecutor
    def one(k): b,im=lamps(k,True); cv2.imwrite(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))+'/work/towns/lamps%d.png'%k,im[...,::-1]); return k,len(b)//8,im.shape
    with ThreadPoolExecutor(6) as e:
        for r in e.map(one,[int(v) for v in sys.argv[1:]] or sorted(L)): print(*r)
