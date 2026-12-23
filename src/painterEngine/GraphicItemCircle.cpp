#include "painterEngine/GraphicItemCircle.h"
#include "common/commonDef.h"
GraphicItemCircle::GraphicItemCircle(float r, int sector_count, glm::vec4 color)
  : GraphicItemBase(color)
{
  setRadius(r);
  setsector_count(sector_count);
  //设置内存布局
  std::vector<display_utils::BufferLayout> layouts;
  display_utils::BufferLayout lay_1 = { display_utils::BufferDataType::BUFFER_FLOAT3, "a_position", 0, 0, 0, true };
  layouts.push_back(lay_1);
  setBufferLayout(layouts);
  //initVAOVBO();
}

GraphicItemCircle::~GraphicItemCircle()
{

}

void GraphicItemCircle::initVAOVBO()
{
  buildCircleFaceVertices(vertices_);

  GraphicItemBase::initVAOVBO();

}

std::vector<display_utils::RVertex> GraphicItemCircle::getUnitCircleVertices()
{
  //const float PI = 3.1415926f;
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

    glm::vec4 tempPos = glm::vec4(position, 1.0f);
    glm::mat4 trans = glm::mat4(1.0f);
    ////使用glm::translate
    //trans = glm::translate(trans, pier_origin_);
    //使用glm::rotate 对点做变换
    trans = glm::rotate(trans, glm::radians(-90.0f), pier_rotate_axis_);
    tempPos = trans * tempPos;

    position.x = tempPos.x;
    position.y = tempPos.y;
    position.z = tempPos.z;

    normal.x = cos(sector_angle);
    normal.y = 0.0f;
    normal.z = sin(sector_angle);

    glm::vec4 tempNormal = glm::vec4(normal, 1.0f);
    tempNormal = trans * tempNormal;
    normal.x = tempNormal.x;
    normal.y = tempNormal.y;
    normal.z = tempNormal.z;

    vertex.Position = position;
    vertex.Normal = normal;
    unit_circle_vertices.push_back(vertex);
  }

  return unit_circle_vertices;
}
void GraphicItemCircle::buildCircleFaceVertices(std::vector<display_utils::RVertex>& vertices)
{
  vertices_.clear();
  std::vector<display_utils::RVertex> unit_vertices = getUnitCircleVertices();
  // 获取圆周点数组
  std::vector<display_utils::RVertex> vct_top;

  display_utils::RVertex vertex;

  for (int i = 0; i < unit_vertices.size(); ++i)
  {
    vertex.Position = unit_vertices[i].Position;
    vertex.Normal = unit_vertices[i].Normal;
    vct_top.push_back(vertex);
  }

  //添加三角形点逼近圆形
  glm::vec3 position;

  for (int i = 0; i < vct_top.size() - 1; ++i)
  {
    glm::vec3 position(0.0f, 0.0f, 0.0f);
    glm::vec3 normal(0.0f, 1.0f, 0.0f);
    //glm::vec4 tempPos1 = glm::vec4(position, 1.0f);
    //glm::mat4 trans = glm::mat4(1.0f);
    ////使用glm::translate
    //trans = glm::translate(trans, pier_origin_);
    //tempPos1 = trans * tempPos1;
    //position.x = tempPos1.x;
    //position.y = tempPos1.y;
    //position.z = tempPos1.z;

    vertex.Position = position;
    vertex.Normal = normal;
    vertices.push_back(vertex);
    //std::cout<<"1 -------" <<"x is : " << Vertex.Position.x << "y is : " << Vertex.Position.y << "z is: " << Vertex.Position.z << std::endl;
    vertex.Position = vct_top[i].Position;
    vertices.push_back(vertex);
    //std::cout<< "2 -------" <<"x is : " << Vertex.Position.x << "y is : " << Vertex.Position.y << "z is: " << Vertex.Position.z << std::endl;
    vertex.Position = vct_top[i + 1].Position;
    vertices.push_back(vertex);
    //std::cout<< "3 -------" <<"x is : " << Vertex.Position.x << "y is : " << Vertex.Position.y << "z is: " << Vertex.Position.z << std::endl;
  }

  float_vertices_.clear();

  for (int i = 0; i < vertices.size(); i++)
  {
    float_vertices_.push_back(vertices[i].Position.x);
    float_vertices_.push_back(vertices[i].Position.y);
    float_vertices_.push_back(vertices[i].Position.z);
  }

  //std::cout << "size is -----------" << vertices.size() << std::endl;
}
void GraphicItemCircle::setsector_count(int count)
{
  sector_count_ = count;
}
void GraphicItemCircle::setRadius(float radius)
{
  pier_radius_ = radius;
}
bool GraphicItemCircle::RayHit(glm::vec3 ray_origin, glm::vec3 ray_vector, float ray_radius,
                               glm::vec3& hit, float& param)
{
  bool retval = false;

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
    bool this_rriangle_hits = geometry_math_.rayHitsTriangle(
                                point_1,
                                point_2,
                                point_3,
                                ray_origin,
                                ray_vector,
                                hit,
                                param,
                                coincident);

    if (this_rriangle_hits)
    {
      retval = true;
      break;
    }
    else
    {
      is_high_light_ = false;
    }
  }

  return retval;
}
void GraphicItemCircle::drawCall()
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

  //setTransparency(1.0f);
  //switch (display_mode_)
  //{
  //case display_utils::DISPLAY_FILL:
  //  glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
  //  break;
  //case display_utils::DISPLAY_LINE:
  //  glPolygonMode(GL_FRONT_AND_BACK,GL_LINE);
  //  break;
  //case display_utils::DISPLAY_TRANSPARENT:
  //  glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
  //  setTransparency(0.5);
  //  break;
  //default:
  //  break;
  //}
  glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
  //激活要启用的VAO
  glBindVertexArray(vao_);
  int Num = float_vertices_.size() / 3;
  glDrawArrays(GL_TRIANGLES, 0, Num);

}

void GraphicItemCircle::setOrgin(glm::vec3 origin)
{
  pier_origin_ = origin;
}
