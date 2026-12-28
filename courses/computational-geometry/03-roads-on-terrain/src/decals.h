#ifndef DECALS_H
#define DECALS_H

#include "mesh.h"
#include "camera.h"

std::vector<unsigned int> getColisionTrianglesAproximation(Mesh* curve, Mesh* terrain, unsigned int triangle);


//-------- Para Test de Interseccion con segmentos ---------
class Segmento
{
public:

	Vector3 pInicio;
	Vector3 pFinal;
	Segmento();
	Segmento (const Vector3& , const Vector3& );
	bool Intersects(const Segmento& , Vector3&);
	bool IntersectsPlane(Vector3&,Vector3&, float, Vector3&);
	bool intersectsTriangle(Mesh* mesh, unsigned int triangle, Vector3& intersectionPoint);
	float getAngleWithX();
	float getLenght();
	void render();
};

bool TestInterseccion(Vector3& p0, Vector3& p1, Vector3& p2, Vector3& p3,  Vector3& pIntersects);
bool TestInterseccion_2(Segmento& segmento1, Segmento& segmento2,  Vector3& pIntersects);
void interpolatedPoint(Vector3, Vector3, Vector3&);

int segmentAgaintsTriangle(Mesh* m1, unsigned int t1, Vector3 p1, Vector3 p2, Vector3 * pIntersects1, Vector3 * pIntersects2);

std::vector<Vector3> triangleAgainstTriangle(Mesh* terrain, Mesh* curve, unsigned int triangle1, unsigned int triangle2);

Mesh* meshAgainstMesh(Mesh* terrain, Mesh* curve);

bool pointInsideTriangle2D(Mesh*, unsigned int, Vector3);

float getAreaTriangle(Vector3, Vector3, Vector3);

std::vector<Triangle> triangulatePoints(std::vector<Vector3> points);

float distanceFromCamera(Camera * camera,Vector3 p);

//***
void changeUVCoordinates(Mesh* curve, unsigned int triangle2, std::vector<Vector3> &points);
#endif