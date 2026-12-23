#version 330 core

out vec4 FragColor;

in VS_OUT{
  vec3 FragPos;
  vec3 Normal;
}fs_in;

struct Light{
  vec3 position;
  
  vec3 ambient;
  vec3 diffuse;
  vec3 specular;
  
  float constant;
  float linear;
  float quadratic;
};

uniform Light light;
varying vec3 N;
varying vec3 I;
varying vec4 Cs;

uniform float edgefalloff = 0.05;
uniform float intensity = 0.3;
uniform float  ambient = 0.05;

void main()
{
    float opac = dot(normalize(N),normalize(-I));
	opac = abs(opac);
	opac = ambient+intensity*(1.0 - pow(opac,edgefalloff));
	//opac = 1.0 - pow(opac,edgefalloff);
	FragColor = opac*Cs;
	FragColor.a  = opac;
}

