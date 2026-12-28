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
Point last_point;
// utilizamos esta variable para indicar con que 
// algoritmo dibujaremos 1->DDA; 2->Bresenh.; 3-> Circul.
int defineTipoDibujo;

//vectorPuntos es el vector que tendrá los pixeles a iluminar
std::vector< Point > vectorPuntos;
Line linea;
Circle circulo;

bool primerClick= true;
bool DDA = false;
bool Bresenham = false;
bool CirculosBresenham = false;

//Qué hace cuando escogemos alguna de estas opciones del menú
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
		case alg1:
		{
			DDA=true;
			Bresenham = false;
			CirculosBresenham = false;
			break;
		}
		case alg2:
		{
			DDA=false;
			DDA = true;
			Bresenham = false;
			CirculosBresenham = false;
			break;
		}
		case alg3:
		{
			DDA=false;
			DDA = false;
			Bresenham = false;
			CirculosBresenham = true;

			break;
		}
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

	//test line algorythms
	/*long start_time = getTime();

	Line my_line; //my test line

	for (int i = 0; i < 10000; i++) //for every line
	{
		my_line.start.Random( 200 ); //set a random start
		my_line.end.Random( 200 ); //Set a random end
		my_line.CalculePointsUsingDDA(); //we dont grab the return because we dont care, it is just a benchmark
		//my_line.CalculePointsUsingBresenham(); //we dont grab the return because we dont care, it is just a benchmark
		
	}*/


	//std::cout << "Milliseconds elapsed to calcule 10K lines: " << getTime() - start_time << std::endl;

}

void drawPoints(std::vector<Point> points)
{
	glColor3f(1,1,1);
	glPointSize(1);
	glBegin ( GL_POINTS );
		for (int i = 0; i < points.size(); i++)
			glVertex2f( points[i].x, points[i].y );
	glEnd();
}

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


//what to do when the image has to be draw
void onDraw(void)
{
	//set the clear color (the background color)
	//glClearColor(0.0, 0.0, 0.0, 1.0);

	// Clear the window and the depth buffer
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	drawAxis();

	glColor3f(1,0,0);
	glPointSize(3);
	glBegin(GL_POINTS);
		glVertex2f( last_point.x, last_point.y );
	glEnd();

	//draw the scene
	

	//---- Dibujamos los puntos del vector que pasamos

	drawPoints(vectorPuntos);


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

//what to do on a key event
void onKeyEvent(unsigned char key, int x, int y)
{
    switch (key) 
	{	

		case '1': // Dibuja con DDA
			DDA=true;
			Bresenham = false;
			CirculosBresenham = false;
		break;		
		case '2': // Dibuja con Bresenham
			DDA=false;
			Bresenham = true;
			CirculosBresenham = false;
			break;
		case '3': //Dibuja Circulo bresenham
			DDA=false;
			Bresenham = false;
			CirculosBresenham = true;
			break;

		
		case 27: //ESC key
		{
			exit(0);
			break;
		}
	}
}

void onMouseEvent(int button, int state, int x, int y)
{
	if ( button ==  GLUT_LEFT_BUTTON )
	{
		int  width = glutGet(GLUT_WINDOW_WIDTH);
		int  height = glutGet(GLUT_WINDOW_HEIGHT);
		if ( state == GLUT_DOWN )
		{
			//important to convert the coordinates from window coordinates to world coordinates
			last_point.x = x - width / 2;
			last_point.y = height - y - (height / 2);
			/*
			linea.end=last_point;
			vectorPuntos=linea.CalculePointsUsingBresenham();
			*/

			if(primerClick == true )
			{
					linea.start=last_point;
					circulo.start=last_point;
					primerClick=false;
			}
			else
			{
					linea.end=last_point;
					circulo.end=last_point;
					//.................Para dibujar con DDA........................
					if(DDA == true)
					{
						vectorPuntos=linea.CalculePointsUsingDDA();
					}
					//.................Para dibujar con Bresenham...................
					if(Bresenham == true)
					{
							vectorPuntos=linea.CalculePointsUsingBresenham();					
					}
					//.................Para dibujar circulos con Bresenham...........
					if(CirculosBresenham == true)
					{
						vectorPuntos=circulo.CalculePointsCircleUsingBresenham();
					}
					//vectorPuntos=linea.CalculePointsUsingBresenham();
					primerClick=true;	
			}
		}
	}
}


int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode( GLUT_RGB | GLUT_DEPTH | GLUT_DOUBLE );
    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
	glutCreateWindow("::Algoritmos de trazado de lineas:P2-Infografia I:Tomas & Juan");

    init();

    glutReshapeFunc(onReshape);
	glutKeyboardFunc(onKeyEvent);
	glutMouseFunc(onMouseEvent);
    glutDisplayFunc(onDraw);
	glutIdleFunc(onDraw);
    glutMainLoop();
	return 0;
}
