function y = sinemodel2(x, w, N, H, T)
    t = T;
    M = length(w);
    N2 = N / 2;
    fftbuffer = zeros(N,1);
    y = zeros(2 * length(x),1);
    pin = 0; 
    pend = length(x) - 700; 
    while pin<pend
        fftbuffer = x(pin+1:pin+700) .* w(1:700);
        X = fft(fftbuffer, 1024);
        mX = abs(X);
        pX =angle(X);
        
        plot(20*log10(mX(1:512)));
        ploc = 1 + find((mX(2:N2-1)>t).*(mX(2:N2-1)>mX(3:N2)).*(mX(2:N2-1)>mX(1:N2-2)));
        [iploc, ipmag, ipphase] = peakinterp (mX, pX, ploc);
        Y = genspecsines (iploc, 20*log10(ipmag), ipphase, N);
       
        iY = fftshift(real(ifft(Y)));
        ws = triang(N) ./ blackmanharris(N);
        y(pin + 1: pin + N) =  y(pin + 1: pin + N) + iY(1:N) .* ws(1:N);
        pin  = pin + H;
    end 
end