#version 330 core
layout(triangles) in ;
layout(line_strip,max_vertices = 6) out;

in VS_OUT
{
  vec3 Normal;
}gs_in[];


const float magnitude = 1.2;


vec3 getCentroid()
{
  vec3 midpoint = gl_in[0].gl_Position.xyz;
  midpoint.x = (gl_in[0].gl_Position.x+gl_in[1].gl_Position.x+gl_in[2].gl_Position.x)/3.0;
  midpoint.y = (gl_in[0].gl_Position.y+gl_in[1].gl_Position.y+gl_in[2].gl_Position.y)/3.0;
  midpoint.z = (gl_in[0].gl_Position.z+gl_in[1].gl_Position.z+gl_in[2].gl_Position.z)/3.0;
  return midpoint;
}

void  generatedLine(int index)
{
  gl_Position = gl_in[index].gl_Position;
  EmitVertex();
  gl_Position = (gl_in[index].gl_Position+vec4(gs_in[index].Normal,0.0)*magnitude);
  EmitVertex();  
  EndPrimitive();   
}  	


void main()
{
  //generatedLine(0);
  //generatedLine(1);
  //generatedLine(2);
}