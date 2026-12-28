#include "mesh.h"

#include <iostream>
#include <cassert>
#include "parser.h"

#ifdef WIN32 //under windows we need this file to make opengl work
	#include <windows.h>
#endif
#include <GL/glut.h> //including GLUT we include everything (opengl, glu and glut)




Mesh::Mesh():
lod(1), H(0.75), renderPointer(0)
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

int Mesh::getLod()
{
	return lod;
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

float Mesh::getH()
{
	return H;
}

int Mesh::getInitialTriangles()
{
	return initial_triangles;
}

int Mesh::getRenderPointer()
{
	return renderPointer;
}

unsigned int Mesh::getNumberOfPoints()
{
	return points.size();
}

Point Mesh::getPoint(unsigned int p)
{
	if (p < 0 || p > points.size()-1) return Point(0,0,0);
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
void Mesh::setH(float h)
{
	if (h > 0)
		H = h;
}

void Mesh::setInitialTriangles(int tri)
{
	initial_triangles = tri;
}

void Mesh::increaseRenderPointer()
{
	renderPointer++;
	if (renderPointer > lod) renderPointer = lod;
}

void Mesh::decreaseRenderPointer()
{
	renderPointer--;
	if (renderPointer < 1) renderPointer = 1;
}

float Mesh::getDetail(int i)
{
	if (i < 0 || i > computeDetails.size()-1) return -1;
	return computeDetails[i];
}

int Mesh::getDetailSize()
{
	return computeDetails.size();
}

/*------------------------------------------------------------
-------------------------OTHER METHODS------------------------
------------------------------------------------------------*/
void Mesh::load(Point p1, Point p2, Point p3, Point p4)
{
	lod = 1;

	addPoint(p1.x,p1.y,p1.z);
	addPoint(p2.x,p2.y,p2.z);
	addPoint(p3.x,p3.y,p3.z);
	addPoint(p4.x,p4.y,p4.z);

	float d2 = distance(p1,p2), d3 = distance(p1,p3), d4 = distance(p1,p4);

	//mirem per ajuntar els triangles de la forma correcte
	if (d2 >= d3 && d2 >= d4)
	{
		addTriangle(0,1,2);
		addTriangle(0,1,3);
	} else if (d3 >= d2 && d3 >= d4)
	{
		addTriangle(0,2,1);
		addTriangle(0,2,3);
	} else if (d4 >= d2 && d4 >= d3)
	{
		addTriangle(0,3,1);
		addTriangle(0,2,3);
	} else 
	{
		std::cout << "ERROR: Mesh->load  :  Distancies incorrectes\n";
	}

}

void Mesh::loadUsingParser(std::string file)
{
	lod = 1;
	renderPointer = 1;

	Parser* p = new Parser(this);

	p->load(file);

}

void Mesh::addTriangle(unsigned int a, unsigned int b, unsigned int c)
{
	Triangle t(a,b,c);
	triangles.push_back(t);
}

void Mesh::addPoint(float X, float Y, float Z)
{
	points.push_back(Point(X,Y,Z));
}

void Mesh::computeNormals()
{
	//compute every uncomputed normal
	for (size_t i = normals.size(); i < triangles.size(); i++)
	{
		Point p1 = points[triangles[i].v[0]];
		Point p2 = points[triangles[i].v[1]];
		Point p3 = points[triangles[i].v[2]];

		Vector3 pp1 = pointToVector( p1 );
		Vector3 pp2 = pointToVector( p2 );
		Vector3 pp3 = pointToVector( p3 );
		

		//Vector3 u = pointToVector( - );
		//Vector3 v = pointToVector(points[triangles[i].i] - );
		//de p2 a p1
		Vector3 u = pp2 - pp1;
		Vector3 v = pp3 - pp1;

		Vector3 n = u.cross(v);
		n.normalize();
		if (n.y <= 0) n = n*-1;
		
		
		normals.push_back(n);
	}
}

void Mesh::render(bool strip, bool normal)
{

	//glColor3d(1,1,1);
	if (strip)
	{
		glColor3d(1,1,1);
		glPolygonMode(GL_FRONT_AND_BACK,GL_LINE);
	}
	else glPolygonMode(GL_FRONT_AND_BACK,GL_FILL);


	int begin = 0;
	int end = 0;

	for (unsigned int i = 0; i <= renderPointer-1; i++)
		begin += getNumberOfTrianglesWithLod(i);

	end = begin + getNumberOfTrianglesWithLod(renderPointer);


	glBegin(GL_TRIANGLES);
	for (Triangles::const_iterator it = (triangles.begin() + begin); it != (triangles.begin() + end); it++)
	{
		Point p0 = points[(*it).v[0]];
		Point p1 = points[(*it).v[1]];
		Point p2 = points[(*it).v[2]];
		//asignamos normales
		Vector3 n0 = normals[(*it).v[0]];
		Vector3 n1 = normals[(*it).v[1]];
		Vector3 n2 = normals[(*it).v[2]];

		float x,z;
		
		glNormal3f(n0.x, n0.y, n0.z);
		glVertex3f(p0.x, p0.y, p0.z);

		glNormal3f(n1.x, n1.y, n1.z);
		glVertex3f(p1.x, p1.y, p1.z);

		glNormal3f(n2.x, n2.y, n2.z);
		glVertex3f(p2.x, p2.y, p2.z);


	}
	glEnd();

	//true to print the triangle normals
	if (normal)
	{
		glColor3d(1,0,0);
		glBegin(GL_LINES);
		for (int i = begin; i < end; i++)
		{
			Triangle t = triangles[i];
			Point middle = ((points[triangles[i].i] + points[triangles[i].j] + points[triangles[i].k])/3);
			glVertex3f(middle.x, middle.y, middle.z);
			float m = 0.05;
			Point end = vectorToPoint(normals[i]);
			end = end / m;
			end = end + middle;

			glVertex3f(end.x, end.y, end.z);
		}
		glEnd();
	}
}

void Mesh::calculateNewLod()
{
	//dividir cada triangle en 4
	//mirar per cada parell de punts si ja existeix
	//si existeix simplement crear el triangle tenint en compte els punts
	//sino crear el punt, agregar la parella aresta-punt i crear el triangle

	Triangles aux;

	std::cout << "Calculating next LOD: " << lod << " --> " << lod+1 << "       H: " << H << std::endl;

	Triangles::const_iterator t;

	int size = triangles.size();
	int tri = getNumberOfTrianglesWithLod(lod);

	triangles.begin();

	for (t = (triangles.begin() + size-tri); t != triangles.end(); ++t)
	{
		unsigned int p1, p2, p3;
		Edge e1, e2, e3;

		e1.first = t->i;
		e1.second = t->j;

		e2.first = t->j;
		e2.second = t->k;

		e3.first = t->k;
		e3.second = t->i;

		p1 = returnEdgePoint(e1);
		p2 = returnEdgePoint(e2);
		p3 = returnEdgePoint(e3);
		
		Triangle a;

		a.i = p1; a.j = p2; a.k = p3;
		aux.push_back(a);

		bool peta = false;
		int temp = pointCommonEdges(e1,e2);
		if (temp != -1)
		{
			a.i = p1; a.j = p2; a.k = temp;
			aux.push_back(a);
		}
		else peta = true;
		
		temp = pointCommonEdges(e1,e3);
		if (temp != -1)
		{
			a.i = p1; a.j = p3; a.k = temp;
			aux.push_back(a);
		}
		else peta = true;

		temp = pointCommonEdges(e2,e3);
		if (temp != -1)
		{
			a.i = p2; a.j = p3; a.k = temp;
			aux.push_back(a);
		}
		else peta = true;

		if (peta)
		{
			std::cout << "ERROR: calculateNewLod  -->  algun punt comú entre les edge es -1!\n";
			std::cin >> temp;
			exit(0);
		}
	}

	for (size_t i = 0; i < aux.size(); i++)
		triangles.push_back(aux[i]);

	computeDetails.push_back(H);
	lod++;
	renderPointer++;
}

unsigned int Mesh::returnEdgePoint(Edge e)
{
	EdgeMap::const_iterator temp = edgeMap.find(e);

	if (temp != edgeMap.end())
		return temp->second;

	unsigned int first = e.first;
	e.first = e.second;
	e.second = first;
		
	temp = edgeMap.find(e);
	if (temp != edgeMap.end())
		return temp->second;
	
	//el punt no existeix, de manera que l'hem de crear
	unsigned int p = createRandomPoint(e.first, e.second);

	edgeMap.insert(std::pair<Edge,unsigned int> (e,p));

	return p;
}

unsigned int Mesh::createRandomPoint(unsigned int p1, unsigned int p2)
{
	//alssada = punt_mig + rand(alssada)/H*lod
	
	float x,y,z;
	x = (float)(points[p1].x + points[p2].x)/(float)2;
	z = (float)(points[p1].z + points[p2].z)/(float)2;

	float a = 1;
	if (lod == 1) a = 3;

	y = (points[p1].y+points[p2].y)/2 + rand_value(a*(float)(fabs(points[p1].y - points[p2].y)))/((float)H*lod);

	addPoint(x,y,z);

	return points.size()-1;
}


void Mesh::getScene()
{
	Parser p(this);

	p.getScene();
}

void Mesh::getActualScene()
{
	Parser p(this);

	p.getActualScene();
}

void Mesh::reset()
{
	points.clear();
	triangles.clear();
	normals.clear();
	renderPointer = 0;
	lod = 1;
	H = 0.75;
	initial_triangles = 0;
	edgeMap.clear();
	computeDetails.clear();
}

/*------------------------------------------------------------
-----------------------OUT OF MESH CLASS----------------------
------------------------------------------------------------*/
int pointCommonEdges(const Edge e1, const Edge e2)
{
	if (e1.first == e2.first) return e1.first;
	if (e1.first == e2.second) return e1.first;
	if (e1.second == e2.first) return e1.second;
	if (e1.second == e2.second) return e1.second;

	return -1;
}

float rand_value(float range)
{
	return (float) (((float)rand() / (float)RAND_MAX)*2*range) - range;	//-range ...... range
}

Vector3 pointToVector(Point p)
{
	return Vector3(p.x, p.y, p.z);
}

Point vectorToPoint(Vector3 v)
{
	return Point(v.x, v.y, v.z);
}
