#ifdef WIN32 //if we are under windows...
//we need to have this include
#include <windows.h>
#endif

//include GLUT
#include <GL/glut.h>

//include Math
#include <math.h>

//set the macros for the window size
#define SIZEX 500
#define SIZEY 500

//Defino pi
#define Pi 3.14159265f

float vel = 0.0;

float angle1i=((4*Pi)/6.0f);
float angle1f=((2.0f*Pi)+(Pi/4.0f));
float angle2i=((Pi)/2.0f);
float angle2f=((2.0f*Pi)+(Pi/3.0f));
float angle3i=((Pi)/2.0f);
float angle3f=(2.0f*Pi+((Pi)/2.0f));
GLfloat movimientoX = -0.5f;

//initializing stuff
void init(void)
{
    glDisable( GL_DEPTH_TEST ); //triangles have two sides
glDisable( GL_CULL_FACE ); //triangles have two sides

}

//this function updates the coordinates system
void onReshape(int w, int h)
{
//range is the value from which the coordinates system goes, -range to
+range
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

//process key strokes
void onKey(unsigned char key, int x, int y)
{
    switch (key)
{ //example of keyboard input
case '0':
//glClearColor(0,0,0,0);
vel= 0.1;
 break;
case '1':
//glClearColor(0.2,0,0,0);
vel= 0.3;
break;
case '2':
//glClearColor(0,0.2,0,0);
vel=0.5;
break;
case '3': glClearColor(0,0,0.2,0);
vel= 0.01;
break;

case 27: exit(0); //ESC key
break;
}
}

void cercle(float xo, float yo, float radius){

    glBegin(GL_TRIANGLE_FAN);

    glVertex2f(xo, yo);
    float angle;
    float x;
    float y;
    for(angle = 0.0f; angle <(2.0f*Pi); angle = angle + (Pi/90.0))
{
// Calcula la posicion de x,y del siguiente vertice
        x = xo+(radius*sin(angle));
        y = yo+(radius*cos(angle));
        glVertex2f(x, y);
    }
    glVertex2f(xo, radius);
    glEnd();
}

void pacman(float xo)
{
float angle,anglei,anglef;
    float x;
    float y,yo,radius;
yo=(-0.3);
radius= 0.30;
if(xo <= (-0.3)){
anglei=angle1i;
anglef=angle1f;
glColor3f(100.0,0.19,100.0);
cercle(-0.3,-0.3,0.050);
cercle(0.5,-0.3,0.050);
cercle(0.8,-0.3,0.050);

}
else if(xo<= 0.5){
anglei=angle2i;
anglef=angle2f;
glColor3f(100.0,0.19,100.0);
cercle(0.5,-0.3,0.050);
cercle(0.8,-0.3,0.050);
}
else if(xo<= 0.8){
anglei=angle3i;
anglef=angle3f;
glColor3f(100.0,0.19,100.0);
cercle(0.8,-0.3,0.050);

}
else{
anglei=angle3i;
anglef=angle3f;
}

    glBegin(GL_TRIANGLE_FAN);
glColor3f(255.0f,234.0f,0.0f);
    glVertex2f(xo, yo);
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

//
******************************************************************************
void cielo(){

glBegin(GL_QUADS);
glColor3f(0.0f, 128.0f, 255.0f );
glVertex3f(-2.0f, 1.0f, 0.0f); // Top Left
glVertex3f( 2.0f, 1.0f, 0.0f); // Top Right
glVertex3f( 2.0f,-0.5f, 0.0f); // Bottom Right
glVertex3f(-2.0f,-0.5f, 0.0f);
glEnd();

}
void suelo(){
glBegin(GL_QUADS);
glColor3f(0.4, 0.19, 0.0);
glVertex3f(-2.0f, -0.50f, 0.0f); // Top Left
glVertex3f( 2.0f, -0.50f, 0.0f); // Top Right
glVertex3f( 2.0f,-1.0f, 0.0f); // Bottom Right
glVertex3f(-2.0f,-1.0f, 0.0f);
glEnd();
}
void montanyas()
{
int i;
glBegin(GL_TRIANGLES);
glColor3f(0.0f, 100.0f, 0.0f );
for(i = -1; i <3; i++){
glVertex2d( -2.5f+i, -0.5f );
glVertex2d( 0.5f+i, -0.5f );
glVertex2d( 0.0f+i, 0.5f );
}
glEnd();
}
void paisaje(){
cielo();
suelo();
montanyas();
}
//*******************************************************************************************

//Render one frame
void render(void)
{
glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

paisaje();
 float k;
for(k=-2; k<=2; k+=0.08){
 pacman(movimientoX);
}

    glFlush();
    glutSwapBuffers();
movimientoX+=0.01f;
}

int main(int argc, char **argv)
{

    glutInit(&argc, argv);
    glutInitDisplayMode( GLUT_RGB | GLUT_DEPTH | GLUT_DOUBLE );
    glutInitWindowSize(SIZEX, SIZEY);
    glutCreateWindow("******* P1 INFOGRAFIA I: Tomas & Juan Pacman
 *******");

    init();

glutDisplayFunc(render);
    glutReshapeFunc(onReshape);
glutIdleFunc(render);
glutKeyboardFunc(onKey);
    glutMainLoop();

return 0;

}
