// Practica 6 Infografia I by Javi Agenjo. 2008

//includes
#ifdef WIN32 //under windows we need this file to make opengl work
	#include <windows.h>
#endif
#include <GL/glut.h> //including GLUT we include everything (opengl, glu and glut)

#include "framework.h"
#include "mesh.h"
#include "camera.h"
#include "bspline.h"

#include <iostream> //to output

#define WINDOW_WIDTH 500
#define WINDOW_HEIGHT 500
float h= 3.0; 
/*******************************************************************************
		              Infografia I: Práctica 8: B-Splines UPF				 
													 
				Tomás Bueno Marín		    68462				 
				Juan Chaur Manzanares		68507				 
													 
													 
****************************************************************************** */


std::vector<Vector3> pressed_points;


// Creamos nuestra curva BSpline
BSpline bspline;

// Para las camaras
Camera camera2D;
Camera camera3D;
Camera* current_camera;

//----------Para la camara--------------
float tCamara = 0.0;
float velCamara = 50.0f;

//---------Para los objetos mobibles------------
bool cuadrado=false, punto=false;
float tPunto_Mobil = 0.0f;
float velPunto_Mobil = 20.0f;

// *********************************

void init(void)
{
	//OpenGL flags

	glDisable( GL_CULL_FACE );
	glDisable( GL_DEPTH_TEST );
	bspline.segmentos = 0;
	camera3D.lookAt(Vector3(100,200,400),Vector3(0,0,-100), Vector3(0,1,0));
	current_camera = &camera2D;
}

