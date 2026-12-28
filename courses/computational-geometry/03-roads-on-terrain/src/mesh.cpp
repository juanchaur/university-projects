#include "mesh.h"

#include <iostream>
#include <cassert>
#include "parser.h"


Mesh::Mesh()
{
}

Mesh::~Mesh()
{
}

/*------------------------------------------------------------
-------------------------------GETTERS------------------------
------------------------------------------------------------*/
Triangle Mesh::getTriangle(int i)
{
	return triangles[i];
}

unsigned int Mesh::getNumberOfTriangles()
{
	return triangles.size();
}

double Mesh::getNumberOfTrianglesWithLod(int lod)
{
	if (lod == 0) return 0;
	else if (lod == 1) return initial_triangles;
	else return getNumberOfTrianglesWithLod(lod-1)*4;
}

Vector3 Mesh::getNormal(int n)
{
	if ((unsigned) n < normals.size() && n >= 0) return normals[n];
	else return Vector3(0,0,0);
}

int Mesh::getInitialTriangles()
{
	return initial_triangles;
}

unsigned int Mesh::getNumberOfPoints()
{
	return points.size();
}

Vector3 Mesh::getPoint(unsigned int p)
{
	if (p < 0 || p > points.size()-1) return Vector3(0,0,0);
	else return points[p];
}

Triangle Mesh::getTriangle(unsigned int t)
{
	if (t < 0 || t > triangles.size()-1) return Triangle(0,0,0);
	else return triangles[t];
}

/*------------------------------------------------------------
-------------------------------SETTERS------------------------
------------------------------------------------------------*/
void Mesh::setInitialTriangles(int tri)
{
	initial_triangles = tri;
}

void Mesh::setPoint(unsigned int pos, Vector3 point)
{
	if (pos < 0 || pos > points.size()-1)
	{
		std::cout << "Trying to edit nonexistent point\n";
		std::cin >> pos;
		exit(0);
	} else points[pos] = point;
}


/*------------------------------------------------------------
-------------------------OTHER METHODS------------------------
------------------------------------------------------------*/
void Mesh::loadUsingParser(std::string file)
{
	Parser* p = new Parser(this);

	p->load(file);

	delete (p);
}

void Mesh::addTriangle(unsigned int a, unsigned int b, unsigned int c)
{
	Triangle t(a,b,c);
	triangles.push_back(t);
}

void Mesh::addTriangle(Triangle t)
{
	triangles.push_back(t);
}


void Mesh::addPoint(float X, float Y, float Z)
{
	points.push_back(Vector3(X,Y,Z));
}

void Mesh::computeNormals()
{
	//compute every uncomputed normal
	for (size_t i = normals.size(); i < triangles.size(); i++)
	{
		Vector3 u = points[triangles[i].i] - points[triangles[i].j];
		Vector3 v = points[triangles[i].i] - points[triangles[i].k];
		Vector3 n = u.cross(v);
		n.normalize();
		if (n.y < 0) n = n*-1;

		normals.push_back(n);
	}
}

void Mesh::render(bool strip, bool curva)
{
	if (strip)
	{	
		curva? glColor3d(0,0,1): glColor3d(1,1,1);
		glPolygonMode(GL_FRONT_AND_BACK,GL_LINE);
	}
	else glPolygonMode(GL_FRONT_AND_BACK,GL_FILL);
	
	glBegin(GL_TRIANGLES);
	for (Triangles::const_iterator it = triangles.begin(); it != triangles.end(); it++)
	{
		Vector3 p0 = points[(*it).v[0]];
		Vector3 p1 = points[(*it).v[1]];
		Vector3 p2 = points[(*it).v[2]];
	
		glVertex3f(p0.x, p0.y, p0.z);
		glVertex3f(p1.x, p1.y, p1.z);
		glVertex3f(p2.x, p2.y, p2.z);
	}
	glEnd();

	//true to print the triangle normals
	if (false)
	{
		glColor3d(1,0,0);
		glBegin(GL_LINES);
		for (int i = 0; i < triangles.size(); i++)
		{
			Triangle t = triangles[i];
			Vector3 middle = ((points[triangles[i].i] + points[triangles[i].j] + points[triangles[i].k])/3);
			glVertex3f(middle.x, middle.y, middle.z);
			float m = 0.05;
			Vector3 end = normals[i];
			end = end / m;
			end = end + middle;

			glVertex3f(end.x, end.y, end.z);
		}
		glEnd();
	}

}

