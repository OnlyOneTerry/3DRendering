#pragma once
#include "painterEngine/GraphicItemCone.h"

class GraphicItemArrow :public GraphicItemCone
{
public:
  GraphicItemArrow(glm::vec4 color = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f));
  ~GraphicItemArrow();
  void initVAOVBO();
  //圆上的点
  std::vector<display_utils::RVertex> getUnitCircleVertices();
  void buildCircleFaceVertices();
  virtual bool RayHit(glm::vec3 ray_origin, glm::vec3 ray_vector, float ray_radius, glm::vec3& hit,
    float& param);
private:
  glm::vec3 pier_origin_ = glm::vec3(0.0f, 0.0f, 0.0f);//圆心
  float cylinder_height_ = 1.0f;
  float cylinder_r_ = 1.0f;
  float cone_height_ = 1.0f;
  float cone_r_ = 1.0f;
};