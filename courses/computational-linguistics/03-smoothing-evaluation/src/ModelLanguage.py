#!/usr/bin/python
# -*- coding: utf-8 -*-

#-------------------------------------------------------------------------------------
# Linguistica Computacional - Practica 3
#		Juan Chaur, 68507
#		Pau Cervello, 100774
#		Eduard Galindo, 100769
#-------------------------------------------------------------------------------------

#Clase ML: Modelo de Lenguaje dado un corpus anotado

class ML:
	""" Abstraccion de los objetos ML"""
    #Inicializacion de los miembros de la clase
	def __init__(self):
		self.paraulaTag = {}		#Diccionari amb paraula tag ocurr
		self.ocurrenciesTag = {}	#Diccionari amb tots tags i ocurr
		self.contextual = {}		#Diccionari amb tag tag-1 i ocurr
		self.observations = []
		self.emissionProbability = {}
		self.transitionProbability = {}
		self.states = []
	
	#funcion para introducir una paraula dentro del diccionario incrementando las ocurrencias si hace falta
	#Tambien se introducen los datos para crear la informacion contextual
	def introdueixParaulaITag(self,paraula, tag, tagAnterior):
		if paraula in self.paraulaTag:	#ja hem parsejat la paraula
			if tag in self.paraulaTag[paraula]:	self.paraulaTag[paraula][tag] += 1	#ja teniem el tag per la paraula
			else: self.paraulaTag[paraula][tag] = 1	#no teniem el tag per la paraula
		else:	#paraula nova
			self.paraulaTag[paraula] = {}
			self.paraulaTag[paraula][tag] = 1
	
		if tag in self.ocurrenciesTag: self.ocurrenciesTag[tag] += 1
		else: self.ocurrenciesTag[tag] = 1;
	
		if tag in self.contextual:
			if tagAnterior in self.contextual[tag]: self.contextual[tag][tagAnterior] += 1
			else: self.contextual[tag][tagAnterior] = 1
		else: 
			self.contextual[tag] = {}
			self.contextual[tag][tagAnterior] = 1
	
	#funcion para ir leyendo el fichero del corpus y ponerlo en la estructura de datos
	def parseText(self, fileName):
		#parse text
		
		f = open(fileName, 'r')
		data = f.readlines()
		f.close()
		tagAnterior = ''
		for linea in data:
			linea = linea.split()	#transformem el string en llista
			paraula = linea[0]
			tag = linea[1].replace('\r\n', '')
			self.introdueixParaulaITag(paraula, tag, tagAnterior)
			tagAnterior = tag
	
	#funcion que escribe 2 ficheros de texto: lexico y contextual	
	def writeLanguageModel(self, fileName1, fileName2):
		f = open(fileName1, 'w')	
		for words in self.paraulaTag:
			for tipus in self.paraulaTag[words]:
				f.write(words + '\t' +  tipus + ' ' +str(self.paraulaTag[words][tipus])+'\n')
		f.close()	

		f = open(fileName2, 'w')
		for tag in self.contextual:
			for preTag in self.contextual[tag]:
				f.write(tag + '\t' + str(self.ocurrenciesTag[tag]) +'\t'+ preTag + ' ' + str(self.contextual[tag][preTag]) + '\n')
		f.close()
		


	#Funciones para introducir las probabilidades
	"""----------------------------------------------------------------------------------------------------------------------------------"""
	#Funcion que calcula la probabilidad lexica
	def calculate_LexicalProb(self, wi, ti):
	    #P(wi|ti) = C(wi ^ ti) / C(ti): C(wi ^ ti)=Num de veces que la palabra wi aparece etiquetada como ti 
	    #                               C(ti)=Num ocurr etiqueta ti
	    Cwiti = 0
	    Cti = self.ocurrenciesTag[ti]
	    
	    if wi in self.paraulaTag:
	        if ti in self.paraulaTag[wi]: Cwiti = self.paraulaTag[wi][ti]
	    
	    return float(Cwiti) /float(Cti)
	    
	#Calcula el numero de palabras diferentes que estan etiquetadas con ti
	def calculate_W(self, ti):
	    W = 0
	    for words in self.paraulaTag:
	            for tags in self.paraulaTag[words]:
	                if tags == ti:
	                    W+=1
	    return W
	#Funcion que calcula la probabilidad lexica mediante un algoritmo de Smoothing Simple
	def calculate_SmoothLexicalProb(self, wi, ti):
	    #c(t): numero total de ocurrencias del tag t
	    #W(t): numero de palabras diferentes que han aparecido etiquetadas
	    #    con el tag t
	    #V: numero total de palabras diferentes = tamano vocabulario
	    #Z(t)=V-W(t) =palabras en el vocabulario que no han aparecido en
	    #            tag t
	    
	    Cwiti = 0
	    Cti = self.ocurrenciesTag[ti]
	    V = len(self.paraulaTag)
	    W = self.calculate_W(ti)
	    #W = self.ocurrenciesTag[ti]
	    Zti = V - W
	    
	    if wi in self.paraulaTag:
	        if ti in self.paraulaTag[wi]: 
	            Cwiti = self.paraulaTag[wi][ti]
	    if Cwiti == 0:
	        Cwiti = 1.0
	    
	    return float(float(Cwiti)/float(Cti + Zti))
	    
	#Funcion que calcula la probabilidad lexica mediante un algoritmo de Smoothing Witten-Bell
	def calculate_WittenBellProb(self, wi, ti):
	    Cwiti=1
	    Cti = self.ocurrenciesTag[ti]
	    V = len(self.paraulaTag)
	    W = self.calculate_W(ti)
	    Zti = V - W
	    if wi in self.paraulaTag:
	        if ti in self.paraulaTag[wi]: 
	            Cwiti = self.paraulaTag[wi][ti]
	    if Cwiti == 0:
	        P = float(float(1/Zti)*float((W/(W+Cti))))
	    elif Cwiti > 0:
	        P = float(Cwiti / float(W + Cti))
	    return P

	#Funcion que calcula la probabilidad contextual
	def calculate_ContextualProb(self, tagi, tagAnterior):
		try:
			CtitAnterior = self.contextual[tagi][tagAnterior]
		except:
			CtitAnterior = -1;
		CtAnterior = self.ocurrenciesTag[tagAnterior]
		P= float(CtitAnterior) /float(CtAnterior)
		return P
	    
	#Funcion que calcula la probabilidad total: lexica*contextual
	def calculate_TotalProb(self, wi, tag, tagAnterior, mode):
	    if mode == 'S' or mode == 's':
	        lexicalProb = self.calculate_SmoothLexicalProb(wi, tag)
	    elif mode == 'W'or mode == 'w':
	        lexicalProb = self.calculate_WittenBellProb(wi, tag)
	    elif mode == 'N' or mode == 'n':
	        lexicalProb = self.calculate_LexicalProb(wi, tag)
	        
	    contextualProb = self.calculate_ContextualProb(tag, tagAnterior)
	    PT = float(lexicalProb*contextualProb)
	    return PT
	    
	"""----------------------------------------------------------------------------------------------------------------------------------"""
	#Funcion que inicializa los valores de las probabilidades tanto de las emitidas como las de transicion
	#para el calculo en viterbi    
	def initialize_Probabilities(self, frase):
	    
		self.observations = frase.split()
		#Agregamos en states todas las posibles etiquetas que hay en el corpus.
		self.states = self.ocurrenciesTag.keys()
		
		#bucle for utilizando comprension por listas
		self.transitionProbability = dict([(i,dict([(j,self.calculate_ContextualProb(i, j)) for j in self.states])) for i in self.states])
		self.emissionProbability= dict([(i, dict([(j, self.calculate_LexicalProb(j, i)) for j in self.observations])) for i in self.states])
		#
		#bucle for antiguo para las probabilidades de transicion
		#for i in self.states:
		#	self.transitionProbability[i] = {}
		#	for j in self.states:
		#	    self.transitionProbability[i][j] = self.calculate_ContextualProb(i, j)
		##bucle for antiguo para las probabilidades de emision
		#for i in self.states:
		#	self.emissionProbability[i] = {}
		#	for j in self.observations:
		#		self.emissionProbability[i][j] = self.calculate_SmoothLexicalProb(j, i)


	def viterbi(self):
	    #Lista donde guardaremos los mejores tags dado viterbi
	    ListaTags_Final = {}
	    initialProbability = {}
	    #Sirve para guardar las deltas anteriores (calculadas de los estados anteriores)
	    ListaDeltas = [{}]
	    sizeFrase = len(self.observations)
	    #Probabilidades iniciales a 1
	    initialProbability = dict([(i,1) for i in self.states])
	    	    
	    #Primer nivel: En estos el nivel 2 tendra como probabilidad anterior 1.
	    ListaTags_Final = dict([(tags, [tags]) for tags in self.states])
	    ListaDeltas[0] = dict([(tags, initialProbability[tags] * self.emissionProbability[tags][self.observations[0]]) for tags in self.states])

	    #Para los siguientes niveles ya vamos actualzando las deltas
	    for i in range(1,sizeFrase):
		   ListaTags_Aux = {}
		   ListaDeltas.append({})
		   #para todos los tags
		   for tag_j in self.states:
		       #calculamos el maximo de delta y guardamos su estado
		       (Delta, Psi) = max([(ListaDeltas[i-1][tag_i] * self.transitionProbability[tag_i][tag_j] * self.emissionProbability[tag_j][self.observations[i]], tag_i) for tag_i in self.states])
		       #agregamos la delta calculada para poder despues hacer backtracking
		       ListaDeltas[i][tag_j] = Delta
		       #Vamos guardando en una lista auxiliar el mejor camino (los estados)
		       ListaTags_Aux[tag_j] = ListaTags_Final[Psi] + [tag_j]
	 
		   # Actualizamos todos los posibles combinacioens de tags
		   ListaTags_Final = ListaTags_Aux
	    #Calculamos cuales lamayor de las deltas y hacemos un backtracking encontrando sus estados
	    (Delta, Psi) = max([(ListaDeltas[sizeFrase- 1][j], j) for j in self.states])
	    #devolvemos la probabilidad y la lista de tags.
	    return (Delta, ListaTags_Final[Psi])
	
	
	def print_Results(self, frase ,probabilidad, LlistaTags):
	    Final=[]
	    for i in range(len(self.observations)):
	        Final.append(self.observations[i]+ ':\t---------- '+ LlistaTags[i])
	    
	    print "------------------------------------------------------------------------------"
	    print "\n\nLa frase a etiquetar es: "
	    print "\t" + frase
	    print "\nLa mejor secuencia de tags es: "
	    for words in Final:
	        print '\t' + words
	    print "\nLa probabilidad acumulada de estos tags es: \n\t"+str(probabilidad)
	    
	def calculate_viterbi(self, frase):
	    self.initialize_Probabilities(frase)
	    (probabilitat, llistaTags) = self.viterbi()
	    self.print_Results(frase, probabilitat, llistaTags)
	    
	def viterbi_for_Text(self, frase):
	    self.initialize_Probabilities(frase)
	    (probabilitat, llistaTags) = self.viterbi()
	    return llistaTags
	    
	def tagging_Text(self, fileName, language):
	    if language == 0: output_Name = fileName.replace('.txt', '') + '_procesado_English.txt'
	    else: output_Name = fileName.replace('.txt', '') + '_procesado_Castellano.txt'
	    inputFile = open(fileName, 'r')
	    outputFile = open(output_Name, 'w')
	    data = inputFile.readlines()
	    for linea in data:
	        i=0
	        linea.replace('\n', '')
	        linea = linea.split()
	        tags = self.viterbi_for_Text(linea[0])
	        for w in linea:
	            outputFile.write(w +'\t' +str(tags[i]) +'\n')
	            i+=1
	    inputFile.close()
	    outputFile.close()
	    
	def EvaluateResult(self, filename,filename2):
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

