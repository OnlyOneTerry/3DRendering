#include "painterEngine/GraphicItemArrow.h"

GraphicItemArrow::GraphicItemArrow(glm::vec4 color) :GraphicItemCone(color)
{

}

GraphicItemArrow::~GraphicItemArrow()
{

}

void GraphicItemArrow::initVAOVBO()
{
  //buildCircleFaceVertices();
  GraphicItemBase::initVAOVBO();
}

std::vector<display_utils::RVertex> GraphicItemArrow::getUnitCircleVertices()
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

void GraphicItemArrow::buildCircleFaceVertices()
{
  std::vector<display_utils::RVertex> vertices;

  std::vector<display_utils::RVertex> unit_vertices = getUnitCircleVertices();
  // 获取圆周点数组
  std::vector<display_utils::RVertex> vct_top;
  std::vector<display_utils::RVertex> vct_bot;
  std::vector<display_utils::RVertex> vct_cone_top;

  display_utils::RVertex vertex;

  for (int i = 0; i < unit_vertices.size(); ++i)
  {
    vertex.Position = unit_vertices[i].Position;
    vertex.Normal = unit_vertices[i].Normal;
    vertex.Position.z = height_ - sqrt(3) * pier_radius_ * 2.5;
    vct_top.push_back(vertex);
    vertex.Position.z = 0.0;
    vct_bot.push_back(vertex);
    vertex.Position.x = vertex.Position.x*2.0;
    vertex.Position.y = vertex.Position.y*2.0;
    vertex.Position.z = height_ - sqrt(3) * pier_radius_ * 2.5;
    vct_cone_top.push_back(vertex);
  }

  for (int i = 0; i < vct_top.size() - 1; ++i)
  {
    //添加顶部
    glm::vec3 position(0.0f, 0.0, height_);
    glm::vec3 normal(0.0f, 0.0f, 1.0f);
    vertex.Position = position;
    vertex.Normal = normal;
    vertices.push_back(vertex);
    vertex.Position = vct_top[i].Position;
    vertices.push_back(vertex);
    vertex.Position = vct_top[i + 1].Position;
    vertices.push_back(vertex);
  }

  // 圆柱侧面
  for (int i = 0; i < vct_top.size() - 1; ++i)
  {
    // 左三角形

    glm::vec3 p0 = vct_top[i].Position;
    glm::vec3 p1 = vct_bot[i].Position;
    glm::vec3 p2 = vct_bot[i + 1].Position;
    glm::vec3 normal(0.0f, 0.0f, 1.0f);

    glm::vec3 AB = p0 - p1;
    glm::vec3 AC = p0 - p2;
    normal = glm::cross(AB, AC);
    vct_top[i].Normal = normal;
    vct_bot[i].Normal = normal;
    vct_bot[i + 1].Normal = normal;

    vertices.push_back(vct_top[i]);
    vertices.push_back(vct_bot[i]);
    vertices.push_back(vct_bot[i + 1]);

    // 右三角形
    p0 = vct_top[i].Position;
    p1 = vct_top[i + 1].Position;
    p2 = vct_bot[i + 1].Position;


    vct_top[i].Normal = normal;
    vct_top[i + 1].Normal = normal;
    vct_bot[i + 1].Normal = normal;

    vertices.push_back(vct_top[i]);
    vertices.push_back(vct_top[i + 1]);
    vertices.push_back(vct_bot[i + 1]);
  }

  for (int i = 0; i < vct_bot.size() - 1; ++i)
  {
    //添加底面
    glm::vec3 position_2(0.0f, 0.0, 0.0);
    glm::vec3 normal(0.0f, 0.0f, -1.0f);
    vertex.Position = position_2;
    vertex.Normal = normal;
    vertices.push_back(vertex);
    vertex.Position = vct_bot[i].Position;
    vertices.push_back(vertex);
    vertex.Position = vct_bot[i + 1].Position;
    vertices.push_back(vertex);
  }

  //圆锥部分

  //添加三角形点逼近圆形
  glm::vec3 position;


  for (int i = 0; i < vct_cone_top.size() - 1; ++i)
  {
    //添加底面
    glm::vec3 position_2(0.0f, 0.0, height_ - sqrt(3) * pier_radius_ * 2.5);//
    glm::vec3 normal(0.0f, 0.0f, 1.0f);
    vertex.Position = position_2;
    vertex.Normal = normal;
    vertices.push_back(vertex);
    vertex.Position = vct_cone_top[i].Position;
    vertices.push_back(vertex);
    vertex.Position = vct_cone_top[i + 1].Position;
    vertices.push_back(vertex);
  }

  for (int i = 0; i < vct_cone_top.size() - 1; ++i)
  {
    //添加斜面
    glm::vec3 position(0.0f, 0.0f, height_ /*+ sqrt(3) * pier_radius_*2.5*/);
    glm::vec3 normal(0.0f, 0.0f, 1.0f);

    glm::vec3 p0 = position;
    glm::vec3 p1 = vct_cone_top[i].Position;
    glm::vec3 p2 = vct_cone_top[i + 1].Position;

    glm::vec3 AB = p0 - p1;
    glm::vec3 AC = p0 - p2;
    normal = glm::cross(AB, AC);

    vertex.Position = position;
    vertex.Normal = normal;
    vertices.push_back(vertex);
    vertex.Position = vct_cone_top[i].Position;
    vertices.push_back(vertex);
    vertex.Position = vct_cone_top[i + 1].Position;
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

}

bool GraphicItemArrow::RayHit(glm::vec3 ray_origin, glm::vec3 ray_vector, float ray_radius, glm::vec3& hit, float& param)
{
  return false;
}
