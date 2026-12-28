// Practica 4 Infografia I by Javi Agenjo. 2008

//includes
#ifdef WIN32 //under windows we need this file to make opengl work
	#include <windows.h>
#endif
#include <GL/glut.h> //including GLUT we include everything (opengl, glu and glut)

#include "framework.h"
#include <iostream> //to output

#define WINDOW_WIDTH 500
#define WINDOW_HEIGHT 500

typedef enum {FONDO1,FONDO2,FONDO3,FONDO4,DIBUJO1,alg1,alg2,alg3,EXIT}
opcionesMenu;
//The model matrix
Matrix33 temporalMatrix;


std::vector<Matrix33> VectorMatrix;		//vector de matrices para saber la matriz que pertenece a un triangulo determinado
std::vector<Triangulos>VectorTriangulo;	// Creamos un vector para tener mas de un triangulo
int actual=-1, total;	
//Variables para seleccionar el triangulo que queremos	
std::vector<Poligonos>VectorPoligono;


//variables para las transformaciones
float x_pos= 0.0, y_pos= 0.0;
bool objetoT=true;
bool objetoP=false;

// .......................TO DO...............................................
/* ***************************************************************************
 ***************************************************************************** */
void loadIdentity()
{
	actual+=1;
    total = 0;
    Matrix33 model;
    Triangulos triangulo = Triangulos();
	Poligonos poligono = Poligonos();
	VectorPoligono.push_back(poligono);
    VectorTriangulo.push_back(triangulo);
	model.setIdentity();
	VectorMatrix.push_back(model);
}
/* .......................TO DO..........................
	apply the LOCAL Transalation to the model matrix					
*/
void translateLocal(float x, float y)
{
	temporalMatrix=VectorMatrix[actual];
	VectorMatrix[actual].setTranslation (x,y);
	temporalMatrix.multiply(VectorMatrix[actual]);
	VectorMatrix[actual]=temporalMatrix;
}
/* .......................TO DO..........................
	apply the WORLD Transalation to the model matrix					
*/
void translateWorld(float x, float y)
{
	/*Point vector;
	vector = model[actual].getTranslation();
	model[actual].data[2]=0;
    model[actual].data[5]=0;
    model[actual].data[8]=1;
	temporalMatrix.setTranslation(x,y);
	model[actual].multiply(temporalMatrix);
    model[actual].data[2]=x+vector.x;
    model[actual].data[5]=y+vector.y;*/

	//mejorado
	VectorMatrix[actual].data [2] += x;
	VectorMatrix[actual].data [5] += y;

}

/* .......................TO DO..........................
	apply the LOCAL Rotation to the model matrix					
*/
void rotateLocal(float angle)
{
	temporalMatrix.setRotation(angle);
	VectorMatrix[actual].multiply(temporalMatrix);
}
/* .......................TO DO..........................
	apply the WORLD Rotation to the model matrix					
*/
void rotateWorld(float angle)
{
	temporalMatrix.setRotation(angle);
	temporalMatrix.multiply(VectorMatrix[actual]);
	VectorMatrix[actual]=temporalMatrix;
	/* 
	cosas extrañas del pau XD
	angle = (angle * 3.1415926535) / 180;
	model.data [0] = cos (acos (model.data [0]) + angle);
	model.data [4] = cos (acos (model.data [4]) + angle);
	model.data [1] = sin (asin (model.data [1]) + angle);
	model.data [3] = -sin (asin (model.data [3]) + angle);*/

}
/* .......................TO DO..........................
	apply the World Scalation to the model matrix					
*/
void scaleWorld(float x, float y)
{
	temporalMatrix.setScale(x,y);
	temporalMatrix.multiply(VectorMatrix[actual]);
	VectorMatrix[actual]=temporalMatrix;
}
/* .......................TO DO..........................
	apply the Local Scalation to the model matrix					
*/
void scaleLocal(float x, float y)
{
	temporalMatrix.setScale(x,y);
	VectorMatrix[actual].multiply(temporalMatrix);
}

/* ***************************************************************************************
 ******************************  DIBUJADO  *********************************************** */
void drawAxis()
{
	glLineWidth(1);
	glColor3f(0.5,0.5,0.5);
	glBegin( GL_LINES );
		glVertex2f(-1000,0);
		glVertex2f(1000,0);
		glVertex2f(0,-1000);
		glVertex2f(0,1000);
	glEnd();
}

