#include "decals.h"
#include <iostream> //to output
#define SMALL_AMOUNT      1e-5

//--------USANDO DELANAUY
//std::vector<Triangle> useDelaunay(std::vector<Vector3> points)

#include <list>


//------------------------------------------

std::vector<unsigned int> getColisionTrianglesAproximation(Mesh* curve, Mesh* terrain, unsigned int triangle)
{
	Vector3 cPoints[3];
	Vector3 tPoints[3];

	for (int i = 0; i < 3; i++)
		cPoints[i] = curve->getPoint(curve->getTriangle(triangle).v[i]);


	std::vector<unsigned int> temp;

	float max_x = max (cPoints[0].x, max(cPoints[1].x, cPoints[2].x));
	float min_x = min (cPoints[0].x, min(cPoints[1].x, cPoints[2].x));

	float max_z = max (cPoints[0].z, max(cPoints[1].z, cPoints[2].z));
	float min_z = min (cPoints[0].z, min(cPoints[1].z, cPoints[2].z));

	max_x += 10;
	min_x -= 10;
	max_z += 10;
	min_z -= 10;

	for (unsigned int i = 0; i < terrain->getNumberOfTriangles(); i++)
	{
		for (int j = 0; j < 3; j++)
			tPoints[j] = terrain->getPoint(terrain->getTriangle(i).v[j]);

		bool colisio = false;

		for (int j = 0; j < 3 && !colisio; j++)
			if (max_x >= tPoints[j].x && min_x <= tPoints[j].x && max_z >= tPoints[j].z && min_z <= tPoints[j].z)
				colisio = true;

		if (colisio)
			temp.push_back(i);
		if (!colisio)
               {
                       float pmax_x = max (tPoints[0].x, max(tPoints[1].x, tPoints[2].x));
                       float pmin_x = min (tPoints[0].x, min(tPoints[1].x, tPoints[2].x));

                       float pmax_z = max (tPoints[0].z, max(tPoints[1].z, tPoints[2].z));
                       float pmin_z = min (tPoints[0].z, min(tPoints[1].z, tPoints[2].z));


                       for (int j = 0; j < 3 && !colisio; j++)
                       {
                               if (pmax_x >= cPoints[j].x && pmin_x <= cPoints[j].x && pmax_z >= cPoints[j].z && pmin_z <= cPoints[j].z)
                                       colisio = true;
                       }
               }
	}

	return temp;
}


//------ Clase Segmento------
/*
Como vimos en clase:
(x,y) = po + lamba(vectorDirector) Entonces tenemos las dos ecuaciones de nuestras dos rectas dadas por sus respectivos 2 puntos. Las igualamos en el mismo punto (x,y)
obteniendo:
(x0, y0) + LambaA(x1-x0, y1-y0) = (x2,y2) + LambdaB(x3-x2, y3-y2)
Tener en cuenta los diferentes casos:
	Si el denomnador de lambda es 0-->Son rectas paralelas
	Si el denominador y numerado de lamda son 0--> son rectas coincidentes
Aizlamos para saber las Lambdas. Y sustituyendo el valor encontrado encontramos el punto de interseccion.
*/
Segmento::Segmento(){}

Segmento::Segmento(const Vector3& p0, const Vector3& p1):
pInicio(p0), pFinal(p1)
{
}
//Pasamos el segmento dos y el punto donde guardaremos el punto de interseccion
bool Segmento::Intersects(const Segmento& segmento2 , Vector3& pIntersects)
{
		float numeradorLamba_A, numeradorLamba_B; 
		float denominador, LambdaA, LambdaB;

		denominador = ((segmento2.pFinal.z - segmento2.pInicio.z)*(pFinal.x - pInicio.x)) - ((segmento2.pFinal.x - segmento2.pInicio.x)*(pFinal.z - pInicio.z));
        numeradorLamba_A = ((segmento2.pFinal.x - segmento2.pInicio.x)*(pInicio.z - segmento2.pInicio.z)) -  ((segmento2.pFinal.z - segmento2.pInicio.z)*(pInicio.x - segmento2.pInicio.x));
        numeradorLamba_B = ((pFinal.x - pInicio.x)*(pInicio.z - segmento2.pInicio.z)) - ((pFinal.z - pInicio.z)*(pInicio.x - segmento2.pInicio.x));

		if(denominador == 0.0f) return false;

        LambdaA = numeradorLamba_A / denominador;
        LambdaB = numeradorLamba_B / denominador;

		//Si las lambdas de las dos lineas caen entre 0 y uno quiere decir que hay punto de interseccion
        if(LambdaA >= 0.0f && LambdaA <= 1.0f && LambdaB >= 0.0f && LambdaB <= 1.0f)
        {
            // Para saber el punto de interseccion sustituimos el valor de lambda en las ecuaciones parametricas
            pIntersects.x = pInicio.x + LambdaA*(pFinal.x - pInicio.x);
            pIntersects.z = pInicio.z + LambdaA*(pFinal.z - pInicio.z);

			//interpolem la alçada del punt
			interpolatedPoint(segmento2.pInicio, segmento2.pFinal, pIntersects);

            return true;
		}
		return false;   
}

