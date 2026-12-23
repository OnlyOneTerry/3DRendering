#pragma once
#include "GraphicItemBase.h"

class GraphicItemBezier : public GraphicItemBase
{
public:

public:
  GraphicItemBezier(glm::vec4 color = glm::vec4(1.0f, 0.5f, 0.2f, 1.0f));
  ~GraphicItemBezier();

  void lerp(display_utils::vec2& dest, const display_utils::vec2& a, const display_utils::vec2& b,
            const float t);

  void initVAOVBO();

  void drawCall();

  void bezier(display_utils::vec2& dest, const display_utils::vec2& a, const display_utils::vec2& b,
              const display_utils::vec2& c, const display_utils::vec2& d, const float t);

  void genearteBezier();

  void setControlPoints(std::vector<display_utils::vec2>& control_points);
  virtual bool RayHit(glm::vec3 ray_origin, glm::vec3 ray_vector, float ray_radius, glm::vec3& hit,
                      float& param);
private:
  std::vector<display_utils::vec2> bezier_points_;

  std::vector<display_utils::vec2> control_points_;

};

