#ifndef MESH_H
#define MESH_H

#include <vector>
#include "framework.h"
#include <map>
#include "texture.h"


typedef std::vector<Triangle> Triangles;
typedef std::vector<Point> Points;
typedef std::vector<Vector3> Normals;
typedef std::pair<unsigned int, unsigned int> Edge;
typedef std::map<Edge, unsigned int> EdgeMap;

class Mesh
{
private:
	int initial_triangles;	//the triangles when mesh is loaded
	Triangles triangles;
	Points points;
	Normals normals;	//normals of each triangle
	int lod; //level of detail
	int renderPointer;	//to know witch lod use to render
	EdgeMap edgeMap;	//when compute an edge to know if it has a half point to use
	float H;	//H value to compute the next LOD
	std::vector<float> computeDetails;	//to know witch value is used in each iteration

public:

	Mesh();
	~Mesh();

	//getters
	Triangle getTriangle(int i);
	unsigned int getNumberOfTriangles();
	int getLod();
	double getNumberOfTrianglesWithLod(int lod);
	Vector3 getNormal(int n);
	float getH();
	int getInitialTriangles();
	int getRenderPointer();
	unsigned int getNumberOfPoints();
	Point getPoint(unsigned int p);
	Triangle getTriangle(unsigned int t);
	float getDetail(int i);
	int getDetailSize();


	//setters
	void setH(float h);
	void setInitialTriangles(int tri);
	void increaseRenderPointer();
	void decreaseRenderPointer();

	//other methods
	void load(Point p1, Point p2, Point p3, Point p4);
	void loadUsingParser(const std::string file);
	void addTriangle(unsigned int a, unsigned int b, unsigned int c);
	void addPoint(float X, float Y, float Z);
	void computeNormals();
	void render(bool strip = false, bool normal = false);
	void calculateNewLod();
	unsigned int returnEdgePoint(Edge e);
	unsigned int createRandomPoint(unsigned int p1, unsigned int p2);
	void getScene();
	void getActualScene();
	void reset();
};

int pointCommonEdges(const Edge e1, const Edge e2);

float rand_value(float range);

Vector3 pointToVector(Point p);
Point vectorToPoint(Vector3 v);

Point getMiddleTriangle(int t);
#endif