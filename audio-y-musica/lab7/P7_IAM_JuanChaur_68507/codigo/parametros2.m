

fs = 44100;
w= hamming(1561);
N=1024;
t= -83;
nH=24;
minf0= 113;
maxf0=880;
f0et=5;
maxhd=0.2;

[y,yh,yr] = hprmodel(x,fs,w,N,t,nH,minf0,maxf0,f0et,maxhd);
