#include "spline.h"



/***********************************************************************************************************
************************************************************************************************************
**********************************************SPLINE CLASS**************************************************
************************************************************************************************************
***********************************************************************************************************/
Spline::Spline():
length(0)
{
}

Spline::~Spline()
{
}


/*****************************************************
***********************GETTERS************************
*****************************************************/

int Spline::getNumberOfPoints()
{
	return points.size();
}

float Spline::getLength()
{
	return length;
}

Vector3 Spline::getPoint(int i)
{
	if (i >= 0 && i < 4)
	{
		return points[i];
	} else
	{
		std::cout << "ERROR:  Spline::getPoint  p: " << i << std::endl;
		int i; 
		std::cin >> i;
		exit(0);
	}
}

Vector3 Spline::getInterpolatedPoint(float t)
{
	float polinomis [4];
	
	polinomis [0] = (1 - t)*(1 - t)*(1 - t);
	polinomis [1] = 3*t*(1 - t)*(1 - t);
	polinomis [2] = 3*t*t*(1 - t);
	polinomis [3] = t*t*t;

	return ((points [0] * polinomis [0]) + (points [1] * polinomis [1]) + (points [2] * polinomis [2]) + (points [3] * polinomis [3]));
}

Vector3 Spline::getInterpolatedDerivade(float t, float width)
{
	float delta = 0.00001;

	Vector3 p0 = getInterpolatedPoint(t);
	Vector3 p1 = getInterpolatedPoint(t+delta);

	Vector3 tangen = p0-p1;
	tangen.normalize();

	return tangen.cross(Vector3(0,1,0))*width + p0;
}

/*****************************************************
***********************SETTERS************************
*****************************************************/


/*****************************************************
*********************OTHER METHODS********************
*****************************************************/

void Spline::render(int quality)
{
	glColor3f(0.3,0.3,0.3);

	if (quality < 0) quality = getLength();

	if (points.size() == 4)
	{
		glBegin(GL_LINE_STRIP);
		for (float i = 0; i <= 1; i+= 1.0/(float)quality)
		{
			Vector3 p = getInterpolatedPoint(i);
			glVertex2d(p.x, p.z);
		}
		glVertex2d(points[3].x, points[3].z);
		glEnd();
	}
}

void Spline::addPoint(Vector3 p)
{
	points.push_back(p);

	if (points.size() == 4)
	{
		float l = 0;
		Vector3 p = getInterpolatedPoint(0), temp;
		for (float t = 1.0/20.0; t <= 1.0; t += 1.0/200.0)
		{
			temp = getInterpolatedPoint(t);
			l += (p - temp).length();
			p = temp;
		}
		length = l;
	}

	if (points.size() > 4)
	{
		std::cout << "ERROR: Spline::addPoint  massa punts en una corba --> ";
		p.print();
		int i;
		std::cin >> i;
		exit(0);
	}
}


/***********************************************************************************************************
************************************************************************************************************
**********************************************SPLINE CLASS**************************************************
************************************************************************************************************
***********************************************************************************************************/


Splines::Splines()
{
}

Splines::~Splines()
{
}

/*****************************************************
***********************GETTERS************************
*****************************************************/



/*****************************************************
***********************SETTERS************************
*****************************************************/



/*****************************************************
*********************OTHER METHODS********************
*****************************************************/

void Splines::render(float quality)
{
	for (int i = 0; i < splines.size(); i++)
		splines[i].render(quality);

	if (temp.size() == 0 && splines.size() != 0)
	{

		Vector3 complementari = splines[splines.size()-1].getPoint(3)*2-splines[splines.size()-1].getPoint(2);
		glColor3d(0,0,1);
		glBegin(GL_POINTS);
		glVertex2f(complementari.x, complementari.z);
		glEnd();
	}

	glBegin(GL_POINTS);
	for (int s = 0; s < splines.size(); s++)
	{
		if (quality < 0) quality = splines[s].getLength()/5;
		for (float t = 0; t <= 1; t+=1.0/quality)
		{
			Vector3 d = splines[s].getInterpolatedDerivade(t,10);
			glColor3d(1,0,1);
			glVertex2f(d.x, d.z);
			d = splines[s].getInterpolatedPoint(t)*2 - d;
			glColor3f(1,0,1);
			glVertex2f(d.x, d.z);
		}
	}
	glEnd();

}

Vector3* Splines::addPoint(Vector3 p)
{
	if (temp.size() == 0 && splines.size() != 0)
	{
		Vector3 complementari;
		complementari = splines[splines.size()-1].getPoint(3)*2 - splines[splines.size()-1].getPoint(2);

		if (p == complementari)
		{
			temp.push_back(splines[splines.size()-1].getPoint(3));
			temp.push_back(p);
		} else
		{
			std::cout << "ERROR:  Splines::addPoint  (punt diferent a complementari)  p: ";
			p.print();
			int i;
			std::cin >> i;
			exit(0);
		}
		return NULL;
	} else if(temp.size() < 3)
	{
		temp.push_back(p);
		return NULL;
	} else if (temp.size() == 3)
	{
		Vector3 *complementari = new Vector3();
		*complementari = (p*2 - temp[2]);

		Spline s;

		for (int i = 0; i < 3; i++)
			s.addPoint(temp[i]);
		
		s.addPoint(p);

		splines.push_back(s);

		temp.clear();

		return complementari;
	}

	int i;

	std::cout << "ERROR: Splines::addPoint  --> ";
	p.print();

	std::cin >> i;

	exit(0);
}

Mesh* Splines::createMesh(float quality, float width)
{
	float temp_quality = quality;
	Mesh* m = new Mesh();
	for (int s = 0; s < splines.size(); s++)
	{
		quality *= splines[s].getLength();
		float inc = 1.0/quality;
		for (float t = 0; t <= 1; t+=inc)
		{
			Vector3 p0 = splines[s].getInterpolatedDerivade(t,width);			
			Vector3 p1 = splines[s].getInterpolatedPoint(t)*2 - p0;
			Vector3 p2 = splines[s].getInterpolatedDerivade(t+inc, width);
			Vector3 p3 = splines[s].getInterpolatedPoint(t+inc)*2 - p2;
			
			unsigned int inici = m->getNumberOfPoints();
			/*----definimos las coordenadas de textura del cuadrado:
				p3---- p2
				|   /  |
				|  /   |
				p1----p0
				
			*/
			p0.setUVCoordinates(1.0f,0.0);
			p1.setUVCoordinates(0.0f,0.0);
			p2.setUVCoordinates(1.0f,1.0f);
			p3.setUVCoordinates(0.0f,1.0f);

	
			//----
			m->addPoint(p0);
			m->addPoint(p1);
			m->addPoint(p2);
			m->addPoint(p3);

			Triangle t1(inici, inici+2, inici+1);
			Triangle t2(inici+1, inici+3, inici+2);
			
			m->addTriangle(t1);
			m->addTriangle(t2);
		}
		quality = temp_quality;
	}

	m->setInitialTriangles(m->getNumberOfTriangles());

	return m;
}