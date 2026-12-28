#include "sphere.h"

/*-<==>-----------------------------------------------------------------
 / Constructor
 /----------------------------------------------------------------------*/
CSphere::CSphere(SCALAR a_radius) 
: radius( a_radius ) {
}

/*-<==>-----------------------------------------------------------------
 / 
 /----------------------------------------------------------------------*/
bool CSphere::hits (const CLine &line, SCALAR &t_hit) {
	// Implementat per nosaltres
	float a = line.dir.length_squared();
	float b = 2*line.dir.dot(line.loc - this->getLocation());
	float c = (line.loc - this->getLocation()).length_squared() - this->radius*this->radius;
	
	if (b*b-4*a*c < 0) return false;
	float root = sqrt(b*b-4*a*c);
	
	float t1 = (-b-root)/(2*a);
	float t2 = (-b+root)/(2*a);
	
	
	if (t1 > SMALL_AMOUNT)	//el punt de colisio es t1
	{
		t_hit = t1;
		return true;
	} else if (t2 > SMALL_AMOUNT)
	{
		t_hit = t2;
		return true;
	} else return false;
}

VECTOR CSphere::getNormal(const VECTOR &hit_loc) {
	//Ja implementat
	VECTOR result = hit_loc - this->loc;
	return result.normalize();
}
