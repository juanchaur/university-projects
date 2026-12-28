#ifndef __NODE__
#define __NODE__

#include <string>
#include "puzzle.hxx"


/************************************************************************************************************
*	Inteligencia Artificial y del Conocimiento I - UPF
*	IDA* (IDA Star)
*		Iris Serrano Calabuig, 68526
*		Juan Chaur Manzanares, 68507
*	Tercer Curso, Ingenieria en Informatica, 2010-2011. Barcelona, España
*
************************************************************************************************************/

static const int manhattan[16][16]={
	{0,1,2,3,1,2,3,4,2,3,4,5,3,4,5,6},//Para tile=0.
	{1,0,1,2,2,1,2,3,3,2,3,4,4,3,4,5},//Para tile=1.
	{2,1,0,1,3,2,1,2,4,3,2,3,5,4,3,4},//Para tile=2.
	{3,2,1,0,4,3,2,1,5,4,3,2,6,5,4,3},//Para tile=3.
	{1,2,3,4,0,1,2,3,1,2,3,4,2,3,4,5},//Para tile=4.
	{2,1,2,3,1,0,1,2,2,1,2,3,3,2,3,4},//Para tile=5.
	{3,2,1,2,2,1,0,1,3,2,1,2,4,3,2,3},//Para tile=6.
	{4,3,2,1,3,2,1,0,4,3,2,1,5,4,3,2},//Para tile=7.
	{2,3,4,5,1,2,3,4,0,1,2,3,1,2,3,4},//Para tile=8.
	{3,2,3,4,2,1,2,3,1,0,1,2,2,1,2,3},//Para tile=9.
	{4,3,2,3,3,2,1,2,2,1,0,1,3,2,1,2},//Para tile=10.
	{5,4,3,2,4,3,2,1,3,2,1,0,4,3,2,1},//Para tile=11.
	{3,4,5,6,2,3,4,5,1,2,3,4,0,1,2,3},//Para tile=12.
	{4,3,4,5,3,2,3,4,2,1,2,3,1,0,1,2},//Para tile=13.
	{5,4,3,4,4,3,2,3,3,2,1,2,2,1,0,1},//Para tile=14.
	{6,5,4,3,5,4,3,2,4,3,2,1,3,2,1,0} //Para tile=15.
};

class Node
{
	public:
		Node();
		
	       
		~Node();
		
		int			_vtiles[16];


		int			_f_evaluationFunction;		
		int			_blank_Position;
		int			_g_pathcost;			
		int			_mh;
		
	


	  
		void			swapTiles (int blank_Position, int posBlank);
		void 			findBlankPosition();     
	       	void 			copyState(Puzzle p);
	       	
	       	void 			computeHeuristic_UsingManhattanDistance();
		void		       	computeHeuristic_UsingManhattanDistance2(int oldTile, int posBlank, int accion);
	      	void 			computeHeuristic_UsingPairManhattanDistance();

		long int			expanded;
	
	protected:

	
};




inline void Node::computeHeuristic_UsingManhattanDistance2(int oldTile, int posBlank, int accion)
{
	int h = 0;
	h = (_mh - manhattan[oldTile][accion] )+ manhattan[oldTile][posBlank];
	_mh = h;
	
}

inline void Node::swapTiles (int aux, int posBlank)
{
	int tmp = _vtiles[aux];
	_vtiles[aux] = _vtiles[posBlank];
	_vtiles[posBlank] = tmp;
} 

inline void Node::computeHeuristic_UsingManhattanDistance()
{ 
 
 	int h = 0;
	for ( int i = 0; i < 16; i++ )
	{
		int  aux = _vtiles[i];
		if(aux!=0) h += manhattan[aux][i];
	}
	_mh = h;

}

inline void Node::computeHeuristic_UsingPairManhattanDistance()
{

 	int h = 0;
 	int pairDistance =0;
	for ( int i = 0; i < 16; i++ )
	{
		int  aux = _vtiles[i];
		if(aux!=0) h += manhattan[aux][i];
	}
 	
 	for ( int i = 0; i < 4; i++ )
	{
		for ( int j = 0; j < 4; j++ )
		{
			
			//Horizontal
			int ix = _vtiles[(i*4)+j]/4;
			int jx = _vtiles[(i*4)+j]%4;
			
			//VERTICAL
			int ixV = _vtiles[(j*4)+i]/4;		
			int jxV = _vtiles[(j*4)+i]%4;
			
			//hotizontal
			for(int k=j+1; k<4; k++)
			{
				int ky = _vtiles[(i*4)+k]/4;
				int ly = _vtiles[(i*4)+k]%4;
				
				if((ix == ky) && ((jx > ly) || (jx < ly)))  pairDistance+=2;
			
			}
			
			//verticales
			for(int k=i+1; k<4; k++)
			{
				int kyV = _vtiles[(j*4)+k]/4;
				int lyV = _vtiles[(j*4)+k]%4;
				if((jxV == lyV) && ((ixV > kyV) ||(ixV < kyV)))  pairDistance+=2;
			}	
		}
	}

	_mh = h+pairDistance;
}


#endif // node.hxx
