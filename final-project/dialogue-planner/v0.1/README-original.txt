Dialogue Problem v0.1
-----------------------------------
UPF: IA Department	
		Alexandre Albore
		Pau Cervelló
		Juan Chaur

Resumen:
	Este es un planner para simular un dialogo entre un usuario y un sistema a modo Master-Slave.

	El sistema pretende saber a que ciudad se encuentra el usuario.

	El sistema puede preguntar al usuario directamente en que ciudad se encuentra y reconocerla.

	El usuario puede decir un nombre de una ciudad con ambigüedad y el sistema es capaz de desambiguar la ciudad en la que se encuentra el usuario haciendo varias inferencias.


Explicación del codigo:
	Tenemos 3 ciudades: a1, a2, b1.
	
	a1 y a2 pueden generar ambigüedad si el usuario las llama por a.
	
	Codificamos la ciudad del usuario como un hidden state.

Como ejecutar: ./src/k_replanner --use-ff domain.pddl problem.pddl
