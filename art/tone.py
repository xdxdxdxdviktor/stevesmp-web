import sys,numpy as np
from PIL import Image,ImageFilter
src,W,H,out,ex=sys.argv[1],int(sys.argv[2]),int(sys.argv[3]),sys.argv[4],float(sys.argv[5])
a=np.fromfile(src,np.float32).reshape(H,W,4);c=a[...,:3]*ex;al=a[...,3:]
if out.endswith('.jpg'):  # soft bloom
    b=np.clip(c-1.0,0,3)/3
    im=Image.fromarray((b*255).astype('uint8'));
    for r,k in((W/400,.8),(W/110,.6)): c=c+np.asarray(im.filter(ImageFilter.GaussianBlur(r))).astype('f')/255*k*1.5
else: c=c/np.maximum(al,1e-4)
x=c*(1+c/9)/(1+c*.62)            # gentle shoulder
x=np.clip(x,0,1)**(1/2.2)
l=x.mean(-1,keepdims=True);x=np.clip(l+(x-l)*1.16,0,1)
if out.endswith('.jpg'): Image.fromarray((x*255).astype('uint8')).save(out,quality=90,subsampling=0)
else: Image.fromarray((np.concatenate([x,al],-1)*255).astype('uint8'),'RGBA').save(out)