bool Segmento::IntersectsPlane(Vector3& normal, Vector3& pPlano, float d, Vector3& intersectionPoint)
{
	//Reuilizando la practica de Ray Tracing de Imagen
	Vector3 direccionSegmento = pFinal - pInicio; 
	Vector3 direccionPlano_Segmento = pInicio - pPlano;
	if(normal.dot(direccionSegmento) == 0) return false;
	
	float D = normal.dot(pInicio);
	float N = -normal.dot(direccionSegmento);
	float t_hit = (D + d) / N;

	if(t_hit < SMALL_AMOUNT) return false;
	intersectionPoint =pInicio + Vector3( t_hit*direccionSegmento.x,t_hit*direccionSegmento.y, t_hit*direccionSegmento.z);
	return true;
}

//Siguiendo apuntes clase
bool Segmento::intersectsTriangle(Mesh* mesh, unsigned int triangle, Vector3& intersectionPoint)
{
	Vector3 points[3];
	Vector3 temp;

	for (int i = 0; i < 3; i++)
		points[i] = mesh->getPoint(mesh->getTriangle(triangle).v[i]);

	Vector3 ab = points[1]-points[0], ac = points[2]-points[0];
	ab.normalize();
	ac.normalize();

	Vector3 normalPlane = ab.cross(ac), pointPlane = points[0];

	normalPlane.normalize();

	float dPlane = -(pointPlane.x*normalPlane.x + pointPlane.y*normalPlane.y + pointPlane.z*normalPlane.z);

	if (IntersectsPlane(normalPlane, pointPlane, dPlane, temp))
		if (pointInsideTriangle2D(mesh, triangle, temp))
		{
			intersectionPoint = temp;
			return true;
		}
	return false;
}

float Segmento::getAngleWithX()
{
	float angle = 0;

	Vector3 dir = pFinal-pInicio;
	dir.y = 0;

	dir.normalize();

	Vector3 X(1, 0, 0);
	X.normalize();

	float cos = dir.dot(X);

	angle = acos(cos);

	if (dir.z < 0) return -angle;
	return angle;
}

float Segmento::getLenght()
{
	Vector3 dir = pFinal - pInicio;
	return dir.length();
}

void Segmento::render()
{
	glBegin(GL_LINES);
	glVertex3f(pInicio.x, pInicio.y, pInicio.z);
	glVertex3f(pFinal.x, pFinal.y, pFinal.z);
	glEnd();
}


//Pasamos los 4 y el punto donde se guardara el punto de interseccion
bool TestInterseccion(Vector3& p0, Vector3& p1, Vector3& p2, Vector3& p3,  Vector3& pIntersects)
{
    Segmento segmento1(p0, p1);
    Segmento segmento2(p2, p3);
    //Vector3 interseccion;

	bool intersecta = segmento1.Intersects(segmento2, pIntersects);
	//intersecta? (std::cout << " Intersecta (" << pIntersects.x << ","<< pIntersects.y << std::endl) : (std::cout << "No interecta" << std::endl);
	return intersecta;
}

