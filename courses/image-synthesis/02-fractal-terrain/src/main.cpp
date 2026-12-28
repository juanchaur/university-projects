#include <time.h>
#include <cassert>


#include "framework.h"
#include "mesh.h"
#include "camera.h"
#include "texture.h"
#include "shader.h"
#include "water.h"



#include <iostream> //to output

// local defines
#define LEFTMOUSE 0
#define MIDDLEMOUSE 1
#define RIGHTMOUSE 2

#define WINDOW_WIDTH 500
#define WINDOW_HEIGHT 500

Matrix44 model;
Camera camera;
Texture* texture = new Texture();

Shader* s = NULL;
Shader* s2= NULL;

Vector3 light_position;
Vector3 light_color;
Vector3 light_position_Dos;
Vector3 light_color_Dos;
Vector3 difuse_light;
Vector3 ambient_light;
Vector3 specular_light;
Vector3 Ia;
float Ka, Kd, Ks, glossiness;
Vector3 Is;



int g_buttons[3];
int g_mouse_x,g_mouse_y;


//----Texturas de nieve
Texture* snow;
//----Texturas de roca
Texture* rock;
Texture* rock2;
Texture* rock3;
//----Texturas de cesped
Texture* grass;
Texture* grass2;
Texture* grass3;
//----Texturas de tierra
Texture* tierra;
Texture* tierra2;
Texture* tierra3;
//----Texturas de agua
Texture* water;
Texture* water2;
Texture* water3;

Mesh * mesh = NULL;

//shaders variables
bool debug = false;
bool normal = false;
float variable_height = 30;
float aux_height = 10;
long last_time = 0;


std::string file = "";

/*
//-------------Para el agua-------------
Water* agua;
int altura_Mar=-20;
const float default_waveLen = 1.0f;
float waveLen = default_waveLen;
const float waveHeight_step = 0.1f;
const float default_waveHeight = 1.0f;
float waveHeight = default_waveLen;

*/

void init(void)
{
	if (file == "") file = "scene_1.txt";

	srand(time(NULL));
	//programa = glCreateProgram();
	//----LIGHT 1
	light_position.set(200,150,300);
	light_color.set(0.7,0.7,0.7);
	
	//----LIGHT 2
	light_position_Dos.set(-200,100,0);//**
	light_color_Dos.set(0.6,0.20,0.09);
	//light_position_Dos.set(0,50,0);// Mola
	//light_position_Dos.set(-300,100,300);
	//light_color_Dos.set(0.9,0.7,0.7);
	//light_color_Dos.set(0.0,0.0,0.0);*/
	

	//------Ambiental--------
	Ka = 0.3f;
	//Ia.set(0.9,0.9,0.9);
	Ia.set(0.4,0.7,1.0);
	//-----Difusa------------
	Kd=0.9;
	
	//------Especular--------
	Ks=0.9;
	glossiness = 12.0f;
	//---------------------------

	//init the shader library, do this only once
	Shader::init();

	//Create a shader from two files
	s = new Shader();
	//s2= new Shader();	//---Shader para el agua

	bool isOk = s->load("shaders/mountain.vs", "shaders/mountain.ps");
	//bool isOk2 = s2->load("shaders/water.vs", "shaders/water.ps");

	assert(isOk);
	//assert(isOk2);

	//OpenGL flags
	glDisable( GL_CULL_FACE );
	glEnable( GL_DEPTH_TEST );



	//camera settings
	camera.lookAt(Vector3(0,250,250),Vector3(0,0,0), Vector3(0,1,0));
	camera.setPerspective(70,1,0.1,10000);

	last_time = getTime();

	//loading the scene
	mesh = new Mesh();
	mesh->loadUsingParser(file);

	snow = texture->load("snow3.tga");
	water = texture->load("water.tga");
	water2 = texture->load("water1.tga");
	water3 = texture->load("water2.tga");
	rock = texture->load("rock.tga");
	rock2 = texture->load("rock2.tga");
	rock3 = texture->load("rock3.tga");
	grass = texture->load("grass.tga");
	grass2 = texture->load("grass3.tga");
	grass3 = texture->load("grass2.tga");
	tierra = texture->load("tierra.tga");
	tierra3 = texture->load("tierra_rocas.tga");
	tierra2 = texture->load("rocasjavi.tga");
	

	model.setIdentity();

	last_time = getTime();
}



