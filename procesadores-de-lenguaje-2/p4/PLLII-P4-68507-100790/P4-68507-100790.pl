%::::::::::::::::::::: Procesadores de Lenguaje II-PRACTICA 4::::::::::::::::::::::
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


encodeexpr(const(C), _, instr(loadc, C)).
encodeexpr(name(X), D, instr(load, Z)) :- lookup(X, D, Z).
encodeexpr(expr(Op, E1, const(X)), D, (E1code; instr(Y, X))) :- operc(Op, Y), encodeexpr(E1,D, E1code).
encodeexpr(expr(Op, E1, name(X)), D, (E1code; instr(Y, Addr))) :- lookup(X, D, Addr), operv(Op, Y) , encodeexpr(E1,D, E1code).

%------------- P4 -------------- 

%Operaciones booleanas
encodeoper(=, jumpne). 
encodeoper(<, jumpge). 
encodeoper(>, jumple).

%----------------- IF STATEMENT--------------
/*
if <test> 
    then <then> 
else <else>
    The code for this take the form:

    testcode; 
    thencode; 
    JUMP label2;
label1:
    elsecode
label2:

*/
encodetest( test(Op,A1,A2),D,L, (Ecode; instr(J,L)) ) :- 
        encodeexpr(expr(-,A1,A2),D,Ecode), encodeoper(Op,J).
        
        
encodestatement(if(Test,Then,Else),D, (Testcode; Thencode; instr(jump,L2); label(L1); Elsecode; label(L2)) ) :-
            encodetest(Test,D,L1,Testcode), encodestatement(Then,D,Thencode), encodestatement(Else,D,Elsecode).


                																											   
%----------------- WHILE STATEMENT--------------
/*
while (expresion bool)
    codigo interno

EVAL:
    testcode;---> je finWHILE
    Docode
JUMP EVAL; ---->jmp eval
FINWHILE;--->resto programa																	
*/
encodestatement(while(Test, Do), D, ( label(EVAL); Testcode; Docode; instr(jump, EVAL); label(FINWHILE)) ) :- 
            encodetest(Test, D, FINWHILE, Testcode),encodestatement(Do, D, Docode).
            
%----------------- READ & WRITE STATEMENT--------------
encodestatement( read(name(X)),D, instr(read,Addr) ) :- lookup(X,D,Addr).
encodestatement( write(Expr),D, (Ecode; instr(write,0)) ) :- encodeexpr(Expr, D, Ecode).

%----------------- SEQUENCE STATEMENT--------------
encodestatement( (S1;S2),D, (Code1;Code2) ) :- encodestatement(S1,D,Code1), encodestatement(S2,D,Code2).

