#ifndef FRAMEWORK //macros to ensure the code is included once
#define FRAMEWORK

#include <vector>

//My Point class
class Point
{
public:
	//atributos del objeto en la clase
	float x,y,z;
	
	// Metodos para la clase point
	Point();
	Point(float x, float y, float z);

	void Random(float range);
};


//Line class
class Line
{
public:
	//atributos del objeto en la clase
	Point start;
	Point end;
	
	// Metodos para la clase line
	Line() {}
	Line(Point a, Point b);
	float Lenght();

	// para ver su signo
	float Signo(float numero);

	//nombre clase::metodo
	std::vector<Point> CalculePointsUsingBresenham();
	std::vector<Point> CalculePointsUsingDDA();
};

//Circle class
class Circle
{
public:
	Point start;
	Point end;

	Circle();
	Circle(Point a, Point b);
	std::vector<Point> Circle::CalculePointsCircleUsingBresenham();

};

//General functions **************
long getTime();

#endif