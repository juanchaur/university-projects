//varying vec3 pixel_color;
uniform mat4 mvp;
uniform mat4 model;
uniform mat4 normal_model;
varying vec3 normal;
varying vec3 pixel_position;

void main()
{	
vec3 pixel_position = (model * gl_Vertex).xyz;
normal = (normal_model * vec4(gl_Normal,1) ).xyz;

	//pixel_color = gl_Color.xyz;
	gl_Position = mvp * gl_Vertex;
}