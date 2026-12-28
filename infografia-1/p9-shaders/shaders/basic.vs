varying vec3 pixel_color;
uniform mat4 mvp;

void main()
{	
	pixel_color = gl_Color.xyz;
	gl_Position = mvp * gl_Vertex;
}