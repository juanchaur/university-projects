(define (problem binary-search-problem)
	(:domain binary-search)
	(:init
		(= (total-cost) 0)
		(x-geq-n1)
		(x-leq-n16)
	)
	(:goal
		(and (finish-execution))
	)
	(:metric minimize (total-cost))
)