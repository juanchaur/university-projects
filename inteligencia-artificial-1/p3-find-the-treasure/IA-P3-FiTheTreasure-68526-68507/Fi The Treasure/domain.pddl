; ------------------------------------------------------------------
;	Inteligencia Artificial e Ingenieria del Conocimiento - 1
;	Universitat Pompeu Fabra, 2010-2011
;	Practica 3: aplicacion de Planning
; 	Turista Domain: Typed version
; 	Authors: Iris Serrano, 68526 and Juan Chaur, 68507
; ------------------------------------------------------------------

(define (domain find_The_Treasure)
	(:requirements :strips)
	(:types
	 	Tesoro Llave Location - object
	)
	 
	(:predicates 	
			(connexo ?loc1 ?loc2 - Location)
			(personaje_At ?loc - Location)
			(guardian_At ?loc - Location)
			(tesoro_At ?loc - Location)
			(objeto_At ?loc - Location)
			(llave_enMano ?llave - Llave)
			(tesoro_enMano ?tesoro - Tesoro)
			)

	(:action Moverse
	 	:parameters 	(?loc1 ?loc2 - Location)
	 	:precondition	( and (personaje_At ?loc1)
	 			  (connexo ?loc1 ?loc2) 
	 			  (not(guardian_At ?loc1))
	 			)
		 :effect 	( and (personaje_At ?loc2) 
	 		  	  (not(personaje_At ?loc1 ))  
	 			)
		)
	
	(:action Coger_Llave
	 	:parameters 	(?loc - Location ?llave - Llave)
	 	:precondition	( and (personaje_At ?loc)
	 			  (objeto_At ?loc)
	 			  (not(llave_enMano ?llave))
	 			)	
	 			
		 :effect 	( and (llave_enMano ?llave) 
	 		  	  (not(objeto_At?loc))  
	 			)
		)
	(:action Coger_Tesoro
	 	:parameters 	(?loc - Location ?llave - Llave ?tesoro - Tesoro)
	 	:precondition	( and (tesoro_At ?loc)
	 			  (personaje_At ?loc)
	 			  (llave_enMano ?llave)
	 			)	
	 			
		 :effect 	( and (tesoro_enMano ?tesoro) 
	 		  	  (not(tesoro_At ?loc))
				)
		)
	(:action Dejar_Tesoro
		:parameters 	(?loc - Location ?tesoro - Tesoro)
	 	:precondition	( and (tesoro_enMano ?tesoro)
	 			  (personaje_At ?loc)
	 			)	
		 :effect 	( and (not(tesoro_enMano ?tesoro)) 
	 		  	  (tesoro_At ?loc)
				)
		)
)

