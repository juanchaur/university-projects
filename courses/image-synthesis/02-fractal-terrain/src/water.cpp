#include "water.h"




void Water::render(int y)
{
	//int Ancho = 200;
	int Ancho = 1000;
	 glBegin(GL_POLYGON);
        {
            //float y = -20.0f;

               glNormal3f(0.0f, 1.0f, 0.0f);
			   glVertex3f(-Ancho, y, Ancho);
			   glNormal3f(0.5f, 0.2f, 1.0f);
               glVertex3f(-Ancho, y, -Ancho);
			   glNormal3f(0.1f, 0.4f, -0.5f);
               glVertex3f(Ancho, y, -Ancho);
			   glNormal3f(0.1f, 0.5f, 0.9f);
               glVertex3f(Ancho, y, Ancho);
            
        }
        glEnd();

	
}