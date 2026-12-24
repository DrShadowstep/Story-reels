import sys,json
from faster_whisper import WhisperModel
m=WhisperModel('base.en',device='cpu',compute_type='int8')
for v in sys.argv[1:]:
    s,_=m.transcribe(__import__('scipy.signal',fromlist=['x']).resample_poly(__import__('soundfile').read(v+'.wav',dtype='float32')[0],2,3),word_timestamps=True)
    w=[(x.word.strip(),round(x.start,2),round(x.end,2)) for g in s for x in g.words]
    json.dump(w,open(v+'_w.json','w')); print(v,' '.join(x[0] for x in w))
