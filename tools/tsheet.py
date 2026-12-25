# tsheet.py T: contact sheets of town T from work/towns/T.bin: background, full town, every building with its place in the draw order
import os,sys,struct,numpy as np
from PIL import Image,ImageDraw
ROOT=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
def load(k):
    d=np.memmap(ROOT+'/work/towns/%d.bin'%k,np.uint8,'r'); o=0
    def i4(n=1):
        nonlocal o
        v=np.frombuffer(d[o:o+4*n].tobytes(),'<i4'); o+=4*n; return [int(x) for x in v]
    t,W,H,n=i4(4); bg=np.frombuffer(d[o:o+W*H*4].tobytes(),np.uint8).reshape(H,W,4)[...,2::-1]; o+=W*H*4
    B=[]
    for i in range(n):
        h=i4(8); w,hh,fr=i4(3); name=d[o:o+12].tobytes().split(b'\0')[0].decode('latin1'); o+=12
        F=[]
        for f in range(fr):
            a=np.frombuffer(d[o:o+w*hh*4].tobytes(),np.uint8).reshape(hh,w,4); o+=w*hh*4
            b=np.frombuffer(d[o:o+w*hh*4].tobytes(),np.uint8).reshape(hh,w,4); o+=w*hh*4
            al=255-np.clip(b[...,1].astype(int)-a[...,1],0,255)
            F.append(np.dstack([a[...,2::-1],al.astype(np.uint8)]))
        B.append(dict(i=i,id=h[7],x=h[2],y=h[3],w=w,h=hh,frames=F,name=name,shown=h[6]))
    return t,bg,B
def paste(im,F,x,y):
    a=F[...,3:]/255.; h,w=F.shape[:2]; x0,y0=max(x,0),max(y,0); x1,y1=min(x+w,im.shape[1]),min(y+h,im.shape[0])
    if x1<=x0 or y1<=y0: return
    s=im[y0:y1,x0:x1]; f=F[y0-y:y1-y,x0-x:x1-x]; A=a[y0-y:y1-y,x0-x:x1-x]
    s[:]=np.clip(f[...,:3]+s*(1-A),0,255)
if __name__=='__main__':
    for k in map(int,sys.argv[1:]):
        t,bg,B=load(k); full=bg.copy().astype(np.float32)
        for b in B:
            if b['frames']: paste(full,b['frames'][0],b['x'],b['y'])
            if len(b['frames'])>1: paste(full,b['frames'][1],b['x'],b['y'])
        im=Image.new('RGB',(1610,384*1+10),(40,0,40)); im.paste(Image.fromarray(bg),(0,0)); im.paste(Image.fromarray(full.astype(np.uint8)),(808,0))
        im.save(ROOT+'/work/towns/a%d.png'%k)
        print(k,' '.join('%d:%d(%d,%d %dx%d f%d %s)'%(b['i'],b['id'],b['x'],b['y'],b['w'],b['h'],len(b['frames']),b['name']) for b in B))
