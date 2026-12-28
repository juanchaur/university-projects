#include "bspline.h"


/* *********************TO DO***********************************
Implementation ...
TODO...

************************************************************** */
void BSpline::clear ()
{
	ControlPoints.clear();
}
BSpline::BSpline() 
{
	ControlPoints.clear();
	segmentos = 0;
}

void BSpline::addPoint(Vector3 point) 
{
	ControlPoints.push_back(point);
}

int BSpline::getSegmentos() 
{
	return segmentos + 1;
}
void BSpline::calculaSegmentos()
{
       if(ControlPoints.size() < 4){
               segmentos = 0;
       }
       else if(ControlPoints.size() == 4){
               segmentos = 1;
       }else if(ControlPoints.size() > 4){
               segmentos = ControlPoints.size() - 3;
       }
}
Vector3 BSpline::getNormalizedInterpolatedPoint(float timeLocal) 
{	
	Vector3 puntosNormalizados;
	float realTime,t;
	int realSegment;
	calculaSegmentos();

	realTime= timeLocal * (segmentos);
	realSegment = (int) realTime;
	t = realTime - realSegment;
	int segment = realSegment +3;

	
	// Polinomios de Bernstein:
	float bbs0,bbs1,bbs2,bbs3;
	bbs3 = ((1-t)*(1-t)*(1-t))/6;
	bbs2 = (3*(t*t*t) - 6*(t*t) + 4)/6;
	bbs1 = (-3*(t*t*t) + 3*(t*t) + 3*t + 1)/6;
	bbs0 = (t*t*t)/6;

	puntosNormalizados = (ControlPoints[segment-3]* bbs3) + (ControlPoints[segment-2]*bbs2) + (ControlPoints[segment-1]*bbs1) + (ControlPoints[segment]*bbs0);
	return puntosNormalizados;
}

