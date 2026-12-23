#version 330 core

out vec4 FragColor;

in VS_OUT{
   vec3 FragPos;
   vec3 Normal;
}vs_in;

uniform float depth_near ;
uniform float depth_far ;

float LinearizeDepth(float depth)
{
  float z = depth*2.0 - 1.0;
  return (2.0*depth_near*depth_far)/(depth_far + depth_near - z*(depth_far - depth_near));
}

void main()
{
 float depth = (LinearizeDepth(gl_FragCoord.z))/(depth_far);
 FragColor = vec4(vec3(depth),1.0);
}

void main22()
{
 vec4 v = vec4(vs_in.FragPos,1.0);
 //vec4 p = vec4(1.0,1.0,1.0,1.0);
 //p.x = v.x/v.w;
 //p.y = v.y/v.w;
 //p.z = v.z/v.w;
 //p.w = 1.0;
 float gray = (v.z - depth_near)/(depth_far - depth_near);
 FragColor = vec4(vec3(gray),1.0);
}
