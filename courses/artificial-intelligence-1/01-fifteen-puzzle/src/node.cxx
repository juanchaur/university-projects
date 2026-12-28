#include "node.hxx"
#include <iostream>
#include <cstdlib>
#include <fstream>
#include <math.h>


/************************************************************************************************************
*	Inteligencia Artificial y del Conocimiento I - UPF
*	IDA* (IDA Star)
*		Iris Serrano Calabuig, 68526
*		Juan Chaur Manzanares, 68507
*	Tercer Curso, Ingenieria en Informatica, 2010-2011. Barcelona, España
*
************************************************************************************************************/
Node::Node()
{
	_g_pathcost = 0;
	_f_evaluationFunction = 0;
}


Node::~Node()
{
}


void Node::copyState(Puzzle p)
{
	for ( int i = 0; i < 4; i++ )
	{
		for ( int j = 0; j < 4; j++ )
		{
			_vtiles[i*4+j] =p.verNodo(i,j);	
		}
	}
}

void Node::findBlankPosition()
{
	int pos =0;
	
		for ( int j = 0; j < 16; j++ )
		{
			if((_vtiles[j])==0)
			{	
				pos = (j);	
				break;	
			}
		}
		_blank_Position = pos;
}
