#ifndef IMAGEN_H
#define IMAGEN_H
#include <vector>

/* ---------------------------------------------------------------------------------
	INFOGRAFIA 2 - Practica 3: Image Quilting
	@autor: Juan Chaur, 68507
	@autor: Raul Houso, 68508
	@autor: Marc Gascon, 68499
	@version: 6.0
------------------------------------------------------------------------------------
*/


class Imagen
{
	public:
		int dim[2];
		double * datos; 
		Imagen();
		Imagen(Imagen & im2);
		Imagen(int fil, int col);
		Imagen(int fil, int col, float val);
		~Imagen();
		void  operator*=(float dt);
		void  operator+=(float val);
		void  operator+=(Imagen & im2);
		void  operator-=(Imagen & im2);
		void  operator*=(Imagen & im2);
		void  operator/=(Imagen & im2);
		void  operator=(Imagen & im2);
		int fils(){return dim[0];}
		int cols(){return dim[1];} 
		int area(){return dim[0]*dim[1];}
		inline double & operator()(int i, int j)
		{
		return(datos[i*dim[1]+j]);
		};
		float maxval();
		float minval();
	
		void escribeBloque(Imagen & bloque, const int fila, const int col, const int longitudX, const int longitudY); 
		void escribeBloque(Imagen & bloque, Imagen & solapa, const int fila, const int col, const int longitudX, const int longitudY);
		int calPosMinSolapamiento(std::vector<Imagen *> erroresR, std::vector<Imagen *> erroresG, std::vector<Imagen *> erroresB);
		int calPosMinSolapamiento(std::vector<Imagen *> erroresR, std::vector<Imagen *> erroresG, std::vector<Imagen *> erroresB, const std::vector<double> ilImg, const std::vector<double> ilTex);
		double sumaValImagen();
		std::vector<Imagen *> calculaErrSolapamientoEntero(const std::vector<Imagen *> bloques, const int fil, const int col, const int longX, const int longY, const int longSol);
		const std::vector<Imagen *> calculaBloques(const int longitud, const int longSol);
		Imagen * calculaBloque(const int fil, const int col, const int longitud);
		
};

Imagen & lee(char * archima, int campo);
int compara_dims(Imagen & im1, Imagen & im2);
void escribe(char * archima, Imagen & imR, Imagen & imG, Imagen & imB);
void escribe(char * archima, Imagen & imR);
Imagen * calculaCamino(Imagen & eR, Imagen & eG, Imagen & eB, const int longitud, const int longSol);
Imagen * calculaCamino2(Imagen & eR, Imagen & eG, Imagen & eB, const int longitud, const int longSol);
Imagen * calculaCaminoCompleto(Imagen & eR, Imagen & eG, Imagen & eB, const int fil, const int col, const int longitud, const int longSol);
std::vector<double> calculaIluminancia(const std::vector<Imagen *> bloquesR, const std::vector<Imagen *> bloquesG, const std::vector<Imagen *> bloquesB);

inline double max(double a, double b)
{
  if(a<=b) return(b);
  else return(a);
};


inline double min(double a, double b)
{
  if(a>=b) return(b);
  else return(a);
};

inline int signo(double a)
{ 
	if(a!=0.0)
		if(a>0) return(1);
		else return(-1);
	else return(0);
} ;

#endif

