#!/usr/bin/python

import commands

_file_name = ''
_file_name_problem = ''
_node_list = []
_num_of_elements = 0

# INIT : definition of everything necessary
def init():
	global _file_name
	global _file_name_problem
	global _node_list
	
	_file_name = 'domainPython.pddl'
	_file_name_problem = 'problemPython.pddl'
	
	for i in range (_num_of_elements):
		_node_list.append('n' + str(i+1))


# WRITE DEFINITION
def write_definition(_name_domain):
	f = open(_file_name, "w")
	f.write('(define (domain ' + _name_domain +')\n'+
				'\t(:requirements :strips :typing :equality :action-costs)\n')
	f.close()

# WRITE CONSTANTS
def write_constants():
	f = open(_file_name, "a")
	f.write('\n\t(:constants\n\t\t')
	for i in range (_num_of_elements):
		f.write ('n' + str(i+1) + ' ')
		if ((i+1) % 10 == 0):
			f.write (' - NODE\n\t\t') 
	if ((i+1) % 10 != 0):
		f.write(' - NODE')
	f.write('\n\t)\n')
	f.close()

# WRITE PREDICATES
def write_predicates():
	f = open(_file_name, "a")
	
	buffer_x_geq_node = ''
	buffer_x_le_node = ''
	buffer_test_done = ''



	for i in range(len(_node_list)):
		buffer_x_geq_node = buffer_x_geq_node + '\t\t(x-geq-' + str(_node_list[i]) + ')\n'
		buffer_x_le_node = buffer_x_le_node  + '\t\t(x-leq-' + str(_node_list[i]) + ')\n'
		
		#for nodoj in _node_list[i+1:len(_node_list)]:
			#if (len(_node_list[i+1:len(_node_list)]) != 0):
			#	buffer_test_done = buffer_test_done + '\t\t(test-done-'+ str(_node_list[i]) +'-'+ str(nodoj)+')\n'
		
			

	f.write('\n\t(:predicates\n'
				+ buffer_x_geq_node + '\n'	# all possible x-geq-ni
				+ buffer_x_le_node + '\n'	# all possible x-le-ni

				'\t\t(finish-execution)\n'	#our goal is to out this flag to true
				'\t)\n')
	f.close()

#WRITE FUNCTIONS : codify the cost
def write_functions():
	f = open(_file_name, "a")
	f.write('\n\t(:functions\n\t\t(total-cost) - NUMBER\n\t)')
	
	f.close()

#CALCULATE COST
def calculate_cost(_num):
	return pow (2, _num)


def write_dummy_actions():
	f = open(_file_name, "a")
	f.write('; ++++++ DUMMY ACTIONS\n\n')
	
	buffer_dummy_geq = ''
	buffer_dummy_le = ''
	for i in _node_list[1:len(_node_list)]:
	
		buffer_dummy_geq = buffer_dummy_geq + '\t(:action test-' + i + '\n' + '\t\t:effect (test-done-geq-' + i + ')\n\t)\n'
		buffer_dummy_le = buffer_dummy_le + '\t(:action test-le-' + i + '\n' + '\t\t:effect (test-done-le-' + i + ')\n\t)\n'
	
	f.write(buffer_dummy_geq + '\n\n'+ buffer_dummy_le)

	
#COMPARISON ACTIONS
def write_comparison_actions():
	f = open(_file_name, "a")
	f.write('; ++++++ COMPARISON ACTIONS\n\n')
	buffer_actions_geq = ''
	buffer_actions_le = ''
	for i in xrange (1, len(_node_list)):
		buffer_actions_geq = buffer_actions_geq + '\t(:action assert-geq-n' + str(i+1) + '\n'  + '\t\t:precondition (test-done-geq-n'+ str(i+1) +')\n' + '\t\t:effect (and (x-geq-n'+ str(i+1) +')\n\t\t\t\t\t(increase (total-cost) '+ str(calculate_cost (i))+' )\n\t\t\t\t\t)\n\t)\n'
		buffer_actions_le = buffer_actions_le + '\t(:action assert-le-n' + str(i+1) + '\n'  + '\t\t:precondition (test-done-le-n'+ str(i+1) +')\n' + '\t\t:effect (and (x-le-n'+ str(i+1) +')\n\t\t\t\t\t(increase (total-cost) '+ str(calculate_cost(_num_of_elements - i +1))+' )\n\t\t\t\t\t)\n\t)\n'
	
	f.write(buffer_actions_geq + '\n\n' +buffer_actions_le)

#EQUALITY ACTIONS
def write_equality_actions():
	f = open(_file_name, "a")
	f.write('; ++++++ EQUALITY ACTIONS\n\n')
	f.write('\t(:action identify-n1\n\t\t:precondition(x-le-n2)\n\t\t:effect(finish-execution)\n\t)\n')
	
	for i in xrange (2, len(_node_list)):
		f.write('\t(:action identify-n'+ str(i) +
					'\n\t\t:precondition(and (x-le-n'+ str(i+1) +') (x-geq-n'+ str(i) +'))\n\t\t:effect(finish-execution)\n\t)\n')
	f.write('\t(:action identify-n'+ str(_num_of_elements) +'\n\t\t:precondition(x-geq-n'+ str(_num_of_elements) +')\n\t\t:effect(finish-execution)\n\t)\n')
	
	f.write(')')

