# ************************************************************************************************************************************************* 
# ************* Inteligencia Artificial y del Conocimiento I - UPF			***********************************************************
# *************       P3: Fi The Treasure						***********************************************************
# *************        Iris Serrano Calabuig, 68526					***********************************************************
# *************	       Juan Chaur Manzanares, 68507				        ***********************************************************	
# *************	Tercer Curso, Ingenieria en Informatica, 2010-2011. Barcelona, Espana  ***********************************************************
# ************************************************************************************************************************************************* 
# ************************************************************************************************************************************************* 

Para ejecutar nuestro juego se necesita tener instalado los siguientes programas:
	-Flex
	-Bison
Ya que son dos programas que necesita el solver que utilizamos (ffha)


Una vez instalados, para ejecutar el programa solo hace falta hacer: './Main.py'

Una vez hecho esto, nos saldrá por consola el modo de escoger las instancias para el juego:
		
		Selecciona como iniciar el juego:
		(1) Cargar las instancias Personaje y Guardiam
		(2) Crear instancias Manualmente
		(Q) Cerrar


 * ) Podemos crear nuestra propia instancia marcando 2 y seguidamente cada una de las posiciones de los objetos del juego.
 * ) Si no queremos hacer esto, podemos marcar 1 y escoger una de las instancias de ejemplos que adjuntamos junto al programa en la carpeta: 'Instancias Iniciales'

Para hacer esto, se necesita copiar en la carpeta donde se encuentra el programa (Main.py) las dos instancias, tanto la del jugador como la del guardian.

Una vez hecho esto, cada vez que damos un 'intro' se va actualizando el tablero con los diferentes movimientos tanto del personaje como del guardian.

