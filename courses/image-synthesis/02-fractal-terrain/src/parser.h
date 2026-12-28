#ifndef PARSER_H
#define PARSER_H

#include "mesh.h"
#include <string>

class Parser
{
public:
	Mesh* mesh;
	

	Parser(Mesh* m);
	~Parser();

	void load(const std::string file);
	void getScene();
	void getActualScene();
};

#endif