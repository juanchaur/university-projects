#ifndef SPLINE_H
#define SPLINE_H

#include <iostream>
#include <vector>
#include "framework.h"
#include "mesh.h"

class Spline
{
private:
	Points points;
	float length;
public:
	Spline();
	~Spline();

	//getters
	int getNumberOfPoints();
	float getLength();
	Vector3 getPoint(int i);
	Vector3 getInterpolatedPoint(float t);
	Vector3 getInterpolatedDerivade(float t, float width = 5);

	//setters
	void setLength(float f);

	//other methods
	void render(int quality = -1);
	void addPoint(Vector3 p);
};

class Splines
{
private:
	std::vector<Spline> splines;
	Points temp;
public:

	Splines();
	~Splines();
	//getters

	//setters

	//other methods
	Vector3* addPoint(Vector3 p);	//return the complemetary point if necessary
	void render(float quality = -1);
	Mesh* createMesh(float quality = 1, float width = 5);
};

#endif