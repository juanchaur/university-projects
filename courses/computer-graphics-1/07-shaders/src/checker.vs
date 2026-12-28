uniform mat4 mvp;
varying vec3 pixel_position;
varying vec3 pixel_color;

void main()
{	
	pixel_position = gl_Vertex.xyz; //send the pos to the pixel, we dont have it in the pixel
	pixel_color = gl_Color;
	gl_Position = mvp * gl_Vertex;
}