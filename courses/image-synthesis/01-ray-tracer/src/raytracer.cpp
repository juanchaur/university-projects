#include <assert.h>
#include "raytracer.h"
#include "image.h"
#include "camera.h"
#include "sphere.h"
#include "plane.h"
#include <vector>


extern long Total_LineasTrazadas;
extern long Lineas_Sombras;
extern long Lineas_Reflejos;
extern long Lineas_Refraccion;
extern long Total_TestsInterseccion;
extern long Tests_InterseccionTrue;


int NumeroLineas_Pixel = 4;


/*-<==>-----------------------------------------------------------------
 / ::::PARA HACER SUPERSAMPLING::::
 /----------------------------------------------------------------------*/
float unit_random()
{
	return (float) rand() / RAND_MAX;	//0 ......1
}

float half_random()
{
	return unit_random() - 0.5f;		// -0.5 ...0.5
	
}

COLOR CRayTracer::getColorAtPixel(float center_x, float center_y)
{
	
	
	float w = 1.0f/(float) NumeroLineas_Pixel;
	
	typedef std::vector< COLOR> VColors;
	VColors colors;
	
	
	float top_left = -0.5 + w*0.5;
	for (int y = 0; y < NumeroLineas_Pixel; y++) 
	{
		for (int x = 0; x < NumeroLineas_Pixel; x++) {
			
			//Cooordinates fot my subpixel
			float  cx = top_left +w * x;
			float  cy = top_left +w * y;
			
			//Apply jitter
			cx += half_random() * w;
			cy += half_random() * w;
			
			//Check we are inside the limits of the my original pixel size
			assert(cx >= -0.5f && cx <= 0.5f);
			assert(cy >= -0.5f && cy <= 0.5f);
			
			//Compute line at get color
			CLine line = camera.getLineAt(center_x+cx, center_y +cy);
			trace(line);
			
			colors.push_back(line.color);
		}
	}
	assert(!colors.empty());
	
	//Combinar los colores haciendo un promedio equitativo (por ejemplo)
	COLOR total_color(0,0,0);
	for (size_t i=0; i<colors.size(); i++) 
	{
		total_color += colors[i];
		
	}
	total_color /= colors.size();
	
	return total_color;
}


/*-<==>-----------------------------------------------------------------
 / 
 /----------------------------------------------------------------------*/
CRayTracer::CRayTracer() 
: max_recursion_level( 10 )
, background_color( COLOR(0,0,0) )
{ }

/*-<==>-----------------------------------------------------------------
 / Create an image, and for each pixel in the screen create a line
 / and retrieve which color is seen through this line
 / Save the image to a file
 /----------------------------------------------------------------------*/
void CRayTracer::render() {
	// Pendiente de implementar correctamente
	
	// Crea una imagen de tamao (xres,yres) y 24 bits por pixel (creemos que se puede reducir)
	CBitmap image(camera.getXRes(), camera.getYRes(), 24);
	
	CLine l_aux;
	// Establecer el pixel x,y con el color clr
	for (int i = 0; i < camera.getXRes(); i++)
		for (int j = 0; j < camera.getYRes(); j++)
		{
			l_aux.color = getColorAtPixel(i, j);
			if( l_aux.color.x > 1 )
				l_aux.color.x = 1;
			if( l_aux.color.y > 1 )
				l_aux.color.y = 1;
			if( l_aux.color.z > 1 )
				l_aux.color.z = 1;
			image.setPixel(i, j, l_aux.color);
		}
	
	// Grabar la imagen en formato TGA
	image.saveTGA ("RayTracing - Imagen Sintetica.tga");
	
}

/*-<==>-----------------------------------------------------------------
 / Find which object and at which 't' the line hits and object
 / from the scene.
 / Returns true if the object hits some object
 /----------------------------------------------------------------------*/
