#ifndef FRAMEWORK //macros to ensure the code is included once
#define FRAMEWORK

#ifdef WIN32 //under windows we need this file to make opengl work
	#include <windows.h>
#endif
#include <GL/glew.h>
#include <GL/glut.h> //including GLUT we include everything (opengl, glu and glut)

#include <vector>
#include <map>
#include <cmath>
#include <string>
#include <iostream>
#include <assert.h>

#define DEG2RAD 0.0174532925
#define SMALL_AMOUNT      1e-5
#define PI 3.141592653589

//My Point class
class Vector3
{
public:
	float x,y,z;

	Vector3();
	Vector3(float u, float v);
	Vector3(float x, float y, float z);

	
//*****
	Vector3(float x, float y, float z, float u, float v);
	typedef std::pair<float, float> UVCoordinates;
	UVCoordinates uCoordinates;

//*****

	double length();
	double length() const;

	void set(float x, float y, float z) { this->x = x; this->y = y; this->z = z; }
	void setUVCoordinates(float u, float v){this->uCoordinates.first = u; this->uCoordinates.second = v; }

	void normalize();
	void random(float range);
	float distance(const Vector3& v);

	Vector3 cross( const Vector3& v );
	float dot( const Vector3& v );

	void print();
	void render();
};

//Matrix44 class
class Matrix44
{
	public:

		//This matrix works in 
		union { //allows to access the same var using different ways
			float M[4][4]; //[row][column]
			float m[16];
		};

		Matrix44();
		Matrix44(const float* v);

		void clear();
		void setIdentity();
		void transpose();

		bool inverse();

		void matrixToDoubleArray(double*);

		Matrix44 getRotationMatrix();

		//rotate only
		Vector3 rotateVector( const Vector3& v);

		//traslate using world coordinates
		void traslate(float x, float y, float z);
		void rotate( float angle_in_rad, const Vector3& axis  );
		void traslateLocal(float x, float y, float z);
		void rotateLocal( float angle_in_rad, const Vector3& axis  );

		//create a transformation matrix from scratch
		void setTranslation(float x, float y, float z);
		void setRotation( float angle_in_rad, const Vector3& axis );

		Matrix44 operator * (const Matrix44& matrix) const;
};

//Operators, they are our friends
//Matrix44 operator * ( const Matrix44& a, const Matrix44& b );
Vector3 operator * (const Matrix44& matrix, const Vector3& v);
Vector3 operator + (const Vector3& a, const Vector3& b);
Vector3 operator - (const Vector3& a, const Vector3& b);
Vector3 operator * (const Vector3& a, float v);
Vector3 operator / (const Vector3& a, float v);
bool operator == (const Vector3& a, const Vector3& b);

//General functions **************
long getTime();


class Point
{
public:
	Point();
	Point(float x, float y);
	
	union
	{
		struct {float x, y;};
		struct{ float v[2]; };
	};

	friend Point operator+(const Point& p0, const Point& p1);
	friend Point operator-(const Point& p0, const Point& p1);
	friend Point operator*(const Point& p0, float f);
	Point& operator=(const Point& p);

};
bool operator == (const Point& p1, const Point& p2);

class circle 
{ 
public:
	Point centre;
	float radius;
};


class Edge
{
public:
	union
	{
		struct { unsigned int a, b; };
		struct { unsigned int v[2]; };
	};
	
	bool equal (Edge e)
	{
		if (this->a == e.a && this->b == e.b)
			return true;
		if (this->b == e.a && this->a == e.b)
			return true;
		return false;
	}
};

class Triangle
{
public:
	Triangle();
	Triangle (unsigned int a, unsigned int b, unsigned int c);
	~Triangle();

	circle Circle;
	union
	{
		struct { unsigned int i,j,k; };
		struct { unsigned int  v[3]; };
	};

	void printTriangle()
	{
		std::cout << "i: " << i << "  j: " << j << "   k: " << k << std::endl;
	}

	unsigned int triangleParent;
};

float distance (const Vector3 p1, const Vector3 p2);
float plane_distance (const Vector3 p1, const Vector3 p2);

std::string intToStr(int number);


typedef std::vector<Triangle> Triangles;
typedef std::vector<Vector3> Points;
typedef std::vector<Vector3> Normals;

#endif