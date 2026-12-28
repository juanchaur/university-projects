#include "raytracer.h"

/*-<==>-----------------------------------------------------------------
/ 
/----------------------------------------------------------------------*/
CSolidMaterial::CSolidMaterial(const COLOR &diffuse, SCALAR reflectance) {
  diffuse_color = diffuse;
  reflectance_factor = reflectance;
  refraccion_factor = 0.0;
  coeficientDifuse = 1.0;
  coeficientSpecular= 1.0;
}

//------


CSolidMaterial::CSolidMaterial(const COLOR &diffuse, SCALAR reflectance, SCALAR refraccion){
	diffuse_color = diffuse;
	reflectance_factor = reflectance;
	refraccion_factor = refraccion;
	coeficientDifuse = 1.0;
	coeficientSpecular= 1.0;
}

CSolidMaterial::CSolidMaterial(const COLOR &diffuse, SCALAR reflectance, SCALAR refraccion, SCALAR difuseCoefficient, SCALAR specularCoefficient)
{
	diffuse_color = diffuse;
	reflectance_factor = reflectance;
	refraccion_factor = refraccion;
	coeficientDifuse = difuseCoefficient;
	coeficientSpecular= specularCoefficient;
}



/*-<==>-----------------------------------------------------------------
/ Diffuse and reflectance parameters are independent of the position
/----------------------------------------------------------------------*/
COLOR  CSolidMaterial::getDiffuseColor(const VECTOR &loc) const { 
  return diffuse_color; 
}

SCALAR CSolidMaterial::getReflectance(const VECTOR &loc)  const { 
  return reflectance_factor; 
}

SCALAR CSolidMaterial::getRefraction(const VECTOR &loc)  const { 
	return refraccion_factor; 
}
SCALAR CSolidMaterial::getDifuseCoefficient()
{
	return coeficientDifuse; 
}

SCALAR CSolidMaterial::getSpecularCoefficient()
{
	return coeficientSpecular; 
}



CCheckerMaterial::CCheckerMaterial (CMaterial *white, CMaterial *black, SCALAR size)
{
	this->tile_white = white;
	this->tile_black = black;
	this->side_size = size;
	reflectance_factor = 0.0;
	refraccion_factor = 0.0;
	
}

CCheckerMaterial::CCheckerMaterial (CMaterial *white, CMaterial *black, SCALAR size, SCALAR reflectance, SCALAR refraccion)
{
	this->tile_white = white;
	this->tile_black = black;
	this->side_size = size;
	reflectance_factor = reflectance;
	refraccion_factor = refraccion;
}

COLOR  CCheckerMaterial::getDiffuseColor(const VECTOR &loc) const
{
	bool x_parell, z_parell;
	
	if ((int) (loc.x / side_size) % 2 == 0) x_parell = true;
	else x_parell = false;

	if ((int) (loc.z / side_size) % 2 == 0) z_parell = true;
	else z_parell = false;

	if (loc.x > 0 && loc.z > 0 || loc.x < 0 && loc.z < 0)
		if (z_parell)
		{
			if (x_parell) return tile_black->getDiffuseColor(loc);
			else return tile_white->getDiffuseColor(loc);
		} else
		{
			if (x_parell) return tile_white->getDiffuseColor(loc);
			else return tile_black->getDiffuseColor(loc);
		}
	else
		if (z_parell)
		{
			if (x_parell) return tile_white->getDiffuseColor(loc);
			else return tile_black->getDiffuseColor(loc);
		} else
		{
			if (x_parell) return tile_black->getDiffuseColor(loc);
			else return tile_white->getDiffuseColor(loc);
		}

	return COLOR(0,0,0);
}
