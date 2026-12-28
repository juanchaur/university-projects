#include <Imagen.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <vector>
#include <iostream>
#include <string.h>

#include <valarray>

/* ---------------------------------------------------------------------------------
	INFOGRAFIA 2 - Practica 3: Image Quilting
	@autor: Juan Chaur, 68507
	@autor: Raul Houso, 68508
	@autor: Marc Gascon, 68499
	@version: 6.0
------------------------------------------------------------------------------------
*/

/**
* Función que nos permite escribir por fuerza bruta un bloque.
* @param Imagen bloque	 	- Bloque que queremos añadir en nuestra imagen.
* @param int fila 		- Fila de la imagen donde queremos empezar a copiar el bloque.
* @param int col 		- Columna de la imagen donde queremos empezar a copiar el bloque.
* @param int longitudX 		- Número máximo de filas que podemos copiar para evitar salirnos de rango.
* @param int longitudY 		- Número máximo de columnas que podemos copiar para evitar salirnos de rango.
*/
void Imagen::escribeBloque(Imagen & bloque, const int fila, const int col, const int longitudX, const int longitudY) {
	for (int i = 0; i < longitudX; i++) {
		for (int j = 0; j < longitudY; j++) {
			(*this)(fila + i, col + j) = bloque(i,j);
		}
	}
}

/**
* Función que nos permite escribir un bloque mediante una "solapa" que nos indica en que posiciones de la imagen queremos escribir.
* @param Imagen bloque	 	- Bloque que queremos añadir en nuestra imagen.
* @param Imagen solapa	 	- Imagen con las mismas dimensiones que "bloque" que contiene unicamente valores de 255.0 ó 0.0
* @param int fila 		- Fila de la imagen donde queremos empezar a copiar el bloque.
* @param int col 		- Columna de la imagen donde queremos empezar a copiar el bloque.
* @param int longitudX 		- Número máximo de filas que podemos copiar para evitar salirnos de rango.
* @param int longitudY 		- Número máximo de columnas que podemos copiar para evitar salirnos de rango.
*/
void Imagen::escribeBloque(Imagen & bloque, Imagen & solapa, const int fila, const int col, const int longitudX, const int longitudY) {
	// 128.0 -> VERTICAL     // 255.0 -> HORIZONTAL	
	for (int i = 0; i <= longitudX; i++) {
		for (int j = 0; j <= longitudY; j++) {
			if(abs(solapa(i,j)) != 255.0) (*this)(fila + i, col + j) = bloque(i,j);
		}
		
	}
	//fprintf(stderr, "\n");
}

