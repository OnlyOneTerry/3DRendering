#version 330 core

out vec4 FragColor;

in VS_OUT{
  vec3 FragPos;
  vec3 Normal;
}fs_in;

uniform float transparency;

uniform vec3 color;

void main()
{
   vec3 norm = normalize(fs_in.Normal);
   FragColor = vec4(norm*0.5+0.5,1);
}
