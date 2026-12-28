#!/usr/bin/python
# -*- coding: utf-8 -*-
import ModelLanguage
import time

"""La linea # -*- coding: utf-8 -*- se utiliza para poder utilizar palabras con
acentos y ñ's"""



#------MAIN---------
def printMenu():
	print "------------------------------------------------------------------------------"
	print '1.\t Etiquetar frase utilizando probabilidades normales'
	print '2.\t Etiquetar frase utilizando Smoothing Normal'
	print '3.\t Etiquetar frase utilizando Smoothing Witten-Bell'
	print '4.\t Salir del programa'	
	print '\n'


def main():
	model = ModelLanguage.ML()
	model.parseText('corpus.txt')
	model.writeLanguageModel('lexic.txt','contextual.txt')
	
	print '-----------------------------Welcome to our program---------------------------\n'
	exit = 0
	while exit == 0:
	    printMenu()
	    opcio = input()
	    
	    if opcio == 1:
	        
	        frase = raw_input('Introduce la frase a etiquetar: '+ '\n\n')
	        initialTime = time.time()
	        model.taggedFrase_usingML(frase, 'N')
	        finalTime = (time.time() - initialTime)
	        print '\nEl tiempo en calcular el etiquetado ha sido: \n\t' + str(finalTime)+ 'seconds\n\n'
	        
	    elif opcio == 2:
	        
	        frase = raw_input('Introduce la frase a etiquetar: '+ '\n\n')
	        initialTime = time.time()
	        model.taggedFrase_usingML(frase, 'S')
	        finalTime = (time.time() - initialTime)
	        print '\nEl tiempo en calcular el etiquetado ha sido: \n\t' + str(finalTime)+ 'seconds\n\n'
	        
	    elif opcio == 3:
	        
	        frase = raw_input('Introduce la frase a etiquetar: '+ '\n\n')
	        initialTime = time.time()
	        model.taggedFrase_usingML(frase, 'W')
	        finalTime = (time.time() - initialTime)
	        print '\nEl tiempo en calcular el etiquetado ha sido: \n\t' + str(finalTime)+ 'seconds\n\n'
	        
	        
	    elif opcio == 4:
	        
	        exit = 1
	        
	    else: print 'Opcion no posible'
	
	
    
    
main()