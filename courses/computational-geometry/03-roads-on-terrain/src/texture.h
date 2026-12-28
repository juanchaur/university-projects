#ifndef TEXTURE_H
#define TEXTURE_H

#include <map>
#include <iostream>
#include <utility>
#include <string>
//#include "includes.h"

#ifdef WIN32 //under windows we need this file to make opengl work
	#include <windows.h>
#endif
#include <GL/glew.h>
#include <GL/glut.h> //including GLUT we include everything (opengl, glu and glut)

#include <vector>
#include <cmath>




typedef struct sTGAInfo //a general struct to store all the information about a TGA file
{
	GLuint width;
	GLuint height;
	GLuint bpp; //bits per pixel
	GLubyte* data; //bytes with the pixel information
} TGAInfo;



class Texture{
private:
	static std::map<std::string, Texture*> TextureManager;
	
	std::string name;
	
	TGAInfo* LoadTGA(const char* filename);

public:
	TGAInfo* tgainfo;
	unsigned int texture_id;
	Texture* load(const std::string file);
	void bind();
	void disable();
	
	Texture();
	~Texture();	
	
};


#endif