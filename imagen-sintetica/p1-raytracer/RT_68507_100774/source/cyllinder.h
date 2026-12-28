
#ifndef CYLLINDER_H_
#define CYLLINDER_H_

 #include "raytracer.h"


/*-<==>-----------------------------------------------------------------
/ Cyllinder of radius 'radius' and heigth 'heigth'
/----------------------------------------------------------------------*/
class CCyllinder : public CRTObject 
{
	SCALAR radius;
	SCALAR height;
	VECTOR loc;
	
public:
	
	CCyllinder(SCALAR aradius, SCALAR aheigth);
	CCyllinder(SCALAR aradius, SCALAR aheigth, VECTOR l);
	
	bool hits (const CLine &line, SCALAR &hits);
	VECTOR getNormal (const VECTOR &loc);
};


#endif