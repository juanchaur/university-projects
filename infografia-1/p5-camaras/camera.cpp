#include "camera.h"

#ifdef WIN32 //under windows we need this file to make opengl work
	#include <windows.h>
#endif
#include <GL/glut.h> //including GLUT we include everything (opengl, glu and glut)
//solo la agrego para ciertas comprobaciones
#include <iostream> //to output
#define Pi 3.14159265358979323846

void Camera::setProperties(float fov, float aspect, float near_plane, float far_plane)
{
	this->fov = fov;
	this->aspect = aspect;
	this->near_plane = near_plane;
	this->far_plane = far_plane;

	//update projection
	updateProjectionMatrix();
}

void Camera::lookAt(const Vector3& eye, const Vector3& center, const Vector3& up)
{
	this->eye = eye;
	this->center = center;
	this->up = up;

	updateViewMatrix();
}

/* ***************************************************************************************************************
		TO DO:
    REPLACE THIS CODE WITH YOUR OWN CODE
	Code in Opengl that creates the matrix and uploads it to opengl

   *************************************************************************************************************** */
void Camera::updateViewMatrix()
{
	//...
	//We set the matrizVista as identity
	view_matrix.setIdentity();
	//We initialize the vectors which store the position and orientation camera (as the slides say)
	Vector3 F,U,S;
	F = Camera::center - Camera::eye;	//We calculate the front-vector.
	F = F/F.length();					//We normalize the front-vector.
	U = Camera::up/Camera::up.length();	//We normalize the Up-vector.
	S = F.cross(U);						//We create the Side-vector using the Cross Product (producto vectorial)
	S = S/S.length();					//We normalize the Side-vector.
	U = S.cross(F);						//We calculate an Up-vector that is ortonorla to F-vector and S-vector

	//Now we create our own ViewMatrix
	/*		| Sx  Sy  Sz  0 |
			| Ux  Uy  Uz  0 |
			|-Fx -Fy -Fz  0 |
			|  0   0   0  1 |  */
	view_matrix.m[0] = S.x;
    view_matrix.m[4] = S.y;
    view_matrix.m[8] = S.z;

    view_matrix.m[1] = U.x;
    view_matrix.m[5] = U.y;
    view_matrix.m[9] = U.z;

    view_matrix.m[2] = -F.x;
    view_matrix.m[6] = -F.y;
    view_matrix.m[10]= -F.z;
	//We multiply the matrix by a matrix which does has the inverse traslation of the eye-point
	Matrix44 T;								//First we create a T44-Matrix
    T.setIdentity();						//We initialize the T44-Matrix to the Identity
    T.setTranslation(-eye.x,-eye.y,-eye.z); // We set the inverse traslation of the eye-point to de T44-Matrix
    view_matrix = T* view_matrix;			//Finaly we multiply the viewMatrix by the T44-Matrix so that the whole system stands as if seen from the eye-position 
/* ----Comprobaciones del producto vectorial
Área : el producto vectorial se utiliza para calcular el área del paralelogramo determinado por los vectores
Ejemplo: | (2, 5) x (3, 2)| = | 2 . 2 - 5 . 3| = | 4 - 15| = | - 11| = 11. 
	Vector3 juan= Vector3();
	juan.x = 2.0;
	juan.y=5.0;
	juan.z=0.0;
	Vector3 dani= Vector3();
	dani.x = 3.0;
	dani.y=2.0;
	dani.z=0.0;
	Vector3 result= Vector3();
	result = juan.cross(dani);
	std::cout << " JUAN X: " << juan.x << " JUAN Y:"<< juan.y << " JUAN Z:" << juan.z << "\n" << std::endl;
	std::cout << " DANI X: " << dani.x << " DANI Y:"<< dani.y << " DANI Z:" << dani.z << "\n" << std::endl;
	std::cout << " result X: " << result.x << " result Y:"<< result.y << " result Z:" << result.z << "\n" << std::endl;
*/
	


	

//-----------------------------------------------------------------------------------------------------
	//Opengl Equivalent code, MUST BE REMOVED:

	//We activate the matrix we want to work: modelview
	glMatrixMode(GL_MODELVIEW);
	//We set it as identity
	glLoadIdentity();
	//We find the look at matrix
	gluLookAt( eye.x, eye.y, eye.z, center.x, center.y, center.z, up.x, up.y, up.z);
	//We get the matrix and store it in our app
	glGetFloatv(GL_MODELVIEW_MATRIX, view_matrix.m );

}


/* ***************************************************************************************************************
		TO DO:

	Create a projection matrix
	REPLACE THIS CODE WITH YOUR OWN CODE
	Update the projection_matrix using the fov,aspect,near_plane and far_plane

   *************************************************************************************************************** */
void Camera::updateProjectionMatrix()
{
	
	//....
	//Variable f
	float anguloFov = ((Camera::fov * Pi)/180);
	float f =(1/(tan(anguloFov/2)));
	//Limpiamos la matrix de proyeccion
	projection_matrix.clear();
	/*
		|f/aspect  0            0                      0 |
		|0         f            0                      0 |
		|0         0   (far+near)/(near-far)          -1 |
		|0         0  2(far*near)/(near-far)           1 |
	
	*/
	projection_matrix.m[0] = f/Camera::aspect;
    projection_matrix.m[5] = f;
    projection_matrix.m[10] = ((far_plane + near_plane)/(near_plane - far_plane));
    projection_matrix.m[14] = (2*(far_plane * near_plane)/(near_plane - far_plane));
    projection_matrix.m[11] = -1;
    projection_matrix.m[15] = 1;



//----------------------------------------------------------------------------------------------------------------------------------
	//Opengl Equivalent code, MUST BE REMOVED:

	//We activate the matrix we want to work: modelview
	glMatrixMode(GL_PROJECTION);
	//We set it as identity
	glLoadIdentity();
	//We find the look at matrix
	gluPerspective(fov, aspect, near_plane, far_plane);
	//We get the matrix and store it in our app
	glGetFloatv(GL_PROJECTION_MATRIX, projection_matrix.m );
	glMatrixMode(GL_MODELVIEW); //replace 
}