//Draw the grid
void drawGrid()
{
	float dist = 50.0f;
	int num_lines = 20;
	glLineWidth(1);
	glColor3f(0.5,0.5,0.5);
	glBegin( GL_LINES );
		for (int i = 0; i <= num_lines * 0.5; ++i)
		{
			float a = dist * num_lines * 0.5;
			float b = i * dist;

			if (i == num_lines * 0.5)
				glColor3f(1,0.25,0.25);
			else if (i%2)
				glColor3f(0.25,0.25,0.25);
			else
				glColor3f(0.5,0.5,0.5);


			glVertex3f(a,b,-a);
			glVertex3f(-a,b,-a);
			glVertex3f(a,-b,-a);
			glVertex3f(-a,-b,-a);
			glVertex3f(b,a,-a);
			glVertex3f(b,-a,-a);
			glVertex3f(-b,a,-a);
			glVertex3f(-b,-a,-a);
			glVertex3f(a,b,a);
			glVertex3f(-a,b,a);
			glVertex3f(a,-b,a);
			glVertex3f(-a,-b,a);
			glVertex3f(b,a,a);
			glVertex3f(b,-a,a);
			glVertex3f(-b,a,a);
			glVertex3f(-b,-a,a);


			glVertex3f(a,-a,b);
			glVertex3f(-a,-a,b);
			glVertex3f(a,-a,-b);
			glVertex3f(-a,-a,-b);

			glVertex3f(b,-a,a);
			glVertex3f(b,-a,-a);
			glVertex3f(-b,-a,a);
			glVertex3f(-b,-a,-a);

			glVertex3f(-a, a,b);
			glVertex3f(-a, -a,b);
			glVertex3f(-a, a,-b);
			glVertex3f(-a, -a,-b);
			glVertex3f(-a, b,a);
			glVertex3f(-a, b,-a);
			glVertex3f(-a, -b,a);
			glVertex3f(-a, -b,-a);
			glVertex3f(a, a,b);
			glVertex3f(a, -a,b);
			glVertex3f(a, a,-b);
			glVertex3f(a, -a,-b);
			glVertex3f(a, b,a);
			glVertex3f(a, b,-a);
			glVertex3f(a, -b,a);
			glVertex3f(a, -b,-a);
		}
	glEnd();
}
//----------------DIBUJAR TEXTO EN PANTALA-------------------------------------
void drawText(char cadena[], float x, float y) 
{
    for(int aux=0; aux < strlen(cadena); aux++) {
		glRasterPos2f( x+ aux*11, y );
        glutBitmapCharacter(GLUT_BITMAP_8_BY_13,(int)cadena[aux]);
    }
}
void TextDraw()
{
	glColor3f(0.6f,0.8f,0.5f);
	drawText(" P8: BSplines", -230, -235);
}
//----------------------PARA DIBUJAR EL CUBO-----------------------------------------------------
void DibujarCuadrado(Vector3 punt)
{
				glColor3d (0.6, 0.8, 0.5);
				glPointSize(6);
				//PARA LA PARTE INFERIOR
				glBegin (GL_QUADS);
				glVertex3d (punt.x, punt.y, punt.z);
				glVertex3d (punt.x+10, punt.y, punt.z);
				glVertex3d (punt.x+10, punt.y, punt.z-10);
				glVertex3d (punt.x, punt.y, punt.z-10);
				glEnd ();
				//PARTE SUPERIOR
				glColor3d (1, 1.0, 0.1);
				glBegin (GL_QUADS);
				glVertex3d (punt.x, punt.y+10, punt.z);
				glVertex3d (punt.x+10, punt.y+10, punt.z);
				glVertex3d (punt.x+10, punt.y+10, punt.z-10);
				glVertex3d (punt.x, punt.y+10, punt.z-10);
				glEnd ();
				//PARTE DENTRO
				glColor3d (0,0.7,0.4);
				glBegin (GL_QUADS);
				glVertex3d (punt.x, punt.y, punt.z-10);
				glVertex3d (punt.x+10, punt.y, punt.z-10);
				glVertex3d (punt.x+10, punt.y+10, punt.z-10);
				glVertex3d (punt.x, punt.y+10, punt.z-10);
				
				glEnd ();
				//parte de fuera
				glColor3d (1,0.2,0);
				glBegin (GL_QUADS);
				glVertex3d (punt.x, punt.y, punt.z);
				glVertex3d (punt.x+10, punt.y, punt.z);
				glVertex3d (punt.x+10, punt.y+10, punt.z);
				glVertex3d (punt.x, punt.y+10, punt.z);
				
				glEnd ();

				//PARTE DE AL LADO IZQUIERDO
				glColor3d (0.8, 0.2, 0.5);
				glBegin (GL_QUADS);
				glVertex3d (punt.x, punt.y+10, punt.z);
				glVertex3d (punt.x, punt.y+10, punt.z-10);
				glVertex3d (punt.x, punt.y, punt.z-10);
				glVertex3d (punt.x, punt.y, punt.z);
				glEnd ();
				//PARTE DE AL LADO DERECHO
				glColor3d (0.1, 0.9, 0.3);
				glBegin (GL_QUADS);
				glVertex3d (punt.x+10, punt.y+10, punt.z);
				glVertex3d (punt.x+10, punt.y+10, punt.z-10);
				glVertex3d (punt.x+10, punt.y, punt.z-10);
				glVertex3d (punt.x+10, punt.y, punt.z);
				glEnd ();

}
//what to do when the image has to be draw
void onDraw(void)
{
	current_camera->set();

	//set the clear color (the background color)
	glClearColor(0.0, 0.0, 0.0, 1.0);

	// Clear the window and the depth buffer
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	drawGrid();

	glPointSize(4);
	glColor3f(0,1,0);
	glBegin( GL_POINTS );
		for (unsigned int i = 0; i < pressed_points.size(); ++i)
		{
			 if(i ==1 || i%2 == 0|| (i-1)%2 == 0)
			 {
                       glVertex2f(pressed_points[i].x, pressed_points[i].y);
              }
		}
	glEnd();
		
//----------------------------Pinta de otro color los puntos de inicio y final------------------------------------
       glPointSize(4);
       glColor3f(1,0,0);
       glBegin( GL_POINTS );
       for (unsigned int i = 1; i < pressed_points.size(); i+=2)
	   {
               if(i == 1){ glVertex2f(pressed_points[i-1].x, pressed_points[i-1].y);  }
			   else glVertex2f(pressed_points[i].x, pressed_points[i].y);
	   }
       glEnd();	
	 
//-----------------------------------DIBUJAR PUNTOS MÓBILES------------------------------
	   if (pressed_points.size () >= 4)
		{		
			Vector3 punt;
			punt = bspline.getNormalizedInterpolatedPoint (tPunto_Mobil);
			tPunto_Mobil += 0.003*velPunto_Mobil*0.01;
			if (tPunto_Mobil >= 1.0)
					tPunto_Mobil = 0.0;

			if(punto)
			{
				glColor3d (1.0, 0.2, 0.7);
				glPointSize(7);	
				glBegin (GL_POINTS);
				glVertex3d (punt.x, punt.y, punt.z);
				glEnd ();
			}
			if (cuadrado)
					DibujarCuadrado(punt);
		}
	
		

//-------------------------DIBUJAR BSPLINE----------------------------------------------------		
		glPointSize(3);
		glBegin(GL_LINE_STRIP);
		glColor3f(0,0,1);
		Vector3 vectorPuntosCurva;	
		if (pressed_points.size() >= 4)
		{
			for(float t = 0;t <=1; t+=0.001)
			{
			vectorPuntosCurva = bspline.getNormalizedInterpolatedPoint(t);
			glVertex3f(vectorPuntosCurva.x,vectorPuntosCurva.y, vectorPuntosCurva.z);
			}
		}
		glEnd();
	
	

	//--------------------------------------------------------
	TextDraw();
	//swap between front buffer and back buffer
	glutSwapBuffers();
	

}
//----------- Para ver si son iguales los puntos de un vector ---------------------------------------------------------
bool igual(Vector3 a, Vector3 b)
{
	if (a.x != b.x || a.y != b.y || a.z != b.z )
	{
		return false;
	}
	return true;
}
//what to do on a window reshape
static void onReshape(int w, int h)
{
	// Set Viewport to window dimensions
    glViewport(0, 0, w, h);

	//Set the Camera
	camera2D.setOrthographic(w*-0.5,w*0.5,h*0.5,h*-0.5,-1000,1000);
	camera3D.setPerspective(70,w/(float)h,0.1,10000);

	
	//update the projection matrix
	glMatrixMode( GL_PROJECTION );
	glLoadMatrixf( camera2D.projection_matrix.m );
}


