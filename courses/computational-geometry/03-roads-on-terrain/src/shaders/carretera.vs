uniform mat4 model;
uniform mat4 mvp;

void main()
{
	// Para tener coordenadas de multitextura.
	gl_TexCoord[0] = gl_MultiTexCoord0;
	
	//send the vertex color to the pixel shader
	gl_Position = mvp * gl_Vertex;

}