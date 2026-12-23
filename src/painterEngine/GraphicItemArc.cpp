#include "painterEngine/GraphicItemArc.h"

GraphicItemArc::GraphicItemArc(glm::vec4 color)
  : GraphicItemBase(color)
{
  setTransparency(color.a);
}

GraphicItemArc::~GraphicItemArc()
{

}

void GraphicItemArc::initVAOVBO()
{
  buildCircleFaceVertices();
  GraphicItemBase::initVAOVBO();
}

void GraphicItemArc::drawCall()
{
  if (!visible_)
  {
    return;
  }

  if (!is_frameBuffer_render_)
  {
    shader_->use();
  }

  glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
  //激活要启用的VAO
  glBindVertexArray(vao_);
  int Num = float_vertices_.size() / 3;
  glDrawArrays(GL_LINE_STRIP, 0, Num);
}


std::vector<display_utils::RVertex> GraphicItemArc::getUnitSectorVertices()
{
  //const float PI = scan_angle_;
  float sector_step = angle_ / sector_count_;
  float sector_angle = 0.0f;

  glm::vec3 position;
  glm::vec3 normal;
  display_utils::RVertex vertex;

  std::vector<display_utils::RVertex> unit_circle_vertices;

  for (int i = 0; i <= sector_count_; i++)
  {
    sector_angle = i * sector_step;
    position.x = pier_radius_ * cos(sector_angle);
    position.y = 0.0f;
    position.z = pier_radius_ * sin(sector_angle);

    normal.x = cos(sector_angle);
    normal.y = 0.0f;
    normal.z = sin(sector_angle);

    glm::vec4 temp_pos = glm::vec4(position, 1.0f);
    glm::mat4 trans = glm::mat4(1.0f);

    trans = glm::rotate(trans, glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
    temp_pos = trans * temp_pos;

    position.x = temp_pos.x;
    position.y = temp_pos.y;
    position.z = temp_pos.z;

    glm::vec4 temp_normal = glm::vec4(normal, 1.0f);
    temp_normal = trans * temp_normal;
    normal.x = temp_normal.x;
    normal.y = temp_normal.y;
    normal.z = temp_normal.z;

    vertex.Position = position;
    vertex.Normal = normal;
    unit_circle_vertices.push_back(vertex);
  }

  return unit_circle_vertices;
}

std::vector<display_utils::RVertex> GraphicItemArc::getUnitSectorVertices(float angle)
{
  float sector_step = angle / sector_count_;
  float sector_angle = 0.0f;

  glm::vec3 position;
  glm::vec3 normal;
  display_utils::RVertex vertex;

  std::vector<display_utils::RVertex> unit_circle_vertices;

  for (int i = 0; i <= sector_count_; i++)
  {
    sector_angle = i * sector_step;
    position.x = pier_radius_ * cos(sector_angle);
    position.y = 0.0f;
    position.z = pier_radius_ * sin(sector_angle);

    normal.x = cos(sector_angle);
    normal.y = 0.0f;
    normal.z = sin(sector_angle);

    glm::vec4 temp_pos = glm::vec4(position, 1.0f);
    glm::mat4 trans = glm::mat4(1.0f);

    trans = glm::rotate(trans, glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
    temp_pos = trans * temp_pos;

    position.x = temp_pos.x;
    position.y = temp_pos.y;
    position.z = temp_pos.z;

    glm::vec4 temp_normal = glm::vec4(normal, 1.0f);
    temp_normal = trans * temp_normal;
    normal.x = temp_normal.x;
    normal.y = temp_normal.y;
    normal.z = temp_normal.z;

    vertex.Position = position;
    vertex.Normal = normal;
    unit_circle_vertices.push_back(vertex);
  }

  return unit_circle_vertices;
}

void GraphicItemArc::buildCircleFaceVertices()
{
  std::vector<display_utils::RVertex> unit_vertices = getUnitSectorVertices();

  // 获取圆周点数组
  std::vector<display_utils::RVertex> vct_top;

  display_utils::RVertex vertex;

  for (int i = 0; i < unit_vertices.size(); ++i)
  {
    vertex.Position = unit_vertices[i].Position;
    vertex.Normal = unit_vertices[i].Normal;
    vct_top.push_back(vertex);
  }

  float_vertices_.clear();

  for (int i = 0; i < vct_top.size(); i++)
  {
    float_vertices_.push_back(vct_top[i].Position.x);
    float_vertices_.push_back(vct_top[i].Position.y);
    float_vertices_.push_back(vct_top[i].Position.z);
  }

}

void GraphicItemArc::buildCircleFaceVertices(float angle)
{
  std::vector<display_utils::RVertex> unit_vertices = getUnitSectorVertices(angle);
  // 获取圆周点数组
  std::vector<display_utils::RVertex> vct_top;

  display_utils::RVertex vertex;

  for (int i = 0; i < unit_vertices.size(); ++i)
  {
    vertex.Position = unit_vertices[i].Position;
    vertex.Normal = unit_vertices[i].Normal;
    vct_top.push_back(vertex);
  }

  float_vertices_.clear();

  for (int i = 0; i < vct_top.size(); i++)
  {
    float_vertices_.push_back(vct_top[i].Position.x);
    float_vertices_.push_back(vct_top[i].Position.y);
    float_vertices_.push_back(vct_top[i].Position.z);
  }

}

void GraphicItemArc::setsector_count(int count)
{
  sector_count_ = count;
}

void GraphicItemArc::setRadius(float radius)
{
  pier_radius_ = radius;
}

void GraphicItemArc::setAngle(float angle)
{
  angle_ = angle;
}

void GraphicItemArc::updateAngle(float angle)
{
  angle_ = angle;

  buildCircleFaceVertices(angle);
  GraphicItemBase::initVAOVBO();
}

void GraphicItemArc::getCurrentAngle(float& angle)
{
  angle = angle_;
}

bool GraphicItemArc::RayHit(glm::vec3 ray_origin, glm::vec3 ray_vector, float ray_radius,
                            glm::vec3& hit, float& param)
{
  return false;
}