//what to do on a key event
void onKeyEvent(unsigned char key, int x, int y)
{
	float speed = 10;
    switch (key) 
	{
		case 27: exit(0); break; //ESC
		//-------Reiniciar BSpline-----------------------------------------------------------------------
		case 'r':
			pressed_points.clear (); 
			bspline.clear();
			init();
		break;
		//----------------------------------------------------------------------------------------------

		case '1':  current_camera = &camera2D;break;
		case '2':  current_camera = &camera3D;break;
		
		//----------------------------------------------------------------------------------------------
		case 'w':  camera3D.move(Vector3(0,0,speed));break;
		case 's':  camera3D.move(Vector3(0,0,-speed));break;
		case 'a':  camera3D.move(Vector3(speed,0,0));break;
		case 'd':  camera3D.move(Vector3(-speed,0,0));break;
		case 'q':  camera3D.rotate(-0.1, camera3D.up );break;
		case 'e':  camera3D.rotate(0.1, camera3D.up );break;
		case 'z':  camera3D.rotate(-0.1, camera3D.getLocalVector(Vector3(1,0,0)) );break;
		case 'x':  camera3D.rotate(0.1, camera3D.getLocalVector(Vector3(1,0,0)) );break;
		case '+':
			if (velPunto_Mobil <500){ velPunto_Mobil+=20.0; }
			if(velPunto_Mobil >=400){ velPunto_Mobil-=20.0; }
		break;

		case '-':
			if(velPunto_Mobil >20){ velPunto_Mobil-=20.0; }
		break;

		case ' ': init(); break;
	}

}
//-----------------------------------PARA EL CONTROL DE LA MONTAÑA RUSA-----------------------------------------------------------
void onSpecialEvent(int e, int x, int y)
{
	int modificador;
    switch(e)
    { 
		
			case GLUT_KEY_UP:
				if (pressed_points.size () >= 4)
				{
					modificador = glutGetModifiers();
					if(tCamara >=0.99)
						tCamara=0.0f;
					else
					{
						Vector3 eyeCam = bspline.getNormalizedInterpolatedPoint(tCamara);
						Vector3 centerCam =bspline.getNormalizedInterpolatedPoint(tCamara+0.01);

						current_camera ->lookAt(eyeCam,centerCam,Vector3(0,1,0));
						tCamara+=0.003*velCamara*0.01;
					}
					//-------------------------------------AUMENTAR LA VELOCIDAD--------------------------
					if(modificador == (GLUT_ACTIVE_SHIFT))
					{
						if (velCamara <300)
							velCamara+=20.0;
						if(velCamara >=200)
							velCamara-=20.0;
					}
					//-------------------------------------REDUCIR LA VELOCIDAD---------------------------------
					if(modificador == (GLUT_ACTIVE_CTRL))
					{
						if(velCamara >50)
							velCamara-=20.0;
					}
				}
			break;
			//------------------------------PARA IR PARA ATRAS, CAMBIAMOS SENTIDO EN EL QUE MIRA LA CAMARA-------
			case GLUT_KEY_DOWN:
				if (pressed_points.size () >= 4)
				{
					modificador = glutGetModifiers();
					
					if(tCamara <=0.09)
						tCamara=0.99f;
					else
					{
						Vector3 eyeCam = bspline.getNormalizedInterpolatedPoint(tCamara);
						Vector3 centerCam =bspline.getNormalizedInterpolatedPoint(tCamara-0.01);

						current_camera->lookAt(eyeCam,centerCam,Vector3(0,1,0));
						tCamara-=0.003*velCamara*0.01;
					}
					//-------------------------------------AUMENTAR LA VELOCIDAD--------------------------------
					if(modificador == (GLUT_ACTIVE_SHIFT))
					{
						if (velCamara <300)
							velCamara+=20.0;
						if(velCamara >=200)
							velCamara-=20.0;
					}
					//-------------------------------------REDUCIR LA VELOCIDAD--------------------------------
					if(modificador == (GLUT_ACTIVE_CTRL))
					{
						if(velCamara >50)
							velCamara-=20.0;
					}
				}
			break;
			case GLUT_KEY_F1:
				cuadrado=true;
				punto=false;
			break;
			case GLUT_KEY_F2:
					cuadrado=false;
					punto=true;
			break;
			case GLUT_KEY_F3:
				cuadrado=false;
				punto=false;
			break;
		}
	
}


