#ifndef BSPLINE_H
#define BSPLINE_H

#include "framework.h"
#include <vector>

class BSpline
{
public:


	int segmentos;
	std::vector<Vector3> ControlPoints;

	BSpline();
	void BSpline::clear();
	void BSpline::addPoint(Vector3 point) ;
	Vector3 BSpline::getNormalizedInterpolatedPoint(float tt);
	void BSpline::calculaSegmentos();
	int BSpline::getSegmentos();
};


#endif