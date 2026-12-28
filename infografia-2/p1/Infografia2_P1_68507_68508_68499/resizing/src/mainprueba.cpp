#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>


#include <Imagen.h>
#include <Magick++.h>
#include <iostream>
 
using namespace std; 
using namespace Magick; 
/* ---------------------------------------------------------------------------------
	INFOGRAFIA 2 - Practica 1: Seam Carving
	Juan Chaur, 68507
	Raul Houso, 68508
	Marc Gascon, 68499
	Barcelona, 18/10/2010

------------------------------------------------------------------------------------
*/

void uso()
{
  //fprintf(stderr,"Uso: prueba imagen_entrada imagen_salida dt T \n");
  fprintf(stderr,"Uso: prueba imagen_entrada imagen_salida ancho alto\n");
  exit(1);
};



main(int argc,char **argv)
{
	Imagen temporal,temporalG,temporalB;
 
  //verifica que la cantidad de argumentos es correcta 
  if(argc<5)
    uso();

  argv++;
  char * entrada_char=*argv++;
  char * salida_char=*argv++;
  int ancho = atoi(*argv++);
  int alto  = atoi(*argv++);
  
  //lee el campo R (rojo) de la imagen de entrada
  Imagen u=lee(entrada_char,0);
  //calcula las dimensiones de la imagen 
  int nfil=u.fils();
  int ncol=u.cols();
  if (nfil < alto || ncol < ancho){
	 fprintf(stderr,"Las dimensiones son superiores a las de la imagen original. La imagen original tiene: %d de alto x %d de ancho\n", nfil, ncol);
	 exit(1);
  }
  //los otros campos los leemos asi:
  Imagen uG=lee(entrada_char,1);
  Imagen uB=lee(entrada_char,2);

  
  
  //lee el valor del pixel en las coordenadas (fila,columna)
  int fila= (int) nfil/2;
  int columna= (int) ncol/4;
  float val=u(fila,columna); //originalmente es un valor entre 0.0 y 255.0

  //modifica el valor del pixel en las coordenadas (fila,columna)
  float nuevo_val=128.0;
  u(fila,columna)=nuevo_val;



        temporal = u;	
        temporalG = uG;	
        temporalB = uB;	

	temporal.rotacion();
	temporalG.rotacion();
	temporalB.rotacion();

	alto = nfil - alto;  
		for(int i=0;i<alto;i++){
			Imagen & tmp = temporal.gradiente();
			tmp.gradienteAcumulado();
			std::vector<int> vec =tmp.calculaCamino();
			Imagen &tmp3 = temporal.eliminaCamino(vec);
			Imagen &tmp3g = temporalG.eliminaCamino(vec);
			Imagen &tmp3B = temporalB.eliminaCamino(vec);
			temporal = tmp3;
			temporalG = tmp3g;
			temporalB = tmp3B;
		
			tmp3B.~Imagen();
			tmp3g.~Imagen();
			tmp3.~Imagen();
			tmp.~Imagen();
		}
	temporal.rotacion();
	temporalG.rotacion();
	temporalB.rotacion();
	
	ancho = ncol - ancho;
		for(int i=0;i<ancho;i++){
			Imagen & tmp = temporal.gradiente();
			
			tmp.gradienteAcumulado();
		
			std::vector<int> vec =tmp.calculaCamino();
		
			Imagen &tmp3 = temporal.eliminaCamino(vec);
			Imagen &tmp3g = temporalG.eliminaCamino(vec);
			Imagen &tmp3B = temporalB.eliminaCamino(vec);
			temporal = tmp3;
			temporalG = tmp3g;
			temporalB = tmp3B;
				
			tmp3B.~Imagen();
			tmp3g.~Imagen();
			tmp3.~Imagen();
			tmp.~Imagen();
		}


escribe(salida_char, temporal, temporalG, temporalB);


return 0;
  
}
