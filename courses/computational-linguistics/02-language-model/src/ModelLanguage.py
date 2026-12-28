#!/usr/bin/python
# -*- coding: utf-8 -*-

#-------------------------------------------------------------------------------------
# Linguistica Computacional - Practica 2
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
	    CtitAnterior = self.contextual[tagi][tagAnterior]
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
	     
	#Funcion que calcula todos los posibles tags (tanto actuales como tags anteriores) de una palabra: devuelve un diccionario con las posibilidades
	def getTags_FromWord(self, paraula):
	    llistaTag = {}
	    try:
	        for tags in self.paraulaTag[paraula]:
	            llistaTag[tags] = []
	            for tag_current in self.contextual[tags]:
	                llistaTag[tags].append(tag_current)
	    except:
	        print '[Calculando] Una de las palabras escritas no se encuentra en el corpus------[Espera]'
	        print "------------------------------------------------------------------------------------"
	        for tags in self.ocurrenciesTag:
	            llistaTag[tags] = []
	            for tag_current in self.contextual[tags]:
	                llistaTag[tags].append(tag_current)
	    return llistaTag


	#funcion que calcula todos los posibles tags de una frase: devuelve una lista de tags invertida
	def calculate_Tags(self, llistaFrase, listTag, sizeFrase, prob_Acum,llistaFinal, diccionarioFinal, lAux, mode):
	    palabra = llistaFrase[sizeFrase]
	    #Caso base:
	    if sizeFrase == -1:
	        diccionarioFinal[prob_Acum ]=llistaFinal
	    #Caso recursivo:
	    else:

	        longitudTags_Palabra = len(listTag[palabra])
	        for tagsWord in listTag[palabra]:
	            #se utiliza para cuando hay mas de 1 tag para palabra
	            if longitudTags_Palabra > 1:
	                lNuevo= []
	                longitudTags_Palabra-=1
	                for j in range(len(listTag[palabra][tagsWord])):
	                    tagAnterior = listTag[palabra][tagsWord][j]
	                    prob_Acum *= self.calculate_TotalProb(palabra,tagsWord,tagAnterior, mode)
	                    lNuevo.append(tagsWord)
	                    lNuevo = llistaFinal+lNuevo
	                    if j ==0:
	                        self.calculate_Tags(llistaFrase, listTag, sizeFrase-1, prob_Acum, lNuevo, diccionarioFinal,lNuevo, mode)
	                        
	            elif longitudTags_Palabra==1:
	                lNuevo=[]
	                for j in range(len(listTag[palabra][tagsWord])):
	                    tagAnterior = listTag[palabra][tagsWord][j]
	                    prob_Acum *= self.calculate_TotalProb(palabra,tagsWord,tagAnterior, mode)
	                    diccionarioNuevo = {}
	                    if j ==0:
	                        lAux.append(tagsWord)
	                        llistaFinal = lAux
	                        self.calculate_Tags(llistaFrase, listTag, sizeFrase-1, prob_Acum, llistaFinal,diccionarioFinal,lAux, mode)
	    return diccionarioFinal

	#Funcion para invertir de orden una lista
	def invertirLista(self, lista):
	    lista_Invertida = []
	    for i in range(len(lista)-1,-1,-1):
	        lista_Invertida.append(lista[i])
	    return lista_Invertida
	    


	#Funcion que dado una frase calcula los mejores tags para sus palabras
	def taggedFrase_usingML(self, frase, mode):    
	    #llistaFrase: lista que contiene la frase a etiquetar
	    llistaFrase = []
	    llistaFrase= frase.split()
	    
	    #Para cada una de las palabras de la frase calculamos sus
	    #correspondientes tags y para cada tags sus tags anteriores
	    #listTag = {palabra: {tag: [tags Anteriores ]}}
	    listTag={}	    
	    for word in llistaFrase:
	        listTag[word] = {}
	        listTag[word] = self.getTags_FromWord(word)

	    sizeFrase = len(llistaFrase)
	    for i in range(sizeFrase-1,-1,-1):  #Para recorrer una lista alreves
	        listaTotal_TagAnterior = []
	        
	        #guardamos en una lista los tags de la palabra anterior:
	        listPalabra_anterior =[]
	        for wordAnterior in listTag[llistaFrase[i-1]]:
	            listPalabra_anterior.append(wordAnterior)
	            
	        #Para cada palabra vemos los tags que le pertenece comparamos estos tags con los tags de la palabra anterior 
	        for tagsWord in listTag[llistaFrase[i]]:
	            #vamos guardando en una lista los tags anteriores que coincidan con los tags de la palabra anterior
	            listaAux = [] 
	            for j in range(len(listTag[llistaFrase[i]][tagsWord])):
	                tagAnterior_Current_WordTag = listTag[llistaFrase[i]][tagsWord][j]
	                #Para cada tag anterior dado un tag si coincide con un tag de la palabra anterior lo agregamos a la lista
	                if tagAnterior_Current_WordTag in listPalabra_anterior:
	                    listaAux.append(tagAnterior_Current_WordTag)
	            #Una vez comprobados todos los tags posibles, eliminamos aquellos que no se necesiten
	            #Para hacer esto sustituimos la lista de tags anteriores por la lista auxiliar hecha antes
	            listTag[llistaFrase[i]][tagsWord] = listaAux 

	    #print '--------------- '+str(listTag) + '\n'
	    
	    #Una vez tenemos todas las posibilidades de tags, llamamos a la funcion que calcula todos las posibles
	    #combinaciones y calcula sus probabilidad. Esta funcion nos devolvera un diccionario con cada posibilidad
	    llistaFinal=[]
	    lAux=[]
	    diccionarioFinal = {}
	    llista_TagsPosibles = self.calculate_Tags(llistaFrase, listTag, (sizeFrase-1), 1, llistaFinal, diccionarioFinal,lAux, mode)
	    """Para imprimir todas las posibilidades de etiquetado que sale"""
	    #print '::::::::::::::::::Lista Tag posible::::::::::::::::::'
	    #count = 0
	    #for posibles in llista_TagsPosibles:
	    #    count +=1
	    #    print 'posibilidad: '+ str(count) + ': ' + str(llista_TagsPosibles[posibles])+  ' '+str(posibles)
	    #print '\n'
	    #
	   
	    #Buscamos la probabilidad mas grande: Para hacer esto podemos utilizar una funcion inline
	    #la funcion max(lista A,...) lo que hace e retornar un elemento de A.
	    #Para cada valor k en la lista A, devuelve el valor de la llave
	    try:
	        prob_Max = max(llista_TagsPosibles, key=(lambda k: llista_TagsPosibles[k] and k))
	        
	        #invertimos los tags de los obtenidos (ya que se habia comenzado de atras hacia adelante)
	        mejorSecuencia_Tags = self.invertirLista(llista_TagsPosibles[prob_Max]) 
	        
	        #Concatenamos la palabra de la frase con su tag correspondiente
	        Final=[]
	        for i in range(len(llistaFrase)):
	            Final.append(llistaFrase[i]+ ':\t---------- '+ mejorSecuencia_Tags[i])
	        print "------------------------------------------------------------------------------"
	        print "\n\nLa frase a etiquetar es: "
	        print "\t" + frase
	        print "\nLa mejor secuencia de tags es: "
	        for words in Final:
	            print '\t' + words
	        print "\nLa probabilidad acumulada de estos tags es: \n\t"+str(prob_Max)
	    
	    except:
	        print '\n-------No se ha encontrado una secuencia de tags-----'
	        print 'En: taggedFrase_usingML\n\n'
	        pass
	   
	   
	#-------Esta funcion no se utiliza pero puede ser util para siguientes practicas-------
	#Funcion que calcula la probabilidad acumulada dada una secuencia de tags
	def calculaProbabilidadFrase(self, frase, listaTagsFinal):
	    prob_Acum =1
	    for i in range(len(listaTagsFinal)):
	        if i == 0:
	            prob_Acum *=1
	        else:
	            tagAnterior = listaTagsFinal[i-1]
	            paraula = frase[i]
	            prob_Acum *= self.calculate_TotalProb(paraula,listaTagsFinal[i],tagAnterior, 'N')
	    return prob_Acum
   