/*
//----Para el render del mar
void dibujaMar(Matrix44 mvp, float elapsed_time )
{
		
		s2->enable();
		s2->setMatrix44("mvp", mvp.m);
		s2->setTexture("Tex0", water->texture_id);
		s2->setTexture("Tex1", water1->texture_id);
		s2->setTexture("Tex2", water2->texture_id);
		s2->setFloat("Time",elapsed_time);
		s2->setFloat("WaveLen",waveLen);
		s2->setFloat("WaveHeight",waveHeight);
		s2->setMatrix44("model", model.m);
		agua->render(altura_Mar);
		
}*/
//what to do when the image has to be draw
void onDraw(void)
{
	//time between frames
	//this is helpful to avoid different speeds in different computers
	long current_time = getTime();
	//double elapsed_time = (current_time - last_time) * 0.0001; //in seconds
	double elapsed_time = (current_time - last_time) * 0.0003; //in seconds
	last_time = current_time;

	camera.set();

	//set the clear color (the background color)
	glClearColor(0.0, 0.0, 0.0, 1.0);
	// Clear the window and the depth buffer
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	
	glPointSize(5);
	glColor3f(light_color.x, light_color.y, light_color.z);
	glBegin( GL_POINTS );
		glVertex3f( light_position.x,light_position.y,light_position.z);
	glEnd();

	glPointSize(5);
	glColor3f(light_color_Dos.x, light_color_Dos.y, light_color_Dos.z);
	glBegin( GL_POINTS );
		glVertex3f( light_position_Dos.x,light_position_Dos.y,light_position_Dos.z);
	glEnd();

	int Ancho = 1000;
	int Altura = 1000;

	
	//before painting the object, we enable the shader
	//we need to have the shader enabled to upload vars
	Matrix44 mvp = camera.view_matrix*camera.projection_matrix;
	
	if (!debug)
	{

		s->enable();
	
		s->setMatrix44("mvp", mvp.m);
		s->setMatrix44("model", model.m);
		s->setMatrix44("normal_model", model.getRotationMatrix().m);
		
		//----Variables para la luz -----
		s->setVector3("light_position", light_position);
		s->setVector3("light_color_Dos", light_color_Dos);
		s->setVector3("light_position_Dos", light_position_Dos);
		
		s->setFloat("Ka",Ka);
		s->setVector3("Ia",Ia);
		s->setFloat("Kd",Kd);
		s->setVector3("Ii",light_color);
		s->setFloat("Ks",Ks);
		s->setVector3("eye",camera.eye);
		s->setFloat("glossiness",glossiness);
	
		//----Texturas -----
		s->setTexture("rockmap", rock->texture_id);
		s->setTexture("rockmap2", rock2->texture_id);
		s->setTexture("rockmap3", rock3->texture_id);

		s->setTexture("watermap", water->texture_id);
		s->setTexture("watermap2", water2->texture_id);
		s->setTexture("watermap3", water3->texture_id);

		s->setTexture("snowmap", snow->texture_id);
		
		s->setTexture("grassmap", grass->texture_id);
		s->setTexture("grassmap2", grass2->texture_id);
		s->setTexture("grassmap3", grass3->texture_id);

		s->setTexture("tierramap", tierra->texture_id);
		s->setTexture("tierramap2", tierra2->texture_id);
		s->setTexture("tierramap3", tierra3->texture_id);
		
		s->setFloat("scale", variable_height);

	}
	
	mesh->render(debug, normal);
	//dibujaMar(mvp, elapsed_time);
	if (!debug)
	{
		s->disable();
	}
	//swap between front buffer and back buffer
	glutSwapBuffers();

	model.rotate( elapsed_time, Vector3(1,1,1) );
}


//what to do on a window reshape
static void onReshape(int w, int h)
{
	// Set Viewport to window dimensions
    glViewport(0, 0, w, h);

	//Set the Camera
	camera.aspect = w/(float)h;
	camera.updateProjectionMatrix();
}

