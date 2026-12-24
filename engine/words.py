import json,re,difflib
seg=json.load(open('voice.json'));wh=json.load(open('voice_w.json'))
n=lambda s:re.sub(r"[^a-z']","",s.lower())
W=[];
for i,(s,a,b) in enumerate(seg):
    for w in s.split(): W.append(dict(w=w,seg=i))
m=difflib.SequenceMatcher(None,[n(x['w']) for x in W],[n(x[0]) for x in wh],autojunk=False)
for t in m.get_matching_blocks():
    for k in range(t.size): W[t.a+k]['s'],W[t.a+k]['e']=wh[t.b+k][1:]
for i,(s,a,b) in enumerate(seg):
    ws=[w for w in W if w['seg']==i]; L=sum(len(w['w'])+2 for w in ws);c=a
    for w in ws:
        if 's' not in w or not(a-.35<w['s']<b): w['s']=c;print('est',w['w'],round(c,2))
        w['s']=max(a,min(w['s'],b-.08)); c=w['s']+(b-a)*(len(w['w'])+2)/L
    ws[0]['s']=a
    for p,q in zip(ws,ws[1:]): q['s']=max(q['s'],p['s']+.06)
C=[];ph=[];cur=[]
for i,x in enumerate(W):
    if x['seg']==0: continue
    if cur and (cur[-1]['seg']!=x['seg'] or re.search(r'[.,:?!]"?$',cur[-1]['w']) and cur[-1]['w'] not in ('Now,','Like,','Okay,','Then,')): ph.append(cur);cur=[]
    cur.append(x)
ph.append(cur)
def cost(c):
    k=sum(len(x['w'])+1 for x in c)-1
    if len(c)>4 or (k>19 and len(c)>1): return 1e9
    d=(abs(k-12)/4)**2+(4 if len(c)==1 and k<7 else 0)+(3 if len(c)==4 else 0)
    if c[-1]['w'].lower() in('a','an','the','to','my','her','for','from','and','with','of','i','on','if','in','behind','burger','ten'): d+=4
    return d
for p in ph:
    B=[(0,[])]
    for j in range(1,len(p)+1): B.append(min(((B[i][0]+cost(p[i:j]),B[i][1]+[p[i:j]]) for i in range(j)),key=lambda z:z[0]))
    C+=B[-1][1]
O=[];MAP=json.load(open('story.json')).get('subtitle_map',{})
for i,c in enumerate(C):
    e=seg[c[-1]['seg']][2]+.12
    if i+1<len(C): e=min(e+.25,C[i+1][0]['s'])
    O.append(dict(s=c[0]['s'],e=e,w=[(MAP.get(x['w'].strip('"').rstrip('.,:"'),x['w'].strip('"').rstrip('.,:"')),x['s']) for x in c]))
for a,b in zip(O,O[1:]):
    if a['e']-a['s']<.24 and b['e']-b['s']>.5 and b['s']-a['e']<.01: a['e']=b['s']=a['s']+.24
json.dump(O,open('chunks.json','w'));print(len(O),[' '.join(x[0] for x in c['w'])+'@%.1f'%c['s'] for c in O],'short',min(c['e']-c['s'] for c in O))
