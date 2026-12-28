#include "parser.h"

#include <iostream>

Parser::Parser(Mesh* m)
{
	mesh = m;
}

Parser::~Parser()
{
}

void Parser::load (const std::string file)
{
	std::string name = file;

	FILE* f = fopen(name.c_str(), "r");

	if (!f)
	{
		std::cout << "Fitxer no llegit\n";
		int wait;
		std::cin >> wait;
		exit(0);
	}

	int triangles = 0;
	while (!feof(f))
	{
		char buf[512];
		fgets (buf, 511, f);
		if (strncmp (buf, "point", 5) == 0)
		{
			float x, y, z;
			sscanf (buf, "point %f %f %f\n", &x,&z,&y);
			mesh->addPoint(x, y, z);
		} else if (strncmp (buf, "triangle", 8) == 0)
		{
			int a, b, c;
			sscanf (buf, "triangle %d %d %d\n", &a,&b,&c);
			mesh->addTriangle(a, b, c);
			triangles++;
		}
	}
	mesh->setInitialTriangles(triangles);

	fclose(f);
}