; ------------------------------------------------------------------
;	Inteligencia Artificial e Ingenieria del Conocimiento - 1
;	Universitat Pompeu Fabra, 2010-2011
;	Practica 2: Planners
; 	Turista Domain: Typed version
; 	Authors: Iris Serrano, 68526 and Juan Chaur, 68507
; ------------------------------------------------------------------
	(define(problem problem_Turista)
		(:domain problem_Turista)
		(:objects
			
			bank - BANK
			hotel - HOTEL
			money - MONEY
			turista - TURISTA
			sangria cava vodka - SODA
			disco1 disco2 disco3 - DISCO
			paella tapas tortilla  - FOOD
			monument1 monument2 monument3 - MONUMENT
			badulaque elCorteIngles todoAcien - STORE
			restaurant1 restaurant2 restaurant3 - RESTAURANT
			souvenir1 souvenir2 souvenir3 souvenir4 - SOUVENIR
			loc1 loc2 loc3 loc4 loc5 loc5 loc6 loc7 loc8 - LOCATION
			loc9 loc10 loc11 loc12 loc13 loc14 loc15 loc16 - LOCATION
			h0 h1 h2 h3 h4 h5 h6 - HUNGER			
		)
		
		(:init 
			(hunger h0)
			(at_turista loc1)
			(at_hotel loc1 hotel) 
			
			(at_monument loc2 monument1) 
			(at_monument loc7 monument2) 
			(at_monument loc14 monument3)
			
			(at_restaurant loc3 restaurant1) 
			(at_restaurant loc5 restaurant2) 
			(at_restaurant loc12 restaurant3)
		  	
		  	(at_disco loc6 disco1) 
		  	(at_disco loc9 disco2) 
		  	(at_disco loc16 disco3)
		  	
		  	(at_store loc13 badulaque )
		  	(at_store loc15 elCorteIngles )
		  	(at_store loc8 todoAcien )
		  	
		  	(food_at paella restaurant1)   
		  	(food_at tapas restaurant1) 
		  	(food_at tortilla restaurant2) 
		  	(food_at tortilla restaurant3)
		  	(food_at tapas restaurant2)
		  	
		  	(soda_at sangria restaurant1) 
		  	(soda_at vodka restaurant1)
		  	(soda_at cava restaurant2)    
		  	(soda_at vodka restaurant2)
		  	
		  	(souvenir_at souvenir1 badulaque) 
		  	(souvenir_at souvenir2 elCorteIngles)
		  	(souvenir_at souvenir3 todoAcien) 
		  	(souvenir_at souvenir4 badulaque)
		  	
		  	(at_bank loc4 bank)
		  	(money_at money bank)
		  	
		  	(connexo loc1 loc2)
		  	(connexo loc1 loc5)
		  	(connexo loc2 loc1)
		  	(connexo loc2 loc6)
		  	(connexo loc2 loc3)
		  	(connexo loc3 loc2)
		  	(connexo loc3 loc7)
		  	(connexo loc3 loc4)
		  	(connexo loc4 loc3)
		  	(connexo loc4 loc8)
		  	(connexo loc5 loc1)
		  	(connexo loc5 loc6)
		  	(connexo loc5 loc9)
		  	(connexo loc6 loc2)
		  	(connexo loc6 loc5)
		  	(connexo loc6 loc7)
		  	(connexo loc6 loc10)
		  	(connexo loc7 loc3)
		  	(connexo loc7 loc6)
		  	(connexo loc7 loc8)
		  	(connexo loc7 loc11)
		  	(connexo loc8 loc4)
		  	(connexo loc8 loc7)
		  	(connexo loc8 loc12)
		  	(connexo loc9 loc5)
		  	(connexo loc9 loc10)
		  	(connexo loc9 loc13)
		  	(connexo loc10 loc6)
		  	(connexo loc10 loc9)
		  	(connexo loc10 loc11)
		  	(connexo loc10 loc14)
		  	(connexo loc11 loc7)
		  	(connexo loc11 loc10)
		  	(connexo loc11 loc12)
		  	(connexo loc11 loc15)
		  	(connexo loc12 loc8)
		  	(connexo loc12 loc11)
		  	(connexo loc12 loc16)
		  	(connexo loc13 loc9)
		  	(connexo loc13 loc14)
		  	(connexo loc14 loc10)
		  	(connexo loc14 loc13)
		  	(connexo loc14 loc15)
		  	(connexo loc15 loc11)
		  	(connexo loc15 loc14)
		  	(connexo loc15 loc16)
		  	(connexo loc16 loc12)
		  	(connexo loc16 loc15)
		  	
		  	(next_hunger h0 h1)
			(next_hunger h1 h2)
			(next_hunger h2 h3)
			(next_hunger h3 h4)
			(next_hunger h4 h5)
			(next_hunger h5 h6)
			
			(restore h6 h0)

		   )

		(:goal 	(and 	(at_turista loc14)
				(takenPicture monument1) 
				(takenPicture monument2) 
				(takenPicture monument3)
				(hasDanced Disco1) 
				(hasDanced Disco3) 
				(hasDanced Disco2)
			
				(eaten restaurant1)
				(eaten restaurant2)
				(eaten restaurant3 )
				(drunk restaurant1)
				(drunk restaurant1)
				(hunger h6)
			
				(taken_money money bank)
				(sold_souvenir elCorteIngles) 
				(sold_souvenir badulaque)
			)
		)
	)
