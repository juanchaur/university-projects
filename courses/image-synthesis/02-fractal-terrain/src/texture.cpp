#include "texture.h"
#include <cassert>

std::map<std::string, Texture*> Texture::TextureManager;

float scale = 1;

Texture::Texture()
{
}


Texture* Texture::load(const std::string file)
{
	std::map<std::string, Texture*>::const_iterator it = TextureManager.find(file);

	if (it == TextureManager.end())
	{
		Texture* t = new Texture();
		t->name = file;
		
		std::string adress ("textures/");
		adress = adress + file;


		t->tgainfo = LoadTGA(adress.c_str());
		if (t->tgainfo == NULL)
		{
			std::cout << "TGA File not found" << std::endl;
		//	assert("TGA NO");
		
		}


		//How to store a texture in VRAM
		glGenTextures(1, &t->texture_id); //we need to create an unique ID for the texture
		glBindTexture(GL_TEXTURE_2D, t->texture_id);	//we activate this id to tell opengl we are going to use this texture
		//glTexImage2D(GL_TEXTURE_2D, 0, 3, tgainfo->width, tgainfo->height, 0, GL_RGB, GL_UNSIGNED_BYTE, tgainfo->data); //upload without mipmaps
	
		if (t->tgainfo->bpp == 24) gluBuild2DMipmaps(GL_TEXTURE_2D, 3, t->tgainfo->width, t->tgainfo->height, GL_RGB, GL_UNSIGNED_BYTE, t->tgainfo->data); //upload the texture and create their mipmaps
		else gluBuild2DMipmaps(GL_TEXTURE_2D, 3, t->tgainfo->width, t->tgainfo->height, GL_RGBA, GL_UNSIGNED_BYTE, t->tgainfo->data); //upload the texture and create their mipmaps

		TextureManager.insert(std::pair <std::string,Texture*> (file, t));
		
		std::cout << "Textura '" << file << "' carregada" << std::endl;
		return t;
	}
	
	std::cout << "La textura '" << file << "' ja esta carregada" << std::endl;
	return it->second;
}


TGAInfo* Texture::LoadTGA(const char* filename)
{
    GLubyte TGAheader[12] = {0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    GLubyte TGAcompare[12];
    GLubyte header[6];
    GLuint bytesPerPixel;
    GLuint imageSize;
    GLuint temp;
    GLuint type = GL_RGBA;

    FILE * file = fopen(filename, "rb");
    
    if (file == NULL || fread(TGAcompare, 1, sizeof(TGAcompare), file) != sizeof(TGAcompare) ||
        memcmp(TGAheader, TGAcompare, sizeof(TGAheader)) != 0 ||
        fread(header, 1, sizeof(header), file) != sizeof(header))
    {
        if (file == NULL)
            return NULL;
        else
        {
            fclose(file);
            return NULL;
        }
    }

	TGAInfo* tgainfo = new TGAInfo;
    
    tgainfo->width = header[1] * 256 + header[0];
    tgainfo->height = header[3] * 256 + header[2];
    
    if (tgainfo->width <= 0 || tgainfo->height <= 0 || (header[4] != 24 && header[4] != 32))
    {
        fclose(file);
		delete tgainfo;
        return NULL;
    }
    
    tgainfo->bpp = header[4];
    bytesPerPixel = tgainfo->bpp / 8;
    imageSize = tgainfo->width * tgainfo->height * bytesPerPixel;
    
    tgainfo->data = (GLubyte*)malloc(imageSize);
    
    if (tgainfo->data == NULL || fread(tgainfo->data, 1, imageSize, file) != imageSize)
    {
        if (tgainfo->data != NULL)
            free(tgainfo->data);
            
        fclose(file);
		delete tgainfo;
        return NULL;
    }
    
    for (GLuint i = 0; i < int(imageSize); i += bytesPerPixel)
    {
        temp = tgainfo->data[i];
        tgainfo->data[i] = tgainfo->data[i + 2];
        tgainfo->data[i + 2] = temp;
    }
    
    fclose(file);

	return tgainfo;
}

void Texture::bind()
{
	glEnable( GL_TEXTURE_2D ); //enable the textures 
	glBindTexture( GL_TEXTURE_2D, this->texture_id );	//enable the id of the texture we are going to use
}

void Texture::disable()
{
	glDisable( GL_TEXTURE_2D ); //disable the textures
}

Texture::~Texture()
{
	TextureManager.erase(name);
}