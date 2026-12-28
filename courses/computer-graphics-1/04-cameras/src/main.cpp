// Practica 4 Infografia I by Javi Agenjo. 2008

//includes
#ifdef WIN32 //under windows we need this file to make opengl work
	#include <windows.h>
#endif
#include <GL/glut.h> //including GLUT we include everything (opengl, glu and glut)

#include "framework.h"
#include "mesh.h"
#include "camera.h"

#include <iostream> //to output

//window size
#define WINDOW_WIDTH 500
#define WINDOW_HEIGHT 500

//Global vars
Matrix44 model; //one per object
Mesh* object;	//one per topology
Camera camera;	//one per viewport
Camera camera2;

// *********************************

void init(void)
{
	//OpenGL flags
	glDisable( GL_CULL_FACE );
	glEnable( GL_DEPTH_TEST );

	//Set the Camera
	camera.lookAt( Vector3(0,100,200), Vector3(0,0,0), Vector3(0,1,0) );
	camera.setProperties( 45, WINDOW_WIDTH / (float)WINDOW_HEIGHT, 0.01, 10000 );
	
	//---------------------------nuevo
	//Set the Camera2 
	camera2.lookAt( Vector3(0,2500,1), Vector3(0,0,0), Vector3(0,1,0) );
	camera2.setProperties( 45, WINDOW_WIDTH / (float)WINDOW_HEIGHT, 0.01, 10000 );
	
	//-------------------------------------

	//create and object in the scene
	object = new Mesh();
	object->createCube(50);
	model.setIdentity();
}

//Draw the grid
void drawGrid()
{
	float dist = 100.0f;
	int num_lines = 20;
	glLineWidth(1);
	glBegin( GL_LINES );
		for (int i = 0; i < num_lines * 0.5; ++i)
		{
			if (i == 0)	glColor3f(1.0,0.0,0.0);
			else glColor3f(0.5,0.5,0.5);
			glVertex3f(dist * num_lines * 0.5,0.0f, i * dist);
			glVertex3f(dist * num_lines * -0.5,0.0f, i * dist);
			glVertex3f(dist * num_lines * 0.5,0.0f, i * -dist);
			glVertex3f(dist * num_lines * -0.5,0.0f, i * -dist);

			if (i == 0)	glColor3f(0.0,0.0,1.0);
			else glColor3f(0.5,0.5,0.5);
			glVertex3f(i * dist,0.0f, dist * num_lines * 0.5);
			glVertex3f(i * dist,0.0f, dist * num_lines * -0.5);
			glVertex3f(i * -dist,0.0f, dist * num_lines * 0.5);
			glVertex3f(i * -dist,0.0f, dist * num_lines * -0.5);
		}
	glEnd();
}

//uploads the matrices to OpenGL (hardware)
void loadMatrices(const Matrix44& model, const Matrix44& view, const Matrix44& projection)
{
	//We upload the matrices into opengl
	glMatrixMode( GL_MODELVIEW );
	Matrix44 modelview;
	modelview = model * view;
	glLoadMatrixf( modelview.m );

	//update the projection matrix
	glMatrixMode( GL_PROJECTION );
	glLoadMatrixf( camera.projection_matrix.m );

/*	glMatrixMode( GL_PROJECTION );
	glLoadMatrixf( projection.m );
*/
	glMatrixMode( GL_MODELVIEW );
}

//what to do when the image has to be draw
void onDraw(void)
{
	//set the clear color (the background color)
	glClearColor(0.0, 0.0, 0.0, 1.0);

	// Clear the window and the depth buffer
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	//We need an identity matrix as a model for the grid
	Matrix44 m; m.setIdentity();

	//We load the MODELVIEW into opengl
	loadMatrices(m, camera.view_matrix, camera.projection_matrix);
	drawGrid();

	//We load the MODELVIEW into opengl
	loadMatrices(model, camera.view_matrix, camera.projection_matrix);
	//And render using that matrix
	object->render();

	//After all we rotate the model of the object just to give some animation
	model.rotateLocal(0.02,Vector3(0,1,0));

	//swap between front buffer and back buffer
	glutSwapBuffers();
}


//what to do on a window reshape
static void onReshape(int w, int h)
{
	// Set Viewport to window dimensions
    glViewport(0, 0, w, h);
	//update the projection matrix
	camera.aspect = (w/(float)h);
	camera.updateProjectionMatrix();
}

//what to do on a key event
void onKeyEvent(unsigned char key, int x, int y)
{
    switch (key) 
	{
		case 27: exit(0); break; //ESC
		case 'w': model.traslate(0,0,-10); break;
		case 's': model.traslate(0,0,+10); break;

		case ' ': init(); break;
	}
}

void onSpecialEvent(int e, int x, int y)
{
	switch(e)
	{
		case GLUT_KEY_LEFT: camera.eye.x -= 10; break;
		case GLUT_KEY_RIGHT: camera.eye.x += 10; break;
	}
	camera.updateViewMatrix();
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode( GLUT_RGB | GLUT_DEPTH | GLUT_DOUBLE );
    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
    glutCreateWindow("My application");

    init();

    glutReshapeFunc(onReshape);
	glutKeyboardFunc(onKeyEvent);
	glutSpecialFunc(onSpecialEvent);
    glutDisplayFunc(onDraw);
	glutIdleFunc(onDraw);
    glutMainLoop();
	return 0;
}
