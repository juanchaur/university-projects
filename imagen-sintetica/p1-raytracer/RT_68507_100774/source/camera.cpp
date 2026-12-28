#include "raytracer.h"
#include <math.h>

extern long LineasTrazadas_Camara;
/*-<==>-----------------------------------------------------------------
/ 
/---------------------------------------------------------------------*/
CCamera::CCamera() {
	// Initialize with some default parameters
  setRenderParameters(320, 240, 60.0f);
	setView(VECTOR(0,0,0), VECTOR(0,0,1));
}

CCamera::~CCamera() {
}

/*-<==>-----------------------------------------------------------------
/ Save render parameters for later use
/ fov is in degrees
/---------------------------------------------------------------------*/
void CCamera::setRenderParameters (int axres, int ayres, SCALAR afov_in_deg) {
	xres = axres;
	yres = ayres;
	SCALAR angle = (afov_in_deg * M_PI/2)/90;
	viewd = (yres/2) / tan(angle/2);
}

/*-<==>-----------------------------------------------------------------
/ Define the axis of the camera (front, up, left) in world coordinates 
/ based on the current values of the vectors target & loc 
/---------------------------------------------------------------------*/
void CCamera::initAxis() {
	VECTOR aux(0,1,0);
	front = target - loc;
	front.normalize();

	left = aux.cross(front);

	up = front.cross(left);
}

/*-<==>-----------------------------------------------------------------
/ Save the new camera position and target point
/---------------------------------------------------------------------*/
void CCamera::setView(const VECTOR &src_point, const VECTOR &dst_point) {
  loc = src_point;
  target = dst_point;
  initAxis();
}

/*-<==>-----------------------------------------------------------------
/ return a line which starts on camera position and goes through the pixel
/ (x,y) from the screen
/---------------------------------------------------------------------*/
CLine CCamera::getLineAt (SCALAR x, SCALAR y) const {

  CLine linia;
  linia.loc = loc;
  linia.dir = front*viewd + up*(yres/2 - y - 0.5) + left * (xres/2 - x - 0.5);
  linia.dir.normalize();
	LineasTrazadas_Camara++;

	
	
  return linia;
}

