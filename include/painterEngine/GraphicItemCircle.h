#pragma once
#include "GraphicItemBase.h"

class GraphicItemCircle : public GraphicItemBase
{
public:
  GraphicItemCircle(float r, int sector_count,
                    glm::vec4 color = glm::vec4(1.0f, 0.5f, 0.2f, 1.0f));
  ~GraphicItemCircle();
  void initVAOVBO();
  void drawCall();
  void setOrgin(glm::vec3 origin);
  //圆上的点
  std::vector<display_utils::RVertex> getUnitCircleVertices();
  void buildCircleFaceVertices(std::vector<display_utils::RVertex>& vertices);
  void setsector_count(int count);
  void setRadius(float radius);
  virtual bool RayHit(glm::vec3 ray_origin, glm::vec3 ray_vector, float ray_radius, glm::vec3& hit,
                      float& param);

private:
  int   sector_count_ = 16;
  float pier_radius_ = 1.0f;
  float pier_height_ = 0.3f;
  glm::vec3 pier_origin_ = glm::vec3(0.0f, 0.0f, 0.0f);//圆心
  glm::vec3 pier_rotate_axis_ = glm::vec3(1.0f, 0.0f, 0.0f);//旋转轴
  float rotate_angle = 90.0f;
};

