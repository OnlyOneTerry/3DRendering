#pragma once
#include "GraphicItemBase.h"
class GraphicItemPlane : public GraphicItemBase
{
public:
  GraphicItemPlane(glm::vec4 color = glm::vec4(0.5f, 0.5f, 0.5f, 1.0f));
  ~GraphicItemPlane();
  void initVAOVBO();
  void drawCall();
  bool RayHit(glm::vec3 ray_origin, glm::vec3 ray_vector, float ray_radius, glm::vec3& hit,
              float& param);
  void setTexturePath(std::string texture_path);
  void initTexture();
private:
  unsigned int texture_1_ = 0;
  std::string texture_path_;
};