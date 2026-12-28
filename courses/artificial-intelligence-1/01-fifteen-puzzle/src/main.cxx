#include <iostream>
#include <fstream>
#include <string>
#include <time.h>
#include <sys/times.h>
#include <sys/resource.h>

#include <unistd.h>
#include "options.hxx"
#include "puzzle.hxx"
#include "node.hxx"

/************************************************************************************************************
*	Inteligencia Artificial y del Conocimiento I - UPF
*	IDA* (IDA Star)
*		Iris Serrano Calabuig, 68526
*		Juan Chaur Manzanares, 68507
*	Tercer Curso, Ingenieria en Informatica, 2010-2011. Barcelona, España
*
************************************************************************************************************/

inline double  time_used()
{
	struct rusage  data;

	getrusage( RUSAGE_SELF, &data );

	double system_time = (double)data.ru_stime.tv_sec + ((double)data.ru_stime.tv_usec/1e6);
	double user_time = (double)data.ru_utime.tv_sec + ((double)data.ru_utime.tv_usec/(double)1e6);
	
	return user_time + system_time;
}

//Vemos las posibles acciones que puede hacer el nodo
const static int actions_tiles_can_Do[16][4]={
		
		{1,  4, -1, -1},//Para tile=0. Podemos ir a pos 1 y 4
		{0,  2,  5, -1},//Para tile=1. Podemos ir a pos 0, 2 y 5
		{1,  3,  6, -1},//Para tile=2. Podemos ir a pos 1, 3 y 6
		{2,  7, -1, -1},//Para tile=3. Podemos ir a pos 2 y 7
		{0,  5,  8, -1},//Para tile=4. Podemos ir a pos 0, 5 y 8
		{1,  4,  6,  9},//Para tile=5. Podemos ir a pos 1, 4, 6 y 9
		{2,  5,  7, 10},//Para tile=6. Podemos ir a pos 2, 5, 7 y 10
		{3,  6, 11, -1},
		{4,  9, 12, -1},
		{5,  8, 10, 13},
		{6,  9, 11, 14},
		{7, 10, 15, -1},
		{8, 13, -1, -1},
		{9, 12, 14, -1},
		{10,13, 15, -1},
		{11,14, -1, -1} 
	};

const static int action_names[16][4] = {
		{ 1, 2, -1,-1 },
		{ 3, 1,  2,-1 },
		{ 3, 1,  2,-1 },
		{ 3, 2, -1,-1 },
		{ 0, 1, 2, -1 },
		{ 0, 3, 1, 2  },
		{ 0, 3, 1, 2  },
		{ 0, 3, 2, -1 },
		{ 0, 1, 2, -1 },
		{ 0, 3, 1, 2  },
		{ 0, 3, 1, 2  },
		{ 0, 3, 2, -1 },
		{ 0, 1, -1, -1},
		{ 0, 3, 1, -1 },
		{ 0, 3, 1, -1 },
		{ 0, 3, -1, -1}
	};

const static int inverse_actions[4] = { 2, 3, 0, 1 };

	
	
int IDA(Node* node, int cota, long int& cotaPrima, int idx_accion_padre)
{
	
	int blank_Position = node->_blank_Position; 		//posicion del blanco inicial
	
	node->expanded++;					//Contador para el numero de nodos expandidos
	int old_md = node->_mh;					//distancia manhattan inicial
	
	
	for ( int j = 0; j < 4; j++ )
	{
		int accion = actions_tiles_can_Do[node->_blank_Position][j];
		int idx_accion = action_names[node->_blank_Position][j];

		if ( accion == - 1 ) continue;
		
		//Para hacer el Pruning DUplicate 
		if ( idx_accion_padre != -1 && idx_accion == inverse_actions[idx_accion_padre] ) continue;
		
			
		int _old_vtile = node->_vtiles[accion];
		node->swapTiles(accion,blank_Position);
		
		node->_blank_Position = accion;//actualizo la posicion del blanco	
		int old_g_cost = node->_g_pathcost;
		int old_f = node->_f_evaluationFunction;	
		node->_g_pathcost++;
			
	
		//Solo calculamos la heuristica de las piezas movidas
		node->computeHeuristic_UsingManhattanDistance2(_old_vtile, blank_Position, accion);
		int h = node->_mh;
		node->_f_evaluationFunction = node->_g_pathcost + h;
					
		if(node->_f_evaluationFunction > cota) 
		{
			if(cotaPrima > node->_f_evaluationFunction) cotaPrima = node->_f_evaluationFunction;	
		}
		else
		{
			if(h == 0)	return node->_g_pathcost;

			int r = IDA(node, cota, cotaPrima, idx_accion);
				
			if(r != -1) return r;
		}
		//Deshacemos el movimiento (esto conlleva devolver a su anterior esta la posicion del blanco, g(n), f(n) y la heuristica)
		node->_mh= old_md;
		node->_blank_Position = blank_Position;
		node->_g_pathcost = old_g_cost;
		node->_f_evaluationFunction = old_f;
		node->swapTiles(blank_Position, accion);
	}
	return -1;
}

int main( int argc, char** argv )
{
	
	//Para elegir el tipo de Heuristica
	fprintf(stdout,"Escoge tipo de heuristica: \n \t(1)-Manhattan Distance\n\t(2)-Pair Manhattan Distance:\n ");
	int tipoDistancia;
	std::cin >> tipoDistancia;
	
	
	//Para el calculo del tiempo
	double t0, tf;	
	Options opt;
	opt.process_args( argc, argv );	

	//std::cout << "Processant fitxer d'entrada:" << opt.input() << std::endl;

	Puzzle p( opt.input() );
	p.show();
	
	
	t0 = time_used();
	Node n;
	
	
	n.copyState(p);
	n.findBlankPosition();
	
	//Si no se selecciona otro numero que no sea 1 o 2 se ejecutara la heuristica manhattan distance
	if(tipoDistancia == 1) n.computeHeuristic_UsingManhattanDistance();
	if(tipoDistancia == 2) n.computeHeuristic_UsingPairManhattanDistance();
	if((tipoDistancia != 1) || (tipoDistancia != 2)) n.computeHeuristic_UsingManhattanDistance();

	
	//::::::::::::::::::::::::::::::::IDA CONTROL LOOP:::::::::::::::::::::::::::::::::::::::::::::
	int B = n._mh;
	fprintf(stderr, "\n La heuristica estimada inicialmente: %d \n", n._mh);
	
	int r;
	fprintf(stderr, "\t Threshold = ");
	do{	
		long int Bprima = 1000000;
		
		n.expanded = 0;
		
		r = IDA(&n, B, Bprima, -1);
		
		fprintf(stderr," %d ",B);
		
		if(r ==-1)B = Bprima;
		
	}while(r == -1);
	
	tf = time_used();
	fprintf( stdout, "\n\nCost=%d, Tiempo = %g, Expandidos = %ld, Expandidos/sec = %g\n\n", r, tf-t0, n.expanded, (double)n.expanded/(tf-t0));


	return 0;
}



