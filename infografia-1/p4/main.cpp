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


//The model matrix
Matrix33 temporalMatrix;

//vector de matrices para saber la matriz que pertenece a un triangulo determinado
std::vector<Matrix33> model;
std::vector<Triangulos>t;
std::vector<Poligonos>p;
bool triangulo=false;
bool poligono=false;
int actual=-1, total;

//variable t
float x_pos= 0.0, y_pos= 0.0;

// variables to know what we're doing, if we do a rotation or translation etc.

bool trasladarMundo=false;
bool trasladarLocal=false;
bool rotarMundo=false;
bool rotarLocal=false;
bool escalaMundo=false;
bool escalaLocal=false;




// Transformation functions
//***************************

//Resets the model
void loadIdentity()
{
	actual+=1;
    total = 0;
    Matrix33 m;
    Triangulos tt;
	Poligonos pp;
	//if(triangulo==true){
	tt = Triangulos();
	t.push_back(tt);
	//}
	//else if(poligono==true){
	pp= Poligonos();
	p.push_back(pp);
	//	}
    m.setIdentity();
	model.push_back(m);

}

void translateLocal(float x, float y)
{
	temporalMatrix=model[actual];
	model[actual].setTranslation (x,y);
	temporalMatrix.multiply(model[actual]);
	model[actual]=temporalMatrix;
}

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
	model[actual].data [2] += x;
	model[actual].data [5] += y;

}
void rotateLocal(float angle)
{
	temporalMatrix.setRotation(angle);
	model[actual].multiply(temporalMatrix);
}

void rotateWorld(float angle)
{
	temporalMatrix.setRotation(angle);
	temporalMatrix.multiply(model[actual]);
	model[actual]=temporalMatrix;
	/* 
	cosas extrañas del pau XD
	angle = (angle * 3.1415926535) / 180;
	model.data [0] = cos (acos (model.data [0]) + angle);
	model.data [4] = cos (acos (model.data [4]) + angle);
	model.data [1] = sin (asin (model.data [1]) + angle);
	model.data [3] = -sin (asin (model.data [3]) + angle);*/

}

void scaleWorld(float x, float y)
{
	//apply the scalation to the model matrix
	//...
	temporalMatrix.setScale(x,y);
	temporalMatrix.multiply(model[actual]);
	model[actual]=temporalMatrix;
}
void scaleLocal(float x, float y)
{
	//apply the scalation to the model matrix
	//...
	temporalMatrix.setScale(x,y);
	model[actual].multiply(temporalMatrix);
}

// *********************************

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

