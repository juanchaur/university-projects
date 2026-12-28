%::::::::::::::::::::: Procesadores de Lenguaje II-PRACTICA 1::::::::::::::::::::::
%---------------------------EJERCICIO 3 -------------------------------------------
%   UPF - Curs 2011-2012
%       Enginyeria en Informatica - 4t Curs
%       EDUARD CASTANY: 100790
%       JUAN CHAUR: 68507
%----------------------------------------------------------------------------------
%
%       Ejercicio 3.
%-------------------------------------------------------------

miembro(X,[X|_]).
miembro(X,[_|L]):-  miembro(X,L).

solution :- sudoku(L).
sudoku([A1,A2,A3,A4,B1,B2,B3,B4,C1,C2,C3,C4,D1,D2,D3,D4]) :-
	valida([A1,A2,A3,A4]),
	valida([B1,B2,B3,B4]),
	valida([C1,C2,C3,C4]),
	valida([D1,D2,D3,D4]),
	valida([A1,B1,C1,D1]),
	valida([A2,B2,C2,D2]),
	valida([A3,B3,C3,D3]),
	valida([A4,B4,C4,D4]),
	valida([A1,A2,B1,B2]),
	valida([A3,A4,B3,B4]),
	valida([C1,C2,D1,D2]),
	valida([C3,C4,D3,D4]),
	write([A1,A2,A3,A4]),
	nl,
	write([B1,B2,B3,B4]),
	nl,
	write([C1,C2,C3,C4]),
	nl,
	write([D1,D2,D3,D4]).

valida(L) :-
	miembro(1,L),
	miembro(2,L),
	miembro(3,L),
	miembro(4,L).