def calculate_probability(i , j):
	middle_value=int((i+j)/2)
	cost=0
	interval=[]

	if (j-i == 1):
		cost = 1
		if (j%2 ==1):
			interval =[i,i]
		else: 
			interval =[j,j] 
		return [interval, cost]
	else:
		if( (i+j) % 2 == 1):
				cost = middle_value - i
				interval = [middle_value, j]
		else: #pair case
			cost =  j - middle_value
			interval = [i, middle_value]
		return [interval, cost]

def write_not_X_fluent(probability_cost):
	buffer_x_geq_node = ''
	buffer_x_le_node = ''
	for i in range(len(_node_list)): 
		if (i+1 != probability_cost[0][0]):
			buffer_x_geq_node = buffer_x_geq_node + '(not (x-geq-' + str(_node_list[i]) + '))'
		if(i+1 != probability_cost[0][1]):
			buffer_x_le_node = buffer_x_le_node  + '(not (x-leq-' + str(_node_list[i]) + '))'

	return buffer_x_geq_node + buffer_x_le_node



def test_ij_actions():

	buffer_actions=''
	buffer_finish=''
	buffer_not_fluents =''

	f = open(_file_name, "a")
	f.write('\n\n; *********************************** ACTIONS ****************************************\n\n')

	for i in range(len(_node_list)):
		for j in _node_list[i+1:len(_node_list)]:

			probability_cost = calculate_probability(int(_node_list[i].replace('n','')), int(j.replace('n','')))
			
			if (probability_cost[0][0] == probability_cost[0][1]): buffer_finish = '(finish-execution)'
			else: buffer_finish = ''

			buffer_not_fluents = write_not_X_fluent(probability_cost)				
			buffer_actions = buffer_actions + '\t(:action test-'+ str(_node_list[i]) +'-'+ str(j)+'\n' + '\t\t:precondition (and (x-geq-' + str(_node_list[i]) + ')(x-leq-'+ str(j)+') )\n' + '\t\t:effect (and (x-geq-n'+ str(probability_cost[0][0]) +')(x-leq-n' + str(probability_cost[0][1])+')(increase(total-cost) '+ str(probability_cost[1]) + ')\n\t\t\t\t'+ buffer_not_fluents +'\n\t\t\t\t\t'+buffer_finish+'\n\t\t\t)\n\t)\n'
				



	f.write( buffer_actions)
	f.close()

# WRITE ACTIONS
def write_actions():
	
	f = open(_file_name, "a")
	

	#write_dummy_actions()
	#write_comparison_actions()
	#write_equality_actions()
	
	test_ij_actions()
	f.write(')') #cerramos el domain
	f.close()
	


# WRITE DOMAIN
def write_domain(_name_domain):
	write_definition(_name_domain)
	#write_constants()
	write_predicates()
	write_functions()
	write_actions()


##---------------------------------------------------------
##---------------------------------------------------------
#::::::::::::::::::::::::::::::::PROBLEM::::::::::::::::::::



def write_definition_problem(_name_problem, _name_domain):
	global _file_name_problem
 	fp = open(_file_name_problem, "w")
	fp.write('(define (problem ' + _name_problem +')\n'+
			'\t(:domain '+_name_domain + ')\n')
	fp.close()

def write_initialization_problem():
	global _node_list
	global _file_name_problem
	fp = open(_file_name_problem, "a")
	fp.write('\t(:init\n\t\t(= (total-cost) 0)\n'
				'\t\t(x-geq-n1)\n'
				'\t\t(x-leq-n'+ str(_num_of_elements) +')\n'
				'\t)\n')
	fp.close()
	
	

def write_goal_problem():
	fp = open(_file_name_problem, "a")
	fp.write('\t(:goal\n\t\t(and (finish-execution))\n\t)\n')
	fp.write('\t(:metric minimize (total-cost))\n)')
	fp.close()
	print '\n[Done!]--> domainPython.pddl and problemPython.pddl created\n\n'
	

#Here we define the core of the function that writes de problem PDDL	
def write_problem(_name_problem, _name_domain):
	write_definition_problem(_name_problem, _name_domain)
	write_initialization_problem()
	write_goal_problem()




##---------------------------------------------------------
##---------------------------------------------------------
#::::::::::::::::::::::::::::::::MAIN::::::::::::::::::::
def main():
	global _num_of_elements
	
	done = False
	while not done:
		_num_of_elements = raw_input("\n\nWrite the number of elements you want for your search: ")
		try:
			_num_of_elements = int (_num_of_elements)
			done = True
		except: 
			print "\n\t---> Your input was not a number <---\n"

	init()
	
	#_name_domain = raw_input('Set the domain problem name: ').replace(' ', '-')	
	_name_domain = "binary-search"
	write_domain(_name_domain)


	##-------------------PROBLEM-------------------------------------	
	#_name_problem = raw_input('Set the problem name: ').replace(' ', '-')
	_name_problem = "binary-search-problem"
	write_problem(_name_problem, _name_domain)

	


#if _name_ == '__main__':
main()
