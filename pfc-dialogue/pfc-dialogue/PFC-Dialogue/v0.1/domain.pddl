(define (domain dialog-problem)
    (:requirements :strips :typing :equality)
    (:types city city-l2)
    (:constants
          a b - city
          a1 a2 b1 - city-l2
    )
       
    (:predicates
   
        (from ?x - city)
        (from-l2 ?d - city-l2)
        (f-ask-city-from)
        (f-ask-city-from-l2)
        (know-from)	
    )

    (:action ask-city
        :parameters ()
        :precondition (and (not (f-ask-city-from)))
        :effect (and (f-ask-city-from))
    )
    
    (:action ask-city-level2
        :parameters (?c - city)
        :precondition (and (from ?c) (not(f-ask-city-from-l2)))
        :effect (and (f-ask-city-from-l2))
    )

    (:action know
        :parameters (?a - city-l2)
        :effect (and(when (from-l2 ?a) (know-from))
        )
    )
  
    (:sensor disambiguate-city-l2
        :parameters (?d - city-l2)
        :condition (and (f-ask-city-from-l2))
        :sensed (from-l2 ?d)
    )
   
    (:sensor ask-city-from
        :parameters (?c - city )
        :condition (f-ask-city-from)
        :sensed (from ?c)
    )
    
)