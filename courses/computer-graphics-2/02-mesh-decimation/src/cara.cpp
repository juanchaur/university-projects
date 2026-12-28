#include "vtkRenderer.h"
#include "vtkRenderWindow.h"
#include "vtkRenderWindowInteractor.h"
#include "vtkPolyData.h"
#include "vtkPoints.h"
#include "vtkCellArray.h"
#include "vtkPolyDataMapper.h"
#include "vtkActor.h"
#include "vtkCamera.h"

#include <math.h>

#include "vtkPolyDataReader.h"
#include "vtkPolyDataNormals.h"

#include <fstream>
#include <stdio.h>
#include <stdlib.h>
#include <vector>
#include <vtkStructuredPoints.h>
#include <vtkFloatArray.h>
#include <vtkPointData.h>
#include <vtkCellData.h>
#include <list>
using namespace std;

double * productoVectorial(double* p1, double* p2) {
	double* res;
	res[0] = ((p1[0] * p2[2]) - (p1[2] * p2[1]));
	res[1] = ((p1[2] * p2[0]) - (p1[0] * p2[2]));
	res[2] = ((p1[0] * p2[1]) - (p1[1] * p2[0]));
	return res;
}

vector<double> restaVectorial(double *p1, double *p2) {
	vector<double> res;
	double x1 = p1[0];
	double y1 = p1[1];
	double z1 = p1[2];
	double x2 = p2[0];
	double y2 = p2[1];
	double z2 = p2[2];
	
	/*res.push_back((x1 - x2));
	res.push_back((y1 - y2));
	res.push_back((z1 - z2));*/
	/*fprintf(stderr, "--->PRODUCTO: %f, %f, %f\n", (x1), (y1), (z1));
	fprintf(stderr, "--->PRODUCTO: %f, %f, %f\n", (x2), (y2), (z2));
	fprintf(stderr, "--->PRODUCTO: %f, %f, %f\n", (x1 - x2), (y1 - y2), (z1 - z2));*/
	return res;
}


int num_features_edge(vtkPoints * verts, list <int> ady, const int point) {
	int p1, p2, p3, p4, p5, p6;
	int numFeatrures;
	double *v1; double *UA; double *UB; double* U;
	double *v2; double *v3; double *v4;
	double *v5; double *v6; double *vPunto;
	vector< int > valores;
	for(list<int>::iterator it= ady.begin(); it != ady.end(); it++) {
		valores.push_back((*it));
	}
	
	// Extraemos los id de los adyacentes en el orden que deseamos.
	/*p1 = ady.back(); p2 = ady.back(); p6 = ady.back(); 
	p3 = ady.back(); p5 = ady.back(); p4 = ady.back();*/
	p1 = valores[0]; p2 = valores[1]; p3 = valores[3];
	p4 = valores[5]; p5 = valores[4]; p6 = valores[2];
	
	// Dados los idPuntos, estreamos sus coordenadas.
	v1 = verts->GetPoint(p1);
fprintf(stderr, "---////>PRODUCTO: %f, %f, %f\n", v1[0], v1[1], v1[2]);	
	v2 = verts->GetPoint(p2); 
	fprintf(stderr, "---////>PRODUCTO: %f, %f, %f\n", v2[0], v2[1], v2[2]);
	v3 = verts->GetPoint(p3);
	fprintf(stderr, "---////>PRODUCTO: %f, %f, %f\n", v3[0], v3[1], v3[2]);
	v4 = verts->GetPoint(p4); 
	fprintf(stderr, "---////>PRODUCTO: %f, %f, %f\n", v4[0], v4[1], v4[2]);
	v5 = verts->GetPoint(p5); 
	fprintf(stderr, "---////>PRODUCTO: %f, %f, %f\n", v5[0], v5[1], v5[2]);
	v6 = verts->GetPoint(p6);
	fprintf(stderr, "---////>PRODUCTO: %f, %f, %f\n", v6[0], v6[1], v6[2]);

	vPunto = verts->GetPoint(point);	
	// Aristas ordenadas dados puntos adyacentes y punto central.
	vector< double* > aristas;
	restaVectorial(v1,v2);
	//aristas.push_back(restaVectorial(v1,vPunto));
	/*aristas.push_back(restaVectorial(v2,vPunto));
	aristas.push_back(restaVectorial(v3,vPunto));
	aristas.push_back(restaVectorial(v4,vPunto));
	aristas.push_back(restaVectorial(v5,vPunto));
	aristas.push_back(restaVectorial(v6,vPunto));
	
	//Calculamos el angulo entre 2 planos para ver si la arista es decisiva o no.
	//for(int i = 0; i < aristas.size(); i++) {
	UB = aristas[1];
	U = aristas[2];
	//UA = productoVectorial(UB, U);
 		//UB = productoVectorial(V2, V3);
		//U = productoVectorial(UA, UB);
		fprintf(stderr, "PRODUCTO: %f, PUNTO 1: %f, PUNTO 2: %f", UB, U);
		
	//}	*/
	return numFeatrures;
}


vtkIdList * extraeIdTriangulos(const int punto, vtkPolyData * cara_sfcie) {
	vtkIdList * cellIds= vtkIdList::New();
  	cara_sfcie->GetPointCells(punto,cellIds);
	return cellIds;
}

