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

struct Material
{
  vec3 ambient;
  vec3 diffuse;
  vec3 specular;
  float shiness;
};


in vec3 Normal ;
in vec3 FragPos;
uniform float transparency;

uniform vec3 color;
uniform vec3 viewPos;

uniform Light light;
uniform Material material;


void main()
{
 
   vec3 ambient = light.ambient*color;
   //diffuse
   vec3 norm = normalize(fs_in.Normal);
   vec3 lightDir = normalize(light.position - fs_in.FragPos);
   float diff = max(dot(norm,lightDir),0.0);
   if(dot(norm,lightDir)<0)
   {
    norm = -fs_in.Normal;
    diff = max(dot(norm,lightDir),0.0);
   }
   vec3  diffuse = light.diffuse*diff*color;
  //specular
   vec3 viewDir = normalize(viewPos - fs_in.FragPos);
   vec3 halfwayDir = normalize(lightDir + viewDir);
   float spec = pow(max(dot(norm,halfwayDir),0.0),material.shiness);
   vec3 specular = light.specular* spec*material.specular;
   
   vec3 result = ambient + diffuse + specular;
   
   FragColor = vec4(result,transparency);

}
