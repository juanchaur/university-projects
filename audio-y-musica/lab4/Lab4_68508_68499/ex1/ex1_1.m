function ex1_1(x, w, N, H)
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
        
        ploc = 1+find((mX(2:N2-1)>t).*(mX(2:N2-1)>mX(3:N2)).*(mX(2:N2-1)>mX(1:N2-2)));
        pmag = mX(ploc);
        pphase = pX(ploc);
        
        subplot(2,1,1);
        hold off;
        plot (20*log10(mX(1:512)));
        hold on;
        title('Plot de la magnitud del ploc');
        plot(ploc, (20*log10(pmag)), '*r');
        
        subplot(2,1,2);
        hold off;
        plot(pX(1:512));
        hold on;
        plot(ploc, pphase, '*r');
        title('Plot de la fase del ploc');
        pin  = pin + H;
        
        pause;
        
    end 
end

