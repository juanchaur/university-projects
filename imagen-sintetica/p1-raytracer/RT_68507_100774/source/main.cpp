#include "raytracer.h"
#include "sphere.h"
#include "plane.h"
#include "cyllinder.h"

#define _CRT_SECURE_NO_WARNINGS

long  Total_LineasTrazadas = 0;
long LineasTrazadas_Camara = 0;
long Lineas_Sombras = 0;
long Lineas_Reflejos = 0;
long Lineas_Refraccion = 0;
long Total_TestsInterseccion = 0;
long Tests_InterseccionTrue = 0;



/*-<==>-----------------------------------------------------------------
 / Defines the scene
 /----------------------------------------------------------------------*/
void CRayTracer::load () {
	
	// ----------- CAMARAS ---------------------
	// Add the camera looking at the origin
	camera.setView (VECTOR(300, 120, 120), VECTOR (0,0,0));
	camera.setRenderParameters (640,480,60);
	
	//View 2
	// Add the camera looking at the origin
	//camera.setView (VECTOR(-20, 145, 850), VECTOR (0,0,0));
	//camera.setRenderParameters (640,480,45);
	
	//View 3
	// Add the camera looking at the origin
	//camera.setView (VECTOR(-400, 100, -430), VECTOR (0,0,0));
	//camera.setRenderParameters (1024,800,60);
	
	
	//View 4
	// Add the camera looking at the origin
	//camera.setView (VECTOR(-650, 220, 220), VECTOR (0,0,0));
	//camera.setRenderParameters (640,480,60);
	
	// Define some materials
	
	materials["cristal"]  = new CSolidMaterial (COLOR (0.1, 0.1, 0.1), 0.0, 0.9);
	
	
	materials["blue"]    = new CSolidMaterial (COLOR (0.0, 0.2, 0.8), 0.0, 0.0);
	materials["red"] = new CSolidMaterial (COLOR (0.6, 0.09, 0.09), 0.5, 0.0);
	materials["orange"]  = new CSolidMaterial (COLOR (1, 0.301, 0.074), 0.4, 0.0);
	materials["green"]  = new CSolidMaterial (COLOR (0.2, 0.8, 0.1), 0.2, 0.1);
	materials["blau"]  = new CSolidMaterial (COLOR (0.06, 0.2, 0.5), 0.3, 0.0);
	materials["grana"] = new CSolidMaterial (COLOR (0.3, 0.06, 0.05), 0.5, 0.0);

	materials["purple"]  = new CSolidMaterial (COLOR (0.4, 0.02, 0.5), 0.0, 0.1);
	materials["yellow"]  = new CSolidMaterial (COLOR (0.8, 0.6, 0.264), 0.3, 0.1);
	materials["gray"]  = new CSolidMaterial (COLOR (0.5, 0.45, 0.35), 0.3, 0.0);
	materials["softgreen"]  = new CSolidMaterial (COLOR (0.4, 0.6, 0.4), 0.5, 0.1);
	
	

	materials["white"] = new CSolidMaterial (COLOR (1.0, 1.0, 1.0), 0.0, 0.0);
	materials["black"] = new CSolidMaterial (COLOR (0.0, 0.0, 0.0), 0.0, 0.0);
	materials["chess"] = new CCheckerMaterial (materials["white"], materials["black"], 50, 0.2, 0.0);
	materials["BlauGrana"] = new CCheckerMaterial (materials["blau"], materials["grana"], 10, 0.09, 0.0);
	
	//------- LUCES -----------------
	// Add a single white light
	CLight *light = new CLight(VECTOR (400,400,400), COLOR (1,1,1));
	lights.push_back (light);

	// Add a single white light
	//CLight *light2 = new CLight(VECTOR (-800,500,-800), COLOR (0.5,0.3,0.2));
	//lights.push_back (light2);
	
	//------- PLANO ------------------
	// Add the ground
	CPlane *plane = new CPlane (VECTOR(0,1,0), 0);
	plane->setMaterial (materials["chess"]);
	objects.push_back (plane); 
	
	

	//--------ESFERAS----------------
	
	// Add a sphere
	CSphere *sph4 = new CSphere(30);
	sph4->setLocation (VECTOR(-100,120,50));
	sph4->setMaterial (materials["gray"]);
	objects.push_back (sph4); 
	
	// Add a sphere
	CSphere *sph5 = new CSphere(50);
	sph5->setLocation (VECTOR(-500,40,90));
	sph5->setMaterial (materials["purple"]);
	objects.push_back (sph5); 
	
	// Add a sphere
	CSphere *sph6 = new CSphere(50);
	sph6->setLocation (VECTOR(300,40,50));
	sph6->setMaterial (materials["yellow"]);
	objects.push_back (sph6); 
	
	
	
	
	
	// Add a sphere
	CSphere *sph = new CSphere(50);
	sph->setLocation (VECTOR(100,40,-50));
	sph->setMaterial (materials["softgreen"]);
	objects.push_back (sph); 
	
	// Add a sphere
	CSphere *sph0 = new CSphere(60);
	sph0->setLocation (VECTOR(-380,200,-470));
	sph0->setMaterial (materials["BlauGrana"]);
	objects.push_back (sph0); 
	
	
	// Add a sphere
	CSphere *sph1 = new CSphere(50);
	sph1->setLocation (VECTOR(0,40,100));
	sph1->setMaterial (materials["cristal"]);
	objects.push_back (sph1); 
	
	// Add a sphere
	CSphere *sph2 = new CSphere(50);
	sph2->setLocation (VECTOR(-300,40,-20));
	sph2->setMaterial (materials["blue"]);
	objects.push_back (sph2); 
	
	
	// Add a sphere
	CSphere *sph3 = new CSphere(50);
	sph3->setLocation (VECTOR(-200,40,200));
	sph3->setMaterial (materials["orange"]);
	objects.push_back (sph3); 
	
	//------- CILINDROS --------------
	
	//add a cyllinder
	CCyllinder * cyllinder = new CCyllinder(10,60, VECTOR(-190,60,-130));
	cyllinder->setMaterial (materials["red"]);
	objects.push_back(cyllinder);
	
	//add a cyllinder
	CCyllinder * cyllinder1 = new CCyllinder(10,60, VECTOR(-210,0,20) );
	cyllinder1->setMaterial (materials["green"]);
	objects.push_back(cyllinder1);
	
}


