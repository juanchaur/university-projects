varying vec2 tex_coord;
varying float height;

uniform float Time, WaveLen;

//global info about the light
uniform vec3 light_position;

//-------Para La segunda Luz----------
uniform vec3 light_position_Dos;
uniform vec3 light_color_Dos;
//----------------------------------------
//this will store the color for the pixel shader
varying vec3 pixel_color;


uniform mat4 model;
uniform mat4 normal_model;
uniform mat4 mvp;

// Variables para el calculo del modelo Goureaud
uniform float Ka;  //Ka: coeficiente de reflexion ambiental del objeto
uniform vec3 Ia;  //Ia: intensidad ambiental
uniform vec3 Ii;  //Ii: intensidad luz ambiente proviene de la fuente de luz
uniform float Kd;  //Kd: coeficiente de reflexion difusa del objeto

//------Variables para el reflejo
uniform float glossiness;
uniform vec3 eye;
uniform float Ks;


void main()
{
	// Para tener coordenadas de multitextura.
	gl_TexCoord[0] = gl_MultiTexCoord0;
	gl_TexCoord[1] = gl_MultiTexCoord1;
	
	

	//send the vertex color to the pixel shader
	tex_coord  = gl_Vertex.xz * 0.01;
	height     = gl_Vertex.y;
	

	//----- Parte de las luces utilizando Gouraud -------
	//calcule the normal in camera space (the NormalMatrix is like ViewMatrix but without traslation)
	vec3 normal = (normal_model  * vec4(gl_Normal,1) ).xyz;
	//vec3 normal = (vec4(gl_Normal,1) ).xyz;
	
	//calcule the vertex in object space
	vec3 pixel_pos = (model * gl_Vertex).xyz;
	
	//Para la reflexión especular 
		vec3 V = eye - pixel_pos;
		V = normalize(V);
		
	//calcule the light_vector using the light position in camera space
	//----	Luz 1------------------------------------------------
	
		vec3 light_vector = light_position - pixel_pos;
		light_vector = normalize(light_vector);
		
	//-------calcule the NdotL------------------------------------
		float NdotL = dot (light_vector, normal);
			//avoid negative values
			if (NdotL < 0.0) NdotL = 0.0;
			
	//--------	Para la luz especular-----------------------------------------
			vec3 R = normalize(-reflect(light_vector,normal));
			float RdotV= dot(R,V);
			if(RdotV < 0.0) RdotV= 0.0;	
			
			float fShininessFactor = pow(RdotV, glossiness);
			float RdotV_alfa = pow(RdotV, glossiness);
	
	//******************************************************************		
	//----	Luz 2------------------------------------------------	
	
		vec3 light_vector_Dos = light_position_Dos - pixel_pos;
		light_vector_Dos = normalize(light_vector_Dos);
		
		float NdotL_Dos = dot (light_vector_Dos, normal);
		if (NdotL_Dos < 0.0) NdotL_Dos = 0.0;
		
		vec3 R_Dos = normalize(-reflect(light_vector_Dos,normal));
		float RdotV_Dos= dot(R_Dos,V);
		if(RdotV_Dos < 0.0) RdotV_Dos= 0.0;
		
		float fShininessFactor_Dos = pow(RdotV_Dos, glossiness);
		float RdotV_alfa_Dos = pow(RdotV_Dos, glossiness);
	
		
	//-----Luz Ambiental:--------------------------------------------------------
	
		vec3 LuzAmbiental=(Ia*Ka) ;
	
	//-----Luz Difusa-Reflexion Difusa:------------------------------------------
	// Ley de Lambert: Ir = kd* Ii = Kd*Ii*cos(a)= Kd*Idi(NxL)

		vec3 Ird=(Ii*Kd)*(NdotL);        //Luz 1
		vec3 Ird_Dos=(Ii*Kd)*(NdotL_Dos);//Luz 2
		
		
	//-----Reflexion Especular:---------------------------------------------------	
		vec3 Irs= Ii*Ks*RdotV_alfa;         //Luz 1
		vec3 Irs_Dos= Ii*Ks*RdotV_alfa_Dos; //Luz 2
	
	//----------------------------------------------------------------------------
	vec3 Luz_Uno= Irs+Ird;
	vec3 Luz_Dos= (((Irs_Dos+Ird_Dos))*light_color_Dos);
	

	vec3 EcuacionLuz =LuzAmbiental+ (Luz_Uno + Luz_Dos);
	pixel_color = EcuacionLuz;
	//pixel_color = gl_Normal;
	
	gl_Position = mvp * gl_Vertex;

}