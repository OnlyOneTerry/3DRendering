#include "painterEngine/GraphicItemPoint.h"
#include "common/commonDef.h"
GraphicItemPoint::GraphicItemPoint(glm::vec4 color)
  : GraphicItemBase(color)
{

}

GraphicItemPoint::GraphicItemPoint(const std::vector<float>& data, glm::vec4 color)
  : GraphicItemBase(color)
{
  setvertex_data(data);
  setTransparency(color.a);

  //设置内存布局
  std::vector<display_utils::BufferLayout> layouts;
  display_utils::BufferLayout lay_1 = { display_utils::BufferDataType::BUFFER_FLOAT3, "a_position", 0, 0, 0, true };
  layouts.push_back(lay_1);
  setBufferLayout(layouts);
}

GraphicItemPoint::~GraphicItemPoint()
{

}

void GraphicItemPoint::setPointSize(int size)
{
  point_size_ = size;
}

void GraphicItemPoint::drawCall()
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
  glPointSize(point_size_);
  int num = float_vertices_.size() / 3;
  glDrawArrays(GL_POINTS, 0, num);
}

bool GraphicItemPoint::RayHit(glm::vec3 ray_origin, glm::vec3 ray_vector, float ray_radius,
                              glm::vec3& hit, float& param)
{
  return false;
}
