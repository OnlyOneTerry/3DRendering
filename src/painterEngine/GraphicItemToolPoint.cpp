#include "painterEngine/GraphicItemToolPoint.h"

GraphicItemToolPoint::GraphicItemToolPoint(glm::vec4 color)
  : GraphicItemPoint(color)
{

}
GraphicItemToolPoint::~GraphicItemToolPoint()
{

}

void GraphicItemToolPoint::setBelongToItem(GraphicItemBase* m_unique_belong_to_item)
{
  m_unique_belong_to_item_ = m_unique_belong_to_item;
}

GraphicItemBase* GraphicItemToolPoint::getBelongToItem()
{
  return m_unique_belong_to_item_;
}

std::vector<float> GraphicItemToolPoint::getCurrentFloatVertices()
{
  glm::vec3 vertices(float_vertices_[0], float_vertices_[1], float_vertices_[2]);
  auto vertices_4 = model_matrix_ * glm::vec4(vertices, 1.0f);

  std::vector<float> ret_vector{ vertices_4.x, vertices_4.y, vertices_4.z };
  return ret_vector;
}
