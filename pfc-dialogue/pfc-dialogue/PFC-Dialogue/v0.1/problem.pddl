(define (problem p1)
    (:domain dialog-problem)
 
    (:init
		
    ; (oneof (from a) (from b)) => (a or b) ^ (not a or not b)
        (invariant 	(from a) (from b) )
        (invariant (not (from a)) (not(from b)) )
    
    ; (a -> a1 or a2) => (a1 or a2 or not a)
        (invariant (not(from a)) (from-l2 a1) (from-l2 a2))
        
    ; (b -> b1) => (b1 or not b)
        (invariant (not(from b)) (from-l2 b1))
        
    ; (oneof (from-l2 a1) (from-l2 a2) (from-l2 b1)) => (a1 or a2 or b1) ^
    ;                                           (not a1 or not a2 ) ^
    ;                                           (not a1 or not b1) ^
    ;                                           (not a2 or not b1)
        (invariant (from-l2 a1) (from-l2 a2) (from-l2 b1) )
        (invariant (not (from-l2 a1)) (not (from-l2 a2)))	  
        (invariant (not (from-l2 b1)) (not (from-l2 a2)))	  
        (invariant (not (from-l2 b1)) (not (from-l2 a1)))	  
    )

    (:hidden  (from a) (from-l2 a1)
    )
    
    (:goal  (and(know-from)) 
    )
)