//what to do on a key event
void onKeyEvent(unsigned char key, int x, int y)
{
	float speed = 10;
    switch (key) 
	{
		case 27: exit(0); break; //ESC
		case 'w':  camera.move(Vector3(0,0,speed)); break;
		case 's':  camera.move(Vector3(0,0,-speed)); break;
		case 'a':  camera.move(Vector3(speed,0,0)); break;
		case 'd':  camera.move(Vector3(-speed,0,0)); break;
		case 'q':  camera.rotate(-0.1, camera.up ); break;
		case 'e':  camera.rotate(0.1, camera.up ); break;
		case 'z':  camera.rotate(-0.1, camera.getLocalVector(Vector3(1,0,0)) ); break;
		case 'x':  camera.rotate(0.1, camera.getLocalVector(Vector3(1,0,0)) ); break;
			
		case 'i':
			std::cout << "***************INFO DE LA MESH ACTUAL***************\n";
			std::cout << "Nombre maxim detall: " << mesh->getLod() << std::endl;
			std::cout << "Nombre triangles totals: " << mesh->getNumberOfTriangles() << std::endl;
			std::cout << "Actual: " << mesh->getRenderPointer() << std::endl;
			std::cout << "Nombre actual de triangles en pantalla: " << mesh->getNumberOfTrianglesWithLod(mesh->getRenderPointer()) << std::endl;
			std::cout << "\n";
			break;
		case 'n':
			mesh->calculateNewLod();
			mesh->computeNormals();
			break;
		case '8':
			mesh->setH(mesh->getH()-0.05);
			std::cout << mesh->getH() << std::endl;
			break;
		case '9':
			mesh->setH(mesh->getH()+0.05);
			std::cout << mesh->getH() << std::endl;
			break;
		case '0':
			std::cout << mesh->getH() << std::endl;
			break;
		case '+':
			mesh->increaseRenderPointer();
			break;
		case '-':
			mesh->decreaseRenderPointer();
			break;
		case 'g':
			mesh->getActualScene();
			break;
		case 'G':
			mesh->getScene();
			break;
		case 'D':
			if (debug) debug = false;
			else debug = true;
			break;
		case 'N':
				normal? (normal = false): (normal= true);
				break;
		case 'r':
			mesh->reset();
			delete mesh;
			mesh = NULL;
			std::cout << "Write the name of the scene you want to load (without .txt)\n";
			std::cin >> file;
			file = file + ".txt";

			init();
			break;
	}
}

void motion(int x, int y)
{
	int dx = x - g_mouse_x;
	int dy = y - g_mouse_y;
	//float ix = (float)x - (float)g_mouse_x;

	if (g_buttons[LEFTMOUSE] == 1)
	{
		Vector3 c = camera.center;
		Matrix44 matRotation;
		if( dy != 0 )
		{
			camera.rotate((float) dy/(float)500, camera.getLocalVector(Vector3(1,0,0)));
		}
		if( dx != 0 )
		{
			camera.rotate((float) dx/(float)500, camera.up);	
		}
	}

	if (g_buttons[MIDDLEMOUSE] == 1)
	{
		variable_height += dy;
	}

	g_mouse_x = x;
	g_mouse_y = y;
}

void mouse(int button, int state, int x, int y)
{
    g_mouse_x = x;
    g_mouse_y = y;
    switch (button) {
    case GLUT_LEFT_BUTTON:
        g_buttons[LEFTMOUSE] = (state == GLUT_DOWN);
        break;
    case GLUT_MIDDLE_BUTTON:
        g_buttons[MIDDLEMOUSE] = (state == GLUT_DOWN);
        break;
    case GLUT_RIGHT_BUTTON:
        g_buttons[RIGHTMOUSE] = (state == GLUT_DOWN);
        break;
    }
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode( GLUT_RGB | GLUT_DEPTH | GLUT_DOUBLE );
    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
    glutCreateWindow("Fractal Terrain: Midpoint Displacement");

    init();

    glutReshapeFunc(onReshape);
	glutKeyboardFunc(onKeyEvent);
	glutMouseFunc(mouse);
	glutMotionFunc(motion);
    glutDisplayFunc(onDraw);
	glutIdleFunc(onDraw);
    glutMainLoop();
	return 0;
}