void drawTriangle()
{
	//Triangulos t= Triangulos();
	
	for (int j=0; j<=total; j++)	
    VectorTriangulo[j] = Triangulos();

	//transform the vertices
	for (int j=0; j<=total; j++){
		for (int i = 0; i < 3; i++){
			VectorMatrix[j].transform( VectorTriangulo[j].vertices[i] );
		}
	}
	
	for (int k=0;k<=total;k++)
	{        
    	//cute triangle
		//Diferentes colores para l triangulo
		if(k%2 ==0){
			if(k==2){ glColor3f(0.2,0.7,0.4); }
				else if(k==4){ glColor3f(0.4,0.2,0.1); }
					else if(k==6){ glColor3f(0.1,0.1,0.4); }
						else glColor3f(0.0,0.5,0.6); 		}
		else
		{if(k==1){glColor3f(0.3,1.0,0.2);}
			else if(k==3){glColor3f(0.5,0.3,0.8);}
					else if(k==5){glColor3f(1.0,0.8,0.3);}
						else glColor3f(0.7,0.5,0.6);       }
		glBegin( GL_TRIANGLES );
    	glVertex3fv( (float*)&VectorTriangulo[k].vertices[0] );
    	glVertex3fv( (float*)&VectorTriangulo[k].vertices[1] );
    	glVertex3fv( (float*)&VectorTriangulo[k].vertices[2] );
    	glEnd();
    	glLineWidth(2);
    	glColor3f(1,1,1);
    	glBegin( GL_LINE_LOOP );
    	glVertex3fv( (float*)&VectorTriangulo[k].vertices[0] );
    	glVertex3fv( (float*)&VectorTriangulo[k].vertices[1] );
    	glVertex3fv( (float*)&VectorTriangulo[k].vertices[2] );
    	glEnd();
	}
}

void drawPoligono()
{
	for (int j=0; j<=total; j++)	
    VectorPoligono[j] = Poligonos();

	//transform the vertices
	for (int j=0; j<=total; j++){
		for (int i = 0; i < 6; i++){
			VectorMatrix[j].transform( VectorPoligono[j].vertices[i] );
		}
	}

	for (int k=0;k<=total;k++)
	{        
    	//cute triangle
		//Diferentes colores para l triangulo
		if(k%2 ==0){
			if(k==2){ glColor3f(0.2,0.7,0.4); }
				else if(k==4){ glColor3f(0.4,0.2,0.1); }
					else if(k==6){ glColor3f(0.1,0.1,0.4); }
						else glColor3f(0.0,0.5,0.6); 		}
		else
		{if(k==1){glColor3f(0.3,1.0,0.2);}
			else if(k==3){glColor3f(0.5,0.3,0.8);}
					else if(k==5){glColor3f(1.0,0.8,0.3);}
						else glColor3f(0.7,0.5,0.6);       }
		
		glBegin( GL_POLYGON );
		glVertex3fv( (float*)&VectorPoligono[k].vertices[0] );
		glVertex3fv( (float*)&VectorPoligono[k].vertices[1] );
		glVertex3fv( (float*)&VectorPoligono[k].vertices[2] );
		glVertex3fv( (float*)&VectorPoligono[k].vertices[3] );
		glVertex3fv( (float*)&VectorPoligono[k].vertices[4] );
		glVertex3fv( (float*)&VectorPoligono[k].vertices[5] );
		glEnd();
		glLineWidth(2);
		glColor3f(1,1,1);
		glBegin( GL_LINE_LOOP );
		glVertex3fv( (float*)&VectorPoligono[k].vertices[0] );
		glVertex3fv( (float*)&VectorPoligono[k].vertices[1] );
		glVertex3fv( (float*)&VectorPoligono[k].vertices[2] );
		glVertex3fv( (float*)&VectorPoligono[k].vertices[3] );
		glVertex3fv( (float*)&VectorPoligono[k].vertices[4] );
		glVertex3fv( (float*)&VectorPoligono[k].vertices[5] );
		glEnd();
	}
}

/* ***************************************************************************
 ***************************************************************************** */

//what to do when the image has to be draw
void onDraw(void)
{
	//set the clear color (the background color)
	glClearColor(0.0, 0.0, 0.0, 1.0);

	// Clear the window and the depth buffer
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	drawAxis();
	if(objetoT){drawTriangle();
	}
	if(objetoP){
		drawPoligono();
	}
	
 //drawTriangle();
	//drawPoligono();
	//swap between front buffer and back buffer
	glutSwapBuffers();
}


//what to do on a window reshape
static void onReshape(int w, int h)
{
	float range = w / 2.0f; //we want to match the system with the pixels

	// Prevent a divide by zero
	if(h == 0)
		h = 1;

	// Set Viewport to window dimensions
    glViewport(0, 0, w, h);

	// Reset coordinate system
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();

	// Establish clipping volume (left, right, bottom, top, near, far)
    if (w <= h) 
		glOrtho (-range, range, -range*h/w, range*h/w, -range, range);
    else 
		glOrtho (-range*w/h, range*w/h, -range, range, -range, range);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
}
/* ***************************************************************************************
 ******************************* INTERACCION ********************************************** */
