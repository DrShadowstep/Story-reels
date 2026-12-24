import cairocffi as C,numpy as np,json,cv2,sys,subprocess
from PIL import Image,ImageDraw,ImageFont
W,H=1080,1920
ST=json.load(open('story.json'))
seg=json.load(open('voice.json'));ch=json.load(open('chunks.json'));T0=seg[0][2]+.12
gf='/usr/share/fonts/truetype/google-fonts/ofl/montserrat/Montserrat[wght].ttf'
def F(sz,wt):
    f=ImageFont.truetype(gf,sz);f.set_variation_by_axes([wt]);return f
def arr(im): 
    a=np.asarray(im).astype('f4');al=a[...,3:]/255;return a[...,:3]*al,al
def sub(words,act):
    sz=112
    while 1:
        f=F(sz,900);ws=[f.getlength(w.upper()) for w in words];sp=sz*.27;lines=[[]];x=0
        for i,w in enumerate(ws):
            if lines[-1] and x+w>900: lines.append([]);x=0
            lines[-1].append(i);x+=w+sp
        if max(ws)<=920 and len(lines)<=2:break
        sz-=4
    im=Image.new('RGBA',(W,360),(0,0,0,0));sh=ImageDraw.Draw(im);items=[];lh=sz*1.12;y=180-lh*(len(lines)-1)/2
    for l in lines:
        tw=sum(ws[i] for i in l)+sp*(len(l)-1);x=(W-tw)/2
        for i in l: items.append((x,y,i));x+=ws[i]+sp
        y+=lh
    for x,y,i in items: sh.text((x,y+9),words[i].upper(),font=f,fill=(0,0,0,255),anchor='lm',stroke_width=13,stroke_fill=(0,0,0,255))
    for x,y,i in items: sh.text((x,y),words[i].upper(),font=f,fill=(255,221,40,255) if i==act else (255,255,255,255),anchor='lm',stroke_width=11,stroke_fill=(0,0,0,255))
    return im
def card():
    w,h=920,500;S=C.ImageSurface(C.FORMAT_ARGB32,w+80,h+80);c=C.Context(S)
    def rr(x,y,w,h,r):
        c.new_path();c.arc(x+w-r,y+r,r,-1.5708,0);c.arc(x+w-r,y+h-r,r,0,1.5708);c.arc(x+r,y+h-r,r,1.5708,3.1416);c.arc(x+r,y+r,r,3.1416,4.7124);c.close_path()
    for k in range(12): c.set_source_rgba(0,0,0,.028);rr(40-k*1.5,50-k*1.5,w+3*k,h+3*k,44+k);c.fill()
    c.set_source_rgb(1,1,1);rr(40,40,w,h,42);c.fill()
    # avatar: a lasagna slice
    if ST.get('icon')=='food':
        c.set_source_rgb(1,.82,.35);c.arc(140,138,50,0,7);c.fill()
        for k,col in enumerate([(.80,.52,.22),(.45,.24,.14),(.42,.68,.28),(.86,.58,.26)]): c.set_source_rgb(*col);rr(108,154-k*13,64,12,5);c.fill()
    else:
        c.set_source_rgb(.20,.17,.38);c.arc(140,138,50,0,7);c.fill()
        c.set_source_rgb(.98,.80,.42);rr(115,114,50,34,5);c.fill();c.set_source_rgb(.90,.90,.96);rr(106,151,68,8,4);c.fill()
    c.set_source_rgb(.36,.39,.44);c.set_line_width(5);c.set_line_join(C.LINE_JOIN_ROUND);c.set_line_cap(C.LINE_CAP_ROUND)
    c.move_to(112,440);c.line_to(134,464);c.line_to(121,464);c.line_to(121,488);c.line_to(103,488);c.line_to(103,464);c.line_to(90,464);c.close_path();c.stroke()
    rr(172,444,50,38,14);c.stroke();c.move_to(184,484);c.line_to(182,496);c.line_to(198,484);c.stroke()
    c.move_to(864,490);c.line_to(864,470);c.curve_to(864,456,880,456,904,456);c.move_to(890,442);c.line_to(906,456);c.line_to(890,470);c.stroke()
    a=np.ndarray((h+80,w+80,4),'u1',S.get_data(),strides=(S.get_stride(),4,1)).copy()
    al=a[...,3:].astype('f4');rgb=np.where(al>0,a[...,2::-1].astype('f4')*255/np.maximum(al,1),0);im=Image.fromarray(np.dstack([rgb.clip(0,255),al]).astype('u1'))
    d=ImageDraw.Draw(im);d.text((212,118),ST['username'],font=F(38,800),fill=(24,26,30),anchor='lm');d.text((212,162),ST.get('subtitle','Storytime'),font=F(30,500),fill=(112,118,128),anchor='lm')
    sz=53
    while 1:
        f=F(sz,800);ls=['']
        for x in ST['title'].split():
            t=(ls[-1]+' '+x).strip()
            if f.getlength(t)<=820 or not ls[-1]: ls[-1]=t
            else: ls.append(x)
        if len(ls)<=3: break
        sz-=2
    y=244+32*(3-len(ls))
    for l in ls: d.text((90,y),l,font=f,fill=(20,22,26),anchor='lm');y+=64
    return im