void onMouseEvent(int button, int state, int x, int y)
{
       //important to convert the coordinates from window coordinates to world coordinates
       int  width = glutGet(GLUT_WINDOW_WIDTH);
       int  height = glutGet(GLUT_WINDOW_HEIGHT);
       Vector3 last_point;
       last_point.x = x - width / 2;
       last_point.y = height - y - (height / 2);

	   	if (pressed_points.size() != 0) last_point.z = (rand() / (double)RAND_MAX) * 2 * 200 - 200;
       if ( button ==  GLUT_LEFT_BUTTON )
       {
               if ( state == GLUT_DOWN ){
                       pressed_points.push_back(last_point);
                       bspline.addPoint(last_point);
               }
       }
//----------------------------Para poder mover los puntos de control -----------------------------------
    else if ( button ==  GLUT_RIGHT_BUTTON )
    {
        //find closer pressed point to the mouse pos and changes its pos to the new pos
        int id_closer = -1;
        float min_distance = 100000; //max value possible
        for (unsigned int i = 0; i < pressed_points.size(); ++i)
            if ( pressed_points[i].distance( last_point ) < min_distance)
            {
                id_closer = i;
                min_distance = pressed_points[i].distance( last_point );
            }
            if (id_closer != -1)
            {
                int i = 0;
                while (i < bspline.ControlPoints.size())
                {
                    if (igual(pressed_points[id_closer],bspline.ControlPoints[i]))
                    {
                        bspline.ControlPoints[i] = last_point;
                    }
                    i++;
                }
                pressed_points[id_closer] = last_point;
            }
    }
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
	glutMouseFunc(onMouseEvent);
	glutSpecialFunc(onSpecialEvent);
    glutDisplayFunc(onDraw);
	glutIdleFunc(onDraw);
    glutMainLoop();
	return 0;
}