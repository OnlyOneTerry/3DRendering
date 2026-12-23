#pragma once
#include"painterEngine/GraphicItemCone.h"

class GraphicItemCylinder :public GraphicItemCone
{
public:
  GraphicItemCylinder(glm::vec4 color = glm::vec4(1.0f, 0.5f, 0.2f, 1.0f));
  ~GraphicItemCylinder();
  void initVAOVBO();
  //Ô²ÉÏµÄµã
  std::vector<display_utils::RVertex> getUnitCircleVertices();
  void buildCircleFaceVertices();
  virtual bool RayHit(glm::vec3 ray_origin, glm::vec3 ray_vector, float ray_radius, glm::vec3& hit,
    float& param);
};