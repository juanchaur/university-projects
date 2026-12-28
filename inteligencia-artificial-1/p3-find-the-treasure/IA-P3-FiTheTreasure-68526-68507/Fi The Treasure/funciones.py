#!/usr/bin/python


# ************************************************************************************************************************************************* 
# ************* Inteligencia Artificial y del Conocimiento I - UPF			***********************************************************
# *************       P3: Fi The Treasure						***********************************************************
# *************        Iris Serrano Calabuig, 68526					***********************************************************
# *************	       Juan Chaur Manzanares, 68507				        ***********************************************************	
# *************	Tercer Curso, Ingenieria en Informatica, 2010-2011. Barcelona, Espana  ***********************************************************
# ************************************************************************************************************************************************* 
# ************************************************************************************************************************************************* 
# ************************************************************************************************************************************************* 
#Funcion que encuentra la primera accion de la salida del SOLVER

tablero = ['.','.','.','.','.','.','.','.','.','.','.','.','.','.','.','.','.','.','.','.','.','.','.','.','.','.','.','.','.','.','.','.','.','.','.','.','.','.','.','.','.','.','.','.','.']

#Nos servira para saber las posiciones actuales de los personajes

posPersonaje = ""
posGuardia = ""
posGuardia_P = ""

# ************************************************************************************************************************************************* 
# ************************************************************************************************************************************************* 
# Creamos las instancias iniciales tanto del player como del guardian si el usuario nos inserta las posiciones de los objetos.
def create_Instancia_Inicial_Player(posicionPlayer, posicionGuardian, posicionLlave, posicionTesoro):
	lectura = open('Default_Player.pddl', 'r')
	lineas = lectura.readlines()
	lectura.close()
	
	escritura = open('Instance_Player.pddl',"w")
	for linea in lineas:	

		if linea == "\t\t\t(personaje_At)\n":
			escritura.write("\t\t\t"+ "(personaje_At loc"+posicionPlayer+")\n")
			
		elif linea == "\t\t\t(guardian_At)\n":
			escritura.write("\t\t\t"+ "(guardian_At loc"+posicionGuardian+")\n")
			
		elif linea == "\t\t\t(objeto_At)\n":
			escritura.write("\t\t\t"+ "(objeto_At loc"+posicionLlave+")\n")
			
		elif linea == "\t\t\t(tesoro_At)\n":
			escritura.write("\t\t\t"+ "(tesoro_At loc"+ posicionTesoro +")\n")
			
		else:
			escritura.write(linea)
	escritura.close()
	return 'Instance_Player.pddl'


		
# ************************************************************************************************************************************************* 
def create_Instancia_Inicial_Guardian(posicionPlayer, posicionGuardian):
	lectura = open('Default_Guardian.pddl', 'r')
	lineas = lectura.readlines()
	lectura.close()
	
	escritura = open('Instance_Guardian.pddl',"w")
	for linea in lineas:	

		if linea == "\t\t\t(personaje_At)\n":
			escritura.write("\t\t\t"+ "(personaje_At loc"+posicionPlayer+")\n")
		elif linea == "\t\t\t(guardian_At)\n":
			escritura.write("\t\t\t"+ "(guardian_At loc"+posicionGuardian+")\n")
		
		else:
			escritura.write(linea)
	escritura.close()
	return 'Instance_Guardian.pddl'

# ************************************************************************************************************************************************* 
# ************************************************************************************************************************************************* 
# ************************************************************************************************************************************************* 
# ************************************************************************************************************************************************* 
# ************************************************************************************************************************************************* 
# ************************************************************************************************************************************************* 
# ************************************************************************************************************************************************* 
def inicializaTablero(mapData):
	j=0
	while j< len(mapData):
		#print mapData[j]
		if mapData[j] == 'personaje_At':
			global posPersonaje
			posPersonaje = mapData[j+1].replace('loc','')
			tablero[int(posPersonaje)-1] = 'P'
		
		if mapData[j] == 'tesoro_At':
			posTesoro = mapData[j+1].replace('loc','')
			tablero[int(posTesoro)-1] = 'T'

		if mapData[j] == 'guardian_At':
			global posGuardia_P
			posGuardia_P = mapData[j+1].replace('loc','')
			tablero[int(posGuardia_P)-1] = 'G'

		if mapData[j] == 'objeto_At':
			posLlave = mapData[j+1].replace('loc','')
			tablero[int(posLlave)-1] = 'L'

		j+=1

