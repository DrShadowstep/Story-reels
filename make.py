"""python3 make.py stories/<slug>.json  ->  videos/<slug>.mp4 (and build/<slug>/check.jpg)"""
import sys,os,json,subprocess as sp,shutil,urllib.request
R=os.path.dirname(os.path.abspath(__file__));E=R+'/engine';src=os.path.abspath(sys.argv[1]);slug=os.path.basename(src)[:-5]
B=f'{R}/build/{slug}';os.makedirs(B,exist_ok=True);M=os.environ.setdefault('MODELS',R+'/build/models');os.makedirs(M,exist_ok=True)
for f in('kokoro-v1.0.onnx','voices-v1.0.bin'):
    if not os.path.exists(f'{M}/{f}'): sp.run(['curl','-fsSL','--retry','3','-o',f'{M}/{f}','https://github.com/thewh1teagle/kokoro-onnx/releases/download/model-files-v1.0/'+f],check=True)
st=json.load(open(src));shutil.copy(src,B+'/story.json');os.environ['SEED']=str(st.get('seed',2024))
def run(c): print('>',c[:90],flush=True);sp.run(['bash','-o','pipefail','-c',c],cwd=B,check=True)
run(f'gcc -O3 -march=native -ffast-math -fopenmp {E}/vox.c -o vox -lm')
run(f'python3 {E}/tts.py && python3 {E}/align.py voice && python3 {E}/words.py')
d=open(B+'/dur.txt').read()
run(f'./vox {d} | ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -s 1080x1920 -r 30 -i - -c:v libx264 -preset veryfast -crf 15 -pix_fmt yuv420p gameplay.mp4')
run(f'python3 {E}/mix.py && ffmpeg -v error -y -i raw.wav -af loudnorm=I=-14:TP=-1.5:LRA=7 -ar 48000 mix.wav')
run(f'python3 {E}/comp.py full')
os.makedirs(R+'/videos',exist_ok=True);out=f'{R}/videos/{slug}.mp4';shutil.move(B+'/out_tmp.mp4',out)
s=float(d);ts=[1.5]+[s*q for q in(.2,.4,.6,.8,.97)]
for i,t in enumerate(ts): run(f'ffmpeg -v error -y -ss {t:.2f} -i {out} -frames:v 1 -vf scale=360:-1 c{i}.jpg')
run('ffmpeg -v error -y -i c%d.jpg -vf tile=6x1 -frames:v 1 check.jpg')
print('done',out,os.path.getsize(out)//10**6,'MB')
