#!/usr/bin/python

#-------------------------------------------------------------------------------------
# Linguistica Computacional - Practica 1
#		Juan Chaur, 68507
#		Pau Cervello, 100774
#		Eduard Galindo, 100769
#-------------------------------------------------------------------------------------


#funcio per introduir una paraula dins del diccionari incrementant les ocurrencies si cal
def introdueixParaula(paraula, tipus):
	if paraula in l:	#ja hem parsejat la paraula
		if tipus in l[paraula]:	l[paraula][tipus] += 1	#ja teniem el tipus per la paraula
		else: l[paraula][tipus] = 1	#no teniem el tipus per la paraula
	else:	#paraula nova
		l[paraula] = {}
		l[paraula][tipus] = 1
		
#funcio per veure quina es la etiqueta d'un text
def getType(paraula):
	if paraula in llista: return llista[paraula]
	else: return 'NS/NC'
	
#funcio per anar llegint el fitxer i posar-lo a la estructura de dades,diccionari: l
def parseText(fileName):
	#parse text
	f = open(fileName, 'r')
	data = f.readlines()
	f.close()
	for linea in data:
		#linea = linea.lower()
		linea = linea.split()	#transformem el string en llista
		paraula = linea[0]
		tipus = linea[1].replace('\r\n', '')
		introdueixParaula(paraula, tipus)
		
#funcio que s'utilitza per obtenir les millors etiquetes donat un corpu
def precomputeList():
	#precomputed list of word-type
	for paraula, element in l.iteritems():
		tipusBo = ''
		numeroMax = 0
		for tipus, numero in element.iteritems():
			if numero > numeroMax:
				numeroMax = numero
				tipusBo = tipus
		llista[paraula] = tipusBo

#funcio per clasificar un fitxer donat amb el diccionari amb les etiquetes mes bones
def classifyText(fileName):
	f = open(fileName, 'r')
	data = f.readlines()
	f.close()

	fileName = fileName.replace('.txt', '') + '_procesado.txt'

	f = open(fileName, 'w')

	for linea in data:
		#linea = linea.lower()
		linea = linea.replace('\n', '')
		linea = linea.split()
		tipus = getType(linea[0])
		linea = linea[0] + '\t' + tipus + '\n'
		f.write(linea)

	f.close()

#funcio per comparar dos fitxer i veure quina es la sevasimilitud
def EvaluateResult(filename,filename2):
	f = open(filename,'r')
	fbo = open(filename2, 'r')
	data = f.readlines()
	dataBona = fbo.readlines()
	f.close()
	fbo.close()

	paraulesbencategoritzades = 0
	paraulestotals = 0

	for linea in data:
		lineaBona = dataBona[paraulestotals]
		linea = linea.split()	#transformem el string en llista
		lineaBona = lineaBona.split()
		tipus = linea[1].replace('\r\n', '')
		tipus2 = lineaBona[1].replace('\r\n', '')
		if tipus == tipus2:
			paraulesbencategoritzades = paraulesbencategoritzades + 1
		paraulestotals = paraulestotals+1

	porcentatge = (float(paraulesbencategoritzades)/float(paraulestotals))*100
	print "\nTotal paraules: " + str(paraulestotals)
	print "Paraules ben categorizadas: " + str(paraulesbencategoritzades)
	print "Porcentatge d'encert: " + str(porcentatge) + "%\n"

#funcio per emmatagzemar el model de llenguatge donat un corpus
def writeLanguageModel(fileName):
	f = open(fileName, 'w')	
	for words in l:
		for tipus in l[words]:
			f.write(words + '\t' +  tipus+" "+	str(l[words][tipus])+'\n')

	f.close()

#funcio per obtenir la etiqueta de un metode baseline
def getType_Baseline(paraula):
		if paraula in llista: 
			tipus = llista[paraula]
			if tipus != 'V' and tipus != 'NC': tipus = 'Prep'
		else: return 'NS/NC'
		
		return tipus

#funcio per etiquetar un text amb un metode baseline			
def baseline(fileName):
	f = open(fileName, 'r')
	data = f.readlines()
	f.close()

	fileName = fileName.replace('.txt', '') + '_BaselineTagged.txt'

	f = open(fileName, 'w')

	for linea in data:
		#linea = linea.lower()
		linea = linea.replace('\n', '')
		linea = linea.split()
		tipus = getType_Baseline(linea[0])
		linea = linea[0] + '\t' + tipus + '\n'
		f.write(linea)

	f.close()
	
#-----

def printMenu():
	print '1.\tAprendre d\'un text'
	print '2.\tCrear el model de llenguatge'
	print '3.\tDonar-li un text perque te\'l classifiqui en funcio del que ja he apres'
	print '4.\tEtiquetar un text utilitzant un metode Baseline'
	print '5.\tEvaluar resultat'
	print '6.\tNetejar totes les dades'
	print '7.\tSortir del programa'
	
	print '\n'
	


def menu():
	print '-----------------------------Welcome to our program-----------------------------\n'
	
	exit = 0
	precomputedFlag = 0;
	while exit == 0:
		printMenu()
		opcio = input()
		if opcio == 1:
			fileName = raw_input('Introdueix el nom del fitxer a apendre: ')
			parseText(fileName)
			if precomputedFlag == 0: 
				precomputeList()
				precomputedFlag = 1
			
		elif opcio == 2:
			writeLanguageModel("lexico.txt")
			print '\n--------- S\'ha creat: lexico.txt ---------\n\n'
			
		elif opcio == 3:
			
			fileName = raw_input('Introdueix el nom del fitxer a classificar: ')
			classifyText(fileName)
			
		elif opcio == 4:
			fileName = raw_input('Introdueix el nom del fitxer a etiquetar utilitzant un metodo baseline: ')
			baseline(fileName)
			
		elif opcio == 5:
			filename = raw_input('Introdueix el nom del fitxer a comparar: ')
			filename2 = raw_input('Introdueix el nom del fitxer original: ')
			EvaluateResult(filename,filename2)
				
		elif opcio == 6:
			l = {}
			llista = {}
			precomputedFlag = 0
			print 'Neteja completada\n\n'
		
		elif opcio == 7:
			exit = 1
		else: print 'Opcio no possible'


	
	
	
	
#---------------------------MAIN-------------------------
l = {}
llista = {}
menu()
print "..................................................\n"

