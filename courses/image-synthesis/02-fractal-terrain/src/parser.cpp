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
		} if (strncmp (buf, "compute", 7) == 0)
		{
			mesh->setInitialTriangles(triangles);
			float h;
			sscanf (buf, "compute %f\n", &h);
			mesh->setH(h);
			mesh->calculateNewLod();
			mesh->computeNormals();
		}
	}

	mesh->computeNormals();
	mesh->setInitialTriangles(triangles);

	fclose(f);
}

void Parser::getScene()
{
	std::cout << "\nPlease, type the name of the scene (without .txt)\n";
	std::string file;

	std::cin >> file;

	file += ".txt";

	FILE* f = fopen(file.c_str(), "w");

	for (int i = 0; i < mesh->getNumberOfPoints(); i++)
	{
		Point p = mesh->getPoint(i);
		fprintf(f, "point %f %f %f\n", p.x, p.z, p.y);
	}

	fprintf(f, "\n");

	for (int i = 0; i < mesh->getNumberOfTriangles(); i++)
	{
		Triangle t = mesh->getTriangle(i);
		fprintf(f, "triangle %d %d %d\n", t.i, t.j, t.k);
	}

	fprintf(f, "\n");

	for (int i = 0; i < mesh->getDetailSize(); i++)
	{
		fprintf(f, "compute %f\n", mesh->getDetail(i));
	}

	fclose(f);

	std::cout << "\nFINISHED\n";
}

void Parser::getActualScene()
{
	std::cout << "\nPlease, type the name of the scene (without .txt)\n";
	std::string file;

	std::cin >> file;

	file += ".txt";

	FILE* f = fopen(file.c_str(), "w");

	int begin = 0;
	int end = 0;

	for (unsigned int i = 0; i <= mesh->getRenderPointer()-1; i++)
		begin += mesh->getNumberOfTrianglesWithLod(i);

	end = begin + mesh->getNumberOfTrianglesWithLod(mesh->getRenderPointer());

	for (int i = 0; i < mesh->getNumberOfPoints(); i++)
	{
		Point p = mesh->getPoint(i);
		fprintf(f, "point %f %f %f\n", p.x, p.z, p.y);
	}

	fprintf(f, "\n");	

	for (int i = begin; i < end; i++)
	{
		Triangle t = mesh->getTriangle(i);
		fprintf(f, "triangle %d %d %d\n", t.i, t.j, t.k);
	}


	fclose(f);

	std::cout << "\nFINISHED\n";
	
}