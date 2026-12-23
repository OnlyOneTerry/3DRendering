#include "painterEngine/GraphicItemSphere.h"

GraphicItemSphere::GraphicItemSphere(glm::vec4 color)
  : GraphicItemBase(color)
{
  //generateSphereVertices();
  //generateSphereVerticesIndex();
}

GraphicItemSphere::~GraphicItemSphere()
{

}

void GraphicItemSphere::initVAOVBO()
{

  glGenVertexArrays(1, &vao_);
  glGenBuffers(1, &vbo_);
  glBindVertexArray(vao_);
  glBindBuffer(GL_ARRAY_BUFFER, vbo_);
  glBufferData(GL_ARRAY_BUFFER, float_vertices_.size() * sizeof(float), &float_vertices_[0],
               GL_STATIC_DRAW);

  glGenBuffers(1, &ebo_);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo_);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices_.size() * sizeof(int), &indices_[0], GL_STATIC_DRAW);

  //设置顶点位置属性指针
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
  glEnableVertexAttribArray(0);

  //设置顶点法线指针
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
  glEnableVertexAttribArray(1);

}

void GraphicItemSphere::drawCall()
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
  glDrawElements(GL_TRIANGLES, x_segements_ * y_segements_ * 6, GL_UNSIGNED_INT, 0);
}

void GraphicItemSphere::generateSphereVertices()
{
  float_vertices_.clear();
  float_points_.clear();

  for (int y = 0; y <= y_segements_; y++)
  {
    for (int x = 0; x <= x_segements_; x++)
    {
      float x_segment = (float)x / (float)x_segements_;
      float y_segment = (float)y / (float)y_segements_;
      float xPos = std::cos(x_segment * 2.0f * PI) * std::sin(y_segment * PI);
      float yPos = std::cos(y_segment * PI);
      float zPos = std::sin(x_segment * 2.0f * PI) * std::sin(y_segment * PI);

      //glm::vec4 tempPos;
      //tempPos.x = xPos;
      //tempPos.y = yPos;
      //tempPos.z = zPos;
      //tempPos.w = 1.0f;

      //glm::mat4 trans = glm::mat4(1.0f);
      //trans = glm::translate(trans, origin_);

      //tempPos = trans * tempPos;

      //float_vertices_.push_back(tempPos.x * radius_);
      //float_vertices_.push_back(tempPos.y * radius_);
      //float_vertices_.push_back(tempPos.z * radius_);

      ////计算顶点法线
      //glm::vec3 normal = { tempPos.x - origin_.x,tempPos.y - origin_.y,tempPos.z - origin_.z };

      //float_vertices_.push_back(normal.x);
      //float_vertices_.push_back(normal.y);
      //float_vertices_.push_back(normal.z);


      float_vertices_.push_back(xPos * radius_);
      float_vertices_.push_back(yPos * radius_);
      float_vertices_.push_back(zPos * radius_);

      //计算顶点法线
      glm::vec3 normal = { xPos, yPos, zPos };

      float_vertices_.push_back(normal.x);
      float_vertices_.push_back(normal.y);
      float_vertices_.push_back(normal.z);

      float_points_.push_back(xPos * radius_);
      float_points_.push_back(yPos * radius_);
      float_points_.push_back(zPos * radius_);
    }
  }
}

void GraphicItemSphere::generateSphereVerticesIndex()
{
  indices_.clear();

  //生成球的Indices
  for (int i = 0; i < y_segements_; i++)
  {
    for (int j = 0; j < x_segements_; j++)
    {
      indices_.push_back(i * (x_segements_ + 1) + j);
      indices_.push_back((i + 1) * (x_segements_ + 1) + j);
      indices_.push_back((i + 1) * (x_segements_ + 1) + j + 1);
      indices_.push_back(i * (x_segements_ + 1) + j);
      indices_.push_back((i + 1) * (x_segements_ + 1) + j + 1);
      indices_.push_back(i * (x_segements_ + 1) + j + 1);
    }
  }
}

void GraphicItemSphere::setRadius(float radius)
{
  radius_ = radius;
}

bool GraphicItemSphere::RayHit(glm::vec3 ray_origin, glm::vec3 ray_vector, float ray_radius,
                               glm::vec3& hit, float& param)
{
  bool ret_val = false;

  std::vector<float> vertices;
  geometry_math_.caculateBoundingBoxVertices(float_vertices_, vertices);

  //遍历三角形集合内的所有三角形
  for (int ii = 0; ii < vertices.size(); ii += 9)
  {
    //获取三角形的三个顶点
    glm::vec3 pt_1;
    glm::vec3 pt_2;
    glm::vec3 pt_3;
    pt_1[0] = vertices[ii];
    pt_1[1] = vertices[ii + 1];
    pt_1[2] = vertices[ii + 2];

    pt_2[0] = vertices[ii + 3];
    pt_2[1] = vertices[ii + 4];
    pt_2[2] = vertices[ii + 5];

    pt_3[0] = vertices[ii + 6];
    pt_3[1] = vertices[ii + 7];
    pt_3[2] = vertices[ii + 8];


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

void GraphicItemSphere::setOrigin(glm::vec3 origin)
{
  origin_ = origin;
}

glm::vec3 GraphicItemSphere::getOrigin()
{
  return origin_;
}
