import numpy as np,soundfile as sf
from scipy.signal import resample_poly,butter,sosfilt
sr=48000;DUR=float(open('dur.txt').read());D=int(DUR*sr);v,_=sf.read('voice.wav');v=resample_poly(v,2,1);v=np.pad(v,(0,max(0,D-len(v))))[:D]
v=sosfilt(butter(2,75,'hp',fs=sr,output='sos'),v);v=np.tanh(v/np.abs(v).max()*1.5)*.8
rng=np.random.default_rng(1);g=np.zeros(D)
def add(t,x):
    i=int(t*sr)
    if 0<=i<D: x=x[:D-i];g[i:i+len(x)]+=x
def thud(d,f,a):
    t=np.arange(int(d*sr))/sr;n=sosfilt(butter(2,[180,1300],'bp',fs=sr,output='sos'),rng.normal(size=len(t)));return a*(np.sin(2*np.pi*f*t*(1-t))*.8+n*.9)*np.exp(-t*28)*np.minimum(1,t*600)
ev=[l.split() for l in open('events.txt')];last=0
for k,t in ev:
    t=float(t)
    if k=='0': add(t,thud(.2,85,.5));last=t
    else:
        q=last+.27
        while q<t-.08: add(q,thud(.12,120,.22));q+=.27
        if k=='2':
            x=np.arange(int(.35*sr))/sr;add(t,.35*np.sin(2*np.pi*(190*x+420*x*x))*np.exp(-x*9)*np.minimum(1,x*200))
# soft plucked chords
m=np.zeros(D);b=60/84;ch=[[57,64,67,72],[53,60,64,69],[48,55,64,67],[55,62,65,71]]
t=0;i=0
while t<DUR:
    c=ch[(i//8)%4];n=[c[0]-12,c[1],c[2],c[3],c[2],c[1],c[3],c[2]][i%8];f=440*2**((n-69)/12);x=np.arange(int(1.6*sr))/sr
    y=(np.sin(2*np.pi*f*x)+.35*np.sin(4*np.pi*f*x)*np.exp(-x*5))*np.exp(-x*3)*np.minimum(1,x*150);j=int(t*sr);y=y[:D-j];m[j:j+len(y)]+=y;t+=b/2;i+=1
fade=np.ones(D);fade[-int(.8*sr):]=np.linspace(1,0,int(.8*sr))
x=v+(g*.13+m*.038)*fade;sf.write('raw.wav',np.stack([x,x],1)*.7,sr)
