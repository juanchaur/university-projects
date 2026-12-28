%::::::::::::::::::::: Procesadores de Lenguaje II-PRACTICA 3::::::::::::::::::::::
%---------------------------------------------------------------------
%   UPF - Curs 2011-2012
%       Enginyeria en Informatica - 4t Curs
%       EDUARD CASTANY: 100790
%       JUAN CHAUR: 68507
%---------------------------------------------------------------------


lookup(X, dic(X,Y,_,_),Y).
lookup(X, dic(Z,_,_,Y), W) :- X@>Z, lookup(X,Y,W).
lookup(X, dic(Y,_,Z,_), W) :- X@<Y, lookup(X,Z,W).

look(Name,Value) :- diction(D), lookup(Name,D,Value).

%-------------------------- Part 1 ----------------------------------------------------------------------------------

% Definimos las Operaciones
operc(+, addc).
operc(-, subc).
operc(*, multc).
operc(/, divc).

operv(+, add).
operv(-, sub).
operv(*, mult).
operv(/, div).

encodestatement(assign(name(X),Expr),D,(E_code ; instr(store,Addr))) :-
        lookup(X,D,Addr),encodeexpr(Expr,D,E_code).


%Como se relaciona una constante con una instruccion
encodeexpr(const(C), _, instr(loadc, C)).



%con el look up como se relaciona la X con una instruccion
encodeexpr(name(X), D, instr(load, Z)) :- lookup(X, D, Z).


%-------------------------- Part 2 ----------------------------------------------------------------------------------
%la segunda expresion solo puede ser una variable o constante
%Parte de una constante
encodeexpr(expr(Op, E1, const(X)), D, (E1code; instr(Y, X))) :- operc(Op, Y), encodeexpr(E1,D, E1code).
%Parte de una Variable
encodeexpr(expr(Op, E1, name(X)), D, (E1code; instr(Y, Addr))) :- lookup(X, D, Addr), operv(Op, Y) , encodeexpr(E1,D, E1code).

 
