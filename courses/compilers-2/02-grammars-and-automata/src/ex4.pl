diction(dic(sal,sel, 
	dic(mostaza,moutard,
		void,
		dic(pebre,poivre,void,void)), 
	dic(vinagre,vinaigre,void,void))).

look(Name,Value):-diction(D), lookup(Name,D,Value).

lookup(Name,dic(X,Y,W,Z),Value):- Name == X, Value = Y.
lookup(Name,dic(X,Y,W,Z),Value):- Name @< X, lookup(Name, W, Value).
lookup(Name,dic(X,Y,W,Z),Value):- Name @> X, lookup(Name, Z, Value).