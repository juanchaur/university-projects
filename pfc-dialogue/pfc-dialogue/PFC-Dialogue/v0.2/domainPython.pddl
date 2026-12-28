(define (domain binary-search)
	(:requirements :strips :typing :equality :action-costs)

	(:predicates
		(x-geq-n1)
		(x-geq-n2)
		(x-geq-n3)
		(x-geq-n4)
		(x-geq-n5)
		(x-geq-n6)
		(x-geq-n7)
		(x-geq-n8)
		(x-geq-n9)
		(x-geq-n10)
		(x-geq-n11)
		(x-geq-n12)
		(x-geq-n13)
		(x-geq-n14)
		(x-geq-n15)
		(x-geq-n16)

		(x-leq-n1)
		(x-leq-n2)
		(x-leq-n3)
		(x-leq-n4)
		(x-leq-n5)
		(x-leq-n6)
		(x-leq-n7)
		(x-leq-n8)
		(x-leq-n9)
		(x-leq-n10)
		(x-leq-n11)
		(x-leq-n12)
		(x-leq-n13)
		(x-leq-n14)
		(x-leq-n15)
		(x-leq-n16)

		(finish-execution)
	)

	(:functions
		(total-cost) - NUMBER
	)

; *********************************** ACTIONS ****************************************

	(:action test-n1-n2
		:precondition (and (x-geq-n1)(x-leq-n2) )
		:effect (and (x-geq-n2)(x-leq-n2)(increase(total-cost) 1)
				(not (x-geq-n1))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					(finish-execution)
			)
	)
	(:action test-n1-n3
		:precondition (and (x-geq-n1)(x-leq-n3) )
		:effect (and (x-geq-n1)(x-leq-n2)(increase(total-cost) 1)
				(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n1-n4
		:precondition (and (x-geq-n1)(x-leq-n4) )
		:effect (and (x-geq-n2)(x-leq-n4)(increase(total-cost) 1)
				(not (x-geq-n1))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n1-n5
		:precondition (and (x-geq-n1)(x-leq-n5) )
		:effect (and (x-geq-n1)(x-leq-n3)(increase(total-cost) 2)
				(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n1-n6
		:precondition (and (x-geq-n1)(x-leq-n6) )
		:effect (and (x-geq-n3)(x-leq-n6)(increase(total-cost) 2)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n1-n7
		:precondition (and (x-geq-n1)(x-leq-n7) )
		:effect (and (x-geq-n1)(x-leq-n4)(increase(total-cost) 3)
				(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n1-n8
		:precondition (and (x-geq-n1)(x-leq-n8) )
		:effect (and (x-geq-n4)(x-leq-n8)(increase(total-cost) 3)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n1-n9
		:precondition (and (x-geq-n1)(x-leq-n9) )
		:effect (and (x-geq-n1)(x-leq-n5)(increase(total-cost) 4)
				(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n1-n10
		:precondition (and (x-geq-n1)(x-leq-n10) )
		:effect (and (x-geq-n5)(x-leq-n10)(increase(total-cost) 4)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n1-n11
		:precondition (and (x-geq-n1)(x-leq-n11) )
		:effect (and (x-geq-n1)(x-leq-n6)(increase(total-cost) 5)
				(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n1-n12
		:precondition (and (x-geq-n1)(x-leq-n12) )
		:effect (and (x-geq-n6)(x-leq-n12)(increase(total-cost) 5)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n1-n13
		:precondition (and (x-geq-n1)(x-leq-n13) )
		:effect (and (x-geq-n1)(x-leq-n7)(increase(total-cost) 6)
				(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n1-n14
		:precondition (and (x-geq-n1)(x-leq-n14) )
		:effect (and (x-geq-n7)(x-leq-n14)(increase(total-cost) 6)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n1-n15
		:precondition (and (x-geq-n1)(x-leq-n15) )
		:effect (and (x-geq-n1)(x-leq-n8)(increase(total-cost) 7)
				(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n1-n16
		:precondition (and (x-geq-n1)(x-leq-n16) )
		:effect (and (x-geq-n8)(x-leq-n16)(increase(total-cost) 7)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))
					
			)
	)
	(:action test-n2-n3
		:precondition (and (x-geq-n2)(x-leq-n3) )
		:effect (and (x-geq-n2)(x-leq-n2)(increase(total-cost) 1)
				(not (x-geq-n1))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					(finish-execution)
			)
	)
	(:action test-n2-n4
		:precondition (and (x-geq-n2)(x-leq-n4) )
		:effect (and (x-geq-n2)(x-leq-n3)(increase(total-cost) 1)
				(not (x-geq-n1))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n2-n5
		:precondition (and (x-geq-n2)(x-leq-n5) )
		:effect (and (x-geq-n3)(x-leq-n5)(increase(total-cost) 1)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n2-n6
		:precondition (and (x-geq-n2)(x-leq-n6) )
		:effect (and (x-geq-n2)(x-leq-n4)(increase(total-cost) 2)
				(not (x-geq-n1))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n2-n7
		:precondition (and (x-geq-n2)(x-leq-n7) )
		:effect (and (x-geq-n4)(x-leq-n7)(increase(total-cost) 2)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n2-n8
		:precondition (and (x-geq-n2)(x-leq-n8) )
		:effect (and (x-geq-n2)(x-leq-n5)(increase(total-cost) 3)
				(not (x-geq-n1))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n2-n9
		:precondition (and (x-geq-n2)(x-leq-n9) )
		:effect (and (x-geq-n5)(x-leq-n9)(increase(total-cost) 3)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n2-n10
		:precondition (and (x-geq-n2)(x-leq-n10) )
		:effect (and (x-geq-n2)(x-leq-n6)(increase(total-cost) 4)
				(not (x-geq-n1))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n2-n11
		:precondition (and (x-geq-n2)(x-leq-n11) )
		:effect (and (x-geq-n6)(x-leq-n11)(increase(total-cost) 4)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n2-n12
		:precondition (and (x-geq-n2)(x-leq-n12) )
		:effect (and (x-geq-n2)(x-leq-n7)(increase(total-cost) 5)
				(not (x-geq-n1))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n2-n13
		:precondition (and (x-geq-n2)(x-leq-n13) )
		:effect (and (x-geq-n7)(x-leq-n13)(increase(total-cost) 5)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n2-n14
		:precondition (and (x-geq-n2)(x-leq-n14) )
		:effect (and (x-geq-n2)(x-leq-n8)(increase(total-cost) 6)
				(not (x-geq-n1))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n2-n15
		:precondition (and (x-geq-n2)(x-leq-n15) )
		:effect (and (x-geq-n8)(x-leq-n15)(increase(total-cost) 6)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n16))
					
			)
	)
	(:action test-n2-n16
		:precondition (and (x-geq-n2)(x-leq-n16) )
		:effect (and (x-geq-n2)(x-leq-n9)(increase(total-cost) 7)
				(not (x-geq-n1))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n3-n4
		:precondition (and (x-geq-n3)(x-leq-n4) )
		:effect (and (x-geq-n4)(x-leq-n4)(increase(total-cost) 1)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					(finish-execution)
			)
	)
	(:action test-n3-n5
		:precondition (and (x-geq-n3)(x-leq-n5) )
		:effect (and (x-geq-n3)(x-leq-n4)(increase(total-cost) 1)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n3-n6
		:precondition (and (x-geq-n3)(x-leq-n6) )
		:effect (and (x-geq-n4)(x-leq-n6)(increase(total-cost) 1)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n3-n7
		:precondition (and (x-geq-n3)(x-leq-n7) )
		:effect (and (x-geq-n3)(x-leq-n5)(increase(total-cost) 2)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n3-n8
		:precondition (and (x-geq-n3)(x-leq-n8) )
		:effect (and (x-geq-n5)(x-leq-n8)(increase(total-cost) 2)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n3-n9
		:precondition (and (x-geq-n3)(x-leq-n9) )
		:effect (and (x-geq-n3)(x-leq-n6)(increase(total-cost) 3)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n3-n10
		:precondition (and (x-geq-n3)(x-leq-n10) )
		:effect (and (x-geq-n6)(x-leq-n10)(increase(total-cost) 3)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n3-n11
		:precondition (and (x-geq-n3)(x-leq-n11) )
		:effect (and (x-geq-n3)(x-leq-n7)(increase(total-cost) 4)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n3-n12
		:precondition (and (x-geq-n3)(x-leq-n12) )
		:effect (and (x-geq-n7)(x-leq-n12)(increase(total-cost) 4)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n3-n13
		:precondition (and (x-geq-n3)(x-leq-n13) )
		:effect (and (x-geq-n3)(x-leq-n8)(increase(total-cost) 5)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n3-n14
		:precondition (and (x-geq-n3)(x-leq-n14) )
		:effect (and (x-geq-n8)(x-leq-n14)(increase(total-cost) 5)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n3-n15
		:precondition (and (x-geq-n3)(x-leq-n15) )
		:effect (and (x-geq-n3)(x-leq-n9)(increase(total-cost) 6)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n3-n16
		:precondition (and (x-geq-n3)(x-leq-n16) )
		:effect (and (x-geq-n9)(x-leq-n16)(increase(total-cost) 6)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))
					
			)
	)
	(:action test-n4-n5
		:precondition (and (x-geq-n4)(x-leq-n5) )
		:effect (and (x-geq-n4)(x-leq-n4)(increase(total-cost) 1)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					(finish-execution)
			)
	)
	(:action test-n4-n6
		:precondition (and (x-geq-n4)(x-leq-n6) )
		:effect (and (x-geq-n4)(x-leq-n5)(increase(total-cost) 1)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n4-n7
		:precondition (and (x-geq-n4)(x-leq-n7) )
		:effect (and (x-geq-n5)(x-leq-n7)(increase(total-cost) 1)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n4-n8
		:precondition (and (x-geq-n4)(x-leq-n8) )
		:effect (and (x-geq-n4)(x-leq-n6)(increase(total-cost) 2)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n4-n9
		:precondition (and (x-geq-n4)(x-leq-n9) )
		:effect (and (x-geq-n6)(x-leq-n9)(increase(total-cost) 2)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n4-n10
		:precondition (and (x-geq-n4)(x-leq-n10) )
		:effect (and (x-geq-n4)(x-leq-n7)(increase(total-cost) 3)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n4-n11
		:precondition (and (x-geq-n4)(x-leq-n11) )
		:effect (and (x-geq-n7)(x-leq-n11)(increase(total-cost) 3)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n4-n12
		:precondition (and (x-geq-n4)(x-leq-n12) )
		:effect (and (x-geq-n4)(x-leq-n8)(increase(total-cost) 4)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n4-n13
		:precondition (and (x-geq-n4)(x-leq-n13) )
		:effect (and (x-geq-n8)(x-leq-n13)(increase(total-cost) 4)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n4-n14
		:precondition (and (x-geq-n4)(x-leq-n14) )
		:effect (and (x-geq-n4)(x-leq-n9)(increase(total-cost) 5)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n4-n15
		:precondition (and (x-geq-n4)(x-leq-n15) )
		:effect (and (x-geq-n9)(x-leq-n15)(increase(total-cost) 5)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n16))
					
			)
	)
	(:action test-n4-n16
		:precondition (and (x-geq-n4)(x-leq-n16) )
		:effect (and (x-geq-n4)(x-leq-n10)(increase(total-cost) 6)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n5-n6
		:precondition (and (x-geq-n5)(x-leq-n6) )
		:effect (and (x-geq-n6)(x-leq-n6)(increase(total-cost) 1)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					(finish-execution)
			)
	)
	(:action test-n5-n7
		:precondition (and (x-geq-n5)(x-leq-n7) )
		:effect (and (x-geq-n5)(x-leq-n6)(increase(total-cost) 1)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n5-n8
		:precondition (and (x-geq-n5)(x-leq-n8) )
		:effect (and (x-geq-n6)(x-leq-n8)(increase(total-cost) 1)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n5-n9
		:precondition (and (x-geq-n5)(x-leq-n9) )
		:effect (and (x-geq-n5)(x-leq-n7)(increase(total-cost) 2)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n5-n10
		:precondition (and (x-geq-n5)(x-leq-n10) )
		:effect (and (x-geq-n7)(x-leq-n10)(increase(total-cost) 2)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n5-n11
		:precondition (and (x-geq-n5)(x-leq-n11) )
		:effect (and (x-geq-n5)(x-leq-n8)(increase(total-cost) 3)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n5-n12
		:precondition (and (x-geq-n5)(x-leq-n12) )
		:effect (and (x-geq-n8)(x-leq-n12)(increase(total-cost) 3)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n5-n13
		:precondition (and (x-geq-n5)(x-leq-n13) )
		:effect (and (x-geq-n5)(x-leq-n9)(increase(total-cost) 4)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n5-n14
		:precondition (and (x-geq-n5)(x-leq-n14) )
		:effect (and (x-geq-n9)(x-leq-n14)(increase(total-cost) 4)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n5-n15
		:precondition (and (x-geq-n5)(x-leq-n15) )
		:effect (and (x-geq-n5)(x-leq-n10)(increase(total-cost) 5)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n5-n16
		:precondition (and (x-geq-n5)(x-leq-n16) )
		:effect (and (x-geq-n10)(x-leq-n16)(increase(total-cost) 5)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))
					
			)
	)
	(:action test-n6-n7
		:precondition (and (x-geq-n6)(x-leq-n7) )
		:effect (and (x-geq-n6)(x-leq-n6)(increase(total-cost) 1)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					(finish-execution)
			)
	)
	(:action test-n6-n8
		:precondition (and (x-geq-n6)(x-leq-n8) )
		:effect (and (x-geq-n6)(x-leq-n7)(increase(total-cost) 1)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n6-n9
		:precondition (and (x-geq-n6)(x-leq-n9) )
		:effect (and (x-geq-n7)(x-leq-n9)(increase(total-cost) 1)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n6-n10
		:precondition (and (x-geq-n6)(x-leq-n10) )
		:effect (and (x-geq-n6)(x-leq-n8)(increase(total-cost) 2)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n6-n11
		:precondition (and (x-geq-n6)(x-leq-n11) )
		:effect (and (x-geq-n8)(x-leq-n11)(increase(total-cost) 2)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n6-n12
		:precondition (and (x-geq-n6)(x-leq-n12) )
		:effect (and (x-geq-n6)(x-leq-n9)(increase(total-cost) 3)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n6-n13
		:precondition (and (x-geq-n6)(x-leq-n13) )
		:effect (and (x-geq-n9)(x-leq-n13)(increase(total-cost) 3)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n6-n14
		:precondition (and (x-geq-n6)(x-leq-n14) )
		:effect (and (x-geq-n6)(x-leq-n10)(increase(total-cost) 4)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n6-n15
		:precondition (and (x-geq-n6)(x-leq-n15) )
		:effect (and (x-geq-n10)(x-leq-n15)(increase(total-cost) 4)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n16))
					
			)
	)
	(:action test-n6-n16
		:precondition (and (x-geq-n6)(x-leq-n16) )
		:effect (and (x-geq-n6)(x-leq-n11)(increase(total-cost) 5)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n7-n8
		:precondition (and (x-geq-n7)(x-leq-n8) )
		:effect (and (x-geq-n8)(x-leq-n8)(increase(total-cost) 1)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					(finish-execution)
			)
	)
	(:action test-n7-n9
		:precondition (and (x-geq-n7)(x-leq-n9) )
		:effect (and (x-geq-n7)(x-leq-n8)(increase(total-cost) 1)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n7-n10
		:precondition (and (x-geq-n7)(x-leq-n10) )
		:effect (and (x-geq-n8)(x-leq-n10)(increase(total-cost) 1)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n7-n11
		:precondition (and (x-geq-n7)(x-leq-n11) )
		:effect (and (x-geq-n7)(x-leq-n9)(increase(total-cost) 2)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n7-n12
		:precondition (and (x-geq-n7)(x-leq-n12) )
		:effect (and (x-geq-n9)(x-leq-n12)(increase(total-cost) 2)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n7-n13
		:precondition (and (x-geq-n7)(x-leq-n13) )
		:effect (and (x-geq-n7)(x-leq-n10)(increase(total-cost) 3)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n7-n14
		:precondition (and (x-geq-n7)(x-leq-n14) )
		:effect (and (x-geq-n10)(x-leq-n14)(increase(total-cost) 3)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n7-n15
		:precondition (and (x-geq-n7)(x-leq-n15) )
		:effect (and (x-geq-n7)(x-leq-n11)(increase(total-cost) 4)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n7-n16
		:precondition (and (x-geq-n7)(x-leq-n16) )
		:effect (and (x-geq-n11)(x-leq-n16)(increase(total-cost) 4)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))
					
			)
	)
	(:action test-n8-n9
		:precondition (and (x-geq-n8)(x-leq-n9) )
		:effect (and (x-geq-n8)(x-leq-n8)(increase(total-cost) 1)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					(finish-execution)
			)
	)
	(:action test-n8-n10
		:precondition (and (x-geq-n8)(x-leq-n10) )
		:effect (and (x-geq-n8)(x-leq-n9)(increase(total-cost) 1)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n8-n11
		:precondition (and (x-geq-n8)(x-leq-n11) )
		:effect (and (x-geq-n9)(x-leq-n11)(increase(total-cost) 1)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n8-n12
		:precondition (and (x-geq-n8)(x-leq-n12) )
		:effect (and (x-geq-n8)(x-leq-n10)(increase(total-cost) 2)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n8-n13
		:precondition (and (x-geq-n8)(x-leq-n13) )
		:effect (and (x-geq-n10)(x-leq-n13)(increase(total-cost) 2)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n8-n14
		:precondition (and (x-geq-n8)(x-leq-n14) )
		:effect (and (x-geq-n8)(x-leq-n11)(increase(total-cost) 3)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n8-n15
		:precondition (and (x-geq-n8)(x-leq-n15) )
		:effect (and (x-geq-n11)(x-leq-n15)(increase(total-cost) 3)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n16))
					
			)
	)
	(:action test-n8-n16
		:precondition (and (x-geq-n8)(x-leq-n16) )
		:effect (and (x-geq-n8)(x-leq-n12)(increase(total-cost) 4)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n9-n10
		:precondition (and (x-geq-n9)(x-leq-n10) )
		:effect (and (x-geq-n10)(x-leq-n10)(increase(total-cost) 1)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					(finish-execution)
			)
	)
	(:action test-n9-n11
		:precondition (and (x-geq-n9)(x-leq-n11) )
		:effect (and (x-geq-n9)(x-leq-n10)(increase(total-cost) 1)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n9-n12
		:precondition (and (x-geq-n9)(x-leq-n12) )
		:effect (and (x-geq-n10)(x-leq-n12)(increase(total-cost) 1)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n9-n13
		:precondition (and (x-geq-n9)(x-leq-n13) )
		:effect (and (x-geq-n9)(x-leq-n11)(increase(total-cost) 2)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n9-n14
		:precondition (and (x-geq-n9)(x-leq-n14) )
		:effect (and (x-geq-n11)(x-leq-n14)(increase(total-cost) 2)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n9-n15
		:precondition (and (x-geq-n9)(x-leq-n15) )
		:effect (and (x-geq-n9)(x-leq-n12)(increase(total-cost) 3)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n9-n16
		:precondition (and (x-geq-n9)(x-leq-n16) )
		:effect (and (x-geq-n12)(x-leq-n16)(increase(total-cost) 3)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))
					
			)
	)
	(:action test-n10-n11
		:precondition (and (x-geq-n10)(x-leq-n11) )
		:effect (and (x-geq-n10)(x-leq-n10)(increase(total-cost) 1)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					(finish-execution)
			)
	)
	(:action test-n10-n12
		:precondition (and (x-geq-n10)(x-leq-n12) )
		:effect (and (x-geq-n10)(x-leq-n11)(increase(total-cost) 1)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n10-n13
		:precondition (and (x-geq-n10)(x-leq-n13) )
		:effect (and (x-geq-n11)(x-leq-n13)(increase(total-cost) 1)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n10-n14
		:precondition (and (x-geq-n10)(x-leq-n14) )
		:effect (and (x-geq-n10)(x-leq-n12)(increase(total-cost) 2)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n10-n15
		:precondition (and (x-geq-n10)(x-leq-n15) )
		:effect (and (x-geq-n12)(x-leq-n15)(increase(total-cost) 2)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n16))
					
			)
	)
	(:action test-n10-n16
		:precondition (and (x-geq-n10)(x-leq-n16) )
		:effect (and (x-geq-n10)(x-leq-n13)(increase(total-cost) 3)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n11-n12
		:precondition (and (x-geq-n11)(x-leq-n12) )
		:effect (and (x-geq-n12)(x-leq-n12)(increase(total-cost) 1)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					(finish-execution)
			)
	)
	(:action test-n11-n13
		:precondition (and (x-geq-n11)(x-leq-n13) )
		:effect (and (x-geq-n11)(x-leq-n12)(increase(total-cost) 1)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n11-n14
		:precondition (and (x-geq-n11)(x-leq-n14) )
		:effect (and (x-geq-n12)(x-leq-n14)(increase(total-cost) 1)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n11-n15
		:precondition (and (x-geq-n11)(x-leq-n15) )
		:effect (and (x-geq-n11)(x-leq-n13)(increase(total-cost) 2)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n11-n16
		:precondition (and (x-geq-n11)(x-leq-n16) )
		:effect (and (x-geq-n13)(x-leq-n16)(increase(total-cost) 2)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))
					
			)
	)
	(:action test-n12-n13
		:precondition (and (x-geq-n12)(x-leq-n13) )
		:effect (and (x-geq-n12)(x-leq-n12)(increase(total-cost) 1)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					(finish-execution)
			)
	)
	(:action test-n12-n14
		:precondition (and (x-geq-n12)(x-leq-n14) )
		:effect (and (x-geq-n12)(x-leq-n13)(increase(total-cost) 1)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n14))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n12-n15
		:precondition (and (x-geq-n12)(x-leq-n15) )
		:effect (and (x-geq-n13)(x-leq-n15)(increase(total-cost) 1)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n16))
					
			)
	)
	(:action test-n12-n16
		:precondition (and (x-geq-n12)(x-leq-n16) )
		:effect (and (x-geq-n12)(x-leq-n14)(increase(total-cost) 2)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n13-n14
		:precondition (and (x-geq-n13)(x-leq-n14) )
		:effect (and (x-geq-n14)(x-leq-n14)(increase(total-cost) 1)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n15))(not (x-leq-n16))
					(finish-execution)
			)
	)
	(:action test-n13-n15
		:precondition (and (x-geq-n13)(x-leq-n15) )
		:effect (and (x-geq-n13)(x-leq-n14)(increase(total-cost) 1)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n14))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n15))(not (x-leq-n16))
					
			)
	)
	(:action test-n13-n16
		:precondition (and (x-geq-n13)(x-leq-n16) )
		:effect (and (x-geq-n14)(x-leq-n16)(increase(total-cost) 1)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))
					
			)
	)
	(:action test-n14-n15
		:precondition (and (x-geq-n14)(x-leq-n15) )
		:effect (and (x-geq-n14)(x-leq-n14)(increase(total-cost) 1)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n15))(not (x-leq-n16))
					(finish-execution)
			)
	)
	(:action test-n14-n16
		:precondition (and (x-geq-n14)(x-leq-n16) )
		:effect (and (x-geq-n14)(x-leq-n15)(increase(total-cost) 1)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n15))(not (x-geq-n16))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n16))
					
			)
	)
	(:action test-n15-n16
		:precondition (and (x-geq-n15)(x-leq-n16) )
		:effect (and (x-geq-n16)(x-leq-n16)(increase(total-cost) 1)
				(not (x-geq-n1))(not (x-geq-n2))(not (x-geq-n3))(not (x-geq-n4))(not (x-geq-n5))(not (x-geq-n6))(not (x-geq-n7))(not (x-geq-n8))(not (x-geq-n9))(not (x-geq-n10))(not (x-geq-n11))(not (x-geq-n12))(not (x-geq-n13))(not (x-geq-n14))(not (x-geq-n15))(not (x-leq-n1))(not (x-leq-n2))(not (x-leq-n3))(not (x-leq-n4))(not (x-leq-n5))(not (x-leq-n6))(not (x-leq-n7))(not (x-leq-n8))(not (x-leq-n9))(not (x-leq-n10))(not (x-leq-n11))(not (x-leq-n12))(not (x-leq-n13))(not (x-leq-n14))(not (x-leq-n15))
					(finish-execution)
			)
	)
)