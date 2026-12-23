#pragma once
#include "GraphicItemBase.h"

class GraphicItemRing : public GraphicItemBase
{
public:
  GraphicItemRing(glm::vec4 color = glm::vec4(1.0f, 0.5f, 0.2f, 1.0f));
  ~GraphicItemRing();
  void initVAOVBO();
  void drawCall();
  void setOrgin(glm::vec3 origin);
  //圆上的点
  std::vector<display_utils::RVertex> getUnitRingVertices();
  void buildCircleFaceVertices(std::vector<display_utils::RVertex>& vertices);
  void setsector_count(int count);
  void setRadius(float radius);
  void setScanAngle(float angle);
  virtual bool RayHit(glm::vec3 ray_origin, glm::vec3 ray_vector, float ray_radius, glm::vec3& hit,
                      float& param);

private:
  int   sector_count_ = 16;
  float pier_radius_ = 1.0f;
};

