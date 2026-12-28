concatena([], L, L).                        %Concateno nada con L->L
concatena([X|Y], L, ZS):-                   %Concateno [X|Y] en L -> ZS si:
	concatena(Y, L, TMP), ZS=[X|TMP].

rule(n(e),[n(t),n(e1)]).
rule(n(e1),[t(+),n(t),n(e1)]).
rule(n(e1),[]).
rule(n(t),[n(f),n(t1)]).
rule(n(t1),[t(*),n(f),n(t1)]).
rule(n(t1),[]).
rule(n(f),[t('('),n(e),t(')')]).
rule(n(f),[t(a)]).
rule(n(f),[t(b)]).
rule(n(f),[t(c)]).
rule(n(f),[t(d)]).

find([],[]).
find(Z,[n(X)|R]) :- rule(n(X), L), concatena(L,R,R1), find(Z,R1).
find([t(X)|R1],[t(X)|R]) :- find(R1, R).