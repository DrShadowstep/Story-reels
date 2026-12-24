import soundfile as sf,numpy as np,json,os
from kokoro_onnx import Kokoro
M=os.environ['MODELS'];st=json.load(open('story.json'))
k=Kokoro(M+'/kokoro-v1.0.onnx',M+'/voices-v1.0.bin');out=[np.zeros(3600)];t=.15;seg=[]
for s,p in st['lines']:
    a,sr=k.create(s,voice=st.get('voice','am_fenrir'),speed=st.get('speed',1.12),lang='en-us');i=np.where(abs(a)>.01)[0];a=a[max(0,i[0]-600):i[-1]+1500]
    seg.append((s,t,t+len(a)/sr));out+=[a,np.zeros(int(p*sr))];t+=len(a)/sr+p
sf.write('voice.wav',np.concatenate(out),24000);json.dump(seg,open('voice.json','w'));open('dur.txt','w').write(f'{t:.2f}');print('duration',round(t,2))
