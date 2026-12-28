#ifdef WIN32 //if we are under windows...
//we need to have this include
#include <windows.h>
#endif


//********************************** Library **********************************
//include GLUT
#include <GL/glut.h>
#include <math.h>
//******************************************************************************
//set the macros for the window size
#define SIZEX 500
#define SIZEY 500

/*******************************************************************************
*		              Infografia I: Practica 1- UPF								*
*																				*
*				Tomás Bueno Marín			68462								*
*				Juan Chaur Manzanares		68507								*
*																				*
*																				*
****************************************************************************** */



//We define Pi as:
#define Pi 3.14159265f

// vel and velInicial are variables we use in order to move our character
float vel = 0.01;
float velInicial = vel;

// variables that allow to move our character. They are used to redraw the scenary
GLfloat PacmanMovement=-1.0f;
GLfloat EnemyMovement=-2.0f;
GLfloat EnemyMovementY = -0.3;

// These are angles we use to create movement to pacman's mouth
float angle1i=((4*Pi)/6.0f);
float angle1f=((2.0f*Pi)+(Pi/4.0f));
float angle2i=(((Pi)/2.0f)+((Pi)/12));
float angle2f=((2.0f*Pi)+(Pi/3.0f));
float angle3i=((Pi)/2.0f);
float angle3f=(((4.0*Pi)/2.0)+((Pi)/2.0f));

// Yellow color
float c1 = 255.0f;
float c2 = 234.0f;
float c3 = 0.0f;
//******************************************************************************


//initializing stuff
void init(void)
{
    glDisable( GL_DEPTH_TEST ); //triangles have two sides
	glDisable( GL_CULL_FACE ); //triangles have two sides
}

