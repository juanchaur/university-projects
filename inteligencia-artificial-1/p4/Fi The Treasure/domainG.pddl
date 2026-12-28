; ------------------------------------------------------------------
;	Inteligencia Artificial e Ingenieria del Conocimiento - 1
;	Universitat Pompeu Fabra, 2010-2011
;	Practica 3: aplicacion de Planning
; 	Turista Domain: Typed version
; 	Authors: Iris Serrano, 68526 and Juan Chaur, 68507
; ------------------------------------------------------------------

(define (domain find_The_Treasure_Guardian)
	(:requirements :strips :typing :equality)
	(:types
	 	Tesoro Llave Location Player - object
	)
	 
	(:predicates 	
			(connexo ?loc1 ?loc2 - Location)
			(guardian_At ?loc - Location)
			(capturado ?player - Player)
			(personaje_At ?loc - Location)
			(tesoro_At ?loc - Location)
			(objeto_At ?loc - Location)
			(tesoro_enMano ?tesoro - Tesoro)
			(llave_enMano ?llave - Llave)
			)

	(:action Moverse
	 	:parameters 	(?loc1 ?loc2 - Location)
	 	:precondition	( and (guardian_At ?loc1)
	 			  (connexo ?loc1 ?loc2) 
	 			)
		 :effect 	( and (guardian_At ?loc2) 
	 		  	  (not(guardian_At ?loc1 ))  
	 			)
		)
	(:action Capturar 
		:parameters (?loc1 - Location )
		:precondition (and (guardian_At ?loc1)(personaje_At ?loc1)
				(capturado no))
		:effect (and(capturado si)) 
	)
)

