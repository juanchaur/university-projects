#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#include <Imagen.h>
#include <Magick++.h>
#include <iostream>
#include <sstream>
 
using namespace std; 
using namespace Magick; 

/* ---------------------------------------------------------------------------------
	INFOGRAFIA 2 - Practica 3: Image Quilting
	@autor: Juan Chaur, 68507
	@autor: Raul Houso, 68508
	@autor: Marc Gascon, 68499
	@version: 6.0
------------------------------------------------------------------------------------
*/

void uso()
{
  fprintf(stderr,"Uso1 : imgq imagen_entrada imagen_salida Ancho_bloque ancho_nuevo alto_nuevo\n"
		 "Uso2 : imgq textura_entrada imagen_entrada imagen_salida Ancho_bloque\n");
  exit(1);
};

main(int argc,char **argv)
{
	bool tipoEj = false;
	//verifica que la cantidad de argumentos es correcta 
	if (argc == 5) tipoEj = true;
	else if(argc != 6) uso();
	if (!tipoEj) {
		// Recuperamos los parametros introducidos por el usuario	
		argv++;
		char * entrada_char=*argv++;
		char * salida_char=*argv++;
		int longitud = atoi(*argv++);
		int nCol = atoi(*argv++);
		int nFil = atoi(*argv++);
		// Creamos los contenedores de Imagen para cada componente de la imagen Final
		Imagen * salidaR = new Imagen(nFil, nCol);
		Imagen * salidaG = new Imagen(nFil, nCol);
		Imagen * salidaB = new Imagen(nFil, nCol);
		//lee el campo R (rojo) de la imagen de entrada
		Imagen uR=lee(entrada_char,0);
		//lee el campo G (verde) de la imagen de entrada
		Imagen uG=lee(entrada_char,1);
		//lee el campo B (azul) de la imagen de entrada
		Imagen uB=lee(entrada_char,2);
		//calcula las dimensiones de la imagen 
		int nfil=uR.fils();
		int ncol=uR.cols();
		// Comprobamos que los paramentros introducidos sean los correctos, en caso contrario mostramos un mensaje de error
		if (longitud > (nfil / 2) || longitud > (ncol / 2)) uso();
		// Calculamos la longitud del bloque (#Filas, #columnas)
		const unsigned int longBloque = (longitud - abs(longitud / 6));
		// Calculamos el # de pixeles que se solaparán con el siguiente bloque 
		const unsigned int longSol = longitud - longBloque;
		// Calculamos todos los posibles bloques que podemos extraer de la Imagen Original, para cada componente
		std::vector<Imagen *> bloquesR = uR.calculaBloques(longitud, longSol);
		std::vector<Imagen *> bloquesG = uG.calculaBloques(longitud, longSol);
		std::vector<Imagen *> bloquesB = uB.calculaBloques(longitud, longSol);
		// Iteramos para ir rellenando la Imagen final
		for (unsigned int i = 0; i < nFil; i = i + longBloque) {	
			for (unsigned int j = 0; j < nCol; j = j + longBloque) {
				// Calculamos las longitudes máximas de los bloques. Inicialmente será la longitud máxima estipulada por el usuario (pasado por parametro).
				int longX = longitud;
				int longY = longitud;
				if (i > (nFil - longitud)) longX = (nFil - i) - 1;
				if (j > (nCol - longitud)) longY = (nCol - j) - 1;
				// Caso básico en que colocamos un bloque elegido al azar
				if (i == 0 && j == 0) {
					// El primer bloque lo elejimos de forma aleatoria.
					srand( time(NULL) );
					int random = rand() % bloquesR.size();
				
					Imagen * bloqueR = bloquesR[random];
					Imagen * bloqueG = bloquesG[random];
					Imagen * bloqueB = bloquesB[random];

					salidaR->escribeBloque((*bloqueR), 0, 0, longitud, longitud);
					salidaG->escribeBloque((*bloqueG), 0, 0, longitud, longitud);
					salidaB->escribeBloque((*bloqueB), 0, 0, longitud, longitud); 
					// Escribimos el bloque
					escribe(salida_char, (*salidaR), (*salidaG), (*salidaB) );
					(*bloqueB).~Imagen();
					(*bloqueG).~Imagen();
					(*bloqueR).~Imagen();

				} else {
					// Calculamos el bloque que menos error tiene a la hora de solapar con el anterior (para cada componente)
					std::vector<Imagen *> erroresR = salidaR->calculaErrSolapamientoEntero(bloquesR, i, j, longX, longY, longSol);
					std::vector<Imagen *> erroresG = salidaG->calculaErrSolapamientoEntero(bloquesG, i, j, longX, longY, longSol);
					std::vector<Imagen *> erroresB = salidaB->calculaErrSolapamientoEntero(bloquesB, i, j, longX, longY, longSol);
					// Extraemos la posición del vector en que se encuentra el Bloque con menor error de solapamiento
					int resultadoPos = salidaR->calPosMinSolapamiento(erroresR, erroresG, erroresB);
					// Recuperamos los bloques
					Imagen * errorR =  erroresR[resultadoPos];
					Imagen * errorG =  erroresG[resultadoPos];
					Imagen * errorB =  erroresB[resultadoPos];
					Imagen * bloqueRRR = bloquesR[resultadoPos];
					Imagen * bloqueGGG = bloquesG[resultadoPos];
					Imagen * bloqueBBB = bloquesB[resultadoPos];	
					// Calculamos el camino mínimo
					Imagen * resultado = calculaCaminoCompleto((*errorR), (*errorG), (*errorB), i, j, longitud, longSol);
					// Escribimos
					salidaR->escribeBloque((*bloqueRRR), (*resultado), i, j, longX, longY);
					salidaG->escribeBloque((*bloqueGGG), (*resultado), i, j, longX, longY);
					salidaB->escribeBloque((*bloqueBBB), (*resultado), i, j, longX, longY);
					// Limpiamos los vectores (de la memoria) para la siguiente iteración
					for (std::vector<Imagen *>::iterator it = erroresR.begin(); it != erroresR.end(); it++) {
						Imagen * im = (*it);
						(*im).~Imagen();
					}
					for (std::vector<Imagen *>::iterator it = erroresB.begin(); it != erroresB.end(); it++) {
						Imagen * im = (*it);
						(*im).~Imagen();
					}
					for (std::vector<Imagen *>::iterator it = erroresG.begin(); it != erroresG.end(); it++) {
						Imagen * im = (*it);
						(*im).~Imagen();
					}
				} 
			}
		}
		// Escribimos la imagen final con todos sus componentes
		escribe(salida_char, (*salidaR), (*salidaG), (*salidaB) );
	} else {
		argv++;
		char * textEnt_char =*argv++;
		char * imgEnt_char =*argv++;
		char * imgSal_char =*argv++;
		int longitud = atoi(*argv++);
		//lee el campo R (rojo) de la imagen de entrada
		Imagen iR=lee(imgEnt_char,0);
		//lee el campo G (verde) de la imagen de entrada
		Imagen iG=lee(imgEnt_char,1);
		//lee el campo B (azul) de la imagen de entrada
		Imagen iB=lee(imgEnt_char,2);

		//lee el campo R (rojo) de la textura de entrada
		Imagen tR=lee(textEnt_char,0);
		//lee el campo G (verde) de la textura de entrada
		Imagen tG=lee(textEnt_char,1);
		//lee el campo B (azul) de la textura de entrada
		Imagen tB=lee(textEnt_char,2);
		
		//calcula las dimensiones de la imagen 
		int nfil=iR.fils();
		int ncol=iR.cols();
		// Creamos los contenedores de Imagen para cada componente de la imagen Final
		Imagen * salidaR = new Imagen(nfil, ncol);
		Imagen * salidaG = new Imagen(nfil, ncol);
		Imagen * salidaB = new Imagen(nfil, ncol);
		
		// Comprobamos que los paramentros introducidos sean los correctos, en caso contrario mostramos un mensaje de error
		if (longitud > (nfil / 2) || longitud > (ncol / 2)) uso();
		// Calculamos la longitud del bloque (#Filas, #columnas)
		const unsigned int longBloque = (longitud - abs(longitud / 6));
		// Calculamos el # de pixeles que se solaparán con el siguiente bloque 
		const unsigned int longSol = longitud - longBloque;
		// Calculamos todos los posibles bloques que podemos extraer de la Imagen Original, para cada componente
		std::vector<Imagen *> imgBloqR = iR.calculaBloques(longitud, longSol);
		std::vector<Imagen *> imgBloqG = iG.calculaBloques(longitud, longSol);
		std::vector<Imagen *> imgBloqB = iB.calculaBloques(longitud, longSol);
		std::vector<double> ilImg = calculaIluminancia(imgBloqR, imgBloqG, imgBloqB);
		//for (int i = 0; i < ilImg.size(); i++) fprintf(stderr, "IMG IL bloque: %d --> %f\n", i, ilImg[i]);
		//fprintf(stderr, "\n");
		std::vector<Imagen *> texBloqR = tR.calculaBloques(longitud, longSol);
		std::vector<Imagen *> texBloqG = tG.calculaBloques(longitud, longSol);
		std::vector<Imagen *> texBloqB = tB.calculaBloques(longitud, longSol);
		std::vector<double> ilTex = calculaIluminancia(texBloqR, texBloqG, texBloqB);
		//for (int i = 0; i < ilTex.size(); i++) fprintf(stderr, "TEX IL bloque: %d --> %f\n", i, ilTex[i]);
		for (unsigned int i = 0; i < nfil; i = i + longBloque) {	
			for (unsigned int j = 0; j < ncol; j = j + longBloque) {
				// Calculamos las longitudes máximas de los bloques. Inicialmente será la longitud máxima estipulada por el usuario (pasado por parametro).
				int longX = longitud;
				int longY = longitud;
				if (i > (nfil - longitud)) longX = (nfil - i) - 1;
				if (j > (ncol - longitud)) longY = (ncol - j) - 1;
				// Calculamos el bloque que menos error tiene a la hora de solapar con el anterior (para cada componente)
				std::vector<Imagen *> erroresR = salidaR->calculaErrSolapamientoEntero(texBloqR, i, j, longX, longY, longSol);
				std::vector<Imagen *> erroresG = salidaG->calculaErrSolapamientoEntero(texBloqG, i, j, longX, longY, longSol);
				std::vector<Imagen *> erroresB = salidaB->calculaErrSolapamientoEntero(texBloqB, i, j, longX, longY, longSol);
				// Extraemos la posición del vector en que se encuentra el Bloque con menor error de solapamiento
				int resultadoPos = salidaR->calPosMinSolapamiento(erroresR, erroresG, erroresB, ilImg, ilTex);
				// Recuperamos los bloques
				Imagen * errorR =  erroresR[resultadoPos];
				Imagen * errorG =  erroresG[resultadoPos];
				Imagen * errorB =  erroresB[resultadoPos];
				Imagen * bloqueRRR = texBloqR[resultadoPos];
				Imagen * bloqueGGG = texBloqG[resultadoPos];
				Imagen * bloqueBBB = texBloqB[resultadoPos];	
				
				// Escribimos
				if (i == 0 && j == 0) {
					salidaR->escribeBloque((*bloqueRRR), i, j, longX, longY);
					salidaG->escribeBloque((*bloqueGGG), i, j, longX, longY);	
					salidaB->escribeBloque((*bloqueBBB), i, j, longX, longY);
				} else {
					// Calculamos el camino mínimo
					Imagen * resultado = calculaCaminoCompleto((*errorR), (*errorG), (*errorB), i, j, longitud, longSol);
					salidaR->escribeBloque((*bloqueRRR), (*resultado), i, j, longX, longY);
					salidaG->escribeBloque((*bloqueGGG), (*resultado), i, j, longX, longY);	
					salidaB->escribeBloque((*bloqueBBB), (*resultado), i, j, longX, longY);
				}
				// Limpiamos los vectores (de la memoria) para la siguiente iteración
				for (std::vector<Imagen *>::iterator it = erroresR.begin(); it != erroresR.end(); it++) {
					Imagen * im = (*it);
					(*im).~Imagen();
				}
				for (std::vector<Imagen *>::iterator it = erroresB.begin(); it != erroresB.end(); it++) {
					Imagen * im = (*it);
					(*im).~Imagen();
				}
				for (std::vector<Imagen *>::iterator it = erroresG.begin(); it != erroresG.end(); it++) {
					Imagen * im = (*it);
					(*im).~Imagen();
				}
			}
		}
		escribe(imgSal_char, (*salidaR), (*salidaG), (*salidaB) );
	}
return 0;
  
}
