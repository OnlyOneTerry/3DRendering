#pragma once
#include "GraphicItemBase.h"

class GraphicItemPoint : public GraphicItemBase
{
public:
  GraphicItemPoint(glm::vec4 color = glm::vec4(1.0f, 1.0f, 0.0f, 1.0f));
  GraphicItemPoint(const std::vector<float>& data, 
                   glm::vec4 color = glm::vec4(1.0f, 1.0f, 0.0f, 1.0f));
  ~GraphicItemPoint();
  void setPointSize(int size);
  void drawCall();
  virtual bool RayHit(glm::vec3 ray_origin, glm::vec3 ray_vector, float ray_radius, glm::vec3& hit,
                      float& param);
private:
  int point_size_ = 5.0f;
};