bool TestInterseccion_2(Segmento& segmento1, Segmento& segmento2,  Vector3& pIntersects)
{
    //Vector3 interseccion;
	bool intersecta = segmento1.Intersects(segmento2, pIntersects);
	//intersecta? (std::cout << " Intersecta (" << pIntersects.x << ","<< pIntersects.y << std::endl) : (std::cout << "No interecta" << std::endl);
	return intersecta;
}


int segmentAgaintsTriangle(Mesh* m1, unsigned int t1, Vector3 p1, Vector3 p2, Vector3 * pIntersects1, Vector3 * pIntersects2)
{
	Vector3 points[3];
	for (int i = 0; i < 3; i++)
		points[i] = m1->getPoint(m1->getTriangle(t1).v[i]);

	Vector3 temp;
	int colisions = 0;

	Segmento s(p1, p2);
	Segmento sTemp(points[0], points[1]);

	for (int i = 0; i < 3; i++)
	{
		if (i == 1 )
			sTemp.pFinal = points[2];
		else if (i == 2)
			sTemp.pInicio = points[1];

		if (s.Intersects(sTemp, temp))
		{
			colisions++;
			if (colisions == 1)
			{
				*pIntersects1 = temp;
			}
			else if (colisions == 2)
			{
				*pIntersects2 = temp;
				return 2;
			}
		}
	}


	return colisions;
}

std::vector<Vector3> triangleAgainstTriangle(Mesh* terrain, Mesh* curve, unsigned int triangle1, unsigned int triangle2)
{
	std::vector<Vector3> temp;
	Triangle t = curve->getTriangle(triangle2);
	for (int i = 0; i < 3; i++)
	{
		Vector3 point = curve->getPoint(curve->getTriangle(triangle2).v[i]);
		if (pointInsideTriangle2D(terrain, triangle1, point))
		{
			Segmento s(Vector3 (point.x, 1000, point.z), Vector3(point.x, -1000, point.z));
			if (s.intersectsTriangle(terrain, triangle1, point))
				temp.push_back(point);
			else
			{
				std::cout << "Error: point no inside\n";
				std::cin >> i;
				exit(0);
			}
		}
	}

	for (int i = 0; i < 3; i++)
	{
		Vector3 point = terrain->getPoint(terrain->getTriangle(triangle1).v[i]);
		if (pointInsideTriangle2D(curve, triangle2, point))
			temp.push_back(point);
	}

	Vector3 p1 = curve->getPoint(t.i), p2 = curve->getPoint(t.j);
	for (int i = 0; i < 3; i++)
	{
		Vector3 temp1, temp2;

		if (i == 1)
		{
			p2 = curve->getPoint(t.k);
		} else if (i == 2)
		{
			p1 = curve->getPoint(t.j);
		}

		int colisions = segmentAgaintsTriangle(terrain, triangle1, p1, p2, &temp1, &temp2);
		if (colisions > 0)
		{
			temp.push_back(temp1);
			if (colisions == 2)
				temp.push_back(temp2);
			if (colisions > 2)
			{
				std::cout << "ERROR: triangleAgaintsTriangle --> Colisions: " << colisions;
				std::cin >> colisions;
				exit(0);
			}
		}
	}
	return temp;
}
//Para saber las coordenadas de textura dado un triangulo y un punto.
void changeUVCoordinates(Mesh* curve, unsigned int triangle, std::vector<Vector3> &points)
{
	Triangle t = curve->getTriangle(triangle);
	for(int i=0; i < points.size(); i++)
	{
		curve->interpolateCoords(t,points[i]);
	}
}

