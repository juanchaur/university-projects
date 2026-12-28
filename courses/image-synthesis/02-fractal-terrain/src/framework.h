#ifndef FRAMEWORK //macros to ensure the code is included once
#define FRAMEWORK

#ifdef WIN32 //under windows we need this file to make opengl work
	#include <windows.h>
#endif
#include <GL/glew.h>
#include <GL/glut.h> //including GLUT we include everything (opengl, glu and glut)

#include <vector>
#include <cmath>
//#include "includes.h"


#include <string>

#define DEG2RAD 0.0174532925


//My Point class
class Vector3
{
public:
	float x,y,z;

	Vector3();
	Vector3(float x, float y, float z);

	double length();
	double length() const;

	void set(float x, float y, float z) { this->x = x; this->y = y; this->z = z; }

	void normalize();
	void random(float range);
	float distance(const Vector3& v);

	Vector3 cross( const Vector3& v );
	float dot( const Vector3& v );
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

//General functions **************
long getTime();



// global includes
#include <GL/glut.h>
#include <cmath>

class Point
{
public:
	Point();
	Point (float X, float Y, float Z);

	union
	{
		struct {float x, y, z;};
		struct{ float v[3]; };
	};

	friend Point operator+(const Point& p0, const Point& p1);
	friend Point operator-(const Point& p0, const Point& p1);
	friend Point operator*(const Point& p0, float f);
	friend Point operator/(const Point& p0, float f);
	Point& operator=(const Point& p);
};

class Triangle
{
public:
	Triangle();
	Triangle (unsigned int a, unsigned int b, unsigned int c);
	~Triangle();
	union
	{
		struct { unsigned int i, j, k;};
		struct{ unsigned int v[3]; };
	};
};

float distance (const Point p1, const Point p2);
float plane_distance (const Point p1, const Point p2);

std::string intToStr(int number);

#endif