void drawPoligono()
{
	for (int j=0; j<=total; j++)	
    p[j] = Poligonos();

	//transform the vertices
	for (int j=0; j<=total; j++){
		for (int i = 0; i < 6; i++){
			model[j].transform( p[j].vertices[i] );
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
		glVertex3fv( (float*)&p[k].vertices[0] );
		glVertex3fv( (float*)&p[k].vertices[1] );
		glVertex3fv( (float*)&p[k].vertices[2] );
		glVertex3fv( (float*)&p[k].vertices[3] );
		glVertex3fv( (float*)&p[k].vertices[4] );
		glVertex3fv( (float*)&p[k].vertices[5] );
		glEnd();
		glLineWidth(2);
		glColor3f(1,1,1);
		glBegin( GL_LINE_LOOP );
		glVertex3fv( (float*)&p[k].vertices[0] );
		glVertex3fv( (float*)&p[k].vertices[1] );
		glVertex3fv( (float*)&p[k].vertices[2] );
		glVertex3fv( (float*)&p[k].vertices[3] );
		glVertex3fv( (float*)&p[k].vertices[4] );
		glVertex3fv( (float*)&p[k].vertices[5] );
		glEnd();
	}
}

void drawTriangle()
{
	//Triangulos t= Triangulos();
	
	for (int j=0; j<=total; j++)	
    t[j] = Triangulos();

	//transform the vertices
	for (int j=0; j<=total; j++){
		for (int i = 0; i < 3; i++){
			model[j].transform( t[j].vertices[i] );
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
    	glVertex3fv( (float*)&t[k].vertices[0] );
    	glVertex3fv( (float*)&t[k].vertices[1] );
    	glVertex3fv( (float*)&t[k].vertices[2] );
    	glEnd();
    	glLineWidth(2);
    	glColor3f(1,1,1);
    	glBegin( GL_LINE_LOOP );
    	glVertex3fv( (float*)&t[k].vertices[0] );
    	glVertex3fv( (float*)&t[k].vertices[1] );
    	glVertex3fv( (float*)&t[k].vertices[2] );
    	glEnd();
	}
}

//what to do when the image has to be draw
void onDraw(void)
{
	//set the clear color (the background color)
	glClearColor(0.0, 0.0, 0.0, 1.0);

	// Clear the window and the depth buffer
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	drawAxis();
	if(triangulo){ drawTriangle();}
	if(poligono){drawPoligono();}
	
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

		case ' ': model[actual].setIdentity();
			break;
		case 27: 
			exit(0); 
			
			break; //ESC

		//some interaction over here
		//...
		case 't':
			
			trasladarMundo=true;
			trasladarLocal=false;
			rotarMundo=false;
			rotarLocal=false;
			escalaMundo=false;
			escalaLocal=false;
			//translateWorld(0.0, y_pos);
			break;
			

		case 'l':
			
			trasladarMundo=false;
			trasladarLocal=true;
			rotarMundo=false;
			rotarLocal=false;
			escalaMundo=false;
			escalaLocal=false;
			//translateLocal(0.0, 1.0);
			
			break;
		case 'r':
			
			rotarMundo=true;
			rotarLocal=false;
			trasladarMundo=false;
			trasladarLocal=false;
			escalaMundo=false;
			escalaLocal=false;
			break;

		case 'k':
			
			rotarLocal=true;
			rotarMundo=false;
			trasladarMundo=false;
			trasladarLocal=false;
			escalaMundo=false;
			escalaLocal=false;
			break;

		case 'e':
			rotarLocal=false;
			rotarMundo=false;
			trasladarMundo=false;
			trasladarLocal=false;
			escalaMundo=true;
			escalaLocal=false;
		break;
		case 'j':
			
			rotarLocal=false;
			rotarMundo=false;
			trasladarMundo=false;
			trasladarLocal=false;
			escalaMundo=false;
			escalaLocal=true;
		break;
		//------------------Control de Triangulos-----------------------------------------
		case 'x'://retrocede de triangulo
			if( actual > 0 )
              actual -=1;
		break;

		case 'c':// avanza triangulo
			if( actual < (model.size()-1))
              actual +=1;
		break;

		case 'q':
			triangulo=true;
			poligono=false;
		break;

		case 'w':
			triangulo=false;
			poligono=true;
		break;
		/*case 'z'://triangulo nuevo
			total += 1;
            actual =  total;
            Matrix33 ste;
            ste.setIdentity();
            Triangulos es = Triangulos();
            t.push_back(es);             
	        model.push_back(ste);
		break;*/
		case 'a':
			if(poligono){
			total += 1;
            actual =  total;
            Matrix33 pe;
            pe.setIdentity();
            Poligonos ep = Poligonos();
            p.push_back(ep);             
	        model.push_back(pe);
			}

		break;
	}
}


void keyboard_special(int k, int x, int y)
{
	char changed = 0;
	switch (k)
	{
		case GLUT_KEY_UP:
			
			y_pos = +1.5;
			//-------------Mundo-------------------------------
			if (trasladarMundo){ translateWorld(0.0, y_pos); }
			if(escalaMundo)     { scaleWorld(1.02,1.02);     }

			//-------------Local--------------------------------
			if(trasladarLocal) { translateLocal(0.0, y_pos); }
			if(escalaLocal)     { scaleLocal(1.02,1.02);     }
			
		break;

		case GLUT_KEY_DOWN:

			y_pos = -1.5;
			//-------------Mundo--------------------------------
			if (trasladarMundo){ translateWorld(0.0, y_pos); }
			if(escalaMundo)     { scaleWorld(0.98,0.98);     }

			//-------------Local--------------------------------
			if(trasladarLocal){ translateLocal(0.0, y_pos);  }
			if(escalaLocal)    { scaleLocal(0.98,0.98);      }

		break;
 
	
		case GLUT_KEY_LEFT:
			
			x_pos = -1.5;
			//-------------Mundo--------------------------------
			if (trasladarMundo){ translateWorld(x_pos, 0.0); }
			if(rotarMundo)      { rotateWorld(-50);          }

			//-------------Local--------------------------------
			if(trasladarLocal) { translateLocal(x_pos, 0.0); }
			if(rotarLocal)      { rotateLocal(-50);          }
		break;
 

		case GLUT_KEY_RIGHT:

			x_pos = +1.5;
			//-------------Mundo---------------------------------
			if (trasladarMundo){ translateWorld(x_pos, 0.0); }
			if(rotarMundo)      { rotateWorld(+50);          }

			//-------------Local---------------------------------
			if(trasladarLocal){ translateLocal(x_pos, 0.0);  }
			if(rotarLocal)     { rotateLocal(+50);           }
			
		break;
 
		default:
			break;
	}
}



void init(void)
{
	loadIdentity();
	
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
