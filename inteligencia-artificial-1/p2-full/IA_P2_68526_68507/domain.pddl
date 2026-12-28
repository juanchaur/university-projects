; ------------------------------------------------------------------
;	Inteligencia Artificial e Ingenieria del Conocimiento - 1
;	Universitat Pompeu Fabra, 2010-2011
;	Practica 2: Planners
; 	Turista Domain: Typed version
; 	Authors: Iris Serrano, 68526 and Juan Chaur, 68507
; ------------------------------------------------------------------

(define (domain problem_Turista)
	(:requirements :strips :typing :adl)
	(:types
	 	TURISTA HOTEL  LOCATION RESTAURANT DISCO MONUMENT FOOD SODA MONEY SOUVENIR BANK STORE HUNGER - object
	)
	 
	(:predicates 	
			(connexo ?loc1 ?loc2 - LOCATION)
			(at_turista ?loc - LOCATION)
			
			(at_bank ?loc - LOCATION ?bank - BANK)
			(at_hotel ?loc - LOCATION ?hotel - HOTEL)
			(at_disco ?loc - LOCATION ?disco - DISCO)	
			(at_store ?loc - LOCATION ?store - STORE)
			(at_monument ?loc - LOCATION ?monument - MONUMENT)
			(at_restaurant ?loc - LOCATION ?restaurant - RESTAURANT)
			
			(money_at ?money - MONEY ?bank - BANK)
			(souvenir_at ?souvenir - SOUVENIR ?store - STORE)
			
			(food_at ?food - FOOD ?restaurant - RESTAURANT)
			(soda_at ?soda - SODA ?restaurant - RESTAURANT)

			(drunk ?restaurant - RESTAURANT )
			(eaten ?restaurant - RESTAURANT )
			
			(hasDanced ?disco - DISCO)
			(takenPicture ?monument - MONUMENT)
			
			(sold_souvenir ?store - STORE)
			(taken_money ?money - MONEY ?bank - BANK)
			
			
			 (hunger ?h - HUNGER)
	 	    	 (next_hunger ?h1 ?h2 - HUNGER)
	 	    	 (restore ?h6 ?h0 - HUNGER)
			
	)
	(:action EAT
	 :parameters (?food - FOOD ?restaurant - RESTAURANT ?loc - LOCATION ?h6 ?h0 - HUNGER)
	 :precondition (and (at_turista ?loc) (food_at ?food ?restaurant) (at_restaurant ?loc ?restaurant) (restore ?h6 ?h0) )	
	 :effect (and (eaten ?restaurant) (hunger ?h0) (not (hunger ?h6)))
	 )
	 
	(:action BUY
	 :parameters (?souvenir - SOUVENIR ?store - STORE ?loc - LOCATION)
	 :precondition (and (at_turista ?loc)(souvenir_at ?souvenir ?store)(at_store ?loc ?store) )
	 :effect(and(sold_souvenir ?store)(not(souvenir_at ?souvenir ?store)))
	)
	
	(:action PICK_UP_MONEY
	 :parameters(?loc - LOCATION ?bank - BANK ?money - MONEY)
	 :precondition(and(at_turista ?loc)(money_at ?money ?bank)(at_bank ?loc ?bank) )
	 :effect(and(taken_money ?money ?bank)(not(money_at ?money ?bank)))
	)
	

	(:action MOVE
	 :parameters (?loc1 ?loc2 - LOCATION ?h1 ?h2 - HUNGER)
	 :precondition (and (at_turista ?loc1)(connexo ?loc1 ?loc2) (hunger ?h1) (next_hunger ?h1 ?h2) )	
	 :effect (and (at_turista ?loc2) (not(at_turista ?loc1 )) (not(hunger ?h1)) (hunger ?h2) )
	)
	
	(:action DRINK
	 :parameters (?soda - SODA ?restaurant - RESTAURANT ?loc - LOCATION)
	 :precondition (and (at_turista ?loc)(soda_at ?soda ?restaurant) (at_restaurant ?loc ?restaurant))
	 :effect (and (drunk ?restaurant))  
	 )
	
	(:action DANCE
	 :parameters (?loc - LOCATION ?disco - DISCO)
	 :precondition(and (at_turista ?loc) (at_disco ?loc ?disco))	
	 :effect (and (hasDanced ?disco))
	)

	(:action TAKEAPICTURE
	 :parameters (?loc - LOCATION ?monument - MONUMENT)
	 :precondition(and (at_turista ?loc) (at_monument ?loc ?monument))	
	 :effect (and (takenPicture ?monument))
	)

)
