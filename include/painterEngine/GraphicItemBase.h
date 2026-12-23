#pragma once

#include <learnopengl/shader.h>
#include <vector>
#include <string>
#include "common/commonDef.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "geometryMath/GeometryMath.h"
#include "GraphicObject.h"

class GraphicItemBase : public GraphicObject
{
public:
  GraphicItemBase(glm::vec4 color = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f)); 
  virtual ~GraphicItemBase();
  void setvertex_data(std::vector<display_utils::RVertex>& vertexs);
  void setvertex_data(const std::vector<float>& vertexs);
  void setApha(float apha);
  void setShaderMat4(std::string name, glm::mat4 value);
  void setShaderVec3(std::string name, glm::vec3 value);
  void setShaderVec2(std::string name, glm::vec2 value);
  void setShaderFloat(std::string name, float value);
  virtual void initVAOVBO();
  virtual void drawCall() = 0;
  virtual void useShader(Shader* shader);

  virtual bool RayHit(glm::vec3 ray_origin, glm::vec3 ray_vector, float ray_radius, glm::vec3& hit,
                      float& param) = 0;
  void setTransparentModel(bool transparent);
  void setRotateAngle(float angle);
  void setRotateAxis(const glm::vec3& axis);
  void setIsFrameBufferRender(bool is_frameBuffer_render);
  void setDisplayMode(display_utils::DisplayMode mode);
  int getComponentCount(display_utils::BufferDataType type);
  int getDataTypeIndex(display_utils::BufferDataType type);
  int getLayoutSize();
  const std::vector<float>& getFloatVertices();
  void setFloatPoints(std::vector<float>& points);
  const std::vector<float>& getFloatPoints();
  void setBufferLayout(std::vector<display_utils::BufferLayout>& layout);
  int getStride();
  void setPose(display_utils::Posef& pose);
  display_utils::Posef getPose();
  glm::mat4 getRefMatrix();
  glm::vec3 getCenterPoint();
  void setNoraml(const glm::vec3& normal);
  glm::vec3 getNormal();
  void getCurrentFloatVetices(std::vector<float>& point_values);
  void setBoundboxCenter(const glm::vec3& center);
  glm::vec3 getBoundboxCenter();
public:
  GeometryMath geometry_math_;
protected:
  // 初始化VAO
  unsigned int vbo_, vao_, ebo_;
  Shader* shader_ = nullptr;
  std::vector<display_utils::RVertex> vertices_;
  std::vector<float> float_vertices_;
  std::vector<float> float_points_;//只存位置
  std::vector<int>   indices_;
  float apha_ = 1.0f;

  //旋转轴及较多
  glm::vec3 rotate_axis_ = { 1.0f, 0.0f, 0.0f };
  float rotate_angle_ = 0;//关节旋转角度
  // 透明模式布尔值用于测试
  bool transparent_model_ = false;
  bool is_frameBuffer_render_ = false;

  std::vector<display_utils::BufferLayout> buffer_layout_;//内存布局
  int m_stride_ = 0;

  display_utils::Posef pose_;

  glm::mat4 ref_matrix_;//参考变换矩阵即从世界坐标变换到局部坐标的变换矩阵

  display_utils::DisplayMode display_mode_ =
    display_utils::DISPLAY_FILL;//显示模式 线框或填充，半透明

  glm::vec3 normal_ = { 0.0f, 0.0f, 1.0f }; //法线

  glm::vec3 boundbox_center_ = {0.0,0.0,0.0 };
};

