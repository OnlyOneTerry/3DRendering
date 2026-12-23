#include "painterEngine/GraphicItemCube.h"
#include "stb_image.h"
#include "common/commonDef.h"
GraphicItemCube::GraphicItemCube(const glm::vec3& center, float length, float width, float height,
                                 glm::vec4 color)
  : GraphicItemBase(color)
{
  //TODO 根据入参信息生成立方体点坐标

  std::vector<float> vertex_data =
  {

    -0.5f * length, -0.5f * width, -0.5f * height,
      +0.5f * length, -0.5f * width, -0.5f * height,
      +0.5f * length, +0.5f * width, -0.5f * height,

      +0.5f * length, +0.5f * width, -0.5f * height,
      -0.5f * length, +0.5f * width, -0.5f * height,
      -0.5f * length, -0.5f * width, -0.5f * height,

      -0.5f * length, -0.5f * width, +0.5f * height,
      +0.5f * length, -0.5f * width, +0.5f * height,
      +0.5f * length, +0.5f * width, +0.5f * height,

      +0.5f * length, +0.5f * width, +0.5f * height,
      -0.5f * length, +0.5f * width, +0.5f * height,
      -0.5f * length, -0.5f * width, +0.5f * height,

      -0.5f * length, +0.5f * width, +0.5f * height,
      -0.5f * length, +0.5f * width, -0.5f * height,
      -0.5f * length, -0.5f * width, -0.5f * height,

      -0.5f * length, -0.5f * width, -0.5f * height,
      -0.5f * length, -0.5f * width, +0.5f * height,
      -0.5f * length, +0.5f * width, +0.5f * height,

      +0.5f * length, +0.5f * width, +0.5f * height,
      +0.5f * length, +0.5f * width, -0.5f * height,
      +0.5f * length, -0.5f * width, -0.5f * height,

      +0.5f * length, -0.5f * width, -0.5f * height,
      +0.5f * length, -0.5f * width, +0.5f * height,
      +0.5f * length, +0.5f * width, +0.5f * height,

      -0.5f * length, -0.5f * width, -0.5f * height,
      +0.5f * length, -0.5f * width, -0.5f * height,
      +0.5f * length, -0.5f * width, +0.5f * height,

      +0.5f * length, -0.5f * width, +0.5f * height,
      -0.5f * length, -0.5f * width, +0.5f * height,
      -0.5f * length, -0.5f * width, -0.5f * height,

      -0.5f * length, +0.5f * width, -0.5f * height,
      +0.5f * length, +0.5f * width, -0.5f * height,
      +0.5f * length, +0.5f * width, +0.5f * height,

      +0.5f * length, +0.5f * width, +0.5f * height,
      -0.5f * length, +0.5f * width, +0.5f * height,
      -0.5f * length, +0.5f * width, -0.5f * height
    };

  setvertex_data(vertex_data);
  setItemPosition(glm::vec3(center.x, center.y, center.z));
  glm::mat4 model = glm::mat4(1.0f);
  model = glm::translate(model, center);
  setFloatPoints(vertex_data);
  setModelmatrix(model);
  setInitModelMatrix(model);
  //设置内存布局
  std::vector<display_utils::BufferLayout> layouts;
  display_utils::BufferLayout lay_1 = { display_utils::BufferDataType::BUFFER_FLOAT3, "a_position", 0, 0, 0, true };
  layouts.push_back(lay_1);
  setBufferLayout(layouts);

  //记录特殊点
  std::vector<glm::vec3> feature_p;
  for (int i = 0; i < vertex_data.size(); )
  {
    auto iter = find(feature_p.begin(), feature_p.end(), glm::vec3(vertex_data[i], vertex_data[i + 1], vertex_data[i + 2]));
    if (iter == feature_p.end())
    {
      feature_p.push_back(glm::vec3(vertex_data[i], vertex_data[i + 1], vertex_data[i + 2]));
    }
    i += 3;
  }
  feature_p.push_back(glm::vec3(0, 0, 0));
  setFeaturePoints(feature_p);
}

GraphicItemCube::~GraphicItemCube()
{

}

void GraphicItemCube::initVAOVBO()
{
  GraphicItemBase::initVAOVBO();

  if (!texture_path_.empty())
  {
    initTexture();
  }
}
void GraphicItemCube::drawCall()
{
  if (!is_renderable_)
  {
    return;
  }

  if (!visible_)
  {
    return;
  }

  //激活shader
  if (!is_frameBuffer_render_)
  {
    shader_->use();
  }

  // 选中则显示为红色
#if 1

  if (!texture_path_.empty())
  {
    glBindTexture(GL_TEXTURE_2D, texture_1_);
  }

#endif
  //激活要启用的VAO
  glBindVertexArray(vao_);
 // glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
  //drawCall
  int cube_points_num = float_vertices_.size() / 3;
  glDrawArrays(GL_TRIANGLES, 0, cube_points_num);
}


bool GraphicItemCube::RayHit(glm::vec3 ray_origin, glm::vec3 ray_vector, float ray_radius,
                             glm::vec3& hit, float& param)
{
  param = INT_MAX;
  glm::vec3 hit_param;
  bool ret_val = false;
  //遍历三角形集合内的所有三角形

  float t;

  for (int ii = 0; ii < float_vertices_.size(); ii += 9)
  {
    //获取三角形的三个顶点
    glm::vec3 pt_2;
    glm::vec3 pt_1;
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

    auto point1_4 = this->model_matrix_ * glm::vec4(point_1, 1.0f);
    point_1 = { point1_4.x, point1_4.y, point1_4.z };

    auto point2_4 = this->model_matrix_ * glm::vec4(point_2, 1.0f);
    point_2 = { point2_4.x, point2_4.y, point2_4.z };

    auto point3_4 = this->model_matrix_ * glm::vec4(point_3, 1.0f);
    point_3 = { point3_4.x, point3_4.y, point3_4.z };

    bool coincident = false;
    bool this_triangle_hits = geometry_math_.rayHitsTriangle(
                                point_1,
                                point_2,
                                point_3,
                                ray_origin,
                                ray_vector,
                                hit_param,
                                t,
                                coincident);

    //计算距离眼睛最短距离的
    if (this_triangle_hits)
    {
      if (param > t)
      {
        param = t;
        hit = hit_param;
      }

      ret_val = true;
    }
    else
    {
      is_high_light_ = false;
    }
  }

  return ret_val;
}

void GraphicItemCube::setTexturePath(std::string texture_path)
{
  texture_path_ = texture_path;
}

void GraphicItemCube::initTexture()
{
  glGenTextures(1, &texture_1_);
  glBindTexture(GL_TEXTURE_2D, texture_1_);

  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

  int width, height, nr_channels;
  stbi_set_flip_vertically_on_load(true);

  //unsigned char* data = stbi_load(std::string("D:/DJ/openglTest/OpenglCamera/resources/textures/marble.jpg").c_str(), &width, &height, &nrChannels, 0);
  unsigned char* data = stbi_load(texture_path_.c_str(), &width, &height, &nr_channels, 0);

  if (data)
  {
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);
  }
  else
  {
    std::cout << "failed to load texture...." << std::endl;
  }

  stbi_image_free(data);
}
