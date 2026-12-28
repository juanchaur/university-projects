#!/usr/bin/python
# ************************************************************************************************************************************************* 
# ************* Inteligencia Artificial y del Conocimiento I - UPF			***********************************************************
# *************       P4: Fi The Treasure						***********************************************************
# *************        Iris Serrano Calabuig, 68526					***********************************************************
# *************	       Juan Chaur Manzanares, 68507				        ***********************************************************	
# *************	Tercer Curso, Ingenieria en Informatica, 2010-2011. Barcelona, Espana  ***********************************************************
# ************************************************************************************************************************************************* 
# ************************************************************************************************************************************************* 
from funciones import *
import funciones
import commands
import threading
import os
import sys

instanciaPlayer = ""
instanciaGuardian = ""


def inicio():
	global instanciaGuardian
	global instanciaPlayer
	
	dibujaIsla()
	modoInstancias = raw_input ("""
		Selecciona como iniciar el juego:
		(1) Cargar las instancias Personaje y Guardiam
		(2) Crear instancias Manualmente
		(Q) Cerrar
		 """)
	if(modoInstancias == 'Q' or modoInstancias == 'q'):
		sys.exit(2)

	elif(modoInstancias == '1'):
	 	instanciaPlayer = raw_input("\nSelecciona Instancia para el Personaje:\t\n")
		instanciaGuardian = raw_input("\nSelecciona Instancia para el Guardian:\t\n")

	elif(modoInstancias == '2'):
		posicionPlayer = raw_input("""Selecciona Posicion inicial Personaje [1, 45]:
		ej: 1
			     """)
		posicionGuardian = raw_input("""Selecciona Posicion inicial Guardian entre [1, 45]:
		ej: 41
			     """)
		posicionLlave = raw_input("""Selecciona Posicion de la llave [1, 45]:
		ej: 5
			     """)
		posicionTesoro = raw_input("""Selecciona Posicion del tesoro [1, 45]:
		ej: 45
			     """)
		if not posicionPlayer: 
			inicio()
		elif not posicionGuardian:
			inicio()
		elif not posicionLlave:
			inicio() 
		elif not posicionTesoro:
			inicio()
		else:
		
			instanciaPlayer = create_Instancia_Inicial_Player(posicionPlayer, posicionGuardian, posicionLlave, posicionTesoro)
			instanciaGuardian = create_Instancia_Inicial_Guardian(posicionPlayer, posicionGuardian)
	else:
		inicio()

