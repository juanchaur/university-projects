arco(3,4,'!').
arco(2,3,a).
arco(2,1,a).
arco(1,2,j).


reconoce1([],4).
reconoce1([X|R],Y):- arco(Y,F,X), reconoce1(R,F).

reconoce(X):-reconoce1(X,1).


genera(X):-reconoce(X).