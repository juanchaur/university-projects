// Practica 4 Infografia I by Javi Agenjo. 2008

//includes
#ifdef WIN32 //under windows we need this file to make opengl work
	#include <windows.h>
#endif
#include <GL/glut.h> //including GLUT we include everything (opengl, glu and glut)

#include "framework.h"
#include "mesh.h"
#include "camera.h"
#include "spline.h"

#include <iostream> //to output

#define WINDOW_WIDTH 500
#define WINDOW_HEIGHT 500

//The model matrix
std::vector<Vector3> pressed_points;

Matrix44 model;

// Creamos nuestra Spline
Spline spline;
Mesh* object;
Camera camera2D;
Camera camera3D;
Camera camera3DMontañaRusa;
Camera* current_camera;
bool practica6, practica7=true,curvaCerrada=false;
float tt = 0.0;
float ttt = 1.0;


// *********************************

void init(void)
{
	//OpenGL flags

	glDisable( GL_CULL_FACE );
	glDisable( GL_DEPTH_TEST );
	
	//----
	spline.segmentos = 0;
	camera3D.lookAt(Vector3(100,200,400),Vector3(0,0,-100), Vector3(0,1,0));
	camera3DMontañaRusa.lookAt(Vector3(0,0,400),Vector3(0,0,-100), Vector3(0,1,0));

	current_camera = &camera2D;
	object = new Mesh();
	object->createCube(20);
	//model.setIdentity();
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
	//Pinta de otro color los puntos de inicio y final
       glPointSize(4);
       glColor3f(1,0,0);
       glBegin( GL_POINTS );
       for (unsigned int i = 1; i < pressed_points.size(); i+=2)
	   {
               if(i == 1)
			   {
				    glVertex2f(pressed_points[i-1].x, pressed_points[i-1].y);
			   }
			   else glVertex2f(pressed_points[i].x, pressed_points[i].y);
	   }
       glEnd();
	

	/* *********************TO DO***********************************
		render the interpolated points of the spline
		//...
	************************************************************** */
	glPointSize(3);
	glBegin(GL_LINE_STRIP);
	glColor3f(0,0,1);
	Vector3 vectorPuntosCurva;
	float t = 0.0;
	if(practica6)
	{
		//--------------------Practica 6------------------------------
		//float tt = 0.0;
		if (pressed_points.size() == 4) 
		{
			for (float tt=0.0f; tt< 1.0f; tt+=0.001)
			{
				vectorPuntosCurva= spline.getInterpolatedPoint(tt);
				vectorPuntosCurva= spline.getInterpolatedPoint(tt);
				glVertex3f(vectorPuntosCurva.x,vectorPuntosCurva.y, vectorPuntosCurva.z);
			}
		}
		else
		{
		}
	}
// -------------------------------------------------PRACTICA 7---------------------------------------------------------------
	if(practica7)
	{
		if (pressed_points.size() == 4) 
		{
			while (t <= 1.0f)
			{
				vectorPuntosCurva= spline.getNormalizedInterpolatedPoint(t);
				glVertex3f(vectorPuntosCurva.x,vectorPuntosCurva.y, vectorPuntosCurva.z);
				t += 0.001;
			}	
		} 
		else if (pressed_points.size() >= 4 && pressed_points.size() % 2 == 0) 
		{
			while (t <= 1.0f){
				vectorPuntosCurva = spline.getNormalizedInterpolatedPoint(t);
				glVertex3f(vectorPuntosCurva.x,vectorPuntosCurva.y, vectorPuntosCurva.z);
				t += 0.001;
			}
		}
	}
	glEnd();

	// ---------------PARA EL PUNTO MOBIBLE----------------------
	glPointSize(3);
	glBegin(GL_POINTS);
	glColor3f(0,1,1);
	glEnd();
	float tttt=0.0f;
	while(tttt<=1.0f)
	{
			vectorPuntosCurva= spline.getNormalizedInterpolatedPoint(tttt);
			glVertex3f(vectorPuntosCurva.x,vectorPuntosCurva.y, vectorPuntosCurva.z);
			tttt+=0.001;
	}
				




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

//---------------------Para calcular la continuidad de la curva y poder cerrar la curva con continuidad------------------
void curvaContinuidad(int p4, int p3, bool cerrarCurva) 
{
	Vector3 aux = Vector3();

	spline.calculaSegmentos();
	Vector3 pp4 = pressed_points[p4];
	Vector3 pp3 = pressed_points[p3];

	aux= pp4+(pp4 -pp3);
	if (cerrarCurva) //Para poder cerrar la curva con continuidad
	{
		spline.addPoint(aux);
		spline.addPoint(pp4);
	} 
	//Para poder dibujar la curva siguiente con continudad
	else 
	{
		spline.addPoint(pp4);
		spline.addPoint(aux);
	}
}
//what to do on a window reshape
static void onReshape(int w, int h)
{
	// Set Viewport to window dimensions
    glViewport(0, 0, w, h);

	//Set the Camera
	camera2D.setOrthographic(w*-0.5,w*0.5,h*0.5,h*-0.5,-1000,1000);
	camera3D.setPerspective(70,w/(float)h,0.1,10000);

	camera3DMontañaRusa.setPerspective(70,w/(float)h,0.1,10000);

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

		case '1':  current_camera = &camera2D;break;
		case '2':  current_camera = &camera3D;break;
		case '3':  
			if(tt >=1)
			{
				tt=0.0f;
			}
			else{
				current_camera ->lookAt(spline.getNormalizedInterpolatedPoint(tt),spline.getNormalizedInterpolatedPoint(tt+0.0001),Vector3(0,1,0));
				tt+=0.003;
			}
				
		break;

		case 'w':  camera3D.move(Vector3(0,0,speed));
			
			
		break;
		case 's':  camera3D.move(Vector3(0,0,-speed));break;
		case 'a':  camera3D.move(Vector3(speed,0,0));break;
		case 'd':  camera3D.move(Vector3(-speed,0,0));break;
		case 'q':  camera3D.rotate(-0.1, camera3D.up );break;
		case 'e':  camera3D.rotate(0.1, camera3D.up );break;
		case 'z':  camera3D.rotate(-0.1, camera3D.getLocalVector(Vector3(1,0,0)) );break;
		case 'x':  camera3D.rotate(0.1, camera3D.getLocalVector(Vector3(1,0,0)) );break;
		
		case 'c':
			if(!curvaCerrada)
			{
					curvaContinuidad((int)pressed_points.size()- 1, (int)pressed_points.size()-2, false);
					curvaContinuidad(0, 0, true);				
					curvaCerrada=true;
			}else{}
		break;
	
		case '6':
			practica6=true;
			practica7=false;
		break;
		case '7':
			practica6=false;
			practica7=true;
		break;

		case ' ': init(); break;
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
		if ( state == GLUT_DOWN )
		{
			pressed_points.push_back(last_point);

			//Solo 4 puntos pantalla
			if (pressed_points.size() < 4) 
			{
				spline.addPoint(last_point);
			}
			/* Si tenemos 4 puntos ya podemos dibujar la curva. Una vez hecha la curva, si queremos hacer una curva
			continua a la que ya hemos hecho, sabemos que el primer punto será el ultimo de la curva-1,
			el siguiente punto de la curva nueva sera el punto 
			*/
			else if (pressed_points.size() >= 4 && pressed_points.size() % 2 == 1) 
			{
				//Aqui calculamos el punto de control en base al P3 y P4, cambiandole de signo como se explico en clase.
				curvaContinuidad((int)pressed_points.size()-2, (int) pressed_points.size()-3, false);
				spline.addPoint(last_point);
			}
			//Si hacemos mas puntos y no es par aun tenemos que dar mas puntos para poder dibujar la linea
			else if (pressed_points.size() >= 4 && pressed_points.size() % 2 == 0) 
			{
				spline.addPoint(last_point);
			}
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
				while (i < spline.ControlPoints.size()) 
				{
					if (igual(pressed_points[id_closer],spline.ControlPoints[i]))
					{ 
						spline.ControlPoints[i] = last_point;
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
    glutDisplayFunc(onDraw);
	glutIdleFunc(onDraw);
    glutMainLoop();
	return 0;
}