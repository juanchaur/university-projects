#include <time.h>


#include <iostream> //to output


#include <iostream> //to output
#include "spline.h"
#include "camera.h"
#include "decals.h"
#include "texture.h"
#include "shader.h"

// local defines
#define LEFTMOUSE 0
#define MIDDLEMOUSE 1
#define RIGHTMOUSE 2

#define WINDOW_WIDTH 500
#define WINDOW_HEIGHT 500

Matrix44 model;
Camera* camera = NULL;
Camera camera3D;

int g_buttons[3];
int g_mouse_x,g_mouse_y;

Mesh* mesh = NULL;
Mesh* curve = NULL;
Mesh* curveMesh = NULL;
Splines* splines = NULL;

bool debug;
bool visualizeSplines;
bool visualizePoints;

Points pressedPoints;
Vector3 * temp_complementari;
float speed;
//-------------------------------------------------------

//----shaders
Texture* texture = new Texture();
Shader* s = NULL;
Shader* s2 = NULL;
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

Texture* carretera;
float variable_height = 150;
float aux_height = 10;


// *********************************




void init(void)
{
	//inicialize all global variables
	mesh = new Mesh();
	curveMesh = new Mesh();
	splines = new Splines();

	debug = false;
	visualizeSplines = true;
	visualizePoints = true;


	temp_complementari = NULL;
	speed = 10;

	srand(time(NULL));
	
	//camera settings
	camera3D.lookAt(Vector3(0,250,250),Vector3(0,0,0), Vector3(0,1,0));
	camera3D.setPerspective(70,1,0.1,10000);
	camera3D.eye = Vector3(100,200,250);

	camera = &camera3D;

	mesh->loadUsingParser("mesh.txt");
	mesh->computeNormals();
	//--
	Shader::init();
	s = new Shader();
	s2 = new Shader();
	bool isOk = s->load("shaders/mountain.vs", "shaders/mountain.ps");
	assert(isOk);
	bool isOk2 = s2->load("shaders/carretera.vs", "shaders/carretera.ps");
	assert(isOk2);

	//OpenGL flags
	glDisable( GL_CULL_FACE );
	glEnable( GL_DEPTH_TEST );

	snow = texture->load("snow3.tga");
	water = texture->load("water.tga");
	water2 = texture->load("water1.tga");
	water3 = texture->load("water2.tga");
	rock = texture->load("rock.tga");
	rock2 = texture->load("rock2.tga");
	rock3 = texture->load("rock3.tga");
	grass = texture->load("grass.tga");
	grass2 = texture->load("grass.tga");
	grass3 = texture->load("grass2.tga");
	tierra = texture->load("tierra.tga");
	tierra3 = texture->load("tierra_rocas.tga");
	tierra2 = texture->load("rocasjavi.tga");
	//carretera = texture->load("road.tga");//Textura Javi
	//carretera = texture->load("carretera1.tga"); // No mola, muy simple
	carretera = texture->load("carretera2.tga"); //Muy guapa, pero sin alpha

	model.setIdentity();
}


void drawPressedPoints()
{
	glBegin(GL_POINTS);
	glColor3d(1,0,0);
	for (int i = 0; i < pressedPoints.size(); i++)
		glVertex3f(pressedPoints[i].x, pressedPoints[i].y ,pressedPoints[i].z);
	glEnd();
	//----PETA!!!!!!!!!!
	if (temp_complementari != NULL)
		temp_complementari->render();
}

