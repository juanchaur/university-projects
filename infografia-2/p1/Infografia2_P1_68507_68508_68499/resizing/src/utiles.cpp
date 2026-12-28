#include <Imagen.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <vector>
#include <iostream>

/* ---------------------------------------------------------------------------------
	INFOGRAFIA 2 - Practica 1: Seam Carving
	Juan Chaur, 68507
	Raul Houso, 68508
	Marc Gascon, 68499
	Barcelona, 18/10/2010

------------------------------------------------------------------------------------
*/

void Imagen::recorta(float M,float m)
{
  // recorta los valores mayores que M y menores que m

  int largo=dim[0]*dim[1];
  for(int i=0;i<largo;i++)
    {
      datos[i]=min(datos[i],M);
      datos[i]=max(datos[i],m);
    }
}

Imagen & Imagen::gradiente() {
	int fil=this->fils();
  	int col=this->cols();
	float pn, pu, pl, pr, pd; 		// Creamos contenendores de pixeles
	Imagen * res =  new Imagen(fil, col);
	for (int i = 0; i < fil; i++) {
		for(int j = 0; j < col; j++) {	
			pn = (*this)(i,j);
			if (i == 0) pu = pn; else pu = (*this)(i - 1,j);
			if (j == 0) pl = pn; else pl = (*this)(i,j - 1);
			if (i == (fil - 1)) pd = pn; else pd = (*this)(i + 1,j);			
			if (j == (col - 1)) pr = pn; else pr = (*this)(i,j + 1);
			float suma = abs(pn - pu) + abs(pn - pd) + abs(pn - pr) + abs(pn - pl);
			(*res)(i,j)= suma;	
		}
	}	
	return (*res);	
}

void Imagen::gradienteAcumulado() {
	
	int fil=this->fils();
  	int col=this->cols();
	float pu, pul, pur,pn;
	for(int i = 1; i < fil; i++) {
		for(int j = 0; j < col; j++) {	
			pu = (*this) (i - 1, j);
			pn=(*this)(i,j);
			if (j == 0) pul = pu; else pul = (*this)(i - 1 ,j - 1);
			if (j == (col - 1)) pur = pu; else pur = (*this)(i - 1, j + 1);
			float minValor = min(min(pul, pur), pu);
			(*this)(i,j) = pn + minValor;
			
		}
	}

	//Normalizamos-->valores entre 0-256 para los pixeless
	float maxval = (*this).maxval();
	for(int i = 1; i < fil; i++) {
		for(int j = 0; j < col; j++) {
			(*this)(i,j) = ((*this)(i,j) / maxval) * 256.0f;
		}
	}
}

std::vector<int> Imagen::calculaCamino() {
	int fil=this->fils();
  	int col=this->cols();
	std::vector <int> posiciones;
	float minvalue = 1e20; 
	int posicion = -1;
	for (int j = 0; j < col; j++) {
		if ((*this)(fil - 1,j) < minvalue) {
			minvalue = (*this)(fil - 1,j);
			posicion = j;
		}
	}
	
	posiciones.push_back(posicion);
	for (int i = fil - 2; i >= 0; i--) {
		float lpos, pos, rpos;
		int minpos = posiciones[posiciones.size() - 1];

		pos = (*this)(i,minpos);
		if (minpos != 0)lpos = (*this)(i,minpos - 1);
		else lpos = pos;
		if (minpos != col - 1)rpos = (*this)(i,minpos + 1);
		else rpos = pos;

		if (lpos < pos && lpos < rpos) posiciones.push_back(minpos - 1);
		else if (rpos < pos && rpos < lpos) posiciones.push_back(minpos + 1); 
		else posiciones.push_back(minpos);
	}
	return posiciones;
}

/*
Imagen & Imagen::pintaCamino(std::vector<int> vec) {
	int fil=this->fils();
  	int col=this->cols();
  	for (int i = 0; i < fil; i++) {
		int valorMin = vec[(fil - 1) - i];
		for (int j = 0; j < col; j++) {
			if (j == valorMin) (*this)(i,j) = 200.0;
		}
	}
	return (*this);
}
*/

//Traspone la imagen quer estamos tratando.
void Imagen::rotacion() {
	int fil=this->fils();
  	int col=this->cols();
	Imagen res(col,fil);
	for (int i = 0; i < fil; i++) {
		for (int j = 0; j < col; j++) {
			(res)(j,i) = (*this)(i,j);
		}
	}
	(*this) = res;
}

//Elimina siempre una COLUMNA de la imagen que estamos tratando.
Imagen & Imagen::eliminaCamino(std::vector<int> vec){
	int fil=this->fils();
  	int col=this->cols();
	Imagen * res = new Imagen(fil,col-1);

	for (int i = 0; i < fil; i++) {
		int valorMin = vec[(fil - 1) - i];
	
		for (int j = 0; j < col-1; j++) {
			if ((j < valorMin)) 
			{
				(*res)(i,j) = (*this)(i,j);
			}
			else
			{
				(*res)(i,j) = (*this)(i,j+1);
			}
		}
		
	}
	return(*res);
}


Imagen & Imagen::desplaza(int dim, int paso)
{

  // devuelve una nueva imagen, resultado de desplazar
  // una cantidad _paso_ de pixels en la direccion _dim_

  int fil=this->fils();
  int col=this->cols();
  Imagen * res=new Imagen(fil,col);
  switch(dim)
    {
    case 0:
      for(int i=0;i<fil;i++)
	for(int j=0;j<col;j++)
	  (*res)(i,j)=(*this)(div(i+paso,fil).rem,j);
      break;
    case 1:
      for(int i=0;i<fil;i++)
	for(int j=0;j<col;j++)
	  (*res)(i,j)=(*this)(i,div(j+paso,col).rem);
      break;
    default:
      fprintf(stderr,"\n Error en desplaza \n");
      break;
    }
  return(*res);
}


