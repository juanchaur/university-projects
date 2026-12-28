#!/usr/bin/python
# -*- coding: utf-8 -*-
import ModelLanguage
import time
import os

"""La linea # -*- coding: utf-8 -*- se utiliza para poder utilizar palabras con
acentos y ñ's"""

#-------------------------------------------------------------------------------------
# Linguistica Computacional - Practica 3
#		Juan Chaur, 68507
#		Pau Cervello, 100774
#		Eduard Galindo, 100769
#-------------------------------------------------------------------------------------
#------MAIN---------
def printMenu():
	print "------------------------------------------------------------------------------"
	print '1.\t Etiquetar frase utilizando Viterbi'
	print '2.\t Etiquetar un texto utilizando Viterbi'
	print '3.\t Compara dos ficheros'
	print '4.\t Cambia de idioma'
	print '6.\t Salir del programa'	
	print '\n'
def printMenuLanguage():
	print '-----------------------------Welcome to our program---------------------------\n'
	print "------------------------------------------------------------------------------"
	print 'Escoge idioma:\n'
	print '1.\t Spanish / Castellano'
	print '2.\t English / Ingles'
	print '3.\t Exit / Salir\n'



def functions(model, flag_Language):
	exit = 0
	while exit == 0:
	    printMenu()
	    opcio = input()
	    if opcio == 1:
	        frase = raw_input('Introduce la frase a etiquetar: '+ '\n\n')
	        initialTime = time.time()
	        model.calculate_viterbi(frase)
	        finalTime = (time.time() - initialTime)
	        print '\n\nEl tiempo en calcular el etiquetado ha sido: \n\t' + str(finalTime)+ 'seconds\n\n'
	        
	    elif opcio == 2:
	        nombreFichero = raw_input('Introduce el nombre del fichero a etiquetar: ')
	        model.tagging_Text(nombreFichero, flag_Language)
	        print '\n------>Fichero: ['+ nombreFichero + '] etiquetado con exito\n\n\n'
	    elif opcio == 3:
	        filename = raw_input('Introduce el nombre del fichero a comparar: ')
	        filename2 = raw_input('Introduce el nombre del fichero original: ')
	        model.EvaluateResult(filename,filename2)
	    elif opcio == 4:
	        exit = 1
	    elif opcio == 6:
	         exit = 1
	         return exit
	    else: print 'Opcion no posible'
	    
def main():
	#Diferentes instacias de ModelLanguage para cada idioma.
	model = ModelLanguage.ML()
	modelEnglish = ModelLanguage.ML()
	#1:castellano, 0: english
	flag_Language = 1 
	exit2 = 0
	funcitonFlag = 0
	while exit2 == 0:
	    printMenuLanguage()
	    opcio1 = input()
	    if opcio1 == 1:
	        #model.parseText('corpus.txt') #Da error ya que la codificacion no es UTF-8
	        model.parseText('corpusUTF.txt')
	        model.writeLanguageModel('lexic.txt','contextual.txt')
	        funcitonFlag = functions(model, flag_Language)
	        if funcitonFlag == 1: exit2 = 1 
	        
	    elif opcio1 == 2:
	        flag_Language = 0
	        modelEnglish.parseText('training.txt')
	        modelEnglish.writeLanguageModel('lexic-English.txt','contextual-English.txt')
	        funcitonFlag =functions(modelEnglish, flag_Language)
	        if funcitonFlag == 1: exit2 = 1 
	    elif opcio1 == 3:
	        exit2 = 1

main()