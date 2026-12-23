#include "painterEngine/GraphicItemLine.h"

GraphicItemLine::GraphicItemLine(glm::vec4 color)
  : GraphicItemBase(color)
{

}

GraphicItemLine::~GraphicItemLine()
{

}

void GraphicItemLine::drawCall()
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

  glBindVertexArray(vao_);

  glLineWidth(line_width_);

  int num = float_vertices_.size() / 3;

  if (is_closed_)
  {
    glDrawArrays(GL_LINE_LOOP, 0, num);
  }
  else
  {
    glDrawArrays(GL_LINE_STRIP, 0, num);
  }
}

void GraphicItemLine::setClosed(bool closed)
{
  is_closed_ = closed;
}

void GraphicItemLine::setLinewidth(float width)
{
  line_width_ = width;
}

bool GraphicItemLine::RayHit(glm::vec3 ray_origin, glm::vec3 ray_vector, float ray_radius,
                             glm::vec3& hit, float& param)
{
  glm::vec3 start_point(float_vertices_[0], float_vertices_[1], float_vertices_[2]);
  glm::vec3 end_point(float_vertices_[3], float_vertices_[4], float_vertices_[5]);

  return geometry_math_.rayHitsLineSegment(start_point, end_point, 0.02, ray_origin, ray_vector, hit,
         param);
}

void GraphicItemLine::setIsDotted(bool dotted)
{
  is_dotted_ = dotted;
}

bool GraphicItemLine::getIsDotted()
{
  return is_dotted_;
}

void GraphicItemLine::update(const float* data, int data_len)
{
  if (!data) return;

  float_vertices_.clear();

  for (int i = 0; i < data_len; i++)
  {
    float_vertices_.push_back(data[i]);
  }

  initVAOVBO();
}
