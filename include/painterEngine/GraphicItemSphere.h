#pragma once
#include "GraphicItemBase.h"



class GraphicItemSphere : public GraphicItemBase
{
public:
  GraphicItemSphere(glm::vec4 color = glm::vec4(1.0f, 1.0f, 0.0f, 1.0f));
  ~GraphicItemSphere();

  void initVAOVBO();
  void drawCall();
  void setOrigin(glm::vec3 origin);
  glm::vec3 getOrigin();
  void generateSphereVertices();
  void generateSphereVerticesIndex();
  void setRadius(float radius);
  virtual bool RayHit(glm::vec3 ray_origin, glm::vec3 ray_vector, float ray_radius, glm::vec3& hit,
                      float& param);

private:
  int y_segements_ = 30;
  int x_segements_ = 30;
  float radius_ = 1.0f;
  glm::vec3 origin_ = { 0.0f, 0.0f, 0.0f };

};