/**
* Funcion que nos permite saber los pixeles mínimos por donde tiene que pasar el camino ( vertical ).
* @param Imagen eR 		- Imagen que contiene un bloque del canal Rojo.
* @param Imagen eG		- Imagen que contiene un bloque del canal Verde.
* @param Imagen eB 		- Imagen que contiene un bloque del canal Azul.
* @param int longitud 		- Número máximo de filas.
* @param int longSol 		- Número máximo de columnas del solapamiento.
* @return Nos devolverá una imagen que contendrá los píxeles a conservar con valor 255.0.
*/
Imagen * calculaCamino(Imagen & eR, Imagen & eG, Imagen & eB, const int longitud, const int longSol) {
	Imagen * camino = new Imagen(eR.fils(), eR.cols(), 0.0);
	Imagen * resultado = new Imagen(eR.fils(), eR.cols(), 0.0);
	float pn, pu, pul, pur;

	for(int i = 1; i < longitud - 1; i++) {
		for (int j = 0; j < longSol; j++) {
			pn = eR(i,j) + eG(i,j) + eB(i,j);
			pu = eR(i - 1,j) + eG(i - 1,j) + eB(i - 1,j);
			if (j == 0) pul =pu; else pul = (eR(i - 1,j - 1) + eG(i - 1,j - 1) + eB(i - 1,j - 1));
			if (j == (longSol - 1)) pur = pu; else pur = (eR(i - 1,j + 1) + eG(i - 1,j + 1) + eB(i - 1,j + 1));
			float minValor = min(min(pul, pur), pu);
			(*camino)(i,j) = pn + minValor;
		}
	}
	int pos = -1;
	float min = 1e20;
	for (int i = 0; i < longSol; i++) {
		float valor = (*camino)(longitud - 1, i);
		if (min > valor) {
			min = valor;
			pos = i;		
		}
	}
	(*resultado)(longitud - 1, pos) = 255.0;
	for(int j = 0; j < pos; j++) (*resultado)(longitud - 1, j) = 255.0;
	for(int i = longitud - 2; i > 0; i--) {
		float pul, pu, pur;
		pu = (*camino)(i, pos);
		if (pos != 0) pul = (*camino)(i, pos - 1); else pul = pu;
		if (pos != longSol - 1) pur = (*camino)(i, pos + 1); else pur = pu;
		if (pul < pu && pul < pur) {
			(*resultado)(i, pos - 1) = 255.0;
			pos--; 
		} else if (pur < pu && pur < pul) {
			(*resultado)(i, pos + 1) = 255.0;
			pos++;
		} else (*resultado)(i, pos) = 255.0;
		for(int j = 0; j < pos; j++) (*resultado)(i, j) = 255.0;
	}
	return resultado;
}
/**
* Funcion que nos permite saber los pixeles mínimos por donde tiene que pasar el camino ( horizontal ).
* @param Imagen eR 		- Imagen que contiene un bloque del canal Rojo.
* @param Imagen eG		- Imagen que contiene un bloque del canal Verde.
* @param Imagen eB 		- Imagen que contiene un bloque del canal Azul.
* @param int longitud 		- Número máximo de columnas.
* @param int longSol 		- Número máximo de filas del solapamiento.
* @return Nos devolverá una imagen que contendrá los píxeles a conservar con valor 255.0.
*/
Imagen * calculaCamino2(Imagen & eR, Imagen & eG, Imagen & eB, const int longitud, const int longSol) {
	Imagen * camino = new Imagen(eR.fils(), eR.cols(), 0.0);
	Imagen * resultado = new Imagen(eR.fils(), eR.cols(), 0.0);
	float pn, pu, pul, pur;
		
	for(int i = 0; i < longSol; i++) {
		for (int j = 1; j < longitud - 1; j++) {
			pn = eR(i,j) + eG(i,j) + eB(i,j);
			pu = eR(i,j - 1) + eG(i,j - 1) + eB(i,j - 1);
			if (i == 0) pul =pu; else pul = (eR(i - 1,j - 1) + eG(i - 1,j - 1) + eB(i - 1,j - 1));
			if (i == (longSol - 1)) pur = pu; else pur = (eR(i + 1,j - 1) + eG(i + 1,j - 1) + eB(i + 1,j - 1));
			float minValor = min(min(pul, pur), pu);
			(*camino)(i,j) = pn + minValor;
		}
	}


	int pos = -1;
	float min = 1e20;
	for (int i = 0; i < longSol; i++) {
		float valor = (*camino)(i, longitud - 1);
		if (min > valor) {
			min = valor;
			pos = i;		
		}
	}
	
	(*resultado)(pos, longitud - 1) = 255.0;
	for(int j = 0; j < pos; j++) (*resultado)(j,  longitud - 1) = 255.0;
	
	for(int i = longitud - 2; i > 0; i--) {
		float pul, pu, pur;
		pu = (*camino)(pos, i);
		
		if (pos != 0) pul = (*camino)(pos - 1, i); else pul = pu;
		if (pos != longSol - 1) pur = (*camino)(pos + 1, i); else pur = pu;
		if (pul < pu && pul < pur) {
			(*resultado)(pos - 1, i) = 255.0;
			pos--; 
		} else if (pur < pu && pur < pul) {
			(*resultado)(pos + 1, i) = 255.0;
			pos++;
		} else (*resultado)(pos, i) = 255.0;
		for(int j = 0; j < pos; j++) (*resultado)(j, i) = 255.0;
	}
	return resultado;
}