# ************************************************************************************************************************************************* 
def inicializaTableroGuardian(mapData):
	j=0
	while j< len(mapData):
		#print mapData[j]
		if mapData[j] == 'personaje_At':
			global posPersonaje
			posPersonajeG = mapData[j+1].replace('loc','')
			tablero[int(posPersonajeG)-1] = 'P'
		
		if mapData[j] == 'guardian_At':
			global posGuardia
			posGuardia = mapData[j+1].replace('loc','')
			tablero[int(posGuardia)-1] = 'G'

		j+=1
			
		
# ************************************************************************************************************************************************* 
def imprimeTablero(tablero):
       
       	output = "  # # # # # # # # # # # \n"
    	for i in range(len(tablero)):
       		
       		if i==0:
       			output += "#"
       				
        	output += "  "+ str(tablero[i]) + "  "
               	if i%5 == 4:
                       output += "#\n#"
	output += "  # # # # # # # # # # # #"
     	print output
       
# ************************************************************************************************************************************************* 
def encontrarAccion(filename):
	f = open(filename,'r')	
	datos = f.readlines()

	tokens = []
	
	for linea in datos:
		#Reemplazamos todos los saltos de linea y tabuladores y parentesis
		linea = linea.replace('\r\n','').replace('\n','').replace(')','').replace('(','')
		palabras = linea.split(' ')
		
		#Para cada palabra vemos que sea diferente de '' 
		#y las agregamos a la lista de token
		for token in palabras:
			if token != '':
				tokens.append(token)
	#Buscamos el indice de la primera accion y sumamos +1 para no coger el primer token	
	index0 = tokens.index('0:')+1
	index1 = tokens.index('Total')

	f.close()
	return tokens[index0:index1]
	
# ************************************************************************************************************************************************* 
def getMapData(filename):
	
	#inicializarTablero(find_The_Treasure.pddl')
	f = open(filename,'r')	
	datos = f.readlines()

	tokens = []
	
	for linea in datos:
		#Reemplazamos todos los saltos de linea y tabuladores y parentesis
		linea = linea.replace('\r\n','').replace('\n','').replace(')','').replace('(','').replace('\t','')
		palabras = linea.split(' ')
		
		#Para cada palabra vemos que sea diferente de '' 
		#y las agregamos a la lista de token
		for token in palabras:
			if token != '':
				tokens.append(token)
	#Buscamos el indice de la primera accion y sumamos +1 para no coger el primer token	
	#print tokens
	index0 = tokens.index(':init')
	index0+=1
	indexFin = tokens.index('connexo')
	f.close()
	return tokens[index0:indexFin]
	
	
	
# ************************************************************************************************************************************************* 


def moverPersonaje(posPersonaje_1, posPersonaje_2):
	global posPersonaje

	aux1 = tablero[posPersonaje_1]
	tablero[posPersonaje_1] = '.'
	posPersonaje = posPersonaje_2+1
	tablero[posPersonaje_2] = aux1 

  
# ************************************************************************************************************************************************* 


def moverGuardian(posGuardian_1, posGuardian_2):
	global posGuardia
	posGuardia = posGuardian_2+1
	tablero[posGuardian_2] =tablero[posGuardian_1]
	tablero[posGuardian_1] = '.'
	
# ************************************************************************************************************************************************* 
def createNewInstance(filename, posPersonaje_1, posPersonaje_2):
		
	lectura = open(filename, 'r')
	lineas = lectura.readlines()
	lectura.close()
	
	escritura = open(filename,"w")
	
	for linea in lineas:	

		if linea == "\t\t\t(personaje_At loc"+posPersonaje_1 +")\n":
			escritura.write("\t\t\t"+ "(personaje_At loc"+posPersonaje_2+")\n")
		else:
			escritura.write(linea)
	
	
	escritura.close()

# ************************************************************************************************************************************************* 
def createNewInstance_GetKey(filename,  posPersonaje_2, llave):

	lectura = open(filename, 'r')
	lineas = lectura.readlines()
	lectura.close()
	
	escritura = open(filename,"w")
	
	for linea in lineas:	
			
		if linea == "\t\t\t(objeto_At loc"+posPersonaje_2 +")\n":
			escritura.write("\t\t\t"+ "(llave_enMano llave)\n")
		else:
			escritura.write(linea)
	
	
	escritura.close()
	
