#include "painterEngine/GraphicItemBase.h"


GraphicItemBase::GraphicItemBase(glm::vec4 color) : GraphicObject()
{
  item_color_ = glm::vec3(color);
  un_high_light_color_ = glm::vec3(color);
  setTransparency(color.a);
}

GraphicItemBase::~GraphicItemBase()
{

}


void GraphicItemBase::setvertex_data(std::vector<display_utils::RVertex>& vertexs)
{
  vertices_ = vertexs;
}

void GraphicItemBase::setvertex_data(const std::vector<float>& vertexs)
{
  float_vertices_.clear();
  float_vertices_ = vertexs;
}

void GraphicItemBase::setApha(float apha)
{
  apha_ = apha;

  if (shader_)
  {
    shader_->setFloat("apha", apha_);//TODO: 着色器添加apha值
  }
}

void GraphicItemBase::useShader(Shader* shader)
{
  if (shader)
  {
    shader_ = shader;
    shader_->use();
  }
}

void GraphicItemBase::setTransparentModel(bool transparent)
{
  if (shader_)
  {
    shader_->use();

    // 透明模式
    if (transparent)
    {
      setTransparency(0.2);
    }
    else
    {
      setTransparency(1);
    }
  }

}

void GraphicItemBase::setRotateAngle(float angle)
{
  rotate_angle_ = angle;
}

void GraphicItemBase::setRotateAxis(const glm::vec3& axis)
{
  rotate_axis_ = axis;
}

void GraphicItemBase::setDisplayMode(display_utils::DisplayMode mode)
{
  display_mode_ = (display_utils::DisplayMode)mode;
}

int GraphicItemBase::getComponentCount(display_utils::BufferDataType type)
{
  switch (type)
  {
    case display_utils::BUFFER_FLOAT:
      return 4;

    case display_utils::BUFFER_FLOAT2:
      return 4 * 2;

    case display_utils::BUFFER_FLOAT3:
      return 4 * 3;

    case display_utils::BUFFER_FLOAT4:
      return  4 * 4;

    case display_utils::BUFFER_INT:
      return 4;

    case display_utils::BUFFER_INT2:
      return 4 * 2;

    case display_utils::BUFFER_INT3:
      return 4 * 3;

    case display_utils::BUFFER_INT4:
      return 4 * 4;

    case display_utils::BUFFER_MAT3:
      return 3 * 3 * 4;

    case display_utils::BUFFER_MAT4:
      return 4 * 4 * 4;

    case display_utils::BUFFER_BOOL:
      return 1;

    default:
      break;
  }

  return 0;
}

int GraphicItemBase::getDataTypeIndex(display_utils::BufferDataType type)
{
  switch (type)
  {
    case display_utils::BUFFER_FLOAT:
      return 1;

    case display_utils::BUFFER_FLOAT2:
      return 2;

    case display_utils::BUFFER_FLOAT3:
      return 3;

    case display_utils::BUFFER_FLOAT4:
      return 4;

    case display_utils::BUFFER_INT:
      return 1;

    case display_utils::BUFFER_INT2:
      return 2;

    case display_utils::BUFFER_INT3:
      return 3;

    case display_utils::BUFFER_INT4:
      return 4;

    case display_utils::BUFFER_MAT3:
      return 3 * 3;

    case display_utils::BUFFER_MAT4:
      return 4 * 4;

    case display_utils::BUFFER_BOOL:
      return 1;

    default:
      break;
  }

  return 0;
}

int GraphicItemBase::getLayoutSize()
{
  int sum = 0;

  for (auto layout : buffer_layout_)
  {
    sum += getComponentCount(layout.type);
  }

  m_stride_ = sum;
  return sum;
}

const std::vector<float>& GraphicItemBase::getFloatVertices()
{
  return float_vertices_;
}

void GraphicItemBase::setFloatPoints(std::vector<float>& points)
{
  float_points_ = points;
}

const std::vector<float>& GraphicItemBase::getFloatPoints()
{
  return float_points_;
}

void GraphicItemBase::setBufferLayout(std::vector<display_utils::BufferLayout>& layout)
{
  buffer_layout_ = layout;
}

int GraphicItemBase::getStride()
{
  return m_stride_;
}

void GraphicItemBase::setPose(display_utils::Posef& pose)
{
  pose_.origin = pose.origin;
  pose_.axis_x = pose.axis_x;
  pose_.axis_y = pose.axis_y;
}

display_utils::Posef GraphicItemBase::getPose()
{
  return pose_;
}