# ************************************************************************************************************************************************* 
# ************************************************************************************************************************************************* 
# *************************************************MAIN************************************************************************************************ 
# ************************************************************************************************************************************************* 
# ************************************************************************************************************************************************* 
def main():
	ultimaAccionPersonaje = False
	ultimaAccionGuardian = False
	
	inicio()		           

	commands.getoutput('./seq-sat-ffha/ffha -o ./domain.pddl -f ./'+instanciaPlayer+' > salidaSolver_Personaje.txt')

	mapData = getMapData(instanciaPlayer)
	os.system("clear")

	inicializaTablero(mapData)
	imprimeTablero(tablero)




	while True:
		turnoPersonaje = True
		turnoGuardia = False
	
	
	
		if ultimaAccionGuardian:
			print """\n\n\t...Personaje Capturado...
			:::::::::GAME OVER::::::::::: \n"""
			break
		elif ultimaAccionPersonaje:
			print """\n\n\t...El Personaje ha conseguido el Tesoro...
			::::::::::: FIN ::::::::::: \n"""
			break
		else:
			raw_input()
			while turnoPersonaje and not ultimaAccionPersonaje:

				if int(funciones.posGuardia_P) == int(funciones.posPersonaje):
						turnoPersonaje = False
						turnoGuardia = False
						ultimaAccionGuardian = True 
						break
					
				os.system("clear")	
			
				accion = encontrarAccion('salidaSolver_Personaje.txt')
				mapData = getMapData(instanciaPlayer)
				inicializaTablero(mapData)
				imprimeTablero(tablero)
			
				os.system("clear")
				i = 0
				if accion[i] == 'MOVERSE':
					posPersonaje_1 = accion[i+1].replace('LOC','')
					posPersonaje_2 = accion[i+2].replace('LOC','')
				
					moverPersonaje((int(posPersonaje_1)-1),(int(posPersonaje_2)-1))
					imprimeTablero(tablero)
				
					createNewInstance(instanciaPlayer, posPersonaje_1, posPersonaje_2)
					create_MovePlayer_Guardian_Instance(instanciaGuardian, posPersonaje_1, posPersonaje_2)
				
					commands.getoutput('./seq-sat-ffha/ffha -o ./domain.pddl -f ./'+instanciaPlayer+' > salidaSolver_Personaje.txt')
				
					turnoPersonaje = False
					turnoGuardia = True

				elif accion[i] == 'COGER_LLAVE':
			
					posPersonaje_2 = accion[i+1].replace('LOC','')
					llave = accion[i+2].lower()
				
					createNewInstance_GetKey(instanciaPlayer, posPersonaje_2, llave)

					imprimeTablero(tablero)
				
					commands.getoutput('./seq-sat-ffha/ffha -o ./domain.pddl -f ./'+instanciaPlayer+' > salidaSolver_Personaje.txt')
					turnoPersonaje = True
					turnoGuardia = False


				elif accion[i] == 'COGER_TESORO':
			
			
					posPersonaje_2 = accion[i+1].replace('LOC','')
					tesoro = accion[i+3].lower()
				
					createNewInstance_GetTreasure(instanciaPlayer, posPersonaje_2, tesoro)
				
					imprimeTablero(tablero)
				
					commands.getoutput('./seq-sat-ffha/ffha -o ./domain.pddl -f ./'+instanciaPlayer+' > salidaSolver_Personaje.txt')
					turnoPersonaje = False
					turnoGuardia = True

				elif accion[i] == 'DEJAR_TESORO':
				
					turnoPersonaje = False
					ultimaAccionPersonaje = True
								
					posPersonaje_2 = accion[i+1].replace('LOC','')
					tesoro = accion[i+2].lower()
					imprimeTablero(tablero)
					if int(posPersonaje_2)== 1:
						break
					else:
						print "::::::::::::::::GAME OVER:::::::: Objetivo no optenido::::::::::::::::::::::::::::::::"
					break		

			
			while turnoGuardia and not ultimaAccionGuardian:
			
				commands.getoutput('./seq-sat-ffha/ffha -o ./domainG.pddl -f ./'+instanciaGuardian+' > salidaSolver_Guardian.txt')
			
				mapData = getMapData(instanciaGuardian)
				inicializaTablero(mapData)
			
				os.system("clear")
		
				imprimeTablero(tablero)
				accion = encontrarAccion('salidaSolver_Guardian.txt')
				os.system("clear")
		
				inicializaTableroGuardian(mapData)
	
				i=0
				if accion[i] == 'MOVERSE':
				
					posGuardian_1 = accion[i+1].replace('LOC','')
					posGuardian_2 = accion[i+2].replace('LOC','')
				
					moverGuardian((int(posGuardian_1)-1),(int(posGuardian_2)-1))
					imprimeTablero(tablero)
				
					create_MoveGuardian_Instance(instanciaGuardian, posGuardian_1, posGuardian_2)
					crate_MoveGuardian_PersonajeInstance(instanciaPlayer, posGuardian_1, posGuardian_2)
				
					commands.getoutput('./seq-sat-ffha/ffha -o ./domainG.pddl -f ./'+instanciaGuardian+' > salidaSolver_Guardian.txt')
					turnoPersonaje = True
					turnoGuardia = False

				if accion[i] == 'CAPTURAR':

					imprimeTablero(tablero)
					turnoGuardia = False
					turnoPersonaje = False
					ultimaAccionGuardian = True
				
					posGuardian_2 = accion[i+1].replace('LOC','')
					if int(posGuardian_2) == int(funciones.posPersonaje):
						break
		
# ************************************************************************************************************************************************* 
# ************************************************************************************************************************************************* 
# ************************************************************************************************************************************************* 
# ************************************************************************************************************************************************* 	
	
if __name__=="__main__":
	main()



