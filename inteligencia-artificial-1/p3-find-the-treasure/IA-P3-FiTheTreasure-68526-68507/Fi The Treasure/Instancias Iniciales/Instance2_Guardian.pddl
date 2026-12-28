; ------------------------------------------------------------------
;	Inteligencia Artificial e Ingenieria del Conocimiento - 1
;	Universitat Pompeu Fabra, 2010-2011
;	Practica 3: aplicacion de Planning
; 	Turista Domain: Typed version
; 	Authors: Iris Serrano, 68526 and Juan Chaur, 68507
; ------------------------------------------------------------------
	(define(problem find_The_Player)
		(:domain find_The_Treasure_Guardian)
		(:objects
			
			tesoro - Tesoro
			llave - Llave
			loc1 loc2 loc3 loc4 loc5 loc5 loc6 loc7 loc8 - LOCATION
			loc9 loc10 loc11 loc12 loc13 loc14 loc15 loc16 - LOCATION
			loc17 loc18 loc19 loc20 loc21 loc22 loc23 loc24 - LOCATION
			loc25 loc26 loc27 loc28 loc29 loc30 loc31 loc32 - LOCATION
			loc33 loc34 loc35 loc36 loc37 loc38 loc39 loc40 - LOCATION
			loc41 loc42 loc43 loc44 loc45 - LOCATION
			si no - Player
		
		)
		
		(:init 
						
			(personaje_At loc1)
			(tesoro_enMano tesoro)
			(llave_enMano llave)
			(guardian_At loc41)
		  	(capturado no)

		  	(connexo loc1 loc2)
		  	(connexo loc1 loc6)
		  	(connexo loc2 loc1)
		  	(connexo loc6 loc1)
		  	
		  	(connexo loc2 loc3)
		  	(connexo loc3 loc2)
		  	(connexo loc2 loc7)
		  	(connexo loc7 loc2)
		  	
		  	(connexo loc3 loc4)
		  	(connexo loc4 loc3)
		  	(connexo loc8 loc3)
		  	(connexo loc3 loc8)
		  	
		  	(connexo loc4 loc9)
		  	(connexo loc9 loc4)
		  	
		  	(connexo loc5 loc10)
		  	(connexo loc10 loc5)
		  	
		  	(connexo loc6 loc11)
		  	(connexo loc11 loc6)

		  	(connexo loc7 loc12)
		  	(connexo loc12 loc7)
		  	(connexo loc7 loc8)
		  	(connexo loc8 loc7)

		  	(connexo loc8 loc9)
		  	(connexo loc9 loc8)
		  	(connexo loc8 loc13)
		  	(connexo loc13 loc8)
		  	
		  	(connexo loc9 loc10)
		  	(connexo loc10 loc9)
		  	(connexo loc9 loc14)
		  	(connexo loc14 loc9)
		  	
		  	(connexo loc10 loc15)
		  	(connexo loc15 loc10)
		  	
		  	(connexo loc11 loc16)
		  	(connexo loc16 loc11)
		  	(connexo loc11 loc12)
		  	(connexo loc12 loc11)
		  	
		  	(connexo loc12 loc13)
		  	(connexo loc13 loc12)
		  	(connexo loc12 loc17)
		  	(connexo loc17 loc12)
		  	
		  	(connexo loc13 loc14)
		  	(connexo loc14 loc13)
		  	(connexo loc13 loc18)
		  	(connexo loc18 loc13)
		  	
		  	(connexo loc14 loc15)
		  	(connexo loc15 loc14)
		  	(connexo loc14 loc19)
		  	(connexo loc19 loc14)
		  	
		  	(connexo loc15 loc20)
		  	(connexo loc20 loc15)
		  	
		  	(connexo loc16 loc17)
		  	(connexo loc16 loc21)
		  	(connexo loc17 loc16)
		  	(connexo loc21 loc16)
		  	
		  	(connexo loc17 loc18)
		  	(connexo loc18 loc17)
		  	(connexo loc17 loc22)
		  	(connexo loc22 loc17)
		  	
		  	(connexo loc18 loc19)
		  	(connexo loc19 loc18)
		  	(connexo loc18 loc23)
		  	(connexo loc23 loc18)

		  	(connexo loc19 loc20)
		  	(connexo loc20 loc19)
		  	(connexo loc19 loc24)
		  	(connexo loc24 loc19)
		  	
		  	(connexo loc20 loc25)
		  	(connexo loc25 loc20)
		  	
		  	(connexo loc21 loc22)
		  	(connexo loc21 loc26)
		  	(connexo loc22 loc21)
		  	(connexo loc26 loc21)
		  	
		  	(connexo loc22 loc23)
		  	(connexo loc23 loc22)
		  	(connexo loc22 loc27)
		  	(connexo loc27 loc22)
		  	
		  	(connexo loc23 loc24)
		  	(connexo loc24 loc23)
		  	(connexo loc23 loc28)

		  	(connexo loc24 loc25)
		  	(connexo loc25 loc24)
		  	(connexo loc24 loc29)
		  	(connexo loc29 loc24)
		  	
		  	(connexo loc25 loc30)
		  	(connexo loc30 loc25)
		  	
		  	(connexo loc26 loc27)
		  	(connexo loc27 loc26)
		  	(connexo loc26 loc31)
		  	(connexo loc31 loc26)
		  	
		  	(connexo loc27 loc32)
		  	(connexo loc32 loc27)
		  	(connexo loc27 loc28)
		  	(connexo loc28 loc27)

		  	(connexo loc28 loc29)
		  	(connexo loc29 loc28)
		  	(connexo loc28 loc33)
		  	(connexo loc33 loc28)
		  	
		  	(connexo loc29 loc30)
		  	(connexo loc30 loc29)
		  	(connexo loc29 loc34)
		  	(connexo loc34 loc29)
		  	
		  	(connexo loc30 loc35)
		  	(connexo loc35 loc30)
		  	
		  	(connexo loc31 loc32)
		  	(connexo loc32 loc31)
		  	(connexo loc31 loc36)
		  	(connexo loc36 loc31)
		  	
		  	(connexo loc32 loc33)
		  	(connexo loc33 loc32)
		  	(connexo loc32 loc37)
		  	(connexo loc37 loc32)
		  	
		  	(connexo loc33 loc38)
		  	(connexo loc38 loc33)
		  	
		  	(connexo loc34 loc39)
		  	(connexo loc39 loc34)
		  	(connexo loc34 loc35)
		  	(connexo loc35 loc34)
		  	
		  	(connexo loc35 loc40)
		  	(connexo loc40 loc35)
		  	
		  	(connexo loc36 loc41)
		  	(connexo loc41 loc36)
		  	(connexo loc36 loc37)
		  	(connexo loc37 loc36)
		  	
		  	(connexo loc37 loc38)
		  	(connexo loc38 loc37)
		  	(connexo loc37 loc42)
		  	(connexo loc42 loc37)
		  	
		  	(connexo loc38 loc39)
		  	(connexo loc39 loc38)
		  	(connexo loc38 loc43)
		  	(connexo loc43 loc38)

		  	(connexo loc39 loc40)
		  	(connexo loc40 loc39)
		  	(connexo loc39 loc44)
		  	(connexo loc44 loc39)
		  	
		  	(connexo loc41 loc42)
		  	(connexo loc42 loc41)

		  	(connexo loc42 loc43)
		  	(connexo loc43 loc42)
		  	
		  	(connexo loc43 loc44)
		  	(connexo loc44 loc43)
		  	
		  	(connexo loc44 loc45)
		  	(connexo loc45 loc44)
		  	
		   )

		(:goal 	(and (capturado si))
				
		)
	)
