#pragma once
#include "GraphicItemBase.h"

class GraphicItemCone : public GraphicItemBase
{
public:
  GraphicItemCone(glm::vec4 color = glm::vec4(1.0f, 0.5f, 0.2f, 1.0f));
  ~GraphicItemCone();
  void initVAOVBO();
  void drawCall();
  void setOrgin(glm::vec3 origin);
  void setHeight(float height);
  //圆上的点
  std::vector<display_utils::RVertex> getUnitCircleVertices();
  void buildCircleFaceVertices();
  void setsector_count(int count);
  void setRadius(float radius);
  virtual bool RayHit(glm::vec3 ray_origin, glm::vec3 ray_vector, float ray_radius, glm::vec3& hit,
                      float& param);

protected:
  int   sector_count_ = 16;
  float pier_radius_ = 1.0f;
  glm::vec3 pier_origin_ = glm::vec3(0.0f, 0.0f, 0.0f);//圆心
  float height_ = 1.0f;
};

