#version 330 core

in vec3 FragPos;          // Fragment position in world space
in vec3 Normal;           // Fragment normal vector

out vec4 FragColor;

const float ior = 1.0;    // Index of refraction for glass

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

uniform vec3 color;
uniform vec3 viewPos;

uniform Light light;
uniform Material material;


void main()
{
    // Calculate the direction of the incoming light
      vec3 viewDir = normalize(viewPos - FragPos);
    
    // Calculate the Fresnel effect (reflection coefficient)
    float fresnel = mix(pow(1.0 - dot(viewDir, Normal), 5), 1.0, 0.9);
    
    // Calculate the refraction direction
    vec3 refractDir = refract(viewDir, Normal, 1.0 / ior);
    
    // Calculate the reflection direction
    vec3 reflectDir = reflect(viewDir, Normal);
    
    // Calculate the final color using Fresnel effect
    vec3 finalColor = mix(refract(color, refractDir, fresnel), reflect(color, reflectDir), fresnel);
    
    FragColor = vec4(finalColor, 1.0);
}




