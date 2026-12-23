#include "../include/painterEngine/GraphicItemRing.h"

GraphicItemRing::GraphicItemRing(glm::vec4 color)
  : GraphicItemBase(color)
{

}

GraphicItemRing::~GraphicItemRing()
{
}

void GraphicItemRing::initVAOVBO()
{
  std::vector<display_utils::RVertex> vertices = getUnitRingVertices();
  buildCircleFaceVertices(vertices);

  GraphicItemBase::initVAOVBO();
}

void GraphicItemRing::drawCall()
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

  glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
  glLineWidth(3);
  //激活要启用的VAO
  glBindVertexArray(vao_);
  int Num = float_vertices_.size() / 3;
  glDrawArrays(GL_LINE_LOOP, 0, Num);
}

void GraphicItemRing::setOrgin(glm::vec3 origin)
{
}

std::vector<display_utils::RVertex> GraphicItemRing::getUnitRingVertices()
{
  //const float PI = 3.1415926f;
  float sector_step = 2 * PI / sector_count_;
  float sector_angle = 0.0f;

  glm::vec3 position;
  glm::vec3 normal;
  display_utils::RVertex vertex;

  std::vector<display_utils::RVertex> unit_circle_vertices;

  for (int i = 0; i < sector_count_; i++)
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

void GraphicItemRing::buildCircleFaceVertices(std::vector<display_utils::RVertex>& vertices)
{
  vertices_.clear();
  std::vector<display_utils::RVertex> unit_vertices = getUnitRingVertices();
  float_vertices_.clear();

  for (int i = 0; i < unit_vertices.size(); i++)
  {
    float_vertices_.push_back(vertices[i].Position.x);
    float_vertices_.push_back(vertices[i].Position.y);
    float_vertices_.push_back(vertices[i].Position.z);
    //std::cout << "x is :" << vertices[i].Position.x << " y is: " << vertices[i].Position.y << " z is: " << vertices[i].Position.z << std::endl;
  }
}

void GraphicItemRing::setsector_count(int count)
{
  sector_count_ = count;
}

void GraphicItemRing::setRadius(float radius)
{
  pier_radius_ = radius;
}

bool GraphicItemRing::RayHit(glm::vec3 ray_origin, glm::vec3 ray_vector, float ray_radius,
                             glm::vec3& hit, float& param)
{
  return false;
}
