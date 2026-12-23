#version 330 core

layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;

out VS_OUT{
   vec3 FragPos;
   vec3 Normal;
}vs_out;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform vec3 color;

varying vec3 N;
varying vec3 I;
varying vec4 Cs;


void main()
{
  vs_out.FragPos = vec3(model*vec4(aPos,1.0));
  //vs_out.Normal = mat3(transpose(inverse(model))) * aNormal;
  N = mat3(transpose(inverse(model))) * aNormal;
  I = vs_out.FragPos.xyz - vec3(0);
  Cs = vec4(color,1.0);
  gl_Position = projection*view*model*vec4(aPos,1.0);
}