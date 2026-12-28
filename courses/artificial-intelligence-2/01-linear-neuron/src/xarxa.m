function [ y ] = xarxa(n, p)
%UPF-Ingenieria Superior en Informatica - Curso 2011-2012
%EDUARD CASTANY: 100790
%JUAN CHAUR: 68507

NSTOP = 0;
xi = 10.*rand(p,2);

%Genero ruido gausiado de amplitud 0.2:
%   mitjana mu=0 y desviacion estandar o=0.2
ruidoGaussiano = 0.2*randn(p,1);


% --------------------------- TA -----------------------------
di(:,1)= (4*xi(:,1))+ ((1/2)*xi(:,2)) + ruidoGaussiano(:,1);
% ------------------------------------------------------------


% --------------------------- TB -----------------------------
ruidoGaussiano_B = 0.01 + (0.01*randn(p,1));
%di(:,1)= (3*(xi(:,1).^3))+ (xi(:,2)).^2 + ruidoGaussiano_B(:,1);
% ------------------------------------------------------------

w = randn(1,2);
wj= zeros(1,2);
output = zeros(p,1);
error = zeros(p,1);
h = 1;


done = 0;
while ~done
    
        output(:,1)= xi(:,1)*w(1,1) + xi(:,2)*w(1,2);
        error(:,1) = di(:,1)  - output(:,1);
        
        CurbaAprendizaje(h) = (1/(2*p))*sum(error(:,1).*error(:,1)); 
      
        for i=1:p
            
            wj(1,:) = w(1,:)+ n*error(i,1)*xi(i,:);
            condicion = w - wj;
            %StopCondition = (w(1,1)-wj(1,1))^2 + (w(1,2) - wj(1,2))^2;
            % condicion_raiz1 = sqrt(dot(condicion, condicion))
            condicion_a = dot(condicion, condicion);
           
            if  (condicion_a < 1.0000e-23)|| (NSTOP >= 500), done = 1; end
            w(:) = wj(:);
        end

   
    NSTOP= NSTOP+1;
    h = h+1;

end

%-----Plots de las funciones para ver cuanto se parecen. Tambien se
%representa el error
% ttt= [1: 1:length(xi)];
% subplot(2,1,1)
% plot(output, 'b')
% hold on
% plot(error, 'r')
% plot(di, 'g')
% hold off
% subplot(2,1,2)

t = [1: 1:length(CurbaAprendizaje)];

p=plot(t, CurbaAprendizaje);
xlabel('numero de iteraciones');
ylabel('Coste');
title('Promedio de la función de coste ')
grid on
set(p,'Color','red','LineWidth',1.2)
clear plot


y=wj;
end

