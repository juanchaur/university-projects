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

// *****************************************
//Definimos la variable Pi

#define Pi 3.14159265358979323846 

// *****************************************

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
	x = (rand() / (double)RAND_MAX) * 2 * range - range; //value between -range and range
	y = (rand() / (double)RAND_MAX) * 2 * range - range; //value between -range and range
	z = (rand() / (double)RAND_MAX) * 2 * range - range; //value between -range and range
}
//metodo de la clase triangulo
Triangulos::Triangulos(){
 
	vertices[0].y = 30;
	vertices[0].z = 1;
	vertices[1].x = -20;
	vertices[1].y = -20;
	vertices[1].z = 1;
	vertices[2].x = 20;
	vertices[2].y = -20;
	vertices[2].z = 1;
}

Poligonos::Poligonos(){
	//Point vertices[6];
	vertices[0].x = 0;
	vertices[0].y = 30;
	vertices[0].z = 1;
	vertices[1].x = 20;
	vertices[1].y = 10;
	vertices[1].z = 1;
	vertices[2].x = 20;
	vertices[2].y = -10;
	vertices[2].z = 1;
	vertices[3].x = 0;
	vertices[3].y = -30;
	vertices[3].z = 1;
	vertices[4].x = -20;
	vertices[4].y = -10;
	vertices[4].z = 1;
	vertices[5].x = -20;
	vertices[5].y = 10;
	vertices[5].z = 1;

}




//*********************************
// Inicializa la Matrix a 0
Matrix33::Matrix33()
{
	memset(data,0, sizeof(float) * 9);
}
/*  Matrix Identidad 	
	  | 1 0 0 |
	  | 0 1 0 |
	  | 0 0 1 |        */

void Matrix33::setIdentity()
{
	data[0]=1; data[1]=0; data[2]=0;
	data[3]=0; data[4]=1; data[5]=0;
	data[6]=0; data[7]=0; data[8]=1;
}


/*  --------------------------- TO DO ----------------------------------
	multiply one matrix by the other and store the result in this one
    this matrix has to store the concatenation of both matrices       
	------------------------------------------------------------------  */
void Matrix33::multiply( const Matrix33& m )
{
	//Auxiliary variables & auxiliary matrix
	int i,j,k;
	Matrix33 auxiliaryMatrix = Matrix33(); //inicializamos la matriz a 0 para que no hayan posibles problemas
	//    Cjk = A ki * B ij                     
	for(k=0; k<3;k++)
	{
		for(j=0; j<3;j++)
		{            
    		for(i=0; i<3;i++)
			{
				auxiliaryMatrix.data[(j*3)+k] = auxiliaryMatrix.data[(j*3)+k] + (this->data[(j*3)+i]* m.data[(i*3)+k]);
/*  		       data[(j*3)+i]   data[(i*3)+k]
					rowns count    colums count
					 i ->              i| 
				  | a j k |        | B G M |    | d0 d1 d2 |
				  | z d f |   *    | E W O | =  | d3 d4 d5 |
				  | x k p |        | P A K |    | d6 d7 d8 |            */
			}
		}
	}
	// Store the result in the original matrix
    for(i=0;i<9;i++)
    this->data[i] = auxiliaryMatrix.data[i];
	

}

/*  --------------------------- TO DO ----------------------------------
		multiply the vector by the matrix
		vector should be changed to have the transform
		be aware of reusing the same container as input on the calculations
	------------------------------------------------------------------  */
void Matrix33::transform( Point& vector )
{	//Auxiliary vector. It is initialized to zero on xy-coordinates and 1 on z-coordinate to have homologous coordinates 
	 Point auxiliaryVector = Point(0,0,1);

    for(int j=0;j<3;j++)
	for(int i=0;i<3;i++)
	auxiliaryVector[j] = auxiliaryVector[j]+ (data[(j*3)+i]*vector[i]);
	
	
	vector[0]= auxiliaryVector.x;
	vector[1]= auxiliaryVector.y;
	vector[2]= auxiliaryVector.z;
}

//assign a matrix to perform a transform
void Matrix33::setTranslation(float x, float y)
{
	//set the matrix data to be a translation matrix
	data[0]=1.0f; data[1]=0.0f; data[2]=x;
	data[3]=0.0f; data[4]=1.0f; data[5]=y;
	data[6]=0.0f; data[7]=0.0f; data[8]=1.0f;
}
/* ---------------TO DO------------
	Translation:
		Set the vector
	-------------------------------- */
Point Matrix33::getTranslation()
{
	Point vector;

	vector.x = this->data[2];
    vector.y = this->data[5];
	return vector;
}

/* ---------------TO DO------------
	Rotation:
		set the matrix data to be a rotation matrix
		remember that the angle will be in DEGREES so convert it to radians
	-------------------------------- */
void Matrix33::setRotation(float angle)
{
	float angulo = (angle);
	float radian = angulo*(Pi/180);
	// radianes = grados x PI / 180 

    data[0]= cos(angulo); data[1]= -sin(angulo); data[2]= 0.0f;
	data[3]= sin(angulo); data[4]=  cos(angulo); data[5]= 0.0f;
	data[6]= 0.0f;        data[7]= 0.0f;         data[8]= 1.0f;


}



/* ---------------TO DO------------
	Scalation:
		set the matrix data to be a scale matrix
	-------------------------------- */
void Matrix33::setScale(float x, float y)
{
	
	data[0]=x;       data[1]=0.0f;      data[2]=0.0f;
	data[3]=0.0f;    data[4]=y;         data[5]=0.0f;
	data[6]=0.0f;    data[7]=0.0f;      data[8]=1.0f;
	
}
