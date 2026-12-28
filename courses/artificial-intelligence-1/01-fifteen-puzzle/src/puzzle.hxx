#ifndef __PUZZLE__
#define __PUZZLE__

#include <string>
#include <fstream>

/************************************************************************************************************
*	Inteligencia Artificial y del Conocimiento I - UPF
*	IDA* (IDA Star)
*		Iris Serrano Calabuig, 68526
*		Juan Chaur Manzanares, 68507
*	Tercer Curso, Ingenieria en Informatica, 2010-2011. Barcelona, España
*
************************************************************************************************************/

class Puzzle
{
public:

	Puzzle( std::string fname );
	~Puzzle();

	void 	show();
	
	//
	int	verNodo(int posicioni, int posicionj);

protected:

	void	load( std::ifstream& in );

protected:

	int			tiles[4][4];
	static 	const int	N;
};


#endif // puzzle.hxx
