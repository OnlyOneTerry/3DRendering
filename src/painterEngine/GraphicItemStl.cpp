#include "painterEngine/GraphicItemStl.h"

GraphicItemStl::GraphicItemStl(glm::vec4 color)
  : GraphicItemBase(color)
{

}

GraphicItemStl::~GraphicItemStl()
{
  //std::cout << "~GraphicItemStl() invoked...." << std::endl;
}

void GraphicItemStl::setStlFilePath(std::string path)
{
  file_path_ = path;
}

void GraphicItemStl::setScale(glm::vec3 scale)
{
  scale_ = scale;
}

void GraphicItemStl::initVAOVBO()
{
  GraphicItemBase::initVAOVBO();
}

void GraphicItemStl::drawCall()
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

  //glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
  //激活要启用的VAO
  glBindVertexArray(vao_); 
  int Num = float_vertices_.size() / 3;
  glDrawArrays(GL_TRIANGLES, 0, Num);
}

bool GraphicItemStl::parseData()
{
  urdf::STLDocument stlDoc;

  return openBinary(file_path_, stlDoc);
}

bool GraphicItemStl::openBinary(const std::string& p_FileName, urdf::STLDocument& p_STLDocument)
{
  p_STLDocument.clear();
  FILE* fp;
  int numFacet;

#ifdef  _MSC_VER
  int error = fopen_s(&fp, p_FileName.c_str(), "rb");
#else
  fp = fopen(p_FileName.c_str(), "rb");
  int error = (NULL == fp);
#endif

  float normal[3];
  float point1[3];
  urdf::STLDocument::STLPoint stl_point;
  urdf::STLDocument::STLFacet stl_face;

  if (0 == error)//成功打开文件
  {
    fseek(fp, STL_LABEL_SIZE, SEEK_SET);//跳过开头
    fread(&numFacet, sizeof(int), 1, fp);//读取facet的数目

    for (int facetIndex = 0; facetIndex < numFacet; ++facetIndex)
    {
      unsigned short attr; //用来储存属性,实际上把这个值丢弃了
      fread(normal, sizeof(float), 3, fp);//读取facet的法向量
      stl_face.normal = normal;

      for (int i = 0; i < 3; ++i)
      {
        fread(point1, sizeof(float), 3, fp);//读取vertex
        stl_face.point_list[i] = point1;
        stl_point = point1;
        //调整缩放比例
        stl_point.x = stl_point.x * scale_.x;
        stl_point.y = stl_point.y * scale_.y;
        stl_point.z = stl_point.z * scale_.z;
        p_STLDocument.vertex_list.push_back(stl_point);

        float_vertices_.push_back(stl_point.x);
        float_vertices_.push_back(stl_point.y);
        float_vertices_.push_back(stl_point.z);

        float_vertices_.push_back(stl_face.normal.x);
        float_vertices_.push_back(stl_face.normal.y);
        float_vertices_.push_back(stl_face.normal.z);

        float_points_.push_back(stl_point.x);
        float_points_.push_back(stl_point.y);
        float_points_.push_back(stl_point.z);
      }

      fread(&attr, sizeof(unsigned short), 1, fp);//读取属性
      p_STLDocument.face_list.push_back(stl_face);
    }
  }
  else
  {
    std::cout << "failed to open filed....." << std::endl;
    return false;
  }

  fclose(fp);

  //std::cout << "point size is : " << p_STLDocument.m_VertexList.size() << std::endl;
  //std::cout << "face size is : " << p_STLDocument.m_FacetList.size() << std::endl;

  return true;
}

bool GraphicItemStl::RayHit(glm::vec3 ray_origin, glm::vec3 ray_vector, float ray_radius,
                            glm::vec3& hit, float& param)
{
  bool retval = false;
  //std::vector<float> vertices;
  //geometry_math_.caculateBoundingBoxVertices(float_vertices_, vertices);

  //遍历三角形集合内的所有三角形
  //for (int ii = 0; ii < vertices.size(); ii += 9)
  //{
  //  //获取三角形的三个顶点
  //  glm::vec3 pt1;
  //  glm::vec3 pt2;
  //  glm::vec3 pt3;
  //  pt1[0] = vertices[ii];
  //  pt1[1] = vertices[ii + 1];
  //  pt1[2] = vertices[ii + 2];

  //  pt2[0] = vertices[ii + 3];
  //  pt2[1] = vertices[ii + 4];
  //  pt2[2] = vertices[ii + 5];

  //  pt3[0] = vertices[ii + 6];
  //  pt3[1] = vertices[ii + 7];
  //  pt3[2] = vertices[ii + 8];


  //  glm::vec3 point1 = { pt1[0], pt1[1], pt1[2] };
  //  glm::vec3 point2 = { pt2[0], pt2[1], pt2[2] };
  //  glm::vec3 point3 = { pt3[0], pt3[1], pt3[2] };

  //  bool coincident = false;
  //  bool thisTriangleHits = geometry_math_.RayHitsTriangle(
  //    point1,
  //    point2,
  //    point3,
  //    ray_origin,
  //    ray_vector,
  //    hit,
  //    param,
  //    coincident);
  //  if (thisTriangleHits)
  //  {
  //    retval = true;
  //    break;
  //  }
  //  else
  //  {
  //    is_high_light_ = false;
  //  }
  //}

  for (int ii = 0; ii < float_vertices_.size(); ii += 9)
  {
    //获取三角形的三个顶点
    glm::vec3 pt1;
    glm::vec3 pt2;
    glm::vec3 pt3;
    pt1[0] = float_vertices_[ii];
    pt1[1] = float_vertices_[ii + 1];
    pt1[2] = float_vertices_[ii + 2];

    pt2[0] = float_vertices_[ii + 3];
    pt2[1] = float_vertices_[ii + 4];
    pt2[2] = float_vertices_[ii + 5];

    pt3[0] = float_vertices_[ii + 6];
    pt3[1] = float_vertices_[ii + 7];
    pt3[2] = float_vertices_[ii + 8];


    glm::vec3 point_1 = { pt1[0], pt1[1], pt1[2] };
    glm::vec3 point_2 = { pt2[0], pt2[1], pt2[2] };
    glm::vec3 point_3 = { pt3[0], pt3[1], pt3[2] };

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