//--link Javi: http://www.cc.gatech.edu/classes/AY2007/cs3451_spring/lininter.pdf
// Esta función encuentra la coordenada de textura en un punto del triangulo
void Mesh::interpolateCoords(Triangle triangle, Vector3& pPrima)
{
	
	Vector3 v0 = points[triangle.v[2]] - points[triangle.v[0]];// p3 -p1;
	Vector3 v1 = points[triangle.v[1]] - points[triangle.v[0]];
	Vector3 v2 = pPrima - points[triangle.v[1]];
	//(x',y') = u*v0 + v*v1, donde v0 = p1p2 y v1 =p1p3::Ecuacion Inicial
	
	// Asi encontramos las incognitas u y v
	float dot0 = v0.dot(v0);
    float dot1 = v0.dot(v1);
    float dot2 = v0.dot(v2);
    float dot3 = v1.dot(v1);
    float dot4 = v1.dot(v2);

	//Calulamos las coordenadas baricentricas
    float u = (dot3 * dot2 - dot1 * dot4) / (dot0 * dot3 - dot1 * dot1);
    float v = (dot0 * dot4 - dot1 * dot2) / (dot0 * dot3 - dot1 * dot1);

	Vector3 p0UV(points[triangle.v[0]].uCoordinates.first, points[triangle.v[0]].uCoordinates.second, 0.0);
	Vector3 p1UV(points[triangle.v[1]].uCoordinates.first, points[triangle.v[1]].uCoordinates.second, 0.0);
	Vector3 p2UV(points[triangle.v[2]].uCoordinates.first, points[triangle.v[2]].uCoordinates.second, 0.0);
	
	Vector3 t2 = p1UV - p0UV;
	Vector3 t1 = p2UV - p0UV;
	Vector3 nuevasUV = p0UV + t1*u +t2*v;
	pPrima.setUVCoordinates(nuevasUV.x, nuevasUV.y);

	
}
void Mesh::render_road(bool strip)
{
	if (strip)
	{
		glColor3d(0,1,0);
		glPolygonMode(GL_FRONT_AND_BACK,GL_LINE);
	}
	else glPolygonMode(GL_FRONT_AND_BACK,GL_FILL);
	
	glBegin(GL_TRIANGLES);
	for (Triangles::const_iterator it = triangles.begin(); it != triangles.end(); it++)
	{
		Vector3 p0 = points[(*it).v[0]];
		Vector3 p1 = points[(*it).v[1]];
		Vector3 p2 = points[(*it).v[2]];

		//Asignem les coordenadas de textura		
		glTexCoord2f(p0.uCoordinates.first, p0.uCoordinates.second);
		glVertex3f(p0.x, p0.y, p0.z);
		glTexCoord2f(p1.uCoordinates.first, p1.uCoordinates.second);
		glVertex3f(p1.x, p1.y, p1.z);
		glTexCoord2f(p2.uCoordinates.first, p2.uCoordinates.second);
		glVertex3f(p2.x, p2.y, p2.z);
	}

	glEnd();
	
}

void Mesh::addPoint(Vector3 p)
{
	points.push_back(p);
}


void Mesh::renderTriangle(int tri)
{
	Triangle t = getTriangle(tri);
	Vector3 p;

	glBegin(GL_TRIANGLES);
	for (int i = 0; i < 3; i++)
	{
		p = getPoint(t.v[i]);
		glVertex3f(p.x,p.y,p.z);
	}
	glEnd();
}

void Mesh::clear()
{
	initial_triangles = 0;
	triangles.clear();
	points.clear();
	normals.clear();
}

void Mesh::elevateMesh(float delta)
{
	for (int i = 0; i < points.size(); i++)
		points[i].y += delta;
}


/*------------------------------------------------------------
-----------------------OUT OF MESH CLASS----------------------
------------------------------------------------------------*/

float rand_value(float range)
{
	return (float) (((float)rand() / (float)RAND_MAX)*2*range) - range;	//-range ...... range
}
