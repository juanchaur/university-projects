#include "options.hxx"
#include <iostream>
#include <cstdlib>
#include <fstream>

/************************************************************************************************************
*	Inteligencia Artificial y del Conocimiento I - UPF
*	IDA* (IDA Star)
*		Iris Serrano Calabuig, 68526
*		Juan Chaur Manzanares, 68507
*	Tercer Curso, Ingenieria en Informatica, 2010-2011. Barcelona, España
*
************************************************************************************************************/

Options::Options()
{
}

Options::~Options()
{
}

void Options::process_args( int argc, char** argv )
{

	if ( argc < 2 )
	{
		std::cerr << "Nombre d'arguments insuficient" << std::endl;
		show_help();
		exit(1);	
	}	
	// argv[1] = nom del fitxer
	m_input = argv[1];

	std::ifstream test_stream( m_input.c_str() );
	if ( test_stream.fail() )
	{
		std::cerr << "El fitxer " << m_input << " no s'ha pogut obrir" << std::endl;
		exit(1);
	}
	test_stream.close();
}

void	Options::show_help()
{
	std::cerr << "Us:" << std::endl;
	std::cerr << "./solver <instancia 15-puzzle>" << std::endl;
}
