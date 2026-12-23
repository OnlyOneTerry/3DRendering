#pragma once

#include "GraphicItemBase.h"

#include<GLFW/glfw3.h>


class FrameSelectRectangle :public GraphicItemBase
{
public:

  FrameSelectRectangle(glm::vec4 color);

  ~FrameSelectRectangle();

  void initVAOVBO() override;

  void drawCall() override;

  bool RayHit(glm::vec3 ray_origin, glm::vec3 ray_vector, float ray_radius, glm::vec3& hit,
              float& param)
  {
    return false;
  }
  void setVisible(bool visible);

  void setRectangle(glm::vec3 start_pos, glm::vec3 end_pos);

private:
  std::vector<float> rectangle_vertices_;

  std::vector<std::vector<glm::vec3>> line_vector_;
};