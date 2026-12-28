function sinemodel(x, w, N, H)
 %   hold off;
  %  plot(x);
    t = -80;
    N2 = N / 2;
    fftbuffer = zeros(N,1);
    pin = 0; 
    pend = length(x) - 700; 
    while pin<pend
        
        fftbuffer = x(pin+1:pin+700) .* w(1:700);
        X = fft(fftbuffer, 1024);
        mX = abs(X);
        pX =angle(X);
        hold off;
        plot(20*log10(mX(1:512)));
        title('Magnitud');
        ploc = 1+find((mX(2:N2-1)>t).*(mX(2:N2-1)>mX(3:N2)).*(mX(2:N2-1)>mX(1:N2-2)));
        [iploc, ipmag, ipphase] = peakinterp (mX, pX, ploc);
        pin  = pin + H;
        hold on;
        plot(iploc, 20*log10(ipmag), '*r');
        pause;
    end 
end