

Autores
-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

* Juan Chaur (68507)
* Raul Houso (68508)
* Marc Gascon (68499)

Comentarios de la Practica 1
--------------------------------------------------------------------------------------------------------------------------------------------

* mainprueba.cpp:
	- Cuando ejecutamos nuestro programa, hay que pasarle un total de 5 parametros en el siguiente orden:
		1- nombre_programa.
		2- imagen entrada.
		3- imagen salida.
		4- numero de columnas de la imagen final.
		5- numero de filas de la imagen final.

	- Cuando eliminamos los seams siempre eliminamos primero las "n" filas y después las "m" columnas que tiene de menos la imagen final respecto la imagen original.

* utiles.cpp:
	- En la funcion donde calculamos las posiciones del seam a borrar, primero calculamos el píxel con menor información de la última fila y luego seguimos para arriba hasta llegar a la primera. 
	Después vale la pena comentar que si en algun momento nos salimos del rango de la imagen, tanto por la izquierda como por la derecha, entonces lo que hacemos es figurar que ese píxel que en 
	realidad no existe tiene el mismo valor que justo el de arriba del que estamos mirando.

Problemas de la practica 1
-----------------------------------------------------------------------------------------------------------------------------------------------------------------------

* El problema principal que nos hemos encontrado en esta practica es que al eliminar un gran numero de filas o de columnas entonces al ejecutar nuestro programa, creemos que estamos utilizando demasiada memória, y por eso no lo acaba de ejecutar sino que salta el siguiente error:
	-what(): Bad alloc...
* No nos ha dado tiempo para solucionar este problema de sobrecarga de memoria.