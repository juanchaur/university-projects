%::::::::::::::::::::: Procesadores de Lenguaje II-PRACTICA 1::::::::::::::::::::::
%---------------------------EJERCICIO 1 -------------------------------------------
%   UPF - Curs 2011-2012
%       Enginyeria en Informatica - 4t Curs
%       EDUARD CASTANY: 100790
%       JUAN CHAUR: 68507
%----------------------------------------------------------------------------------
%
%	Para ejecutar: consult('nombre-fichero.pl').
%	Para listar: listing.
%	una vez hecho esto, podemos probar el programa; p.ej: miembro(5,[1,3,6,5]). devuelve true


%---------------------------------------------------------------------------------------
%--------------------------- Ejercicio 1.1 Miembro ------------------------------------- 

miembro(X,[X|_]).       %X es miembro de una lista que tiene X como cabeza
miembro(X,[_|L]):-      %X es miembro de una Lista de algo y L si X es miembro de L
	            miembro(X,L).
	

%---------------------------------------------------------------------------------------
%--------------------------- Ejercicio 1.2 Añade ---------------------------------------- 
anade(X,L,[X|L]).


%---------------------------------------------------------------------------------------
%--------------------------- Ejercicio 1.2 Quita --------------------------------------- 
quita(X,[X|L], L).          % Quito X de una lista que tiene x y L-> L
quita(X,[Y|L], [Y|FIN]):-  % Si quito x de una lista que tiene algo y L ->algo + final si
	quita(X,L,FIN).         %al quitar x de L me queda el final

% Cuando X se quita de X|L, L es el resultado.
% Cuando X se quita de la cola Y|L, Y|FIN es el resultado, donde FIn es el resultado
% de quitar X de L



%---------------------------------------------------------------------------------------
%--------------------------- Ejercicio 1.3 Concatena ----------------------------------- 
%concatena(X,Y,Z): Z es el resutlado de concatenar las listas X y Z

concatena([], L, L).                        %Concateno nada con L->L
concatena([X|Y], L, ZS):-                   %Concateno [X|Y] en L -> ZS si:
	concatena(Y, L, TMP), ZS=[X|TMP].       % Y concatena con L ->tmp y ZS es: X|TMP

% Tambien podria escribir: concatena([X|Y], L, [X|W]):- concatena(Y, L, W).


%---------------------------------------------------------------------------------------
%--------------------------- Ejercicio 1.4 Sublista ------------------------------------ 
%sublista (X,Y): X es una sublista de Y

sublista(X,L):-concatena(_,X,P), concatena(P,_,L).

%--- Otra manera:
sublista2(X,Y):- concatena(X,_,Y).
sublista2([X|L1],[_|Y]):-sublista([X|L1],Y).





