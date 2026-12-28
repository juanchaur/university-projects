#include "framework.h"

#include <cmath> //for sqrt (square root) function

//**************************************
#ifdef WIN32
	#include <windows.h>
#else
	#include <sys/time.h>
#endif

long getTime()
{
	#ifdef WIN32
		return GetTickCount();
	#else
		struct timeval tv;
		gettimeofday(&tv,NULL);
		return (int)(tv.tv_sec*1000 + (tv.tv_usec / 1000));
	#endif
}

// **************************************

// constructor	
Point::Point()
{
	x = y = z = 0.0f;
}

Point::Point(float x, float y, float z)
{
	this->x = x;
	this->y = y;
	this->z = z;
}

void Point::Random(float range)
{
	//rand returns a value between 0 and RAND_MAX
	x = (float)(rand() / (double)RAND_MAX) * 2 * range - range; //value between -range and range
	y = (float)(rand() / (double)RAND_MAX) * 2 * range - range; //value between -range and range
	z = (float)(rand() / (double)RAND_MAX) * 2 * range - range; //value between -range and range
}

//***********************************

Line::Line(Point a, Point b)
{
	start = a;
	end = b;
}
// devuelve la longitud 
float Line::Lenght()
{
	//pitagoras
	return sqrt( (end.x - start.x) * (end.x - start.x) + (end.y - start.y) * (end.y - start.y) );
}

/* ***********************************************************************************************
									 ALGORITMO DE DDA
**************************************************************************************************
*/


//Funcion para el algotimo DDA que devuelve si un numero es negativo o positivo 
float Line::Signo(float numero) 
{
	if (numero >= 0)
	{
		return (1.0f);
	}
	else{
		return (-1.0f);
	}	
}

std::vector<Point> Line::CalculePointsUsingDDA()
{
	// (std)vector "Result" de puntos
	std::vector<Point> result;
	
	//DDA algorythm:
	
	//inicializamos las variables
	float dist, x, y;
	float dx, dy;

	//añadimos el primero punto en el vectot
	result.push_back(start);

	if(fabs(end.x-start.x) >= fabs(end.y-start.y) )
	{
		
		dist = fabs (end.x-start.x);
	}
	else{
			
			dist = fabs (end.y-start.y);
	}
	
	dx = (end.x-start.x) / dist;
	dy = (end.y-start.y) / dist;
	x = start.x + (Line::Signo(start.x)*0.5f);
	y = start.y + (Line::Signo(start.y)*0.5f);
	
	for(int i=0; i<=dist; i++)
	{
		result.push_back(Point(x,y,0.0f));
		x = x+dx;
		y = y+dy;
	}
	return result;
}



/* ***********************************************************************************************
									 ALGORITMO DE BRESENHAM
***************************************************************************************************/
std::vector<Point> Line::CalculePointsUsingBresenham()
{
	std::vector<Point> result;
	int x, y, dx, dy, auxCambio, signoY, errorY;
	//errorY es el error entre el redondeo de y's y su punto exacto
	bool m= false;// nos indica si la pendiente está o no en [0,1]
	signoY=1;
		
	if (fabs(end.y -start.y) > fabs(end.x -start.x))// cambiamos los puntos "x0->y0" y "x1->y1" 
	{	// "x0->y0" y "x1->y1" 
		auxCambio=start.x;
		start.x= start.y; 
		start.y=auxCambio;
		//"x1->y1"
		auxCambio=end.x; 
		end.x= end.y; 
		end.y=auxCambio;
		m= true;
	}
	if(start.x > end.x){
		// "x0->x1"
		auxCambio=start.x;  
		start.x= end.x;
		end.x=auxCambio;
		// "y0->y1"
		auxCambio=start.y;
		start.y= end.y;
		end.y=auxCambio;
	}
	dx= abs(end.x - start.x);
	dy= abs(end.y - start.y);
	errorY= dx/2.0;
	y= start.y;
	//Cambiamos el signo de la y para ver su sentido-> "sube" o "baja"
	if(start.y > end.y){signoY =-1;}
	// La longitud total de la linea que queremos dibujar ya la sabemos en relacion a xo y x1
	for (x = start.x; x <= end.x; x++) 
	{
		if (m== true){
			//al pasar los puntos a nuestro vector resultante, deshacemos el intercambio de coordenadas que hicimos antes
			result.push_back(Point(y,x,0.0f));
		} 
		else {
			result.push_back(Point(x,y,0.0f));
		}// Calculamos cual será la y siguiente. Pixel de al lado o pixel superior al lado
		errorY = errorY - dy;
            if (errorY < 0) {
                y = y + signoY;
                errorY = errorY + dx;
			}
       }
	return result;
}

/* ***********************************************************************************************
									 ALGORITMO DE CIRCULOS-BRESENHAM
**************************************************************************************************
*/
Circle::Circle()
{
	Point a=Point();
	Point b=Point();
	start=a;
	end=a;
}
Circle::Circle(Point a, Point b)
{
    start = a;
    end = b;                     
}


std::vector<Point> Circle::CalculePointsCircleUsingBresenham()
{
	 std::vector<Point> result;
    Line linea;
    linea.start = start;
    linea.end = end;
    float radio;
	radio= linea.Lenght();
     
    int x, y,ox,oy, v;
    x=0;
    y=radio;
    v=1-radio;
	//variables para aplicar un punto del octante original a los otros 7
	ox=start.x;
	oy=start.y;

	//Hacemos "x+ox" y "y+oy" para porder escoger cualquier punto como origen del circulo
	//Puntos para cubrir los ocho octantes de sin tener que hacer cada caso
	result.push_back( Point(x + ox, y + oy,0.0f));
	result.push_back( Point(-x + ox, y + oy,0.0f));
	result.push_back( Point(x + ox, -y + oy,0.0f));
   	result.push_back( Point(-x + ox, -y + oy,0.0f));
	result.push_back( Point(y + ox, x + oy,0.0f));
	result.push_back( Point(y + ox, -x + oy,0.0f));
	result.push_back( Point(-y + ox, x + oy,0.0f));
	result.push_back( Point(-y + ox, -x + oy,0.0f));
	
    while (y > x)
	{
        if ( v < 0) 
		{
            v=v+2*x+3;
            x++;
        }
        else 
		{
            v=v+2*(x-y)+5;
            x++;
            y--;
        }
		result.push_back( Point(x + ox, y + oy,0.0f));
		result.push_back( Point(-x + ox, y + oy,0.0f));
		result.push_back( Point(x + ox, -y + oy,0.0f));
   		result.push_back( Point(-x + ox, -y + oy,0.0f));
		result.push_back( Point(y + ox, x + oy,0.0f));
		result.push_back( Point(y + ox, -x + oy,0.0f));
		result.push_back( Point(-y + ox, x + oy,0.0f));
		result.push_back( Point(-y + ox, -x + oy,0.0f));

    }
    return result;
}

