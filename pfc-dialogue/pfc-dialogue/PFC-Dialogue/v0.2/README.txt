Dialogue Problem v0.2
--------------------------------------------------------------------
UPF: IA Department	
		Pau Cervelló
		Juan Chaur
--------------------------------------------------------------------


Objetivo:
---------- 
Plan que haga las acciones correctas para encontrar un valor determinado dentro de un rango de valores; en el peor de los casos tendría que tener coste log (N) donde N es el numero total de elementos


Resumen:
--------
Hemos partido de la pregunta:
"como hacer un dialogo que encuentre una hoja en un arbol binario?"

En este siguiente paso se ha creado un script para crear un Domain y un Problem automaticamente para realizar busqueda binaria de manera real sin ir preguntando por cada nodo, lo cual no es eficiente.

Para que el solver relamente hiciese busqueda binaria en un intervalo, se necesito la codificación de las siguiesntes acciones:

   + Acciones que se puede hacer:
      * x < i ?
      * x >= i ?
      
A la hora de hacer esto se necesito permitir costes para poder elegir las accioes a preguntar. Se utilizo Lama como solver y la codificacion siguió la sintaxis para lama.

Cada acción tiene un coste asociado, este coste se ha calculado mediante el numero de elementos que se quedan fuera del intervalo que preguntamos. Ej: si tenemos el intervalo 1-10, la acción a este intervalo nos devolverá el intervalo 5-10, ya que es el que tiene más sentido probabilísticamente.

Para hacer esto se codifico una accion test(i,j) en donde el fluent i es siempre menor que el fluent j.
En esta accion se comprueba si el valor que se busca, x, esta en el intervalo [i,(i+j)/2] o en el intervalor [(i+j)/2, j]. Esta accion nos dara cual de los dos intervalos es mas probable y su probabilidad (la probabilidad se calcula como ya hemos explicado anteriormente)

A la hora de la codificación se utilizo diferentes fluents para indicar si el numero buscado, x, está entre un cierto intervalo.
Ej: 
	x-geq-n2 que representaria que x>=2
	x-geq-n3 que representaria que x>=3
	x-leq-n2 que representaria que x <= 2
	etc.

Como goal se ha creado un goal dummy que se activa una vez se ha combrobado un intervalo con solo dos elementos, de modo que solo podrá elegir uno de los dos.



Como ejecutar: 
--------------
	Se necesita de Lama
	
	Para ejecutar el script que nos crea el domain y el problem:
	./binary-search.py
	En la ejecución se nos pedira el numero de elementos que tendra el intervalo
	El script creara los ficheros: domainPython.pddl y problemPython.pddl

	Para ejecutar el planer:
	./plan domainPython.pddl problemPython.pddl resultado-lama2011.txt



Resultados:
-----------
	Numero de elementos usados: 16
	Resultado:
		(test-n1-n16 )
		(test-n8-n16 )
		(test-n8-n12 )
		(test-n8-n10 )
		(test-n8-n9 )

		
