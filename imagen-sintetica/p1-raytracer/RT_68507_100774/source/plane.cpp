#include "plane.h"

/*-<==>-----------------------------------------------------------------
/ n.x * x + n.y * y + n.z * z = d
/----------------------------------------------------------------------*/
CPlane::CPlane (const VECTOR &normal, SCALAR distance) : norm(normal), dist(distance) {
	norm.normalize();
}

bool CPlane::hits (const CLine &line, SCALAR &t_hit) {
	// Implementat per nosaltres
	if (norm.dot(line.dir) == 0) return false;
	
	t_hit = (norm.dot(line.loc)+dist)/(-norm.dot(line.dir));

	if (t_hit < SMALL_AMOUNT) return false;

	return true;
}

VECTOR CPlane::getNormal (const VECTOR &loc) {
	// Implementat per nosaltres
	return norm;
}

