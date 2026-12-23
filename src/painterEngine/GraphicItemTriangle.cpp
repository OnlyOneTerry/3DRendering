#include "painterEngine/GraphicItemTriangle.h"

GraphicItemTriangle::GraphicItemTriangle(glm::vec4 color)
  : GraphicItemBase(color)
{

}

GraphicItemTriangle::~GraphicItemTriangle()
{

}

void GraphicItemTriangle::drawCall()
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
  glBindVertexArray(vao_);
  int num = float_vertices_.size() / 3;
  //drawCall
  glDrawArrays(GL_TRIANGLES, 0, num);
}

bool GraphicItemTriangle::RayHit(glm::vec3 ray_origin, glm::vec3 ray_vector, float ray_radius,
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