//this function updates the coordinates system
void onReshape(int w, int h)
{
//range is the value from which the coordinates system goes, -range to +range
float range = 1.0f;

// Prevent a divide by zero
if(h == 0) h = 1;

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


//********************* Interaction: Keyboard & mouse ********************************************
//process key strokes
void onKey(unsigned char key, int x, int y)
{
    switch (key)
{ //**********************************  Keyboard *************************************************
	
case '0': 
			vel= (-vel);		
	break;
case '1': 
			vel= 0.005;	
	break;
case '2': 
			vel=0.001;
	break;
case '3':  
			vel= 0.05;
		break;
case '4':
			vel=0.0;
    break;
case '5':
			vel=velInicial;
	break;
case '6':
		  c1 = 255.0f;
          c2 = 234.0f;
          c3= 0.0f;
		
	break;

case 27: exit(0); //ESC key
break;
}
}

//*****************************  mouse *************************************************
void mouse(int btn, int state, int x, int y){
  if (state == GLUT_DOWN){
      if (btn == GLUT_LEFT_BUTTON){
      c1 = 100.0f;
      c2 = 0.0f;
      c3 = 0.0f;
      }
      if (btn == GLUT_RIGHT_BUTTON){
      c1 = 0.0f;
      c2 = 0.0f;
      c3 = 100.0f;
      }
    }
}
//***************************** CERCLE **********************************************************************
void cercle(float xo, float yo, float radius){
   
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(xo, yo);
    float angle;
    float x;
    float y;
    for(angle = 0.0f; angle <=(2.0f*Pi); angle = angle + (Pi/90.0))
	{
		// Calcula la posicion de x,y del siguiente vertice
        x = xo+(radius*sin(angle));
        y = yo+(radius*cos(angle));   
        glVertex2f(x, y);
    }
    glVertex2f(xo, radius);
    glEnd();    
}
//*************************************  PACMAN  ***********************************************************
void pacman(float xo, float c1, float c2, float c3)
{
	float angle,anglei,anglef;
    float x;
    float y,yo,radius;
	
	yo=(-0.3);
	radius= 0.30;
	//************************Conditions of mouth movement****************************************************
	if(xo <= (-0.3)){
		anglei=angle1i;
		anglef=angle1f;
		// Cookies we made
		glColor3f(100.0,0.19,100.0);
		cercle(-0.3,-0.3,0.050);
		cercle(0.5,-0.3,0.050);
		cercle(0.8,-0.3,0.050);
	}
	else if(xo<= 0.5){
		anglei=angle2i;
		anglef=angle2f;
		// Cookies we made
		glColor3f(100.0,0.19,100.0);
		cercle(0.5,-0.3,0.050);
		cercle(0.8,-0.3,0.050);
	}
	else if(xo<= 0.8){
		anglei=angle3i;
		anglef=angle3f;
		// Cookies we made
		glColor3f(100.0,0.19,100.0);
		cercle(0.8,-0.3,0.050);

	}
	else{
		anglei=angle3i;
		anglef=angle3f;
	}
    glBegin(GL_TRIANGLE_FAN);
	 // Pacman's color
    glColor3f(c1,c2,c3);
    glVertex2f(xo, yo);
	
	// This function is like the cercle one, the difference is the angles we want to draw.
	for(angle = anglei; angle <= anglef; angle = angle + (Pi/100)){ 
		// Calcula la posicion de x,y del siguiente vertice
        x = xo+(radius*sin(angle));
        y = yo+(radius*cos(angle)); 
        // Siguiente vertice para el TRIANGLEFAN
        glVertex2f(x, y);
    }
    glEnd();
	//Creo el circulo del ojo
	float ojox =xo;
	float ojoy= yo+0.2;
	glColor3f(0.0f, 0.0f, 0.0f );
	cercle(ojox,ojoy,0.050);
}
//*************************************  ENEMY  ***********************************************************
void enemy(float x){
	float y, radius;
	radius=0.19;
	y=(-0.3);
	glColor3f(0.4,0.1,1.0);
	cercle(x,y,radius);
	//:::::::::::::: "Patas" ::::::::::::::::::::::
	// Izquierda
	glBegin(GL_TRIANGLES);
	glVertex2d((x-radius),y);
	glVertex2d((x+radius),y);       
	glVertex2d((x-radius),(y-0.28));
	glEnd();
	//derecha
	glBegin(GL_TRIANGLES);
	glVertex2d((x+radius),y);
	glVertex2d((x-radius),y);       
	glVertex2d((x+radius),(y-0.28));
	glEnd();
	//Centro
	glBegin(GL_TRIANGLES);
	glVertex2d((x+radius),y);
	glVertex2d((x-radius),y);       
	glVertex2d(x,(y-0.28));
	glEnd();

	//::::::::::: ojos ::::::::::::::::::::::::::::
	// izquierdo
	glColor3f(1.0, 1.0, 1.0);
	cercle(x-0.1,y+0.025,0.08);
	glColor3f(0.0, 0.0, 0.0);
	cercle(x-0.085,y+0.025,0.05);
	// Derecho
	glColor3f(1.0, 1.0, 1.0);
	cercle(x+0.08,y+0.025,0.08);
	glColor3f(0.0, 0.0, 0.0);
	cercle(x+0.1,y+0.025,0.05);	
}

// **********************************  CLOUDS **************************************************************
void nube(float xo, float yo){
	float i;
	glColor3f(1.0f, 1.0f, 1.0f );
	for(i=0.0; i<=0.3;i+=0.086)
	{
		cercle(xo+i,yo,0.07);	
	}

}
//************************************ THE SKY  **************************************************************
void cielo(){

	glBegin(GL_QUADS);
	glColor3f(0.0f, 0.2f, 0.8f );
	glVertex3f(-2.0f, 1.0f, 0.0f); // Top Left
	glVertex3f( 2.0f, 1.0f, 0.0f); // Top Right
	glColor3f(0.0f, 0.0f, 0.1f );
	glVertex3f( 2.0f,-0.5f, 0.0f); // Bottom Right
	glVertex3f(-2.0f,-0.5f, 0.0f);
	glEnd();

	// we make the sun's cercle
	glColor3f(255.0f,234.0f,0.0f);
	cercle(0.8,0.8,0.2);

	// we call nubes function
	nube(-0.7,0.8);
	nube(-0.3,0.5);
	nube(0.5,0.74);
	nube(-1.5,0.5);
}
//************************************ THE GROUND  **************************************************************
void suelo(){
	glBegin(GL_QUADS);
	glColor3f(0.4, 0.19, 0.0);
	glVertex3f(-2.0f, -0.50f, 0.0f); // Top Left
	glVertex3f( 2.0f, -0.50f, 0.0f); // Top Right
	glColor3f(0.2, 0.19, 0.0);
	glVertex3f( 2.0f,-1.0f, 0.0f); // Bottom Right
	glVertex3f(-2.0f,-1.0f, 0.0f); // Bottom Left
	glEnd();
	// Linea entre montañas y suelo
	glBegin(GL_LINES);
	glColor3f(0.0, 0.0, 0.0);
	glVertex3f(-2.0f, -0.50f, 0.0f);
	glVertex3f(2.0f, -0.50f, 0.0f);
	glEnd();
	// Puntos del suelo
	glPointSize(3.0f);
	glBegin(GL_POINTS);
	glColor3f(0.0, 0.0, 0.0);
	float h,p;
	for (h=-2.0;h<2.0;h+=0.1)
	{
		for(p=-0.59;p>-2;p-=0.1){
			glVertex2f(h,p);
		}
	}
	
	glEnd();
}
//************************************ THE MOUNTAINS  **************************************************************
void montanyas(){

	// faraway mountain
	glBegin(GL_TRIANGLES);
	int i;
	for(i = -1; i <3; i++){
		glColor3f(0.4f, 100.0f, 0.0f );
			glVertex2d( -2.5f+i, -0.5f );
			glColor3f(0.0f, 0.8f, 0.1f );
			glVertex2d( 0.5f+i, -0.5f );       
			glVertex2d( 0.0f+i, 0.5f );
	}
	glEnd();

	//nearby mountain
	glBegin(GL_TRIANGLES);
	int z;
	for(z = -1; z <3; z++){
		glColor3f(0.0f, 100.0f, 0.0f );
			glVertex2d( -0.5f+z, -0.5f );
			glColor3f(0.0f, 100.0f, 0.4f );
			glVertex2d( 2.4f+z, -0.5f );       
			glVertex2d( 0.5f+z, 0.6f );
	}
	glEnd();


	// trees
	glBegin(GL_QUADS);
	glColor3f(0.4, 0.2, 0.0);
	glVertex3f(-0.5f, -0.4f, 0.0f); // Top Left
	glVertex3f( -0.4f, -0.4f, 0.0f); // Top Right
	glVertex3f( -0.4f,-0.5f, 0.0f); // Bottom Right
	glVertex3f(-0.5f,-0.5f, 0.0f);	// Bottom Left

	glVertex3f(0.4, -0.4f, 0.0f); // Top Left
	glVertex3f( 0.5f, -0.4f, 0.0f); // Top Right
	glVertex3f( 0.5f,-0.5f, 0.0f); // Bottom Right
	glVertex3f(0.4f,-0.5f, 0.0f); // Bottom Left
	glEnd();

	//derecha
	glBegin(GL_TRIANGLES);
	glColor3f(0.0,0.8,0.5);
	glVertex2d(0.45 ,-0.2 );
	glVertex2d( 0.3,-0.4  );       
	glVertex2d( 0.6,-0.4  );
	glEnd();
	glBegin(GL_TRIANGLES);
	glVertex2d(0.45 ,-0.1 );
	glVertex2d( 0.35,-0.3  );       
	glVertex2d( 0.55,-0.3  );

	// izquierda
	glVertex2d(-0.45 ,-0.2 );
	glVertex2d( -0.6,-0.4  );       
	glVertex2d( -0.3,-0.4  );
	glEnd();
	glBegin(GL_TRIANGLES);
	glVertex2d(-0.45 ,-0.1 );
	glVertex2d( -0.55,-0.3  );       
	glVertex2d( -0.35,-0.3  );

	glEnd();

}
//***********************************  THE LANDSCAPE  ********************************************************
void paisaje(){
	cielo();
	suelo();
	montanyas();
}
//*******************************************************************************************

//Render one frame
void render(void)
{
	//Clear the window and the depth buffer
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);


	
	paisaje();
	pacman(PacmanMovement,c1,c2,c3);
	enemy(PacmanMovement+EnemyMovement);
    

	glFlush();
	glutPostRedisplay(); // Refresca la pantalla
	glutSwapBuffers();
	
}
// Cuando no pasa nada llamamos a esta funcion
void idle(){
		
		PacmanMovement+=vel;
		EnemyMovement=-1.0;
	
		if (PacmanMovement > 3.0){
			PacmanMovement=-2;
			EnemyMovement= -2.0;
		}
		if (PacmanMovement < -2.0){
			PacmanMovement= 2.0;
			EnemyMovement= 2.0;
		}
}


int main(int argc, char **argv)
{
//init all OpenGL stuff
    glutInit(&argc, argv); //init GLUT
    glutInitDisplayMode( GLUT_RGB | GLUT_DEPTH | GLUT_DOUBLE ); //init framebuffer properties
    glutInitWindowSize(SIZEX, SIZEY); //init window dimensions
	glutCreateWindow("***::::::::::  P1 INFOGRAFIA I: PACMAN©   ->Tomas & Juan<-  ::::::::::***"); //create window

//now that we have the window we can set the opengl state
    init();

//set the callbacks
    glutReshapeFunc(onReshape); //when the window shape changes (resizing)
	glutKeyboardFunc(onKey);  //when a key is pressed or released
    glutMouseFunc(mouse);      //when the mouse is clicked
    glutDisplayFunc(render);  //render a frame
    glutIdleFunc(idle);  //what to do when nothing happens

//start the GLUT mainloop (this function will be executed in a loop)
    glutMainLoop(); 

return 0;
}