#include "painterEngine/GraphicItemCone.h"

GraphicItemCone::GraphicItemCone(glm::vec4 color)
  : GraphicItemBase(color)
{
  setTransparency(color.a);
}

GraphicItemCone::~GraphicItemCone()
{

}

void GraphicItemCone::initVAOVBO()
{
  GraphicItemBase::initVAOVBO();
}

std::vector<display_utils::RVertex> GraphicItemCone::getUnitCircleVertices()
{
  float sector_step = 2 * PI / sector_count_;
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
    //旋转，与法线垂直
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
void GraphicItemCone::buildCircleFaceVertices()
{
  std::vector<display_utils::RVertex> vertices;
  std::vector<display_utils::RVertex> unit_vertices = getUnitCircleVertices();
  // 获取圆周点数组
  std::vector<display_utils::RVertex> vct_top;

  display_utils::RVertex vertex;

  for (int i = 0; i < unit_vertices.size(); ++i)
  {
    vertex.Position = unit_vertices[i].Position;
    vertex.Position.z = -height_ / 2.0;
    vertex.Normal = unit_vertices[i].Normal;
    vct_top.push_back(vertex);
  }

  //添加三角形点逼近圆形
  glm::vec3 position;

  for (int i = 0; i < vct_top.size() - 1; ++i)
  {
    //添加斜面
    glm::vec3 position(0.0f, 0.0f, height_/2.0);
    glm::vec3 normal(0.0f, 0.0f, 1.0f);

    glm::vec3 p0 = position;
    glm::vec3 p1 = vct_top[i].Position;
    glm::vec3 p2 = vct_top[i + 1].Position;

    glm::vec3 AB = p0 - p1;
    glm::vec3 AC = p0 - p2;
    normal = glm::cross(AB, AC);

    vertex.Position = position;
    vertex.Normal = normal;
    vertices.push_back(vertex);
    vertex.Position = vct_top[i].Position;
    vertices.push_back(vertex);
    vertex.Position = vct_top[i + 1].Position;
    vertices.push_back(vertex);

  }

  for (int i = 0; i < vct_top.size() - 1; ++i)
  {
    //添加底面
    glm::vec3 position_2(0.0f, 0.0, -height_/2.0);
    glm::vec3 normal(0.0f, 0.0f, 1.0f);
    vertex.Position = position_2;
    vertex.Normal = normal;
    vertices.push_back(vertex);
    vertex.Position = vct_top[i].Position;
    vertices.push_back(vertex);
    vertex.Position = vct_top[i + 1].Position;
    vertices.push_back(vertex);
  }

  float_vertices_.clear();
  float_points_.clear();

  for (int i = 0; i < vertices.size(); i++)
  {
    float_vertices_.push_back(vertices[i].Position.x);
    float_vertices_.push_back(vertices[i].Position.y);
    float_vertices_.push_back(vertices[i].Position.z);
    float_vertices_.push_back(vertices[i].Normal.x);
    float_vertices_.push_back(vertices[i].Normal.y);
    float_vertices_.push_back(vertices[i].Normal.z);

    float_points_.push_back(vertices[i].Position.x);
    float_points_.push_back(vertices[i].Position.y);
    float_points_.push_back(vertices[i].Position.z);

  }

  std::cout << "float point size is :" << float_points_.size() << std::endl;
}
void GraphicItemCone::setsector_count(int count)
{
  sector_count_ = count;
}
void GraphicItemCone::setRadius(float radius)
{
  pier_radius_ = radius;
}
bool GraphicItemCone::RayHit(glm::vec3 ray_origin, glm::vec3 ray_vector, float ray_radius,
                             glm::vec3& hit, float& param)
{
  bool ret_val = false;

  //遍历三角形集合内的所有三角形
  for (int ii = 0; ii < float_vertices_.size(); ii += 9)
  {
    //获取三角形的三个顶点
    glm::vec3 pt_1;
    glm::vec3 pt_2;
    glm::vec3 pt_3;
    pt_1[0] = float_vertices_[ii];
    pt_1[1] = float_vertices_[ii + 1];
    pt_1[2] = float_vertices_[ii + 2];

    pt_2[0] = float_vertices_[ii + 3];
    pt_2[1] = float_vertices_[ii + 4];
    pt_2[2] = float_vertices_[ii + 5];

    pt_3[0] = float_vertices_[ii + 6];
    pt_3[1] = float_vertices_[ii + 7];
    pt_3[2] = float_vertices_[ii + 8];


    glm::vec3 point_1 = { pt_1[0], pt_1[1], pt_1[2] };
    glm::vec3 point_2 = { pt_2[0], pt_2[1], pt_2[2] };
    glm::vec3 point_3 = { pt_3[0], pt_3[1], pt_3[2] };

    bool coincident = false;
    bool this_triangle_hits = geometry_math_.rayHitsTriangle(
                                point_1,
                                point_2,
                                point_3,
                                ray_origin,
                                ray_vector,
                                hit,
                                param,
                                coincident);

    if (this_triangle_hits)
    {
      ret_val = true;
      break;
    }
    else
    {
      is_high_light_ = false;
    }
  }

  return ret_val;
}
void GraphicItemCone::drawCall()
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

  //glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
  //激活要启用的VAO
  glBindVertexArray(vao_);
  int Num = float_vertices_.size() / 3;
  glDrawArrays(GL_TRIANGLES, 0, Num);
}

void GraphicItemCone::setOrgin(glm::vec3 origin)
{
  pier_origin_ = origin;
}

void GraphicItemCone::setHeight(float height)
{
  if (height < 0)
  {
    height_ = 1.0f;
  }
  else
  {
    height_ = height;
  }
}
