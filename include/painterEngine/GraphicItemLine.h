#pragma once
#include "GraphicItemBase.h"

class GraphicItemLine : public GraphicItemBase
{
public:
  GraphicItemLine(glm::vec4 color = glm::vec4(0.0f, 0.0f, 1.0f, 1.0f));
  ~GraphicItemLine();
  void drawCall();
  void setClosed(bool closed);
  void setLinewidth(float width);
  virtual bool RayHit(glm::vec3 ray_origin, glm::vec3 ray_vector, float ray_radius, glm::vec3& hit,
                      float& param);
  void setIsDotted(bool dotted);
  bool getIsDotted();
  void update(const float* data,int data_len);
private:
  bool is_closed_ = false;//是否是闭合
  float  line_width_ = 1;
  bool  is_dotted_ = false;//是否是虚线
};

