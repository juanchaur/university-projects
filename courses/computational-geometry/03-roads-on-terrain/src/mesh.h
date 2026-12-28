#ifndef MESH_H
#define MESH_H

#include <vector>
#include "framework.h"
#include <map>


class Mesh
{
private:
	int initial_triangles;	//the triangles when mesh is loaded
	Triangles triangles;
	Points points;
	Normals normals;	//normals of each triangle

public:

	Mesh();
	~Mesh();
	Matrix44 model; //Es necesaria para el shader
	
	float delta_x, delta_z;

	//getters
	Triangle getTriangle(int i);
	unsigned int getNumberOfTriangles();
	double getNumberOfTrianglesWithLod(int lod);
	Vector3 getNormal(int n);
	int getInitialTriangles();
	unsigned int getNumberOfPoints();
	Vector3 getPoint(unsigned int p);
	Triangle getTriangle(unsigned int t);

	//setters
	void setInitialTriangles(int tri);
	void setPoint(unsigned int, Vector3);

	//other methods
	void loadUsingParser(const std::string file);
	void addTriangle(unsigned int a, unsigned int b, unsigned int c);
	void addTriangle(Triangle t);
	void addPoint(float X, float Y, float Z);
	void computeNormals();
	void render(bool strip = false, bool curva = false);
	void renderTriangle(int tri);
	//void Mesh::render_road(Mesh*, Mesh*);
	void addPoint(Vector3 p);
	void render_road(bool strip = false);
	void clear();
	void elevateMesh(float delta);
	//---
	void interpolateCoords(Triangle, Vector3&);
};

float rand_value(float range);

Vector3 getMiddleTriangle(int t);
#endif