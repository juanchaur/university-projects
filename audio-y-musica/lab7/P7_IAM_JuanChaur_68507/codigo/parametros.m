

fs = 44100;
w= hamming(2048);
N=1024;
t= -85;
nH=47;
minf0= 160;
maxf0=1054;
f0et=5;
maxhd=0.2;

[y,yh,yr] = hprmodel(x,fs,w,N,t,nH,minf0,maxf0,f0et,maxhd);
