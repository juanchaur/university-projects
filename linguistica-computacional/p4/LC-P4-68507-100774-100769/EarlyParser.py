#!/usr/bin/python
# -*- coding: utf-8 -*-

import copy
from copy import deepcopy
import EarlyParser

"""La linea # -*- coding: utf-8 -*- se utiliza para poder utilizar palabras con
acentos y ñ's"""

#-------------------------------------------------------------------------------------
# Linguistica Computacional - Practica 4
#		Juan Chaur, 68507
#		Pau Cervello, 100774
#		Eduard Galindo, 100769
#-------------------------------------------------------------------------------------
#------EP---------
class EP :
	
	def __init__(self):
		self.Gramatica={}	#Tenedremos:--> {Regla: [terminales o no terminares], [terminales o no terminales]
		self.Lexico={}		#Tendremos: -->Tag: [word1, word2,..]
		self.Trace={}		#Tendremos: --> numero_Chart {id ([leftSide, RightSide] init, end, recognized terms)}
							#(diapos)numero_Chart {leftSdice, RightSide, init, end, recognized terms}
		self.Frase = []
		self.Arbol = []


	#Esta fucion lo que hace es cargar los archivos de la gramatica y el lexico y almacenarla
	#en la estructura de datos que se tiene
	def load_Gramatica_Lexico(self, fileNameGrammar, fileNamLexico):
		
		fGrammar = open(fileNameGrammar, 'r')
		dataGrammar = fGrammar.readlines()
		fGrammar.close()
		
		for liniaa in dataGrammar :
			liniaa = liniaa.split()
			Regla = liniaa.pop(0) #La primera palabra sera el inicio de una regla
			if Regla not in self.Gramatica.keys() :
				self.Gramatica[Regla] = liniaa
			else: self.Gramatica[Regla]=[self.Gramatica[Regla],liniaa]
	
		fLexico = open(fileNamLexico, 'r')
		dataLexico = fLexico.readlines()
		fLexico.close()
		
		for liniaa in dataLexico:
			liniaa.strip()
			tag, word = liniaa.split()
			if tag not in self.Lexico.keys():
				self.Lexico[tag] = [word]	#Guardamos la palabra dado un tag
			else: self.Lexico[tag].append(word)



	#Esta funcion imprime por pantalla el lexico y la gramatica que usara el parser
	def print_Gramatica_Lexico(self):
		
		#Bucle para comprobar la gramatica-----
		print '---------------GRAMATICA--------------------------'
		for gramatica in self.Gramatica:
			print '\t'+ str(gramatica) + '-->' + str(self.Gramatica[gramatica])
			
		#Bucle para comprobar el lexico
		print '---------------LEXICO------------------------------'
		for lexico in self.Lexico:
			print '\t'+ str(lexico) + '-->' + str(self.Lexico[lexico])
		print '----------------------------------------------------\n\n'



	
	
	#Function index saca una excepcion: Juan cuidado
	#Funcion booleana, nos devuelve false si es completo y true si es incompleto
	def isIncomplete_Function(self, Chart) :
		#Es completo si el punto esta al final de la regla
		if Chart.index('.') == len(Chart)-1 : return 0
		else : return 1


	#Esta funcion se encarga de apilar las Reglas que va cogiendo el parser a
	#la estructura de datos
	def Enqueue_Function(self, Regla, numero_Chart) :
		igual = 0
		try:
			numLinea = len(self.Trace[numero_Chart].keys())+1
		except:
			self.Trace[numero_Chart] = {}
			numLinea = 1
		for linia_inTrace in self.Trace[numero_Chart].values():
			if linia_inTrace == Regla: igual = 1
		if igual == 0: self.Trace[numero_Chart][numLinea] = Regla


	def Predictor_Function(self, liniaa_Chart) :
		nextPos = (liniaa_Chart[0].index('.'))+1 
		nextElement = liniaa_Chart[0][nextPos]
		Reglas = copy.copy(self.Gramatica[nextElement])
	   
	   #Vemos que tipo de regla es si es de tipo string o de tipo lista.
		if type(Reglas[0]).__name__=="str":
			try:
				reglaAux=Reglas
				reglaAux.insert(0,'.')
			except:
				reglaAux = [Reglas]
				reglaAux.insert(0,'.')
			#create rule of the NT (nextElement) to be Enqueue_Functiond
			nextElement_Rules = [nextElement] + reglaAux
			self.Enqueue_Function((nextElement_Rules,liniaa_Chart[2],liniaa_Chart[2], 'Predictor'), liniaa_Chart[2])
		else:
			for regla_inReglas in Reglas :
				try:
					auxRegla=copy.copy(regla_inReglas)
					auxRegla.insert(0,'.')
				except:
					auxRegla = copy.copy([regla_inReglas])
					auxRegla.insert(0,'.')
				nextElement_Rules = [nextElement] + auxRegla
				self.Enqueue_Function((nextElement_Rules,liniaa_Chart[2],liniaa_Chart[2], 'Predictor'), liniaa_Chart[2])


	def Scanner_Function(self, nextElement, endTrasition, wordFrase) :	
		if nextElement in self.Lexico.keys() :
			for paraula in self.Lexico[nextElement]:
				#Vemos si la palabra aparece en el lexico
				if paraula == wordFrase:
					w = [wordFrase]
					#ponemos . despues de un terminal
					w.insert(1,'.')
					ne = [nextElement]+w
					self.Enqueue_Function((ne,endTrasition,endTrasition+1, 'Scanner'), endTrasition+1)




	def Completer_Function(self, liniaa_Chart) :
		noTerminal_Rule = copy.copy(liniaa_Chart[0][0])
		numero_Chart = liniaa_Chart[1]
		#Escogemos el chart de la noTerminal_Rule
		chart = deepcopy(self.Trace[numero_Chart])
		for chart_id in chart.keys() :
			nonTerminal = copy.copy(chart[chart_id][0].pop(0))
			for element in chart[chart_id][0]:
				if element == noTerminal_Rule :
					noTerminal_aux=[nonTerminal]+copy.copy(chart[chart_id][0])
					indexPunt = noTerminal_aux.index('.')
					noTerminal_aux.pop(indexPunt)
					noTerminal_aux.insert(indexPunt+1,'.')
					self.Enqueue_Function((noTerminal_aux,chart[chart_id][1], liniaa_Chart[2], 'Completer'), liniaa_Chart[2])
	


	def Early_Acceptor(self, frase):
		self.Frase = frase.split()
		sizeFrase = len(self.Frase)
		numLinea = 1
		chartActual = 0

		#--------------- Enqueue((γ → ·S, [0, 0]), chart[0]) ---------------
		Regla = self.Gramatica['LETRA_GRIEGA']
		Regla.insert(0,'.')
		self.Trace[chartActual] = {numLinea : (Regla, 0,0 ,'Dummy start state')}
		
		#--------------- for i from 0 to Length(words) do ---------------
		for i in range(0, sizeFrase) :
			liniaa_dentroChart = 0	  #iterador dentro de cara chart
			state_inChart = self.Trace[i].keys()
			#--------------- foreach state in chart[i] do ---------------
			#Para cada id de chart, vemos todos sus estados (liniaas dento del chart)
			count = 0
			for estat in state_inChart:
				liniaa_dentroChart+=1
				#tiene la liniaa de chart actual. en donde se iterara escogiendo las reglas
				liniaa_Chart = self.Trace[i][liniaa_dentroChart]
				
				#Le pasamos la regla que contiene el punto para saber donde esta y si es completo pasar
				if self.isIncomplete_Function(liniaa_Chart[0]):
					#Movemos el punto a la siguiente posición
					next_Position = liniaa_Chart[0].index('.')+1 
					
					#vemos el despues del dot elemento
					next_Terminal = liniaa_Chart[0][next_Position]
					
					# Vemos si ese next_Terminal esta dentro del Lexico: --> es un terminal
					if next_Terminal not in self.Lexico.keys(): self.Predictor_Function(liniaa_Chart)
					else: 
						
						#Le pasamos el siguiente elemento, el estado end de la transición y la palabra
						self.Scanner_Function(liniaa_Chart[0][liniaa_Chart[0].index('.')+1 ], liniaa_Chart[2], self.Frase[i])
					
				else: self.Completer_Function(liniaa_Chart)
				
				#Aunmentamos los numeros de chart que hay y el indice
				new_state_inChart = self.Trace.keys()
				chartActual = new_state_inChart[len(new_state_inChart)-1]
				#vamos aumentando el numero de estados en un chart dada la cantidad de diferentes estados
				#que tenemos hasta ahora
				state_inChart += [1 for m in range(0,(len(self.Trace[i].keys()) - len(state_inChart)))]
				

	#Funcion que imprime la traza del parser
	def print_Trace(self):
		print '\n\n La traza del Early Parser es: \n'
		
		for Chart in self.Trace:
			imprime_Regla = ""
			imprime_EstadoInit_End = ""
			imprime_TerminosReconocidos = ""
			
			print 'chart['+str(Chart)+']'
			for traceLine in self.Trace[Chart]:
				
				imprime_EstadoInit_End = '['+str(self.Trace[Chart][traceLine][1]) + ', '+str(self.Trace[Chart][traceLine][2]) + ']'
				imprime_TerminosReconocidos = str(self.Trace[Chart][traceLine][3])
				
				for i in range(0,len(self.Trace[Chart][traceLine][0])):
					if i == 0:
						if imprime_TerminosReconocidos == 'Dummy start state':
							imprime_Regla = u'\u0194' + ' -> ' + str(self.Trace[Chart][traceLine][0][i])
						else: imprime_Regla = str(self.Trace[Chart][traceLine][0][i]) + ' ->'
					else: imprime_Regla = imprime_Regla + ' '+ str(self.Trace[Chart][traceLine][0][i])
						
				print '\t' +imprime_Regla + '\t' +	imprime_EstadoInit_End + '\t' + imprime_TerminosReconocidos
			print "\n" 
	

	
	def print_Trace_toFile(self, fileName): 
		fileName = fileName + '.txt'
		fileTrace = open(fileName, 'w')
		LETRA_GRIEGA = u'\u0194'
		LETRA_GRIEGA = LETRA_GRIEGA.encode('UTF-8')
		
		fileTrace.write('\n\nLa traza del Early Parser para la frase: \n')
		imprime_Frase = ""
		for palabras in self.Frase: imprime_Frase = imprime_Frase + ' '+ palabras
		fileTrace.write('\t'+imprime_Frase)
		fileTrace.write('\n------------------------------------------------------------------------\n')
		for Chart in self.Trace:
			imprime_Regla = ""
			imprime_EstadoInit_End = ""
			imprime_TerminosReconocidos = ""
			chart_Number = 'chart['+str(Chart)+']\n'
			fileTrace.write(chart_Number)
			for traceLine in self.Trace[Chart]:
				
				imprime_EstadoInit_End = '['+str(self.Trace[Chart][traceLine][1]) + ', '+str(self.Trace[Chart][traceLine][2]) + ']'
				imprime_TerminosReconocidos = str(self.Trace[Chart][traceLine][3])
				
				for i in range(0,len(self.Trace[Chart][traceLine][0])):
					if i == 0:
						if imprime_TerminosReconocidos == 'Dummy start state':
							imprime_Regla = LETRA_GRIEGA+ ' -> ' + str(self.Trace[Chart][traceLine][0][i])
						else: imprime_Regla = str(self.Trace[Chart][traceLine][0][i]) + ' ->'
					else: imprime_Regla = imprime_Regla + ' '+ str(self.Trace[Chart][traceLine][0][i])
						
				fileTrace.write('\t' +imprime_Regla + '\t' +  imprime_EstadoInit_End + '\t' + imprime_TerminosReconocidos+'\n')
			fileTrace.write("\n")
		
		
		fileTrace.close()
	
	def createTree(self):
		#Para cada palabra en la frase buscamos la Regla en el lexico
		for word in self.Frase:
			for numero_Chart in self.Trace:
				#Buscamos la regla de la palabra en el lexico mediante el Trace
				for liniaa_Chart in self.Trace[numero_Chart]:
					#Si encontramos la palabra dentro de una chart generamos el arbol con backtracking
					if word == self.Trace[numero_Chart][liniaa_Chart][0][1]:
						num_Chart = self.Trace[numero_Chart][liniaa_Chart][1]
						elemento =self.Trace[numero_Chart][liniaa_Chart][0][0]
						estado = self.Trace[numero_Chart][liniaa_Chart][3]
						self.Arbol.append([num_Chart, 1, self.Trace[numero_Chart][liniaa_Chart][0]]) 
						self.generate_BackTrackingRules(num_Chart, elemento, estado)
						



	def generate_BackTrackingRules(self, numero_Chart, element, state):#element to search in a chart rule
		for numLinea in self.Trace[numero_Chart]:
			linia = self.Trace[numero_Chart][numLinea]
			estado_LineaActual = linia[3]
			for i in range(1,len(linia[0])):
				if not element == "F":
					if linia[0][i] == element and linia[0][i-1]==".":
						if estado_LineaActual == 'Completer':
							#Guardamos la posicion del punto ya es un terminal
							punt = linia[0].index('.')
							self.Arbol[len(self.Arbol)-1][1]=numLinea
							self.Arbol.append([linia[1],1,linia[0]])
							self.generate_BackTrackingRules(linia[1],linia[0][punt-1],estado_LineaActual)
							
						else:
							self.Arbol[len(self.Arbol)-1][1] = numLinea
							self.Arbol.append([linia[1],1,linia[0]])
							self.generate_BackTrackingRules(linia[1],linia[0][0],estado_LineaActual)
	
	
	
	
	def process_SolutionTree(self):
		numChar_numLinea = []
		solution_Tree = []
		for numChart,numLinea,word_Lista in self.Arbol :
			if [numChart,numLinea] not in numChar_numLinea:
				numChar_numLinea.append([numChart,numLinea])
				solution_Tree.append([numChart,numLinea,word_Lista])
		solution_Tree.sort()
		word_ArbreT=[]
		
		for numChart in solution_Tree:
			imprimir_arbol = ''
			#print numChart
			word_Arbre =[]
			for lista_arbol in range(0,len(numChart)):
				if lista_arbol > 1:
					for i in range(0,len(numChart[lista_arbol])):
						if numChart[lista_arbol][i] == '.':
							imprimir_arbol= imprimir_arbol
						else:
							if i==0:
								 word_Arbre.append(numChart[lista_arbol][i])
								 word_Arbre.append('->')
							else: word_Arbre.append(numChart[lista_arbol][i])
			word_ArbreT.append(word_Arbre)
		return word_ArbreT
		
		
	def print_Tree(self):
		
		print "\n\n\nEl arbol del Early Parser es: \n "
		word_ArbreT = self.process_SolutionTree()
		for i in range(0,len(word_ArbreT)):
			imprime=''
			for itera in range(0,len(word_ArbreT[i])):
				if word_ArbreT[i][0] == 'F':
					imprime = imprime + word_ArbreT[i][itera]+ '\t'
				else:
					if word_ArbreT[i][0] == word_ArbreT[i-1][2] and word_ArbreT[i-1][0] != 'F':
						
						if len(word_ArbreT[i-1])==3 and word_ArbreT[i][0] == word_ArbreT[i-1][2]:
							imprime = '\t   ' + imprime + '   '+ word_ArbreT[i][itera]
						else: imprime = '\t'+ imprime + ' ' + word_ArbreT[i][itera]
					else:
						if len(word_ArbreT[i-2])>=4:
							
							if word_ArbreT[i][0] == word_ArbreT[i-2][3]:
								imprime = '\t'+imprime + ' '+ word_ArbreT[i][itera]
							else:
								imprime = '\t'+imprime + ' '+ word_ArbreT[i][itera]
						else: 
							if len(word_ArbreT[i-1])==3 and word_ArbreT[i][0] == word_ArbreT[i-1][2]:
								imprime = imprime + '\t'+ word_ArbreT[i][itera]
							else: imprime = imprime + '\t'+ word_ArbreT[i][itera]
			print imprime
			
			
	def print_Tree_toFile(self, fileName):
		fileName = fileName + '.txt'
		fileTree = open(fileName, 'w')
		
		fileTree.write('\n\nEl arbol de Early Parser para la frase: \n')
		imprime_Frase = ""
		for palabras in self.Frase: imprime_Frase = imprime_Frase + ' '+ palabras
		fileTree.write('\t'+imprime_Frase)
		fileTree.write('\n------------------------------------------------------------------------\n')
		
		word_ArbreT = self.process_SolutionTree()
		for i in range(0,len(word_ArbreT)):
			imprime=''
			for itera in range(0,len(word_ArbreT[i])):
				if word_ArbreT[i][0] == 'F':
					imprime = imprime + word_ArbreT[i][itera]+ '\t'
				else:
					if word_ArbreT[i][0] == word_ArbreT[i-1][2] and word_ArbreT[i-1][0] != 'F':

						if len(word_ArbreT[i-1])==3 and word_ArbreT[i][0] == word_ArbreT[i-1][2]:
							imprime = '\t   ' + imprime + '   '+ word_ArbreT[i][itera]
						else: imprime = '\t'+ imprime + ' ' + word_ArbreT[i][itera]
					else:
						if len(word_ArbreT[i-2])>=4:

							if word_ArbreT[i][0] == word_ArbreT[i-2][3]:
								imprime = '\t'+imprime + ' '+ word_ArbreT[i][itera]
							else:
								imprime = '\t'+imprime + ' '+ word_ArbreT[i][itera]
						else: 
							if len(word_ArbreT[i-1])==3 and word_ArbreT[i][0] == word_ArbreT[i-1][2]:
								imprime = imprime + '\t'+ word_ArbreT[i][itera]
							else: imprime = imprime + '\t'+ word_ArbreT[i][itera]
			fileTree.write(imprime+'\n')
		fileTree.close()
			
			
			
			
	
	