Mesh* meshAgainstMesh(Mesh* terrain, Mesh* curve)
{
	Mesh* tMesh = new Mesh();

	int totalTriangles = 0; 

	for (int i = 0; i < curve->getNumberOfTriangles(); i++)
	{
		std::vector<unsigned int> tTriangles = getColisionTrianglesAproximation(curve, terrain, i);
		std::vector<Vector3> tPoints;

		// a tTriangles tenim una primera aproximació dels triangles que hem de mirar

		//per cada triangle:
		for (int j = 0; j < tTriangles.size(); j++)
		{
			//tots els punts amb els que s'ha de triangular
			tPoints = triangleAgainstTriangle(terrain, curve, tTriangles[j], i);
			
			std::vector<Triangle> temp;
			
			if (tPoints.size() >= 3)
			{
				temp = triangulatePoints(tPoints);
				if (temp.size() == 0)
					std::cout <<"ccacacaac";
			}
		
			totalTriangles += temp.size();

			int begin = tMesh->getNumberOfPoints();	//a partir de quan s'ha de començar a copiar

			for (int z = 0; z < tPoints.size(); z++)	//afegim tots els punts a la mesh
			{
				tMesh->addPoint(tPoints[z].x, tPoints[z].y, tPoints[z].z);
			}

			for (int z = 0; z < temp.size(); z++)	//afegim tots els triangles a la nostra mesh
			{
				Triangle t = temp[z];
				t.i += begin;
				t.j += begin;
				t.k += begin;
				t.triangleParent = i;
				for (int a = 0; a < 3; a++)
				{
					if (t.v[a] > tMesh->getNumberOfPoints())
						std:: cin >> a;
					//A cada punto de la intersección, le asignamos sus nuevas coordenadas de textura.
					Vector3 p = tPoints[t.v[a] - begin];
					curve->interpolateCoords(curve->getTriangle(i),p);
					tMesh->setPoint(t.v[a], p);
				}
				tMesh->addTriangle(t);
			}



			tPoints.clear();
		}

	}

	tMesh->setInitialTriangles(tMesh->getNumberOfTriangles());
	std::cout << "Total de triangles amb els que intersecciona: " << totalTriangles << std::endl;
	return tMesh;
}


bool pointInsideTriangle2D(Mesh* mesh, unsigned int triangle, Vector3 point)
{
	Vector3 pts[3];

	for (int i = 0; i < 3; i++)
		pts[i] = mesh->getPoint(mesh->getTriangle(triangle).v[i]);

	float area = 0;

	area = getAreaTriangle(pts[0], pts[1], pts[2]);

	area -= getAreaTriangle(point, pts[0], pts[1]);
	area -= getAreaTriangle(point, pts[2], pts[1]);
	area -= getAreaTriangle(point, pts[0], pts[2]);

	if (area > -SMALL_AMOUNT && area < SMALL_AMOUNT)
		return true;
	return false;
}

float getAreaTriangle(Vector3 a, Vector3 b, Vector3 c)
{
	return fabs(a.x*b.z+b.x*c.z+c.x*a.z-a.x*c.z-c.x*b.z-b.x*a.z)/2;
}

std::vector<Triangle> triangulatePoints(std::vector<Vector3> points)
{
	std::vector<Triangle> triangles;

	typedef std::pair<float, unsigned int> Angle;
	typedef std::list<Angle> Angles;

	Angles angles;

	int inici = 0;

	for (int i = 0; i < points.size(); i++)
		if (points[inici].z > points[i].z)
		{
			inici = i;
		}


	for (int i = 0; i < points.size(); i++)
	{
		if (i != inici)
		{
			Segmento s(points[inici], points[i]);
			Angle a;
			a.second = i;
			float angle = s.getAngleWithX();
			a.first = angle;

			angles.push_back(a);
		}
	}

	std::vector<int> sortPoints;

	Angles::iterator bestAngle = angles.begin();

	while (angles.size() > 0)
	{
		//busquem el millor element
		for (Angles::iterator it = angles.begin(); it != angles.end(); it++)
		{
			if (bestAngle->first > it->first)
				bestAngle = it;
		}
		
		sortPoints.push_back(bestAngle->second);
		angles.erase(bestAngle);
		if (angles.size() > 0)
			bestAngle = angles.begin();
	}

	for (int i = 0; i < sortPoints.size() - 1; i++)
		triangles.push_back(Triangle(inici, sortPoints[i], sortPoints[i+1]));

	return triangles;
}

void interpolatedPoint(Vector3 a, Vector3 b, Vector3 &c)
{
	// Interpolem per trobar la y
			Vector3 inici = a;
			Vector3 final = b;
			Vector3 inters = c;

			inici.y = 0;
			final.y = 0;
			inters.y = 0;

			float total = (inters - inici).length()/(final-inici).length();

			c.y = a.y * (1.0 - total) + b.y * total;
}

float distanceFromCamera(Camera * camera,Vector3 p)
{
	return (camera->eye - p).length();
}