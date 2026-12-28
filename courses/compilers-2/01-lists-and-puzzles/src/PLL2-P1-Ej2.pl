%::::::::::::::::::::: Procesadores de Lenguaje II-PRACTICA 1::::::::::::::::::::::
%---------------------------EJERCICIO 2 -------------------------------------------
%   UPF - Curs 2011-2012
%       Enginyeria en Informatica - 4t Curs
%       EDUARD CASTANY: 100790
%       JUAN CHAUR: 68507
%----------------------------------------------------------------------------------
%
%       Ejercicio 2.
%-------------------------------------------------------------
% 3 casas de diferentes colores: rojo, azul y verde
% Personas de diferentes nacionalidades con dif. mascotas
% Ingles vive en la casa roja
% Jaguar mascota de los Españoles
% Los Japoneses viven a la derecha del que tiene un caracol
%El que tiene un caracol vive a la derecha de la casa azul

miembro(X,[X|_]).
miembro(X,[_|L]):-  miembro(X,L).

concatena([], L, L).                    
concatena([X|Y], L, [X|W]):-    concatena(Y, L, W).

sublista(X,Y):- concatena(X,_,Y).
sublista([X|L1],[_|Y]):-sublista([X|L1],Y).

solution(Street):-
    Street = [X,Y,Z],
    miembro(h(red, englishman,_), Street),
    miembro(h(_, spaniard, jaguar), Street),
    miembro(h(green,_,_), Street),
    miembro(h(_,_,rana), Street),
    sublista([h(_,_,snail),h(_,japanese,_)],Street),
    sublista([h(blue,_,_),h(_,_,snail)],Street).