list<int> calculaAdyacentes(const int punto, vtkPolyData * cara_sfcie) {
	list<int> adyacentes;
	vtkIdList * cellIds = extraeIdTriangulos(punto, cara_sfcie);  		
	int n_cids=cellIds->GetNumberOfIds();					
	for(int i=0;i<n_cids;i++)
	{		
		vtkIdList * pointIds=vtkIdList::New(); 
		cara_sfcie->GetCellPoints(cellIds->GetId(i),pointIds);
		int n_pids=pointIds->GetNumberOfIds(); 
		for (int y = 0; y < n_pids; y++) 
			if (pointIds->GetId(y) != punto) adyacentes.push_back(pointIds->GetId(y));
	}
	adyacentes.sort();
	adyacentes.unique();
	return adyacentes;
}


int compara(vtkIdList * p1, vtkIdList * p2) {
	int count = 0;
	int nP1 = p1->GetNumberOfIds();
	int nP2 = p2->GetNumberOfIds();
	for (unsigned int i = 0; i < nP1; i++) {
		int pos1 = p1->GetId(i);
		for (unsigned int j = 0; j < nP2; j++) {
			int pos2 = p2->GetId(j);
			if (pos1 == pos2) count++;
		}
	}
	return count;
}

int main( int argc, char *argv[] )
{
  vector< list<int> > puntosAdyacentes;
  vector< int > puntosSimples, puntosComplex, puntosBoundary;
	
  /* inicializacion objetos graficos */
  vtkRenderer *renderer = vtkRenderer::New();
  vtkRenderWindow *renWin = vtkRenderWindow::New();
  renWin->AddRenderer(renderer);
  
  vtkRenderWindowInteractor *iren = vtkRenderWindowInteractor::New();
  iren->SetRenderWindow(renWin);

  /* leemos de disco la sfcie. poligonal, la guardamos en cara_sfcie */
  vtkPolyDataReader * cara=vtkPolyDataReader::New();
  cara->SetFileName("../vtkdata/fran_cut2.vtk");
  cara->Update();
  vtkPolyData * cara_sfcie=cara->GetOutput();
  cara_sfcie->Update();
  cara_sfcie->BuildCells();
  cara_sfcie->BuildLinks();


  /* ejemplo: son vecinos los nodos con Id=1 y Id=5 ? */
  /*if(( cara_sfcie->IsEdge(0,49))!=0)
    fprintf(stderr,"\n Los nodos 1 y 5 son vecinos \n");
  else
    fprintf(stderr,"\n Los nodos 1 y 5 no estan unidos \n");
  */


  /* Total de puntos de la sfcie: */
  vtkPoints * verts = cara_sfcie->GetPoints();
  long N=verts->GetNumberOfPoints();
  //fprintf(stderr,"\n El total de puntos de la sfcie es: %d \n",N);

  vector<vtkIdList *> vectorListaTriangulos;
  for(int i=0; i<N; i++)
  {
	list<int> adyacentes = calculaAdyacentes(i, cara_sfcie);
	puntosAdyacentes.push_back(adyacentes);
	vtkIdList * cellIds = extraeIdTriangulos(i, cara_sfcie);
	bool algunValora1 = false;
	bool algunValora2 = false; 
	bool algunValora3 = false;

	for (list<int>::iterator it = adyacentes.begin(); it != adyacentes.end(); it++) {
		vtkIdList * triPointAdy = extraeIdTriangulos((*it), cara_sfcie);
		int unvalor = compara(cellIds, triPointAdy);
		if(unvalor == 1) algunValora1 = true;
		if(unvalor > 2) algunValora3 = true;
	}
	if(algunValora1)puntosBoundary.push_back(i);
	else if(algunValora3)puntosComplex.push_back(i);
	else puntosSimples.push_back(i);
  }
 // for (unsigned int i = 0; i < 2; i++) {
	num_features_edge(verts, puntosAdyacentes[50], 50);
 // }
 
  /* calculo de normales para shading */  
  vtkPolyDataNormals *normals = vtkPolyDataNormals::New();
  normals->SetInput(cara_sfcie);
  normals->SetFeatureAngle(45);
  normals->FlipNormalsOff();
  normals->ComputeCellNormalsOn();
  normals->Update();//actualiza las normales
  
  float *intNormal  = (float*) normals->GetOutput()->GetCellData()->GetNormals()->GetTuple(0);
  /*mapper */   
  vtkPolyDataMapper *cara_sfcieMapper = vtkPolyDataMapper::New();
  //comentamos la siguiente linea para que no haya shading
  //	cara_sfcieMapper->SetInput(normals->GetOutput());
  cara_sfcieMapper->SetInput(cara_sfcie);
  vtkActor *cara_sfcieActor = vtkActor::New();
  cara_sfcieActor->SetMapper(cara_sfcieMapper);


  renderer->AddActor(cara_sfcieActor);
  renderer->SetBackground(0.0,0.25,0.25);
  renWin->SetSize(300,300);

  // interact with data
  renWin->Render();

  iren->Start();

  // Clean up
  renderer->Delete();
  renWin->Delete();
  iren->Delete();
  cara_sfcieMapper->Delete();
  cara_sfcieActor->Delete();
}
