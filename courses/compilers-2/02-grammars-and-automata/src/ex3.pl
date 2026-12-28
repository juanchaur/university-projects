arco(3,4,'!').
arco(2,3,a).
arco(2,1,a).
arco(1,2,j).

concatena([], L, L).
concatena([X|Y], L, ZS):- concatena(Y, L, TMP), ZS=[X|TMP].
	
	
reconoce1([],4, [4]).

reconoce1([X|R],Y,[Y,X|R1]):- 
        arco(Y,F,X), 
        reconoce1(R,F,R1).
        
reconoce(X,L):-reconoce1(X,1,L).

 