//what to do on a key event
void onKeyEvent(unsigned char key, int x, int y)
{
	
    switch (key) 
	{int modificador;
		case ' ': VectorMatrix[actual].setIdentity();
			break;
		case 27: 
			exit(0); 
			
		break; //ESC
		case 't':
			objetoT=true;
			objetoP=false;
		break;
		case 'p':
			objetoT=false;
			objetoP=true;
		break;

		case 'w':
			y_pos = +1.5;
			translateLocal(0.0, y_pos);
		break;
		case 's':
			y_pos = -1.5;
			translateLocal(0.0, y_pos);
		break;
		case 'a':
			x_pos = -1.5;
			translateLocal(x_pos,0.0);
		break;
		case 'd':
			x_pos = 1.5;
			translateLocal(x_pos,0.0);
		break;

		//------------------Control de Triangulos-----------------------------------------
		case '3':			//retrocede de triangulo
			if( actual > 0 )
              actual -=1;
		break;
		case '2':			// avanza triangulo
			if( actual < (VectorMatrix.size()-1))
              actual +=1;
		break;

		case '1':			//triangulo nuevo
			total += 1;
            actual =  total;
            Matrix33 newMatrix;
            newMatrix.setIdentity();

            Triangulos trianguloNuevo = Triangulos();
			Poligonos poligono = Poligonos();
			VectorPoligono.push_back(poligono);
            VectorTriangulo.push_back(trianguloNuevo);             
	        VectorMatrix.push_back(newMatrix);
		break;
	}
}


void keyboard_special(int k, int x, int y)
{
	switch (k)
	{
		//variable para saber si presionamos un modificador (SHIFT o ALT)
		int modificador;
		
		case GLUT_KEY_UP:
			
			y_pos = +1.5;
				modificador=glutGetModifiers();
				if(modificador==(GLUT_ACTIVE_SHIFT))
				{
					scaleWorld(1.02,1.02); 
				}
				if(!modificador==(GLUT_ACTIVE_SHIFT))
				{
					translateWorld(0.0, y_pos);
				}
				if(modificador==(GLUT_ACTIVE_ALT))
				{
					scaleLocal(1.02,1.02); 
				}
		break;

		case GLUT_KEY_DOWN:

			y_pos = -1.5;
			modificador=glutGetModifiers();
				
				if(modificador==(GLUT_ACTIVE_SHIFT))
				{
					scaleWorld(0.98,0.98); 
				}
				if(!modificador==(GLUT_ACTIVE_SHIFT))
				{
					translateWorld(0.0, y_pos);
				}
				if(modificador==(GLUT_ACTIVE_ALT))
				{
					scaleLocal(0.98,0.98);
				}
		break;
 
	
		case GLUT_KEY_LEFT:
			
			x_pos = -1.5;
			modificador=glutGetModifiers();
				if(modificador==(GLUT_ACTIVE_SHIFT))
				{
					 rotateWorld(-50); 
				}
				if(!modificador==(GLUT_ACTIVE_SHIFT))
				{
					translateWorld(x_pos, 0.0); 
				}
				if(modificador==(GLUT_ACTIVE_ALT))
				{
					rotateLocal(-50);     
				}
		break;
 

		case GLUT_KEY_RIGHT:

			x_pos = +1.5;
			modificador=glutGetModifiers();
				if(modificador==(GLUT_ACTIVE_SHIFT))
				{
					 rotateWorld(50); 
				}
				if(!modificador==(GLUT_ACTIVE_SHIFT))
				{
					translateWorld(x_pos, 0.0); 
				}
				if(modificador==(GLUT_ACTIVE_ALT))
				{
					rotateLocal(50);     
				}
		break;
 
		default:
			break;
	}
}




void onMenu(int value)
{
	switch(value){
		case FONDO1:
			glClearColor(0,0,0,0);
			break;
		case FONDO2:
			glClearColor(0,0.2,0,0);
			break;
		case FONDO3:
			glClearColor(0,0,0.2,0); 
			break;
		case FONDO4:
			glClearColor(0.2,0,0,0);
			break;

		case EXIT:
		{
			exit(0);
			break;
		}
	}
	glutPostRedisplay();
}

void init(void)
{
	loadIdentity();
	// Creacion del menu pop up
	//---------------MENU---------------------------------------------
	//Creamos el menú desplegable con el boton derecho
	int menuFondo, menuAlgoritmo, menuPrincipal;
	menuFondo=glutCreateMenu(onMenu);
	glutAddMenuEntry("Negro", FONDO1);
	glutAddMenuEntry("Verde", FONDO2);
	glutAddMenuEntry("Azul", FONDO3);
	glutAddMenuEntry("Rojo", FONDO4);

	menuAlgoritmo=glutCreateMenu(onMenu);
    glutAddMenuEntry("Algoritmo DDA	(1)",alg1);
	glutAddMenuEntry("Algoritmo Bresenham	(2)",alg2);
	glutAddMenuEntry("Circulos Bresenham	(3)",alg3);
	
	menuPrincipal = glutCreateMenu(onMenu);
	glutAddSubMenu("Algoritmo", menuAlgoritmo);
	glutAddSubMenu("Color de fondo",menuFondo);
    glutAddMenuEntry("Salir	(ESC)",EXIT);

    glutAttachMenu(GLUT_RIGHT_BUTTON);



	
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode( GLUT_RGB | GLUT_DEPTH | GLUT_DOUBLE );
    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
	glutCreateWindow("P4-Infografia1::Transformaciones geometricas 2D: Tomas&Juan");

    init();

    glutReshapeFunc(onReshape);
	glutKeyboardFunc(onKeyEvent);
	glutSpecialFunc(keyboard_special);
	glutDisplayFunc(onDraw);
	glutIdleFunc(onDraw);
    glutMainLoop();
	return 0;
}
