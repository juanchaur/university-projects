#ifndef __OPTIONS__
#define __OPTIONS__

#include <string>

/************************************************************************************************************
*	Inteligencia Artificial y del Conocimiento I - UPF
*	IDA* (IDA Star)
*		Iris Serrano Calabuig, 68526
*		Juan Chaur Manzanares, 68507
*	Tercer Curso, Ingenieria en Informatica, 2010-2011. Barcelona, España
*
************************************************************************************************************/

class Options
{
public:
        Options();
        ~Options();

        void 		process_args( int argc, char** argv );
	void 		show_help();

	std::string 	input() const;
	int 		hola() const;

protected:

	std::string	m_input;
	
	int 		tipo;
};

inline std::string	Options::input() const
{
	return m_input;
}


#endif // options.hxx