void writeStatisctics(const std::string file)
{
	Total_LineasTrazadas = LineasTrazadas_Camara + Lineas_Sombras + Lineas_Reflejos + Lineas_Refraccion;
//------ Estadisticas ------
	std::cout << "\n\n::::::::::::::::::::::::::::::::::::::: ESTADISTICAS :::::::::::::::::::::::::::::::::::::::\n" << std::endl;
	std::cout << "Ray Tracing: UPF - Imagen Sintetica 2010-2011\n\tJuan Chaur, 68507\n\tPau Cervello, 100774 \n"  << std::endl;
	std::cout << "\nNumero Total de lineas trazadas: "  << Total_LineasTrazadas << std::endl;
	std::cout << "Numero total de lineas trazadas desde la camara son: "  << LineasTrazadas_Camara << std::endl;
	std::cout << "Numero total de lineas trazadas para los reflejos: "  << Lineas_Reflejos << std::endl;
	std::cout << "Numero total de lineas trazadas para la refraccion: "  << Lineas_Refraccion << std::endl;
	std::cout << "Numero total de lineas trazadas para las sombras: "  << Lineas_Sombras << std::endl;
	std::cout << "Numero total de test de interseccion hechos:  "  << Total_TestsInterseccion << std::endl;
	std::cout << "Numero total de test de interseccion hechos con resultado positivo: "  << Tests_InterseccionTrue << std::endl;
	std:: cout << "Porcentaje de test de interseccion con resultado positivo: "<< ((SCALAR)Tests_InterseccionTrue/(SCALAR)Total_TestsInterseccion)*100.0 << "%" << std::endl;
	std::cout << "\n\n:::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::\n" << std::endl;

	
	std::string name = "Estadisticas " + file;
	FILE* f = fopen(name.c_str(), "w");
	fprintf(f, "\n\n::::::::::::::::::::::::::::::::::::::: ESTADISTICAS :::::::::::::::::::::::::::::::::::::::\n");
	fprintf(f, "Ray Tracing: UPF - Imagen Sintetica 2010-2011\n\tJuan Chaur, 68507\n\tPau Cervello, 100774 \n");
	fprintf(f, "\nNumero Total de lineas trazadas: %ld", Total_LineasTrazadas);
	fprintf(f, "\nNumero total de lineas trazadas desde la camara son: %ld",LineasTrazadas_Camara );
	fprintf(f, "\nNumero total de lineas trazadas para los reflejos: %ld", Lineas_Reflejos);
	fprintf(f, "\nNumero total de lineas trazadas para la refraccion: %ld", Lineas_Refraccion);
	fprintf(f, "\nNumero total de lineas trazadas para las sombras: %ld", Lineas_Sombras);
	fprintf(f, "\nNumero total de test de interseccion hechos: %ld", Total_TestsInterseccion);
	fprintf(f, "\nNumero total de test de interseccion hechos con resultado positivo: %ld", Tests_InterseccionTrue);
	fprintf(f, "\nPorcentaje de test de interseccion con resultado positivo: %lf%%\n", ((double)Tests_InterseccionTrue/(double)Total_TestsInterseccion)*100.0);
	fprintf(f, "\n:::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::\n");
	
	fclose(f);
}

/*-<==>-----------------------------------------------------------------
 / MAIN
 /----------------------------------------------------------------------*/
int main(int argc, char **argv) 
{
	std::string file;
	CRayTracer rt;
	
	file = "scene.txt";
	rt.load();
	
	//file = "balls_3.txt";
	//rt.loadSnowflake(file.c_str());
  
  rt.render();

  writeStatisctics(file);	
	
  return 0;
}

