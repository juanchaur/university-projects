function [ y ] = xarxa(n, p, mode, mu, sigma)
%UPF-Ingenieria Superior en Informatica - Curso 2011-2012
%EDUARD CASTANY: 100790
%JUAN CHAUR: 68507

NSTOP = 0;

%Genero ruido gausiado de amplitud 0.2:
%   mitjana mu=0 y desviacion estandar o=0.2


%T=dsgen(mode,p,0.25,0.25);
T=dsgen(mode,p,mu,sigma);
w = 0.25*randn(3,1);
h = 1;
done = 0;
malClass =100;
while ~done && malClass ~=0             
        %y(:,1)=sign(sum( T(:,1:2)*w(1,1)));
        malClass = 0;
        for i=1:length(T)
            y(i,1) =  w(1,1) + T(i,1)*w(2,1) + T(i,2)*w(3,1);
            if y(i,1) <= 0
                y(i,1) = -1;
            else y(i,1) = 1;
            end
            if y(i,1) ~= T(i,3), malClass = malClass+1; end
            
        end
        error(h) = (malClass / length(T))*100;               
        CurbaAprendizaje(h) = (1/(2*p))*sum(error(h)^2); 
      
        for i=1:length(T)
            %si la aprox no es bona, actualitza
            if y(i,1) ~= T(i,3)
                
                w(1,1) = w(1,1)+ 2*n*T(i,3);
                w(2,1) = w(2,1)+ 2*n*T(i,1)*T(i,3);
                w(3,1) = w(3,1)+ 2*n*T(i,2)*T(i,3);
            end
            if  (NSTOP >= 400), done = 1; end
        end

   
    NSTOP= NSTOP+1;
    h = h+1;

    
end
w
%recta: w1x1+w2x2+w0=0
%aislamos la x2
hold on
    plot([-2 2], [(-1*w(2)*-2-w(1))/w(3) (-1*w(2)*2-w(1))/w(3)]);
hold off
clear plot
subplot(3,1,2)
plot(0:length(error)-1, error);
title('Evolución de errores de clasificacion');
xlabel('Num de iteraciones');
ylabel('Error');
subplot(3,1,3)
plot(0:length(CurbaAprendizaje)-1, CurbaAprendizaje);
title('Curva de aprendizaje');
xlabel('Num de iteraciones');
%Para la matriz de confusión

positivosXarxa = [0,0];
negativosXarxa = [0,0];
for i=1:length(T)
    
    resXarxa = w(1,1) + T(i,1)*w(2,1) + T(i,2)*w(3,1);
    
    if T(i,3) == 1
        if resXarxa > 0, positivosXarxa(1) = positivosXarxa(1) + 1;
        else positivosXarxa(2) = positivosXarxa(2) + 1;
        end    
    else
        if resXarxa > 0, negativosXarxa(1) = negativosXarxa(1) + 1;
        else negativosXarxa(2) = negativosXarxa(2) + 1; 
        end
    end
        
end
matriz_Confusion = [positivosXarxa, sum(positivosXarxa);negativosXarxa, sum(negativosXarxa)]

end

%linealment sep