bool CRayTracer::intersects(CLine &line) 
{
	Total_TestsInterseccion++;
	SCALAR min_t_hit = 9999999;
	
	
	// Example of traversing all the objects registered in the scene
	// Same thing for lights
	bool hit = false;
	line.obj = NULL;
	
	LRTObjects::iterator i = objects.begin();
	while( i != objects.end() ) 
	{
		CRTObject *obj = *i++;
		SCALAR aux;
		if (obj->hits(line, aux))
		{
			if (min_t_hit > aux)
			{
				hit = true;
				min_t_hit = aux;
				line.obj = obj;

			}
			
		}
	}
	line.t = min_t_hit;
	if (hit)
	{ 
		Tests_InterseccionTrue++;
		return true;
	}
	else return false;
	
	
}

/*-<==>-----------------------------------------------------------------
 / Returns in line.color the color captured by the line.
 /----------------------------------------------------------------------*/
void CRayTracer::trace(CLine &line) 
{
	if (!intersects(line)) 
		background(line);
	else 
	{
		//assert(line.obj != NULL);
		
		VECTOR pi = line.getIntersection(); // esta funcion hacia exactamente lo que hicimos con: VECTOR pi = line.loc + line.t * line.dir;
		VECTOR normal = line.obj->getNormal(pi);
		normal.normalize();
		LLights::iterator it = lights.begin();
		
		COLOR colorLuz(0,0,0);
		SCALAR specularAportation = 0.0;
		SCALAR shade_Aportation= 1.0f;
		
		//n es el factor de glossines, cuanto mas bajo, mas grande es el punto de reflejo
		SCALAR n = 90.0;
		SCALAR coeficienteDifusa = line.obj->getMaterial()->getDifuseCoefficient();
		SCALAR coeficienteEspecular = line.obj->getMaterial()->getSpecularCoefficient();
		
		COLOR colorAmbiente(0.0,0.0, 0.0);
		
		// Ray Tracing Refraccion
		SCALAR ni =1.0;
		SCALAR nt =1.01;	//Mu
		SCALAR nr = ni / nt;
		
		VECTOR E = -line.dir;	// Eye
		
		//colorFinal = colorMaterial(colorAmbiente + Sumatiorio(difusa+Especular)) + luzReflejada + LuzTransmitida
		while( it != lights.end() ) 
		{
			//Reiniciamos valores
			shade_Aportation = 1;
			specularAportation = 0;
			
			// -------------------- Para las sombras -----------------------
			VECTOR L = (*it)->getLocation() - pi;
			L.normalize();
			
			CLine piToLight(line.getIntersection() + L* 0.01, L, 0);
			Lineas_Sombras++; //Para las estadisticas
			
			if(intersects(piToLight))
				shade_Aportation = piToLight.obj->getMaterial()->getRefraction(pi); //shade_Aportation -= 1 - 0.7 * piToLight.obj->getMaterial()->getRefraction(pi);
			
			if (shade_Aportation != 0) 
			{
				//-------------------- Luz difusa: N * L -----------------------
				SCALAR difuseAportation = normal.dot(L);				
				if(difuseAportation <=0) difuseAportation = 0;
	
				
				// -------------------- Luz Especular --------------------------
				VECTOR H = L + E;
				H.normalize();
				SCALAR cosB = H.dot(normal);
				
				if(cosB <= 0) specularAportation = 0;
				else specularAportation += pow(cosB, n);
				
				// ------------- Aqui hacemos el sumatorio de colores -----------	
				colorLuz += (*it)->getColor() * ( (difuseAportation*coeficienteDifusa)  + (specularAportation*coeficienteEspecular) ) * shade_Aportation ; 
				
			}
			it++;
			
		}
		
		
		//Sumamos el color ambiente al colorLuz y cargamos en line.color el color del material y utilizamos filter para multiplicar cada componente
		//por la luz calculada antes
		colorLuz += colorAmbiente;	
		line.color += line.obj->getMaterial()->getDiffuseColor(pi);
		line.color = line.color.filter(colorLuz);
		
		
		//Esto lo utilizaremos para calcular las otras luces
		//Calculamos el vector director del rayo reflejado para la luz reflejada
		VECTOR R = 2*(E.dot(normal))*normal - E;
		
		
		if(line.getLevel() < 5 )
		{
			//--------------------- Reflejo ------------------------------------------
			if(line.obj->getMaterial()->getReflectance(pi) > SMALL_AMOUNT)
			{
				CLine lineaReflejo(pi + R * 0.001, R, line.getLevel()+1);
				Lineas_Reflejos++; // Para las estadisticas
				trace(lineaReflejo);
				line.color +=  lineaReflejo.color * (line.obj->getMaterial()->getReflectance(pi));
			}
			
			
			//--------------------- Refraccion -----------------------------------------
			if(line.obj->getMaterial()->getRefraction(pi) > SMALL_AMOUNT)
			{
			
				//Para saber de donde vengo desde afuera y entro o salgo
				if(normal.dot(camera.getLoc()) > SMALL_AMOUNT )//estoy saliendo
					normal *= -1;
			
			
				SCALAR cosOi = E.dot(normal);
				SCALAR sin2Oi = 1- cosOi * cosOi;
				SCALAR root = 1-(nr*nr*sin2Oi);
			
				if( root > 0)
				{
					VECTOR T = (-E * nr) - normal * (sqrt(root) + cosOi * nr);
					CLine lineaRefraccion(pi + T * 0.001, T, line.getLevel()+1);
					Lineas_Refraccion++; // Para als estadisticas
					trace(lineaRefraccion);		
					line.color += lineaRefraccion.color * line.obj->getMaterial()->getRefraction(pi);
				}
			}
		}
		
		
		//----Aqu hacemos la atenuacin de la luz en funcin de la distancia---  
		SCALAR a,b,c, denominador;
		a = 0;
		b = 0.0005; 
		c = 0.00000001;
		denominador = a + (b * line.t) + (c * line.t *line.t);
		if( denominador > 1)
		{
			line.color = line.color / denominador;
		}
		
	}
}