glm::mat4 GraphicItemBase::getRefMatrix()
{
  glm::mat4 ref_matrix = glm::mat4(1.0f);

  //计算从世界坐标系到局部坐标系的变换

  display_utils::Posef world_pos;
  //std::cout << " pos origin x is :" << pose_.origin.x << std::endl;
  //std::cout << " pos origin y is :" << pose_.origin.y << std::endl;
  //std::cout << " pos origin z is :" << pose_.origin.z << std::endl;
  //std::cout << " pos axis_x x is :" << pose_.axis_x.x << std::endl;
  //std::cout << " pos axis_x y is :" << pose_.axis_x.y << std::endl;
  //std::cout << " pos axis_x z is :" << pose_.axis_x.z << std::endl;
  //std::cout << " pos axis_y x is :" << pose_.axis_y.x << std::endl;
  //std::cout << " pos axis_y y is :" << pose_.axis_y.y << std::endl;
  //std::cout << " pos axis_y z is :" << pose_.axis_y.z << std::endl;
  /*glm::vec3 diff_positon = worldPos.origin - pose_.origin;*/

  glm::vec3 l_x = glm::normalize(pose_.axis_x);
  glm::vec3 l_y = glm::normalize(pose_.axis_y);
  glm::vec3 l_z = glm::cross(l_x, l_y);
  glm::vec3 diff_positon = pose_.origin - world_pos.origin;

  glm::mat4 location_matrix = glm::mat4(1.0f);

  location_matrix[0][0] = l_x.x;
  location_matrix[0][1] = l_x.y;
  location_matrix[0][2] = l_x.z;

  location_matrix[1][0] = l_y.x;
  location_matrix[1][1] = l_y.y;
  location_matrix[1][2] = l_y.z;

  location_matrix[2][0] = l_z.x;
  location_matrix[2][1] = l_z.y;
  location_matrix[2][2] = l_z.z;

  location_matrix[3][0] = diff_positon.x;
  location_matrix[3][1] = diff_positon.y;
  location_matrix[3][2] = diff_positon.z;
  location_matrix[3][3] = 1;


  ref_matrix = location_matrix;
  return ref_matrix;
}

glm::vec3 GraphicItemBase::getCenterPoint()
{
  glm::vec3 average = { 0.0f, 0.0f, 0.0f };
  geometry_math_.caculate3DCoordinateAverageValue(float_vertices_, average,
      (float)getLayoutSize() / sizeof(float));
  glm::vec4 pos = { average.x, average.y, average.z, 1.0f };
  pos = model_matrix_ * pos;
  average.x = pos.x;
  average.y = pos.y;
  average.z = pos.z;
  return average;
}

void GraphicItemBase::setNoraml(const glm::vec3& normal)
{
  normal_ = normal;
}

glm::vec3 GraphicItemBase::getNormal()
{
  return normal_;
}

void GraphicItemBase::setShaderMat4(std::string name, glm::mat4 value)
{
  if (shader_)
  {
    shader_->use();
    shader_->setMat4(name, value);
  }
}

void GraphicItemBase::setShaderVec3(std::string name, glm::vec3 value)
{
  if (shader_)
  {
    shader_->use();
    shader_->setVec3(name, value);
  }
}

void GraphicItemBase::setShaderVec2(std::string name, glm::vec2 value)
{
  if (shader_)
  {
    shader_->use();
    shader_->setVec2(name, value);
  }
}

void GraphicItemBase::setShaderFloat(std::string name, float value)
{
  if (shader_)
  {
    shader_->use();
    shader_->setFloat(name, value);
  }
}

void GraphicItemBase::initVAOVBO()
{
  if (float_vertices_.size() < 1)
  {
    return;
  }

  glGenVertexArrays(1, &vao_);
  glGenBuffers(1, &vbo_);
  //绑定当前VAO
  glBindVertexArray(vao_);
  //绑定VBO到当前VAO
  glBindBuffer(GL_ARRAY_BUFFER, vbo_);
  //GPU开辟空间并传入数据
  glBufferData(GL_ARRAY_BUFFER, float_vertices_.size() * sizeof(float), &float_vertices_[0],
               GL_STATIC_DRAW);

  int index = 0;
  int offset = 0;

  for (auto layout : buffer_layout_)
  {
    glVertexAttribPointer(index, getDataTypeIndex(layout.type), GL_FLOAT, GL_FALSE, getLayoutSize(),
                          (void*)offset);
    glEnableVertexAttribArray(index);
    offset += getComponentCount(layout.type);
    index++;
  }
}

void GraphicItemBase::setIsFrameBufferRender(bool is_frameBuffer_render)
{
  is_frameBuffer_render_ = is_frameBuffer_render;
}

void GraphicItemBase::getCurrentFloatVetices(std::vector<float>& point_values)
{
  for (int i = 0; i < float_vertices_.size(); i += 3)
  {
    glm::vec4 point(float_vertices_[i], float_vertices_[i + 1], float_vertices_[i + 2], 1.0f);
    auto p = model_matrix_  * point;
    point_values.push_back(p.x);
    point_values.push_back(p.y);
    point_values.push_back(p.z);
  }
}

void GraphicItemBase::setBoundboxCenter(const glm::vec3& center)
{
  boundbox_center_ = center;
}

glm::vec3 GraphicItemBase::getBoundboxCenter()
{
  return boundbox_center_;
}



