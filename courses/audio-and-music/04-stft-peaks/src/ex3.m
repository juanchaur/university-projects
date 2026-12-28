function ex3(x, sw, N)
     H = sw / 2;
     y = ex2(x, hanning(sw), 1024, H, -100);
     subplot(2,1,1);
     plot(x);
     title('Senal Original solo 1024 muestras');
     subplot(2,1,2);
     plot(y);
     title('Senal STFT');
end