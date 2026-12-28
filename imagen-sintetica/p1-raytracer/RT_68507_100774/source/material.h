#ifndef INC_MATERIAL_H_
#define INC_MATERIAL_H_

#pragma warning (disable : 4786 )

/*-<==>-----------------------------------------------------------------
/ Generic Material definition
/ Some materials will not use the position to define the diffuse or 
/ reflectance values
/----------------------------------------------------------------------*/
class CMaterial {
public:
  CMaterial() {}
  virtual ~CMaterial() {}
  virtual COLOR  getDiffuseColor(const VECTOR &loc) const = 0;
  virtual COLOR  getAmbientColor() = 0;
  virtual SCALAR getReflectance(const VECTOR &loc) const = 0;
  
  //---- nuevo
  virtual SCALAR getRefraction(const VECTOR &loc) const = 0;
  virtual SCALAR getDifuseCoefficient()  = 0;
  virtual SCALAR getSpecularCoefficient() = 0;
};

/*-<==>-----------------------------------------------------------------
/ A map, key is a std::string and the value is a material pointer
/----------------------------------------------------------------------*/
#include <map>
#include <string>
typedef std::map<std::string, CMaterial *> MMaterials;

/*-<==>-----------------------------------------------------------------
/ Solid color material
/----------------------------------------------------------------------*/
class CSolidMaterial : public CMaterial {
  
  COLOR  diffuse_color;
  COLOR  ambient_color;
  SCALAR reflectance_factor;
  SCALAR refraccion_factor;
  SCALAR coeficientDifuse;
  SCALAR coeficientSpecular;	
public:
  CSolidMaterial(const COLOR &diffuse, SCALAR reflectance);
  CSolidMaterial(const COLOR &diffuse, SCALAR reflectance, SCALAR refraccion);
  CSolidMaterial(const COLOR &diffuse, SCALAR reflectance, SCALAR refraccion, SCALAR difuseCoefficient, SCALAR specularCoefficient);
  CSolidMaterial(const COLOR &diffuse, const COLOR&ambiente, SCALAR reflectance, SCALAR refraccion, SCALAR difuseCoefficient, SCALAR specularCoefficient);

	
  COLOR  getDiffuseColor(const VECTOR &loc) const;
  COLOR getAmbientColor() { return ambient_color; }
  SCALAR getReflectance(const VECTOR &loc)  const;
  SCALAR getRefraction(const VECTOR &loc)  const;
  SCALAR getDifuseCoefficient();
  SCALAR getSpecularCoefficient();
};


class CCheckerMaterial : public CMaterial {
private:
	CMaterial *tile_white;
	CMaterial *tile_black;
	SCALAR     side_size;
	SCALAR reflectance_factor;
	SCALAR refraccion_factor;
	
	bool is_white(const VECTOR &loc) const;
public:
	CCheckerMaterial (CMaterial *white, CMaterial *black, SCALAR size);
	CCheckerMaterial (CMaterial *white, CMaterial *black, SCALAR size, SCALAR reflectance, SCALAR refraccion);
	COLOR  getDiffuseColor(const VECTOR &loc) const;
	
	COLOR getAmbientColor() { return COLOR(0,0,0); }

	SCALAR getReflectance(const VECTOR &loc) const { return reflectance_factor; }
	
	//-----
	SCALAR getRefraction(const VECTOR &loc)  const { return refraccion_factor; }
	SCALAR getDifuseCoefficient() {return 1.0; }
	SCALAR getSpecularCoefficient() { return 1.0; }

 };
#endif
