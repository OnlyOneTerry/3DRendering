#include "painterEngine/GraphicItemBezier.h"
#include <GLFW/glfw3.h>

GraphicItemBezier::GraphicItemBezier(glm::vec4 color)
  : GraphicItemBase(color)
{

}

GraphicItemBezier::~GraphicItemBezier()
{

}

void GraphicItemBezier::lerp(display_utils::vec2& dest, const display_utils::vec2& a,
                             const display_utils::vec2& b, const float t)
{
  dest.x = a.x + (b.x - a.x) * t;
  dest.y = a.y + (b.y - a.y) * t;
}


void GraphicItemBezier::initVAOVBO()
{
  genearteBezier();

  GraphicItemBase::initVAOVBO();
}

void GraphicItemBezier::drawCall()
{
  if (!is_renderable_)
  {
    return;
  }

  if (!visible_)
  {
    return;
  }

  if (!is_frameBuffer_render_)
  {
    shader_->use();
  }

  // 选中则显示为红色
  glBindVertexArray(vao_);
  int num = float_vertices_.size() / 3;
  glPointSize(3);
  //glDrawArrays(GL_LINES, 0, num);
  glDrawArrays(GL_POINTS, 0, num);
}

void GraphicItemBezier::bezier(display_utils::vec2& dest, const display_utils::vec2& a,
                               const display_utils::vec2& b, const display_utils::vec2& c, const display_utils::vec2& d,
                               const float t)
{
  display_utils::vec2 ab, bc, cd, abbc, bccd;
  lerp(ab, a, b, t);           // point between a and b (green)
  lerp(bc, b, c, t);           // point between b and c (green)
  lerp(cd, c, d, t);           // point between c and d (green)
  lerp(abbc, ab, bc, t);       // point between ab and bc (blue)
  lerp(bccd, bc, cd, t);       // point between bc and cd (blue)
  lerp(dest, abbc, bccd, t);   // point on the bezier-curve (black)
}

void GraphicItemBezier::genearteBezier()
{
  //display_utils::Point2 a = { -2, 0 };
  //display_utils::Point2 b = { -2, 2 };
  //display_utils::Point2 c = { 2, 2 };
  //display_utils::Point2 d = { 3, -2 };


  for (int i = 0; i < 100; ++i)
  {
    display_utils::vec2 p;
    float t = static_cast<float>(i) / 99.0;

    //bezier(p, a, b, c, d, t);
    if (control_points_.size() == 4)
    {
      bezier(p, control_points_[0], control_points_[1], control_points_[2], control_points_[3], t);
    }
    else
    {
      return;
    }

    printf("%f %f\n", p.x, p.y);
    bezier_points_.push_back(p);
  }

  for (int i = 0; i < bezier_points_.size(); i++)
  {
    display_utils::vec2 p = bezier_points_[i];

    float_vertices_.push_back(p.x);
    float_vertices_.push_back(p.y);
    float_vertices_.push_back(0.0f);

    if (i < bezier_points_.size() - 1)
    {
      display_utils::vec2 pNext = bezier_points_[i + 1];
      float_vertices_.push_back(pNext.x);
      float_vertices_.push_back(pNext.y);
      float_vertices_.push_back(0.0f);
    }

  }
}

void GraphicItemBezier::setControlPoints(std::vector<display_utils::vec2>& control_points)
{
  control_points_ = control_points;
}

bool GraphicItemBezier::RayHit(glm::vec3 ray_origin, glm::vec3 ray_vector, float ray_radius,
                               glm::vec3& hit, float& param)
{
  return false;
}
