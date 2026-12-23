#pragma once
#include "GraphicItemBase.h"

class GraphicItemArc: public GraphicItemBase
{
public:
  GraphicItemArc(glm::vec4 color = glm::vec4(1.0f, 0.5f, 0.2f, 1.0f));
  ~GraphicItemArc();
  void initVAOVBO();
  void drawCall();
  //圆上的点
  std::vector<display_utils::RVertex> getUnitSectorVertices();
  std::vector<display_utils::RVertex> getUnitSectorVertices(float angle);
  void buildCircleFaceVertices();
  void buildCircleFaceVertices(float angle);
  void setsector_count(int count);
  void setRadius(float radius);
  void setAngle(float angle);
  void updateAngle(float angle);
  void getCurrentAngle(float& angle);
  virtual bool RayHit(glm::vec3 ray_origin, glm::vec3 ray_vector, float ray_radius, glm::vec3& hit,
                      float& param);
private:
  int   sector_count_ = 16;
  float pier_radius_ = 1.0f;

  float angle_ = 0.0f;
};

