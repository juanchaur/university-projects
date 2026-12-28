varying vec3 ecPos, nor, lightDir;
varying vec4 shadowCoord;


uniform float Time, WaveLen;
uniform mat4 model;
uniform mat4 normal_model;
uniform mat4 mvp;
varying vec2 tex_coord;
varying float distance;

void main(void)
{
	
	gl_TexCoord[0] = gl_MultiTexCoord0;
	gl_TexCoord[1] = gl_MultiTexCoord1;
	
	
	tex_coord  = gl_Vertex.xz*0.01 +  sin(Time*0.10);
	//tex_coord = tex_coord + gl_Vertex.xy * sin(0.001*Time);

	distance = gl_Position.z;



	//tex_coord  = gl_Vertex.xy * sin(Time);
	ecPos = vec3(mvp * gl_Vertex);
	
	lightDir = gl_LightSource[0].position.xyz - ecPos;
	nor = vec3(gl_NormalMatrix * gl_Normal);
	gl_Position = ftransform();
	
	


}