/**
* Funcion que nos permite saber los pixeles mínimos por donde tiene que pasar el camino ( completo ). Esta función se encarga de juntar las anteriores calculaCamino.
* Para formar una única Imagen del bloque recortado y enviarla al escribeBloque 
* @param Imagen eR 		- Imagen que contiene un bloque del canal Rojo.
* @param Imagen eG		- Imagen que contiene un bloque del canal Verde.
* @param Imagen eB 		- Imagen que contiene un bloque del canal Azul.
* @param int fil		- Fila de la imagen donde queremos empezar a copiar el bloque.
* @param int col 		- Columna de la imagen donde queremos empezar a copiar el bloque.
* @param int longitud 		- Número máximo de columnas.
* @param int longSol 		- Número máximo de filas del solapamiento.
* @return Nos devolverá una imagen que contendrá los píxeles a conservar con valor 255.0.
*/
Imagen * calculaCaminoCompleto(Imagen & eR, Imagen & eG, Imagen & eB, const int fil, const int col, const int longitud, const int longSol) {
	Imagen * resultado = new Imagen(longitud, longitud, 0.0);
	if (col != 0) {
		Imagen * solapa = calculaCamino(eR, eG, eB, longitud, longSol);
		for (int i = 0; i < (*solapa).fils(); i++) {
			for (int j = 0; j < (*solapa).cols(); j++) {
				if ((*solapa)(i,j) != 0) (*resultado)(i,j) = 255.0;
			}
		}
		(*solapa).~Imagen();
	}
	if (fil != 0) {
		Imagen * solapa2 = calculaCamino2(eR, eG, eB, longitud, longSol);
		for (int i = 0; i < (*solapa2).fils(); i++) {
			for (int j = 0; j < (*solapa2).cols(); j++) {
				if ((*solapa2)(i,j) != 0) (*resultado)(i,j) = 255.0;
			}
		}
		(*solapa2).~Imagen();
	}
	/*char indice[40];
  	char salida_completa[256] = {0};
  	sprintf(indice,"../img/salidas/Fila_%d_Col_s%d",fil, col);
  	strcat(salida_completa,indice);
  	strcat(salida_completa,".jpg");
	escribe(salida_completa, (*resultado));*/
	return resultado;
}

/**
* Función que se encargará de recorrer todos los std::vector para encontrar aquel que tiene el menor número de error.
* @param std::vector<Imagen *> erroresR	- Vector que contiene todos los errores de los bloques para el canal Rojo.
* @param std::vector<Imagen *> erroresG	- Vector que contiene todos los errores de los bloques para el canal Verde.
* @param std::vector<Imagen *> erroresB	- Vector que contiene todos los errores de los bloques para el canal Azul.
* @return # de posición dentro del std::vector, que contiene el error mínimo 
*/
int Imagen::calPosMinSolapamiento(std::vector<Imagen *> erroresR, std::vector<Imagen *> erroresG, std::vector<Imagen *> erroresB)
{
	int pos = -1;
	double min = 1e20;
	for (unsigned int i = 0; i < erroresR.size(); i++) {
		
		double sR = (*erroresR[i]).sumaValImagen();
		double sB = (*erroresG[i]).sumaValImagen();
		double sG = (*erroresB[i]).sumaValImagen();
		double sumaTalcarro = sR + sB + sG;
		if(min > sumaTalcarro) {
			pos = i;
			min = sumaTalcarro;
		} 
	}
	return pos;
}
int Imagen::calPosMinSolapamiento(std::vector<Imagen *> erroresR, std::vector<Imagen *> erroresG, std::vector<Imagen *> erroresB, const std::vector<double> ilImg, const std::vector<double> ilTex)
{
	int pos = -1;
	double min = 1e20;
	for (unsigned int i = 0; i < erroresR.size(); i++) {
		
		double sR = (*erroresR[i]).sumaValImagen();
		double sB = (*erroresG[i]).sumaValImagen();
		double sG = (*erroresB[i]).sumaValImagen();
		double difIlum = pow(ilImg[i] + ilTex[i], 2);
		double sumaTalcarro = sR + sB + sG + difIlum;
		if(min > sumaTalcarro) {
			pos = i;
			min = sumaTalcarro;
		} 
	}
	return pos;
}

/**
* Función que nos sumará todos los valores de la Imagen de la llamada.
* @return # total de la suma.
*/
double Imagen::sumaValImagen() {
	double suma = 0.0;
	for(int i = 0; i < (*this).fils(); i++) {
		for(int j = 0; j < (*this).cols(); j++) {	
			suma += (*this)(i,j);		
		}
	}
	return suma;
}

