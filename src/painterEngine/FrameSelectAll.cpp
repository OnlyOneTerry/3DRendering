#include "painterEngine/FrameSelectAll.h"

#include <learnopengl/shader.h>

FrameSelectRectangle::FrameSelectRectangle(glm::vec4 color)
  : GraphicItemBase(color)
{}

FrameSelectRectangle::~FrameSelectRectangle() {}

void FrameSelectRectangle::initVAOVBO()
{
  unsigned int vao, vbo;
  glGenVertexArrays(1, &vao);
  glGenBuffers(1, &vbo);

  glBindVertexArray(vao);
  glBindBuffer(GL_ARRAY_BUFFER, vbo);
}

void FrameSelectRectangle::setVisible(bool visible)
{
  visible_ = visible;
}

void FrameSelectRectangle::setRectangle(glm::vec3 start_pos, glm::vec3 end_pos)
{
  float x_min, y_min;
  float x_max, y_max;

  if (start_pos.x < end_pos.x)
  {
    x_min = start_pos.x;
    x_max = end_pos.x;
  }
  else
  {
    x_min = end_pos.x;
    x_max = start_pos.x;
  }

  if (start_pos.y < end_pos.y)
  {
    y_min = start_pos.y;
    y_max = end_pos.y;
  }
  else
  {
    y_min = end_pos.y;
    y_max = start_pos.y;
  }

  rectangle_vertices_.clear();

  rectangle_vertices_ =
  {
    x_min, y_min, 1.0f,
    x_min, y_max, 1.0f,

    x_min, y_max, 1.0f,
    x_max, y_max, 1.0f,

    x_max, y_max, 1.0f,
    x_max, y_min, 1.0f,

    x_max, y_min, 1.0f,
    x_min, y_min, 1.0f
  };

  for (int k = 0; k < rectangle_vertices_.size(); k += 6)
  {
    glm::vec3 start_point(rectangle_vertices_[k], rectangle_vertices_[k + 1],
                          rectangle_vertices_[k + 2]);
    glm::vec3 end_point(rectangle_vertices_[k + 3], rectangle_vertices_[k + 4],
                        rectangle_vertices_[k + 5]);

    auto p0 = start_point;
    auto direction = end_point - start_point;

    std::vector<glm::vec3> line;
    line.push_back(p0);
    line.push_back(p0 + direction * 1.0f / 50.0f);
    line_vector_.push_back(line);

    for (auto i = 1; i < 50; i++)
    {
      line.clear();
      line.push_back(p0 + direction * (float)i / 50.0f);
      line.push_back(p0 + direction * (float)(i + 1) / 50.0f);
      line_vector_.push_back(line);
    }
  }
}

void FrameSelectRectangle::drawCall()
{
  if (!visible_)
  {
    return;
  }

  for (int i = 0; i < line_vector_.size(); i++)
  {
    if (i % 2)
    {
      continue;
    }

    std::vector<float> point_vec
    {
      line_vector_[i][0].x, line_vector_[i][0].y, line_vector_[i][0].z,
      line_vector_[i][1].x, line_vector_[i][1].y, line_vector_[i][1].z,
    };

    glBufferData(GL_ARRAY_BUFFER, point_vec.size() * sizeof(float), point_vec.data(), GL_STATIC_DRAW);

    //设置顶点属性指针
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    shader_->use();

    shader_->setMat4("projection", glm::mat4(1.0f));

    shader_->setMat4("view", glm::mat4(1.0f));

    shader_->setMat4("model", glm::mat4(1.0f));

    shader_->setVec3("color", glm::vec3(0.5f, 0.5f, 0.5f));

    glClear(GL_DEPTH_BUFFER_BIT);
    //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    int num = point_vec.size() / 3;

    //glLineStipple(1, 0x3F07);

    //glEnable(GL_LINE_STIPPLE);
    glDrawArrays(GL_LINE_LOOP, 0, num);
  }
}
