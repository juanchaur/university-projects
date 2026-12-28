#include "puzzle.hxx"
#include <iostream>
#include <cstdlib>
#include <vector>
#include <cstdio>

/************************************************************************************************************
*	Inteligencia Artificial y del Conocimiento I - UPF
*	IDA* (IDA Star)
*		Iris Serrano Calabuig, 68526
*		Juan Chaur Manzanares, 68507
*	Tercer Curso, Ingenieria en Informatica, 2010-2011. Barcelona, España
*
************************************************************************************************************/

const int	Puzzle::N = 4;

Puzzle::Puzzle( std::string fname )
{
	std::ifstream input_stream( fname.c_str() );

	if ( input_stream.fail() )
	{
		std::cerr << "No s'ha pogut obrir " << fname << std::endl;
		exit(1);
	}
	load( input_stream );
}

Puzzle::~Puzzle()
{
}

void Puzzle::load( std::ifstream& in )
{
	char buffer[2048];
	//	istream& getline (char* s, streamsize n );
	//	A pointer to an array of characters where the string is stored as a c-string.
	//	Maximum number of characters to store (including the terminating null character)
	in.getline( buffer, 2048 );
	
	// tokenize
	std::vector<std::string> 	tokens;
	std::string 		 	current_token;
	int 				i = 0;

	//string::reserve
	//void reserve ( size_t res_arg=0 );pide que la capacidad alocada para almacenar un string sea almenos res_arg.
	current_token.reserve(3);

	while ( buffer[i] != '\0' )
	{
	//Detecta si hay espacio o tabulación en el buffer en la posicion i.
		if ( isblank(buffer[i]) )
		{
			tokens.push_back( current_token );
			current_token.clear();
		}
		current_token.push_back( buffer[i] );
		i++;
	}
	tokens.push_back( current_token);


	//to print out the value of the variable x at some point in your program to see if it's what you expect. To enable debugging printouts, you insert the line
	// ex:#ifdef DEBUG
	// printf("x is %d\n", x);
	// #endif

	#ifdef DEBUG
	std::cout << "Buffer: " <<  buffer << std::endl;
	std::cout << "Tokens: ";
	for ( unsigned i = 0; i < tokens.size(); i++ )
		std::cout << tokens[i] << ", ";
	std::cout << std::endl;
	#endif

	i = 0;
	int j = 0;

	for ( unsigned k = 0; k < tokens.size(); k++ )
	{
		i = k / N; 
		j = k % N;
		#ifdef DEBUG
		std::cout << "k = " << k << " i = " << i << " j = " << j << std::endl;
		#endif
		tiles[i][j] = atoi( tokens[k].c_str() );	
	} 
}


void	Puzzle::show()
{
	std::cout << "Puzzle:" << std::endl;
	for ( int i = 0; i < N; i++ )
	{
		for ( int j = 0; j < N; j++ )
		{
			std::cout << tiles[i][j];
			if ( j < N-1 )
				std::cout << " ";
		}
		std::cout << std::endl;
	}
}


//********************************************************************************
int	Puzzle::verNodo(int posicioni, int posicionj)
{
	return tiles[posicioni][posicionj];
}