/*-<==>-----------------------------------------------------------------
 / Default background 
 /----------------------------------------------------------------------*/
void CRayTracer::background(CLine &line) 
{
	line.color = background_color;
}

/*-<==>-----------------------------------------------------------------
/ Para cargar los ficheros del SnowFlake
/----------------------------------------------------------------------*/
bool CRayTracer::loadSnowflake (const char *filename) 
{
	FILE *f = fopen (filename, "r");
	if (!f){
		
		printf("File\n");
		
		return false;
	}
	// Add the camera looking at the origin
	camera.setView (VECTOR(2.1, 1.7, 1.3), VECTOR (0,0,0));
	camera.setRenderParameters (1024,1024,45);
	
	// Define background color
	background_color = COLOR( 0.078, 0.361, 0.753 );
	
	// Add a two material
	materials["txt001"]    = new CSolidMaterial (COLOR (0.8, 0.6, 0.264), 0, 0.0);
	materials["txt002"]    = new CSolidMaterial (COLOR (0.5, 0.45, 0.35), 0.5 , 0.0, 0.5, 3.08270);
	
	// Add the ground
	CPlane *plane = new CPlane (VECTOR(0,1,0), 0.5);
	plane->setMaterial (materials["txt001"]);
	objects.push_back (plane); 
	
	// This is a very simply parser!!
	while (!feof(f)) {
		char buf[512];
		fgets (buf, 511, f);
		if (strncmp (buf, "sphere", 6) == 0)
		{
			char material[64];
			double x,y,z, rad;
			sscanf (buf, "sphere %s %lf %lf %lf %lf\n", material, &rad, &x,&y,&z);
			CSphere *sph = new CSphere(rad);
			sph->setLocation (VECTOR(x,z,y));
			sph->setMaterial (materials["txt002"]);
			objects.push_back (sph);
		} 
	}
	
	// Add 3 white lights
	lights.push_back (new CLight(VECTOR ( 4, 2, 3), COLOR (1,1,1)));
	lights.push_back (new CLight(VECTOR ( 1, 4,-4), COLOR (1,1,1)));
	lights.push_back (new CLight(VECTOR (-3, 5, 1), COLOR (1,1,1)));
	
	fclose (f);
	return true;
}
