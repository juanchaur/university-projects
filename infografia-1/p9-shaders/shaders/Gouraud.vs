//global info about the light
uniform vec3 light_position;
uniform vec3 light_color;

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

	//calcule the normal in camera space (the NormalMatrix is like ViewMatrix but without traslation)
	vec3 normal = (normal_model * vec4(gl_Normal,1) ).xyz;
	
	//calcule the vertex in object space
	vec3 pixel_pos = (model * gl_Vertex).xyz;

	//calcule the light_vector using the light position in camera space
	vec3 light_vector = light_position - pixel_pos;
	
	//normalize the light vector
	light_vector = normalize(light_vector);
	
	//-------calcule the NdotL----------------------------------------------------------------
	
		float NdotL = dot (light_vector, normal);
		//avoid negative values
		if (NdotL < 0.0) NdotL = 0.0;
		
	//--------	Para la luz especular-----------------------------------------
	vec3 V = eye - pixel_pos;
	V = normalize(V);
	vec3 R = normalize(-reflect(light_vector,normal));

	
		float RdotV= dot(R,V);
		if(RdotV < 0.0) RdotV= 0.0;
		
	 vec3 dist= light_position - pixel_pos;
	 float dist_aux = dist.x;
	 float factor_Atenuacion = (1/0.11+ 2*dist_aux+ 0.23*(dist_aux*dist_aux));
	// float fat = min(factor_Atenuacion,1);
	

	float fAngle= max(0.0,dot(light_vector, normal));
	float fShininessFactor = pow(RdotV, glossiness);
	float RdotV_alfa = pow(RdotV, glossiness);
	
	//-----Luz Ambiental:--------------------------------------------------------
	// Ir= Ka* Ia
	
		vec3 Ira=(Ia*Ka) ;
	
	//-----Luz Difusa-Reflexion Difusa:------------------------------------------
	// Ley de Lambert: Ir = kd* Ii = Kd*Ii*cos(a)= Kd*Idi(NxL)

		vec3 Ird=(Ii*Kd)*(NdotL);
		
	//-----Reflexion Especular:---------------------------------------------------
	
		vec3 Irs= Ii*Ks*RdotV_alfa;
	//----------------------------------------------------------------------------
	
	//vec3 EcuacionLuz= Ia*Ka + (Ii*((Kd*(NdotL))+(Ks*RdotV_alfa)))*light_color ; 
	vec3 EcuacionLuz = Ira+ (Irs+Ird)*light_color ; 
	pixel_color =EcuacionLuz;
	
	//calcule the position of the vertex using the matrices
	gl_Position = mvp * gl_Vertex;
}