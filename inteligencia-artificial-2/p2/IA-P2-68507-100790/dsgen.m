%function T=dsgen (set='A',p=100,mu=0.25,sigma=0.25)
function T=dsgen (set,p,mu,sigma)
%mu = distancia del punt al centre
%sigma = dispersio dels valors al voltant del punt
%REGLA D'APRENENTATGE:
%   Wi = Wi + incWi
%   incWi = if(Yj != Dj){2*heta*Xi*D} else{0}

%AND
if set=='A' 
	for i=1:p
		if rand > 0.5  	T(i,1)=1+(randn*sigma+mu);
				bo1=1;
		else  		T(i,1)=-1+(randn*sigma+mu);
				bo1=-1;
		end

		if rand > 0.5  	T(i,2)=1+(randn*sigma+mu);
				bo2=1;
		else  		T(i,2)=-1+(randn*sigma+mu);
				bo2=-1;
		end
	
		if (bo1==1 && bo2==1) T(i,3)=1; 
		else T(i,3)=-1;
		
		end
	end
end

%OR
if set=='B' 
	for i=1:p
		if rand > 0.5  	T(i,1)=1+(randn*sigma+mu);
				bo1=1;
		else  		T(i,1)=-1+(randn*sigma+mu);
				bo1=-1;
		end

		if rand > 0.5  	T(i,2)=1+(randn*sigma+mu);
				bo2=1;
		else  		T(i,2)=-1+(randn*sigma+mu);
				bo2=-1;
		end
	
		if (bo1==-1 && bo2==-1) T(i,3)=-1; 
		else T(i,3)=1;
		
		end
	end
end

%XOR
if set=='C' 
	for i=1:p
		if rand > 0.5  	T(i,1)=1+(randn*sigma+mu);
				bo1=1;
		else  		T(i,1)=-1+(randn*sigma+mu);
				bo1=-1;
		end

		if rand > 0.5  	T(i,2)=1+(randn*sigma+mu);
				bo2=1;
		else  		T(i,2)=-1+(randn*sigma+mu);
				bo2=-1;
		end
	
		if ((bo1==-1 && bo2==1) || (bo1==1 && bo2==-1)) T(i,3)=1; 
		else T(i,3)=-1;
		
		end
	end
end

subplot(3,1,1)
indx1=find(T(:,3)==1);
indx2=find(T(:,3)==-1);
plot(T(indx1,1),T(indx1,2),'o',T(indx2,1),T(indx2,2),'r+')
title('Conjuntos')