# ************************************************************************************************************************************************* 
def createNewInstance_GetTreasure(filename, posPersonaje_2, tesoro):

	lectura = open(filename, 'r')
	lineas = lectura.readlines()
	lectura.close()
	
	escritura = open(filename,"w")
	
	for linea in lineas:	
			
		if linea == "\t\t\t(tesoro_At loc"+posPersonaje_2 +")\n":
			escritura.write("\t\t\t"+ "(tesoro_enMano "+ tesoro +")\n")
		else:
			escritura.write(linea)
	
	
	escritura.close()


# ************************************************************************************************************************************************* 
# ************************************************************************************************************************************************* 
# ************************************************************************************************************************************************* 
def create_MoveGuardian_Instance(filename, posGuardian_1, posGuardian_2):
		
	lectura = open(filename, 'r')
	lineas = lectura.readlines()
	lectura.close()
	
	escritura = open(filename,"w")
	
	for linea in lineas:	

		if linea == "\t\t\t(guardian_At loc"+posGuardian_1 +")\n":
			escritura.write("\t\t\t"+ "(guardian_At loc"+posGuardian_2+")\n")
		else:
			escritura.write(linea)
	
	
	escritura.close()

# ************************************************************************************************************************************************* 
def crate_MoveGuardian_PersonajeInstance(filename, posGuardian_1, posGuardian_2):
	lectura = open(filename, 'r')
	lineas = lectura.readlines()
	lectura.close()
	
	escritura = open(filename,"w")
	
	for linea in lineas:	

		if linea == "\t\t\t(guardian_At loc"+posGuardian_1 +")\n":
			escritura.write("\t\t\t"+ "(guardian_At loc"+posGuardian_2+")\n")
		else:
			escritura.write(linea)
	
	
	escritura.close()

# ************************************************************************************************************************************************* 
def create_MovePlayer_Guardian_Instance(filename, posPersonaje_1, posPersonaje_2):
		
	lectura = open(filename, 'r')
	lineas = lectura.readlines()
	lectura.close()
	escritura = open(filename,"w")
	
	for linea in lineas:	

		if linea == "\t\t\t(personaje_At loc"+posPersonaje_1 +")\n":
			escritura.write("\t\t\t"+ "(personaje_At loc"+posPersonaje_2+")\n")
		else:
			escritura.write(linea)
	
	
	escritura.close()

# ************************************************************************************************************************************************* 
def create_CapturarGuardian_Instance(filename,  posPersonaje_2):

	lectura = open(filename, 'r')
	lineas = lectura.readlines()
	lectura.close()
	
	escritura = open(filename,"w")
	
	for linea in lineas:	
		if linea == "\t\t\t(capturado no)\n":
			escritura.write("\t\t\t"+ "(capturado si)\n")
		else:
			escritura.write(linea)
	
	
	escritura.close()

# ************************************************************************************************************************************************* 	
def dibujaIsla():

	print"\n::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::"
	print"::::::::::::::::::::::::: Fi The Treasure ::::::::::::::::::::::::::::::::"
	print"::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::\n"
	print"        __ _.--..--._ _                                       		"
	print"     .-' _/   _/\_   \_'-.    		Inteligencia Artificial I -UPF  "
	print"    |__ /   _/\__/\_   \__|              					"
	print"       |___/\_\__/  \___|      						"
	print"              \__/                                           		"
	print"              \__/                      .... Erase una vez...      	"                      
	print"               \__/                      En una isla perdida en el Caribe "
	print"                \__/                     un pirata viajaba en busca de un "                   
	print"             ____\__/___                 gran tesoro ....                 "    
	print"       . - '             ' -.                                 		"
	print"      /                      \                                		"
	print"~~~~~~~  ~~~~~ ~~~~~  ~~~ ~~~  ~~~~~    ~~~~~  ~~~~~  ~~~~~   ~~~~~~      " 
	print"~~~   ~~~~~   ~~~~~~~~ ~~~~~  ~~ ~  ~~~~~~ ~~~~~~ ~ ~~~~~ ~~~~~ ~~~~~	"
	print"~~  Iris Serrano Calabuig, 68526 ~~~~~~~~ ~~~~~  ~~ ~  ~~~~~ ~~~~  ~~~~	"
	print"~~  Juan Chaur Manzanares, 68507 ~~~~~~~~ ~~~~~  ~~ ~  ~~~~~~ ~~~~~~~~~~	"
	print"~~~~~   ~~~~~~~~ ~~~~~  ~~ ~  ~~~~~~ ~~~~~~~~~~~   ~~~~~~~~ ~~~~~ ~~~~~ 	"