/**
* Función que calcula para cada bloque dentro del std::vector el error al efectuar el posible solapamiento.
* @param std::vector<Imagen *> bloques 	- Vector que contiene todos los bloques de los que disponemos
* @param int fil			- Fila de la imagen donde queremos empezar a comparar con el bloque.
* @param int col 			- Columna de la imagen donde queremos empezar a comparar con el bloque.
* @param int longX 			- Número máximo de filas que podemos comparar para evitar salirnos de rango.
* @param int longY 			- Número máximo de columnas que podemos comparar para evitar salirnos de rango.
* @param int longSol 			- Número máximo de filas, columnas del solapamiento.
* @return std::vector que contiene todos los errores para cada bloque de los que disponemos.
*/
std::vector<Imagen *> Imagen::calculaErrSolapamientoEntero(const std::vector<Imagen *> bloques, const int fil, const int col, const int longX, const int longY, const int longSol)
{
	std::vector<Imagen *> errores;
	for (std::vector<Imagen *>::iterator it = errores.begin(); it != errores.end(); it++) {
		Imagen * im = (*it);
		(*im).~Imagen();
	}
	for (int b = 0; b < bloques.size(); b++) {
		Imagen * bloque = bloques[b];
		Imagen * e = new Imagen(bloque->fils(), bloque->cols(), 0.0);
		if (fil != 0) {
			for (int i = 0; i < longSol; i++) {
				for (int j = 0; j < bloque->cols(); j++) {
					if (i <= longX && j <= longY) {
						int valorIMG = (*this)(fil + i, col + j);
						int valorBlq = (*bloque)(i,j);
						double dif = pow(abs(valorIMG - valorBlq), 2);
						(*e)(i,j) += dif;
					}
				}
			}
		}
		if (col != 0) {
			for (int i = 0; i < bloque->fils(); i++) {
				for (int j = 0; j < longSol; j++) {
					if (i <= longX && j <= longY) {
						int valorIMG = (*this)(fil + i, col + j);
						int valorBlq = (*bloque)(i,j);
						double dif = pow(abs(valorIMG - valorBlq), 2);
						(*e)(i,j) += dif;
					}
				}
			}
		}
		errores.push_back(e);
	}
	return errores;	
}

/**
* Función que nos permite calcular a partir de la Imagen de la llamada todos los posibles bloques dado una longitud y una longitud de Solapamiento
* @param int longitud 	- Longitud màxima del bloque
* @param int longSol	- Longitud del solapamiento que nos permitirá saber cada cuanto queremos que nos cree un bloque ( # pixeles)
* @return std::vector que contiene todos los bloques.
*/
const std::vector<Imagen *> Imagen::calculaBloques(const int longitud, const int longSol)
{
	int fil=this->fils();
  	int col=this->cols();
	std::vector<Imagen *> _bloques;
	for (int i = 0; i < fil - longitud; i += abs(longSol / 2)) {
	//for (int i = 0; i < fil - longitud; i += longSol) {
		for(int j = 0; j < col - longitud; j += abs(longSol / 2)) {
	//	for(int j = 0; j < col - longitud; j += longSol) {
			Imagen * res = this->calculaBloque(i,j,longitud);
			_bloques.push_back(res);		
		}	
	}
	return _bloques;
}

/**
* Función que dado una fila y una columna, nos extaerá el bloque de medidas longitud x longitud
* @param int fil			- Fila de la imagen donde queremos empezar a extaer el bloque.
* @param int col 			- Columna de la imagen donde queremos empezar a extaer el bloque.
* @return Nos devolverá la imagen del bloque requerido
*/
Imagen * Imagen::calculaBloque(const int fil, const int col, const int longitud)
{
	Imagen * res =  new Imagen(longitud, longitud);
	for(unsigned int i = 0; i < longitud; i++) {
		for(unsigned int j = 0; j < longitud; j++) {
			(*res)(i,j) = (*this)(fil + i, col + j);				
		}
	}
	return res;
}

/**
* Función que nos calculará un std::vector con la iluminación de cada bloque (la suma para cada canal).
* @param std::vector<Imagen *> bloquesR - Vector que contiene bloques del canal Rojo.
* @param std::vector<Imagen *> bloquesG - Vector que contiene bloques del canal Verde.
* @param std::vector<Imagen *> bloquesB - Vector que contiene bloques del canal Azul.
* @return Vector que contiene para cada bloque, la suma de la iluminación.
*/
std::vector<double> calculaIluminancia(const std::vector<Imagen *> bloquesR, const std::vector<Imagen *> bloquesG, const std::vector<Imagen *> bloquesB) {
    std::vector<double> iluminacion;
       
    for (int b = 0; b < bloquesR.size(); b++) {
        Imagen * bloque_R = bloquesR[b];
        Imagen * bloque_G = bloquesG[b];
        Imagen * bloque_B = bloquesB[b];
	double valorIluminacion = 0.0;
               
        for (int i = 0; i < bloque_R->fils(); i++)
        {
            for (int j = 0; j < bloque_R->cols(); j++)
            {
                double R = (*bloque_R)(i,j);
                double G = (*bloque_G)(i,j);
                double B = (*bloque_B)(i,j);
                valorIluminacion = (0.299*R)+(0.587*G)+(0.11*B);
            }
        }
        iluminacion.push_back(valorIluminacion);
    }
    return iluminacion;
    //    Y = 0,299R + 0,587G + 0,114B
}