void drawRoad(Matrix44 mvp)
{
	if(!debug)
	{
		glEnable(GL_DEPTH_TEST);
		glDepthFunc(GL_LEQUAL);
		glEnable (GL_BLEND);
		glBlendFunc (GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		s2->enable();
		s2->setMatrix44("mvp", mvp.m);
		s2->setTexture("tierramap3", carretera->texture_id);
		curveMesh->render_road();
		
	}
	curveMesh->render_road(debug);
	
	if (!debug)
	{
		s2->disable();
		glDisable(GL_BLEND);
		glEnable(GL_DEPTH_TEST);
	}
	
}
void drawTerrain(Matrix44 mvp)
{	
	if(!debug)
	{
		s->enable();
		s->setMatrix44("mvp", mvp.m);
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
		//mesh->render(debug);
		//s->disable();
	}
	mesh->render(debug, false);
	if(debug)s->disable();
	
	
}
//what to do when the image has to be draw
void onDraw(void)
{
	//set the clear color (the background color)
	glClearColor(0.0, 0.0, 0.0, 1.0);

	// Clear the window and the depth buffer
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	camera->set();
	Matrix44 mvp = camera->view_matrix*camera->projection_matrix;
	

	glColor3d(1,1,1);
	//mesh->render(debug);
	drawTerrain(mvp);
	drawRoad(mvp);	
	if (curve != NULL && visualizeSplines)
	{
		glColor3d(0,0,1);
		curve->render(true, true);	
	} 
	if (visualizePoints)
	{
		glColor3f(0.3,1,0.5);
		glPointSize(5);
		drawPressedPoints();
	}

	

	//swap between front buffer and back buffer
	glutSwapBuffers();
}


//what to do on a window reshape
static void onReshape(int w, int h)
{
	// Set Viewport to window dimensions
    glViewport(0, 0, w, h);

	//Set the Camera
	camera->aspect = w/(float)h;
	camera->updateProjectionMatrix();
}

//what to do on a key event
void onKeyEvent(unsigned char key, int x, int y)
{
    switch (key) 
	{
		case 27: exit(0); break; //ESC
		case 'w': camera->move(Vector3(0,0,speed)); break;
		case 's': camera->move(Vector3(0,0,-speed)); break;
		case 'a': camera->move(Vector3(speed,0,0)); break;
		case 'd': camera->move(Vector3(-speed,0,0)); break;
		case 'q': camera->rotate(-0.1, camera->up ); break;
		case 'e': camera->rotate(0.1, camera->up ); break;
		case 'z': camera->rotate(-0.1, camera->getLocalVector(Vector3(1,0,0)) ); break;
		case 'x': camera->rotate(0.1, camera->getLocalVector(Vector3(1,0,0)) ); break;
		case 'D': if (debug) debug = false; 
				  else debug = true; 
				  break;
		case 'r':
			pressedPoints.clear();
			delete splines;
			delete curveMesh;
			delete curve;
			
			curveMesh = new Mesh();
			splines = new Splines();
			curve = NULL;
		
			debug = false;
			visualizeSplines = true;
			visualizePoints = true;

			temp_complementari = NULL;
			speed = 10;
			break;
		case 'g':
		case 'G':
			curveMesh = meshAgainstMesh(mesh, curve);
			curveMesh->model.setIdentity();
			curveMesh->model.traslate(0,50,0);
			curveMesh->elevateMesh(0.1);
			break;
		case 'p': visualizePoints = visualizePoints ? false : true; break;
		case 'v': visualizeSplines = visualizeSplines ? false : true; break;
		case '-':
			speed -= 0.5;
			if (speed <= 0) speed = 0.01;
			break;
		case '+':
			speed += 0.5;
			if (speed > 20) speed = 20;
			break;
		case 'o':
			std::cout << "DEGUG\n";
			break;
	}
}


void motion(int x, int y)
{
	int dx = x - g_mouse_x;
	int dy = y - g_mouse_y;

	if (g_buttons[LEFTMOUSE] == 1)
	{
		Vector3 c = camera->center;
		Matrix44 matRotation;
		if( dy != 0 )
		{
			Vector3 right = camera->center - camera->eye;
			right.normalize();
			right = right.cross(camera->up);

			camera->rotate((float) dy/(float)500, right);
		}
		if( dx != 0 )
		{
			camera->rotate((float) dx/(float)500, camera->up);	
		}
	}
	if (g_buttons[MIDDLEMOUSE] == 1)
	{
		if (dy != 0)
		{
			speed -= dy/50.0;
			if (speed < 0) speed = 0.05;
			std::cout << speed << std::endl;
		}
		variable_height += dy;

		std::cout << variable_height << std::endl;
	}

	g_mouse_x = x;
	g_mouse_y = y;
}

void mouse(int button, int state, int x, int y)
{
    g_mouse_x = x;
    g_mouse_y = y;


	int view_port[4];
		
	double dirx, diry, dirz;
	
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

	if (g_buttons[RIGHTMOUSE] == 1)
	{
		Vector3 p(g_mouse_x - WINDOW_WIDTH/2, 0, WINDOW_HEIGHT/2-g_mouse_y);
		
		view_port[0] = 0;
		view_port[1] = 0;
		view_port[2] = WINDOW_WIDTH;
		view_port[3] = WINDOW_HEIGHT;

		double view[16], projection[16];
		camera->view_matrix.matrixToDoubleArray(view);
		camera->projection_matrix.matrixToDoubleArray(projection);

		gluUnProject(x,WINDOW_HEIGHT - y,1.,view, projection, view_port, &dirx, &diry, &dirz);

		
		Vector3 begin = camera->eye;
		Vector3 end(dirx, diry, dirz);

		Segmento s(begin, end);
		
		int nearestPoint = -1;
		Vector3 temp;
		float min_distance;

		for (int i = 0; i < mesh->getNumberOfTriangles(); i++)
			if(s.intersectsTriangle(mesh, i, temp))
			{
				float temp_distance = distanceFromCamera(camera, temp);
				if (nearestPoint == -1 || temp_distance < min_distance)
				{
					nearestPoint = i;
					min_distance = temp_distance;
				}
			}


		Vector3 colissionedPoint;

		s.intersectsTriangle(mesh, nearestPoint, colissionedPoint);


		float y_temp = colissionedPoint.y;
		colissionedPoint.y = 0;

		if (temp_complementari == NULL)
		{
			temp_complementari = splines->addPoint(colissionedPoint);
			if (temp_complementari != NULL)
			{
				Segmento Y(Vector3(temp_complementari->x,1000,temp_complementari->z), Vector3(temp_complementari->x,-1000,temp_complementari->z));
				for (int i = 0; i < mesh->getNumberOfPoints(); i++)
				{
					if (Y.intersectsTriangle(mesh, i, *temp_complementari))
						break;
				}
			}
		}
		else
		{
			pressedPoints.push_back(*temp_complementari);
			Vector3 temp(temp_complementari->x, 0, temp_complementari->z);
			splines->addPoint(temp);
			splines->addPoint(colissionedPoint);
			pressedPoints.push_back(*temp_complementari);
			delete temp_complementari;
			temp_complementari = NULL;
		}

		colissionedPoint.y = y_temp;

		pressedPoints.push_back(colissionedPoint);

		if (pressedPoints.size() >= 4 && temp_complementari != NULL)
		{
			curve = splines->createMesh(0.1, 5.0);
			curve->model.setTranslation(0,50,0);
		}
	}
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode( GLUT_RGB | GLUT_DEPTH | GLUT_DOUBLE );
    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
    glutCreateWindow("Cool Roads");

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