CARD=card();cache={}
def scaled(im,s):
    a=np.asarray(im).astype('f4');a=a.copy();a[...,:3]*=a[...,3:]/255
    a=cv2.warpAffine(a,np.float32([[s,0,a.shape[1]/2*(1-s)],[0,s,a.shape[0]/2*(1-s)]]),(a.shape[1],a.shape[0]),flags=cv2.INTER_AREA if s<1 else cv2.INTER_LINEAR);return a[...,:3],a[...,3:]/255
def blend(f,o,x,y,op=1):
    p,al=o;h,w=al.shape[:2];r=f[y:y+h,x:x+w];r[:]=np.clip(r*(1-al*op)+p*op,0,255).astype('u1')
def over(f,t):
    if t<T0+.18:
        if t<.22: u=t/.22;s=.82+.18*(1+2.2*(u-1)**3+1.2*(u-1)**2);op=min(1,.35+u*2)
        else: s=1;op=1
        if t>T0: op=1-(t-T0)/.18;s=1-.12*(1-op)
        blend(f,scaled(CARD,s),40,600,op)
    for i,c in enumerate(ch):
        if c['s']<=t<c['e'] and t>=T0:
            act=max(k for k,w in enumerate(c['w']) if w[1]<=t+1e-6 or k==0);q=t-c['s'];s=1 if q>=.1 else .86+.14*np.sin(q/.1*1.5708)*1.0
            key=(i,act,round(s,2))
            if key not in cache: cache.clear();cache[key]=scaled(sub([w[0] for w in c['w']],act),s)
            blend(f,cache[key],0,780)
    return f
if __name__=='__main__':
    if sys.argv[1]=='test':
        o=[]
        cap=cv2.VideoCapture('gameplay.mp4')
        for t in map(float,sys.argv[2:]):
            cap.set(1,int(t*30));_,f=cap.read();f=cv2.resize(f[...,::-1],(W,H),interpolation=cv2.INTER_CUBIC);o.append(cv2.resize(over(f.copy(),t),(405,720),interpolation=cv2.INTER_AREA)[...,::-1])
        cv2.imwrite('ov.jpg',np.vstack([np.hstack(o[:4]),np.hstack(o[4:8])]))
    else:
        r=subprocess.Popen('ffmpeg -v error -i gameplay.mp4 -f rawvideo -pix_fmt rgb24 -'.split(),stdout=-1,bufsize=W*H*3)
        w=subprocess.Popen(f'ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -s {W}x{H} -r 30 -i - -i mix.wav -c:v libx264 -preset fast -crf 23 -maxrate 8M -bufsize 16M -pix_fmt yuv420p -c:a aac -b:a 192k -shortest -movflags +faststart out_tmp.mp4'.split(),stdin=-1)
        n=0
        while 1:
            b=r.stdout.read(W*H*3)
            if len(b)<W*H*3 or n>=int(float(open('dur.txt').read())*30):break
            w.stdin.write(over(np.frombuffer(b,'u1').reshape(H,W,3).copy(),n/30).tobytes());n+=1
        w.stdin.close();print(n,w.wait())
