#!/usr/bin/python
# -*- coding: utf-8 -*-
import time
import EarlyParser


"""La linea # -*- coding: utf-8 -*- se utiliza para poder utilizar palabras con
acentos y ñ's"""

#-------------------------------------------------------------------------------------
# Linguistica Computacional - Practica 4
#		Juan Chaur, 68507
#		Pau Cervello, 100774
#		Eduard Galindo, 100769
#-------------------------------------------------------------------------------------
#------MAIN---------
def printMenu():
	print "------------------------WELCOME TO OUR PROGRAM-----------------------------------"
	print '1.\t Cargar gramaticas y lexico'
	print '2.\t Ver gramatica y lexico'
	print '\n3.\t Parsear frase'
	print '4.\t Mostrar Traza del earlyParser'
	print '5.\t Imprime Traza en fichero'
	print '\n6.\t Mostrar arbol de Parsing'
	print '7.\t Imprime arbol de Parsing en fichero'
	print '\n8.\t Salir del programa' 
	print '\n'

def main():
	earlyParser = EarlyParser.EP()
	
	exit = 0
	while exit == 0:
		printMenu()
		opcio = input()
		
		if opcio == 1:
			gramatica = raw_input('\n\nIntroduce el documento con la gramatica:\n\t')
			lexico = raw_input('Introduce el documento con el lexico:\n\t')
			earlyParser.load_Gramatica_Lexico('gramatica.txt', 'lexico.txt')
			print '-------[Gramatica y lexico creados]-------\n\n'
			
		elif opcio == 2:
			earlyParser.print_Gramatica_Lexico()
			
			
		elif opcio == 3:
			frase = raw_input('Introduce la frase: \n')
			earlyParser.Early_Acceptor(frase)
			print '\n[LA FRASE: \t'+ frase +'\tPARSEADA]\n\n'
		elif opcio == 4:
		    earlyParser.print_Trace()
		elif opcio == 5:
		    fileName = raw_input('\nIntroduce el nombre del fichero para la traza:\n\t')
		    earlyParser.print_Trace_toFile(fileName)
		    print '\n[FICHERO: '+ fileName +'.txt CREADO ]\n\n'
		elif opcio == 6:
		    earlyParser.createTree()
		    earlyParser.print_Tree()
		elif opcio == 7:
		    fileName = raw_input('\nIntroduce el nombre del fichero para el arbol:\n\t')
		    earlyParser.print_Tree_toFile(fileName)
		    print '[FICHERO: '+ fileName +'.txt CREADO ]\n\n'
		    
		elif opcio == 8: exit = 1
		else: print 'Opcion no posbile'
			

main()