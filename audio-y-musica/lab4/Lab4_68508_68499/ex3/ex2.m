function y = ex2(x, w, N, H, t)
    %t = -80;
    N2 = N / 2;
    y = zeros(length(x), 1);
    pin = 0; 
    %pend = length(x) - 700; 
    pend = length(x) - 1024;
    while pin<pend
        fftbuffer = x(pin+1:pin+700) .* w(1:700);
        X = fft(fftbuffer, 1024);
        X2 = zeros(N,1);
        mX = abs(X);
        pX =angle(X);
        ploc = 1+find((mX(2:N2-1)>t).*(mX(2:N2-1)>mX(3:N2)).*(mX(2:N2-1)>mX(1:N2-2)));
        pmag = mX(ploc);
        pphase = pX(ploc);
        X2(ploc) = pmag .*exp(1i.*pphase);
        X2=[X2(1:N2+1); flipud(conj(X2(2:N2)))];
        iX2 = ifft(X2);
        fftbuffer2 = iX2 .* hanning(1024);
        y(pin+1: pin+1024) =  y(pin+1: pin+1024) + fftbuffer2;
        pin  = pin + H;
    end 
end

