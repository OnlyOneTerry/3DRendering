#pragma once
#include "GraphicItemBase.h"
class GraphicItemCube : public GraphicItemBase
{
public:
  GraphicItemCube(const glm::vec3& center, float length, float width, float height,
                  glm::vec4 color = glm::vec4(1.0f, 0.5f, 0.2f, 1.0f));
  ~GraphicItemCube();

  void initVAOVBO();
  void drawCall();
  virtual bool RayHit(glm::vec3 ray_origin, glm::vec3 ray_vector, float ray_radius, glm::vec3& hit,
                      float& param);
  void setTexturePath(std::string texture_path);
  void initTexture();
private:
  unsigned int texture_1_ = 0;
  std::string texture_path_;
};