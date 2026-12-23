#pragma once
#include "GraphicItemBase.h"
class GraphicItemTriangle : public GraphicItemBase
{
public:
  GraphicItemTriangle(glm::vec4 color = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f));
  ~GraphicItemTriangle();
  void drawCall();
  virtual bool RayHit(glm::vec3 ray_origin, glm::vec3 ray_vector, float ray_radius, glm::vec3& hit,
                      float& param);

};

