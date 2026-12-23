#include"painterEngine/GraphicCreator.h"
#include "painterEngine/PainterScene.h"
#include "painterEngine/PainterViewer.h"
#include "painterEngine/GraphicItemBase.h"
#include "painterEngine/GraphicItemLine.h"
#include "painterEngine/GraphicItemTriangle.h"
#include "painterEngine/GraphicItemCube.h"
#include "painterEngine/GraphicItemPoint.h"
#include "painterEngine/GraphicItemCircle.h"
#include "painterEngine/GraphicItemSphere.h"
#include "painterEngine/GraphicItemBezier.h"
#include "painterEngine/GraphicUrdfModel.h"
#include "painterEngine/GraphicItemPlane.h"
#include "painterEngine/GraphicItemToolPoint.h"
#include "painterEngine/FrameSelectAll.h"
#include "painterEngine/Operator3D.h"
#include "painterEngine/GraphicItemRing.h"
#include "painterEngine/GraphicItemSector.h"
#include "painterEngine/GraphicItemArc.h"
#include "painterEngine/GraphicItemCone.h"
#include "painterEngine/GraphicGrid.h"
#include "painterEngine/GraphicHorizonGrid.h"
#include "painterEngine/GraphicItemText.h"
#include "painterEngine/GraphicCreator.h"
#include "painterEngine/GraphicLocalCoor.h"
#include "painterEngine/GraphicItemCylinder.h"
#include "painterEngine/GraphicItemArrow.h"
#include "geometryMath/GeometryMath.h"
#include <tinynurbs/tinynurbs.h>
#include <iostream>

GraphicCreator::GraphicCreator(PainterScene* scene) :scene_(scene)
{

}

GraphicCreator::~GraphicCreator()
{

}

int GraphicCreator::addPoint(const float* position, const float* color, GraphicItemBase*& item, bool is_in_thread)
{
  if (!position)
  {
    std::cout << "position is null " << std::endl;
    return RP3D_FAILED;
  }

  glm::vec4 clr = { 1.0f, 1.0f, 1.0f, 1.0f };

  if (color)
  {
    clr = { color[0], color[1], color[2], color[3] };
  }
  else
  {
    std::cout << " addPoint color is null !" << std::endl;
  }

  std::vector<float> data;
  data.push_back(0);
  data.push_back(0);
  data.push_back(0);
  glm::mat4 translation = glm::translate(glm::mat4(1.0f),glm::vec3(position[0],position[1],position[2]));

  GraphicItemPoint* point_item = new GraphicItemPoint(data, clr);
  scene_->appendItem(point_item);
  point_item->setFloatPoints(data);
  point_item->setModelmatrix(translation);
  point_item->setInitModelMatrix(translation);
  int id = createId();
  point_item->setId(id);
  point_item->setType(display_utils::ITEM_SINGLE_POINT);
  point_item->setPointSize(10);
  if (!is_in_thread)
  {
    point_item->initVAOVBO();
  }
  item = point_item;
  if (is_in_thread)
  {
    //记录特殊点
    getFeaturePoints(item, data.data(), data.size());
  }
  return id;
}


int GraphicCreator::addPoints(const float* vertex_data, int len, const float* color, GraphicItemBase*& item, bool is_in_thread)
{
  if (!vertex_data)
  {
    std::cout << "position is null " << std::endl;
    return RP3D_FAILED;
  }

  std::vector<float> data;

  for (int i = 0; i < len; i++)
  {
    data.push_back(vertex_data[i]);
  }

  glm::vec4 clr = { 1.0f, 1.0f, 1.0f, 1.0f };

  if (color)
  {
    clr = { color[0], color[1], color[2], color[3] };
  }
  else
  {
    std::cout << " addPoint color is null !" << std::endl;
  }

  GraphicItemPoint* point_item = new GraphicItemPoint(data, clr);
  scene_->appendItem(point_item);
  point_item->setFloatPoints(data);
  int id = createId();
  point_item->setId(id);
  point_item->setType(display_utils::ITEM_MULTI_POINT);
  point_item->setPointSize(1);
  item = point_item;
  if (!is_in_thread)
  {
    point_item->initVAOVBO();
  }

  return id;
}

int GraphicCreator::addLine(const float* start_pos, const float* end_pos, const float* color,
  float line_width, GraphicItemBase*& item, bool is_in_thread)
{
  glm::vec3 start;
  glm::vec3 end;

  if (start_pos)
  {
    start = { start_pos[0], start_pos[1], start_pos[2] };
  }
  else
  {
    return RP3D_FAILED;
  }

  if (end_pos)
  {
    end = { end_pos[0], end_pos[1], end_pos[2] };
  }
  else
  {
    return RP3D_FAILED;
  }

  glm::vec4 clr = { 1.0f, 1.0f, 1.0f, 1.0f };

  if (color)
  {
    clr = { color[0], color[1], color[2], color[3] };
  }
  else
  {
    std::cout << "color is null !" << std::endl;
  }

  std::vector<float> data;
  data.push_back(start.x);
  data.push_back(start.y);
  data.push_back(start.z);

  data.push_back(end.x);
  data.push_back(end.y);
  data.push_back(end.z);

  GraphicItemLine* line_item = new GraphicItemLine(clr);
  line_item->setvertex_data(data);
  line_item->setFloatPoints(data);
  //设置内存布局
  std::vector<display_utils::BufferLayout> layouts;
  BufferLayout lay_1 = { BufferDataType::BUFFER_FLOAT3, "a_position", 0, 0, 0, true };
  layouts.push_back(lay_1);
  line_item->setBufferLayout(layouts);
  line_item->setLinewidth(line_width);

  line_item->setInitModelMatrix(line_item->getModelMatrix());

  item = line_item;
  if (!is_in_thread)
  {
    line_item->initVAOVBO();
  }
  scene_->appendItem(line_item);
  int id = createId();
  line_item->setId(id);
  line_item->setType(display_utils::ITEM_LINE);
  return id;
}

int GraphicCreator::addLine(const glm::vec3 start_pos, const glm::vec3 end_pos, const glm::vec4 color,
  display_utils::ItemType type)
{
  glm::vec4 clr = { color.x, color.y, color.z, color.a };

  std::vector<float> data;
  data.push_back(start_pos.x);
  data.push_back(start_pos.y);
  data.push_back(start_pos.z);

  data.push_back(end_pos.x);
  data.push_back(end_pos.y);
  data.push_back(end_pos.z);

  GraphicItemLine* line_item = new GraphicItemLine(clr);
  line_item->setvertex_data(data);
  //设置内存布局
  std::vector<display_utils::BufferLayout> layouts;
  BufferLayout lay_1 = { BufferDataType::BUFFER_FLOAT3, "a_position", 0, 0, 0, true };
  layouts.push_back(lay_1);
  line_item->setBufferLayout(layouts);

  line_item->initVAOVBO();
  scene_->appendItem(line_item);
  int id = createId();
  line_item->setId(id);
  line_item->setType(type);
  return id;
}

int GraphicCreator::addPolyline(const float* vertex_data, int len, const float* color, bool is_closed,
  float line_width, GraphicItemBase*& item, bool is_in_thread)
{
  if (!vertex_data)
  {
    std::cout << "position is null " << std::endl;
    return RP3D_FAILED;
  }

  std::vector<float> data;

  for (int i = 0; i < len; i++)
  {
    data.push_back(vertex_data[i]);
  }

  glm::vec4 clr = { 1.0f, 1.0f, 1.0f, 1.0f };

  if (color)
  {
    clr = { color[0], color[1], color[2], color[3] };
  }
  else
  {
    std::cout << " addPoint color is null !" << std::endl;
  }

  GraphicItemLine* line_item = new GraphicItemLine(clr);
  line_item->setvertex_data(data);
  line_item->setFloatPoints(data);
  //设置内存布局
  std::vector<display_utils::BufferLayout> layouts;
  BufferLayout lay_1 = { BufferDataType::BUFFER_FLOAT3, "a_position", 0, 0, 0, true };
  layouts.push_back(lay_1);
  line_item->setBufferLayout(layouts);
  line_item->setClosed(is_closed);
  line_item->setLinewidth(line_width);

  line_item->setInitModelMatrix(line_item->getModelMatrix());
  item = line_item;
  if (!is_in_thread)
  {
    line_item->initVAOVBO();
  }
  scene_->appendItem(line_item);
  int id = createId();
  line_item->setId(id);
  line_item->setType(display_utils::ITEM_LINE);

  if (is_in_thread)
  {
    //记录特殊点
    getFeaturePoints(item, data.data(), data.size());
  }
  return id;
}

int GraphicCreator::addCube(const float* center, float length, float width, float height,
  const float* color, GraphicItemBase*& item, bool is_in_thread)
{
  glm::vec3 ctr = { 0.0f, 0.0f, 0.0f };

  if (center)
  {
    ctr = { center[0], center[1], center[2] };
  }
  else
  {
    std::cout << "center is null ,use default value" << std::endl;
  }

  glm::vec4 clr = { 1.0f, 1.0f, 1.0f, 1.0f };

  if (color)
  {
    clr = { color[0], color[1], color[2], color[3] };
  }

  return addCube(ctr, length, width, height, clr, item, is_in_thread);
}

int GraphicCreator::addTriangle(const float* p1, const float* p2, const float* p3, const float* color,
  GraphicItemBase*& item, bool is_in_thread)
{
  if ((!p1) || (!p2) || (!p3))
  {
    std::cout << "p1,p2,p3 must not be null" << std::endl;
    return RP3D_INTERFACE_DATA_INVALID;
  }
  else
  {
    std::vector<float> data;
    data.push_back(p1[0]);
    data.push_back(p1[1]);
    data.push_back(p1[2]);

    data.push_back(p2[0]);
    data.push_back(p2[1]);
    data.push_back(p2[2]);

    data.push_back(p3[0]);
    data.push_back(p3[1]);
    data.push_back(p3[2]);

    glm::vec4 clr = { 1.0f, 1.0f, 1.0f, 1.0f };

    if (color)
    {
      clr = { color[0], color[1], color[2], color[3] };
    }

    GraphicItemTriangle* triangle_item = new GraphicItemTriangle(clr);
    triangle_item->setvertex_data(data);
    //设置内存布局
    std::vector<display_utils::BufferLayout> layouts;
    BufferLayout lay_1 = { BufferDataType::BUFFER_FLOAT3, "a_position", 0, 0, 0, true };
    layouts.push_back(lay_1);
    triangle_item->setBufferLayout(layouts);
    triangle_item->setInitModelMatrix(triangle_item->getModelMatrix());
    if (!is_in_thread)
    {
      triangle_item->initVAOVBO();
    }
    item = triangle_item;
    scene_->appendItem(triangle_item);
    int id = createId();
    triangle_item->setId(id);
    triangle_item->setType(display_utils::ITEM_TRIANGLE);
    return id;
  }
}


int GraphicCreator::addTriangle(const float* p1, int len, const float* color, GraphicItemBase*& item, bool is_in_thread)
{
  if ((!p1) || len < 3)
  {
    std::cout << "p1,p2,p3 must not be null" << std::endl;
    return RP3D_INTERFACE_DATA_INVALID;
  }
  else
  {

    std::vector<glm::vec3> point_vec;
    int count = 0;

    for (int i = 0; i < len; i++)
    {
      glm::vec3 point = { p1[count], p1[count + 1], p1[count + 2] };
      point_vec.push_back(point);
      count += 3;
    }

    //计算法线
    std::vector<glm::vec3> normal_vec;
    if (point_vec.size() % 3 == 1)
    {
      point_vec.push_back(point_vec.back());
      point_vec.push_back(point_vec.back());
    }
    else if (point_vec.size() % 3 == 2)
    {
      point_vec.push_back(point_vec.back());
    }
    int size = point_vec.size() / 3;

    count = 0;

    for (int k = 0; k < size; k++)
    {
      glm::vec3 A = { point_vec[count].x,    point_vec[count].y,  point_vec[count].z };
      glm::vec3 B = { point_vec[count + 1].x,  point_vec[count + 1].y, point_vec[count + 1].z };
      glm::vec3 C = { point_vec[count + 2].x,  point_vec[count + 2].y, point_vec[count + 2].z };
      glm::vec3 BC = point_vec[count + 2] - point_vec[count + 1];
      glm::vec3 BA = point_vec[count] - point_vec[count + 1];
      //std::cout << "BC is :" << " " << BC.x << " " << BC.y << " " << BC.z << std::endl;
      //std::cout << "BA is :" << " " << BA.x << " " << BA.y << " " << BA.z << std::endl;
      glm::vec3 normal = glm::normalize(glm::cross(BC, BA));
      normal_vec.push_back(normal);
      count += 3;
      //std::cout << "normal is :" << normal.x << " " << normal.y << " " << normal.z << std::endl;
    }

    //将法线插入点集
    std::vector<float> data;
    std::vector<float> float_points;
    for (int m = 0; m < point_vec.size(); m++)
    {
      data.push_back(point_vec[m].x);
      data.push_back(point_vec[m].y);
      data.push_back(point_vec[m].z);
      int normalIndex = m / 3;
      data.push_back(normal_vec[normalIndex].x);
      data.push_back(normal_vec[normalIndex].y);
      data.push_back(normal_vec[normalIndex].z);

      float_points.push_back(point_vec[m].x);
      float_points.push_back(point_vec[m].y);
      float_points.push_back(point_vec[m].z);
    }

    glm::vec4 clr = { 1.0f, 1.0f, 1.0f, 1.0f };

    if (color)
    {
      clr = { color[0], color[1], color[2], color[3] };
    }
    GraphicItemTriangle* triangle_item = new GraphicItemTriangle(clr);
    triangle_item->setvertex_data(data);
    triangle_item->setFloatPoints(float_points);
    //设置内存布局
    std::vector<display_utils::BufferLayout> layouts;
    BufferLayout lay_1 = { BufferDataType::BUFFER_FLOAT3, "a_position", 0, 0, 0, true };
    BufferLayout lay_2 = { BufferDataType::BUFFER_FLOAT3, "a_normal", 0, 0, 0, true };
    layouts.push_back(lay_1);
    layouts.push_back(lay_2);
    triangle_item->setBufferLayout(layouts);
    triangle_item->setType(display_utils::ITEM_MESH);
    if (!is_in_thread)
    {
      triangle_item->initVAOVBO();
    }
    item = triangle_item;
    scene_->appendItem(triangle_item);
    int id = createId();
    triangle_item->setId(id);
    return id;
  }
}

int GraphicCreator::addTriangleWithNormal(const float* p1, int len, const float* color,
  const float* normal, GraphicItemBase*& item, bool is_in_thread)
{
  if ((!p1))
  {
    std::cout << "p1,p2,p3 must not be null" << std::endl;
    return RP3D_INTERFACE_DATA_INVALID;
  }
  else
  {
    std::vector<float> data;
    int count = 0;

    for (int i = 0; i < len; i++)
    {

      data.push_back(p1[count]);
      data.push_back(p1[count + 1]);
      data.push_back(p1[count + 2]);
      data.push_back(normal[count]);
      data.push_back(normal[count + 1]);
      data.push_back(normal[count + 2]);
      count += 3;
    }

    //TODO计算法线


    glm::vec4 clr = { 1.0f, 1.0f, 1.0f, 1.0f };

    if (color)
    {
      clr = { color[0], color[1], color[2], color[3] };
    }

    GraphicItemTriangle* triangle_item = new GraphicItemTriangle(clr);
    triangle_item->setvertex_data(data);
    //设置内存布局
    std::vector<display_utils::BufferLayout> layouts;
    BufferLayout lay_1 = { BufferDataType::BUFFER_FLOAT3, "a_position", 0, 0, 0, true };
    BufferLayout lay_2 = { BufferDataType::BUFFER_FLOAT3, "a_normal", 0, 0, 0, true };
    layouts.push_back(lay_1);
    layouts.push_back(lay_2);
    triangle_item->setBufferLayout(layouts);
    if (!is_in_thread)
    {
      triangle_item->initVAOVBO();
    }
    item = triangle_item;
    scene_->appendItem(triangle_item);
    int id = createId();
    triangle_item->setId(id);
    triangle_item->setType(display_utils::ITEM_TRIANGLE);
    return id;
  }
}

int GraphicCreator::addTriangleFaceNormal(const float* p1, int len, const float* color, GraphicItemBase*& item, float scale, bool is_in_thread)
{
  if ((!p1) || len < 3)
  {
    std::cout << "p1,p2,p3 must not be null" << std::endl;
    return RP3D_INTERFACE_DATA_INVALID;
  }
  else
  {

    std::vector<glm::vec3> point_vec;
    int count = 0;

    for (int i = 0; i < len; i++)
    {
      glm::vec3 point = { p1[count], p1[count + 1], p1[count + 2] };
      point_vec.push_back(point);
      count += 3;
    }

    //计算法线
    std::vector<glm::vec3> normal_vec;
    if (point_vec.size() % 3 == 1)
    {
      point_vec.push_back(point_vec.back());
      point_vec.push_back(point_vec.back());
    }
    else if (point_vec.size() % 3 == 2)
    {
      point_vec.push_back(point_vec.back());
    }
    int size = point_vec.size() / 3;

    count = 0;

    for (int k = 0; k < size; k++)
    {
      glm::vec3 A = { point_vec[count].x,    point_vec[count].y,  point_vec[count].z };
      glm::vec3 B = { point_vec[count + 1].x,  point_vec[count + 1].y, point_vec[count + 1].z };
      glm::vec3 C = { point_vec[count + 2].x,  point_vec[count + 2].y, point_vec[count + 2].z };
      glm::vec3 BC = point_vec[count + 2] - point_vec[count + 1];
      glm::vec3 BA = point_vec[count] - point_vec[count + 1];
      glm::vec3 normal = glm::normalize(glm::cross(BC, BA));
      normal_vec.push_back(normal);
      count += 3;
    }

    //将法线插入点集
    std::vector<float> data;

    for (int m = 0; m < point_vec.size(); m++)
    {
      data.push_back(point_vec[m].x);
      data.push_back(point_vec[m].y);
      data.push_back(point_vec[m].z);
      int normalIndex = m / 3;
      data.push_back(normal_vec[normalIndex].x);
      data.push_back(normal_vec[normalIndex].y);
      data.push_back(normal_vec[normalIndex].z);
    }

    //计算三角面法线
    for (int i = 0; i < data.size(); )
    {
      glm::vec3 centroid = { (data[i] + data[i + 6] + data[i + 12]) / 3.0,
                            (data[i + 1] + data[i + 7] + data[i + 13]) / 3.0,
                            (data[i + 2] + data[i + 8] + data[i + 14]) / 3.0 };
      glm::vec3 normal = { data[i + 3] * scale,data[i + 4] * scale,data[i + 5] * scale };

      glm::vec3 end1 = centroid + normal;
      float start[3] = { centroid.x,centroid.y,centroid.z };
      float end[3] = { end1.x,end1.y,end1.z };
      float color[4] = { 1.0,1.0,0.0,1.0 };
      GraphicItemBase* item = nullptr;
      scene_->addLineThread(start, end, color, 1,item);
      triangle_normal_vec_.push_back(item);
      i += 18;
    }
  }
  return RP3D_NO_ERROR;
}

int GraphicCreator::addPlaneWithNormal(
  const float* center,
  float length,
  float width,
  const char* texture_path,
  const float* normal,
  const float* color,
  GraphicItemBase*& item,
  bool is_in_thread
)
{
  int id = addPlaneDefault(length, width, texture_path, color, item, is_in_thread);

  float new_center[3] = { 0.0f, 0.0f, 0.0f };

  if (center)
  {
    new_center[0] = center[0];
    new_center[1] = center[1];
    new_center[2] = center[2];
  }

  scene_->moveObject(id, new_center);

  scene_->transformByNormal(id, normal);

  if (item)
  {
    item->setInitModelMatrix(item->getModelMatrix());
  }

  return id;
}

int GraphicCreator::addPlaneWithNormalAndAixs(const float* center, float length, float width,
  const char* texture_path, const float* normal, const float* axis, const float* color, GraphicItemBase*& item,
  bool is_in_thread)
{
  int id1 = addPlaneDefault(length, width, texture_path, color, item, is_in_thread);

  scene_->moveObject(id1, center);

  scene_->transformByAxisX(id1, axis);

  scene_->transformByNormal(id1, normal);

  return id1;
}

int GraphicCreator::addPlaneDefault(float length, float width, const char* texture_path,
  const float* color, GraphicItemBase*& item, bool is_in_thread)
{
  glm::vec4 clr = { 1.0f, 1.0f, 1.0f, 1.0f };

  if (color)
  {
    clr = { color[0], color[1], color[2], color[3] };
  }
  if (!texture_path)
  {
    texture_path = "";
  }
  std::string texture_path_str = texture_path;
  std::vector<float> vertex_data;

  if (texture_path_str.empty())
  {
    vertex_data =
    {
        -0.5f * length, +0.5f * width, +0.0f,0.0,0,1.0,
        +0.5f * length, +0.5f * width, +0.0f,0.0,0,1.0,
        +0.5f * length, -0.5f * width, +0.0f,0.0,0,1.0,
                                                    
        +0.5f * length, -0.5f * width, +0.0f,0.0,0,1.0,
        -0.5f * length, -0.5f * width, +0.0f,0.0,0,1.0,
        -0.5f * length, +0.5f * width, +0.0f,0.0,0,1.0
    };
  }
  else
  {
    vertex_data =
    {
      -0.5f * length, +0.5f * width,  0,0,1.0, +0.0f, 0.0f, 1.0f,
        +0.5f * length, +0.5f * width,0,0,1.0, +0.0f, 1.0f, 1.0f,
        +0.5f * length, -0.5f * width,0,0,1.0, +0.0f, 1.0f, 0.0f,
                                          
        +0.5f * length, -0.5f * width,0,0,1.0, +0.0f, 0.0f, 1.0f,
        -0.5f * length, -0.5f * width,0,0,1.0, +0.0f, 0.0f, 0.0f,
        -0.5f * length, +0.5f * width,0,0,1.0, +0.0f, 1.0f, 0.0f
    };
  }

  GraphicItemPlane* plane_item = new GraphicItemPlane(clr);
  plane_item->setvertex_data(vertex_data);
  //设置内存布局
  std::vector<display_utils::BufferLayout> layouts;
  BufferLayout lay_1 = { BufferDataType::BUFFER_FLOAT3, "a_position", 0, 0, 0, true };
  BufferLayout lay_2 = { BufferDataType::BUFFER_FLOAT3, "a_normal", 0, 0, 0, true };
  BufferLayout lay_3 = { BufferDataType::BUFFER_FLOAT2, "text_coord", 0, 0, 0, true };
  layouts.push_back(lay_1);
  layouts.push_back(lay_2);

  if (!texture_path_str.empty())
  {
    layouts.push_back(lay_3);
  }

  plane_item->setBufferLayout(layouts);

  plane_item->setTexturePath(texture_path_str);
  if (!is_in_thread)
  {
    plane_item->initVAOVBO();
  }
  item = plane_item;
  scene_->appendItem(plane_item);
  int id = createId();
  plane_item->setId(id);
  plane_item->setType(display_utils::ITEM_PLANE);

  return id;
}

int GraphicCreator::addSphere(const float* center, const float r, const float* color, GraphicItemBase*& item, bool is_in_thread)
{
  glm::vec3 ctr = { 0.0f, 0.0f, 0.0f };
  glm::vec4 clr = { 1.0f, 1.0f, 1.0f, 1.0f };

  if (center)
  {
    ctr = { center[0], center[1], center[2] };
  }
  else
  {
    std::cout << "addSphere center is null !" << std::endl;
  }

  if (color)
  {
    clr = { color[0], color[1], color[2], color[3] };
  }
  else
  {
    std::cout << "addSphere color is null !" << std::endl;
  }

  GraphicItemSphere* sphere_item = new GraphicItemSphere(clr);
  sphere_item->setOrigin(ctr);
  sphere_item->setRadius(r);
  sphere_item->generateSphereVertices();
  sphere_item->generateSphereVerticesIndex();
  //设置内存布局
  std::vector<display_utils::BufferLayout> layouts;
  BufferLayout lay_1 = { BufferDataType::BUFFER_FLOAT3, "a_position", 0, 0, 0, true };
  BufferLayout lay_2 = { BufferDataType::BUFFER_FLOAT3, "a_normal", 0, 0, 0, true };
  layouts.push_back(lay_1);
  layouts.push_back(lay_2);
  sphere_item->setBufferLayout(layouts);

  glm::mat4 model = glm::mat4(1.0f);
  model = glm::translate(model, ctr);
  sphere_item->setModelmatrix(model);
  sphere_item->setInitModelMatrix(model);
  item = sphere_item;

  if (!is_in_thread)
  {
    sphere_item->initVAOVBO();
  }
  scene_->appendItem(sphere_item);
  int id = createId();
  sphere_item->setId(id);
  sphere_item->setType(display_utils::ITEM_SPHERE);

  return id;
}

int GraphicCreator::addGrid(float width, float height, unsigned int row, unsigned int col,
  const float* origin, const float* normal, const float* axis, const float* color, int showCoordinate,
  display_utils::ItemType type, display_utils::GridType grid_type)
{
  glm::vec3 origin_0 = { 0.0f, 0.0f, 0.0f };
  glm::vec4 color_0 = { 1.0f, 1.0f, 1.0f, 1.0f };

  if (origin)
  {
    origin_0 = { origin[0], origin[1], origin[2] };
  }

  if (color)
  {
    color_0 = { color[0], color[1], color[2], color[3] };
  }

  GraphicGrid* grid = nullptr;
  if (grid_type == display_utils::GRID_ORDINARY)
  {
    grid = new GraphicGrid(width, height, row, col, origin_0, color_0,showCoordinate,type);
    scene_->appendGrid(grid, grid_type);
  }
  else
  {
    grid = new GraphicHorizonGrid(width, height, row, col,origin_0, color_0,showCoordinate, type);
    scene_->appendGrid(grid, grid_type);
  }
  grid->setGridType(grid_type);
  grid->setType(display_utils::ITEM_GRID);
  grid->setItemPosition(origin_0);

  //将网格点送入item_vec容器
  for (int i = 0; i < grid->getLineVec().size(); i++)
  {
    scene_->appendItem(grid->getLineVec()[i]);
    grid->getLineVec()[i]->setId(createId());
    scene_->configureMessage(nullptr, grid->getLineVec()[i]);
  }

  int id = createId();
  grid->setId(id);
  //设置网格中每条线所属父id
  grid->setChildBelongId();

  if (normal && axis)
  {
    grid->transformByNormal(id, normal);
    grid->transformByAxisX(id, axis);
    grid->setInitModelMatrix();
  }
  else
  {
    std::cout << "normal or aixs is invalid ,check it out " << std::endl;
  }
  return id;
}

int GraphicCreator::createId()
{
  static int id = 0;
  id++;
  lastest_id_ = id;
  return id;
}

int GraphicCreator::getLastestId()
{
  return lastest_id_;
}

void GraphicCreator::setTriangleNormalVisible(bool visible)
{
  for(auto var : triangle_normal_vec_ )
  {
    var->setVisible(visible);
  }
}

void GraphicCreator::getFeaturePoints(GraphicItemBase* item, float* vertex_data, int len)
{
  //记录特殊点
  std::vector<glm::vec3> feature_p;
  for (int i = 0; i < len; )
  {
    auto iter = find(feature_p.begin(), feature_p.end(), glm::vec3(vertex_data[i], vertex_data[i + 1], vertex_data[i + 2]));
    if (iter == feature_p.end())
    {
      feature_p.push_back(glm::vec3(vertex_data[i], vertex_data[i + 1], vertex_data[i + 2]));
    }
    i += 3;
  }
  item->setFeaturePoints(feature_p);
}

GraphicItemBase*  GraphicCreator::addBoundingbox(GraphicItemBase* item, bool is_in_thread)
{
#if 1
  //创建包围盒
  GeometryMath geometry_math;
  std::vector<float> bound_box_vertices;
  bool res = geometry_math.caculateBoundingBoxVertices2(item->getFloatPoints(), bound_box_vertices);

  if (!res) return nullptr;

  glm::vec4 b_color = { 1.0,1.0,0.0,1.0 };
  GraphicItemLine* line_item = new GraphicItemLine(b_color);
  line_item->setvertex_data(bound_box_vertices);
  //设置内存布局
  std::vector<display_utils::BufferLayout> layouts;
  BufferLayout lay_1 = { BufferDataType::BUFFER_FLOAT3, "a_position", 0, 0, 0, true };
  layouts.push_back(lay_1);
  line_item->setBufferLayout(layouts);
  line_item->setClosed(false);
  line_item->setLinewidth(1);

  line_item->setInitModelMatrix(line_item->getModelMatrix());

  if (!is_in_thread)
  {
    line_item->initVAOVBO();
  }
  scene_->appendItem(line_item);
  int id = createId();
  line_item->setId(id);
  line_item->setType(display_utils::ITEM_BOUNDING_BOX);

  BoundboxObj b;
  b.item_base = item;
  b.bound_line = line_item;
  b.bound_line->setId(id);
  boundbox_vec_.push_back(b);
#endif
  return line_item;
}

bool GraphicCreator::isBoundingBoxExisted(int id)
{
  for (int i = 0; i < boundbox_vec_.size(); i++)
  {
    if (boundbox_vec_[i].bound_line->getId() == id)
    {
      return true;
    }
  }
  return false;
}

GraphicItemBase* GraphicCreator::getBoundingboxByItemId(int item_id)
{
  for (int i = 0; i < boundbox_vec_.size(); i++)
  {
    if (boundbox_vec_[i].bound_line->getId() == item_id)
    {
      return boundbox_vec_[i].item_base;
    }
  }
  return nullptr;
}

void GraphicCreator::setBoundingBoxVisible(bool visible)
{
  is_boundingbox_visible_ = visible;
  for (int i = 0; i < boundbox_vec_.size(); i++)
  {
    glm::mat4 modelmatrix = boundbox_vec_[i].item_base->getModelMatrix();
    boundbox_vec_[i].bound_line->setModelmatrix(modelmatrix);
    boundbox_vec_[i].bound_line->setVisible(visible);
  }
}

void GraphicCreator::setBoundingBoxVisible(GraphicItemBase* item, bool visible)
{
  for (int i = 0; i < boundbox_vec_.size(); i++)
  {
    if (boundbox_vec_[i].item_base == item)
    {
      glm::mat4 modelmatrix = boundbox_vec_[i].item_base->getModelMatrix();
      boundbox_vec_[i].bound_line->setModelmatrix(modelmatrix);
      boundbox_vec_[i].bound_line->setVisible(visible);
      break;
    }
  }
}

bool GraphicCreator::getBoundingBoxVisible()
{
  return is_boundingbox_visible_;
}

void GraphicCreator::removeBoundbox(int bound_id)
{
  for (int i = 0; i < boundbox_vec_.size(); i++)
  {
    if (boundbox_vec_[i].bound_line->getId() == bound_id)
    {
      boundbox_vec_.erase(boundbox_vec_.begin()+i);
      break;
    }
   }
}

GraphicItemBase* GraphicCreator::addTag(GraphicItemBase* item, const wchar_t* text_str, int str_len, float size, float* color, bool is_in_thread)
{
  if (!item) return nullptr;
  GeometryMath math;
  glm::vec3 center = {0.0,0.0,0.0};
  math.getBoundingBoxCenter(item->getFloatPoints(), center);
  item->setBoundboxCenter(center);

  if (item->getType() == display_utils::ITEM_LINE)
  {
    if (item->getFloatPoints().size() >= 1)
    {
      center.x = item->getFloatPoints()[0];
      center.y = item->getFloatPoints()[1];
      center.z = item->getFloatPoints()[2];
      item->setBoundboxCenter(center);
    }
  }

  GraphicItemBase* item_tag = nullptr;

  int id = addText(text_str,str_len, 0, 0, size, color, item_tag, true);

  TagObj obj;
  obj.item_base = item;
  obj.tag = item_tag;
  obj.tag->setId(id);
  tag_vec_.push_back(obj);

  return item_tag;
}

bool GraphicCreator::isTagExisted(int item_id)
{
  for (int i = 0; i < tag_vec_.size(); i++)
  {
    if (tag_vec_[i].item_base->getId() == item_id)
    {
      return true;
    }
  }
  return false;
}

void GraphicCreator::setTagsVisible(bool visible)
{
  for (int i = 0; i < tag_vec_.size(); i++)
  {
    tag_vec_[i].tag->setVisible(visible);
  }
}

void GraphicCreator::setTagVisible(GraphicItemBase* item,bool visible)
{
  for (int i = 0; i < tag_vec_.size(); i++)
  {
    if (tag_vec_[i].item_base == item)
    {
      tag_vec_[i].tag->setVisible(visible);
    }
  }
}

bool GraphicCreator::getTagVisible(GraphicItemBase* item)
{
  if (!item) return false;
  for (int i = 0; i < tag_vec_.size(); i++)
  {
    if (tag_vec_[i].item_base->getId() == item->getId())
    {
      tag_vec_.erase(tag_vec_.begin() + i);
      break;
    }
  }
  return true;
}

void GraphicCreator::removeTag(int tag_id)
{
  for (int i = 0; i < tag_vec_.size(); i++)
  {
    if (tag_vec_[i].tag->getId() == tag_id)
    {
      tag_vec_.erase(tag_vec_.begin() + i);
      break;
    }
  }
}

GraphicItemBase* GraphicCreator::getTagByItem(GraphicItemBase* item)
{
  if (!item) return nullptr;
  for (int i = 0; i < tag_vec_.size(); i++)
  {
    if (tag_vec_[i].item_base->getId() == item->getId())
    {
      return tag_vec_[i].tag;
    }
  }
  return nullptr;
}

void GraphicCreator::updateTagePos(const glm::mat4& view, const glm::mat4& projection, int scr_width, int scr_height)
{
  for (int i = 0; i < tag_vec_.size(); i++)
  {
    GraphicItemText* tag = dynamic_cast<GraphicItemText*>(tag_vec_[i].tag);
    GraphicItemBase* item = tag_vec_[i].item_base;
    if (!tag || !item) return;
    tag->setWindowSize(scr_width,scr_height);
    glm::vec3 world_pos = item->getModelMatrix() * glm::vec4(item->getBoundboxCenter(),1.0f);
    glm::vec2 screen_pos = scene_->worldPosToScreenPos(world_pos, view, projection, glm::mat4(1.0f));
    tag->setOriginPos(screen_pos.x, screen_pos.y);
  }
}

bool GraphicCreator::updateTagText(int item_id, const wchar_t* text_str, int str_len, float scale, const glm::vec4& color)
{
  for (int i = 0; i < tag_vec_.size(); i++)
  {
    if (tag_vec_[i].item_base->getId() == item_id)
    {
      GraphicItemText* tag = dynamic_cast<GraphicItemText*>(tag_vec_[i].tag);
      tag->setUnicodeText(text_str, str_len);
      tag->setScale(scale);
      tag->setItemColor(color);
      tag->setApha(color.a);
      return true;
    }
  }
  return false;
}

int GraphicCreator::getBoundingboxIdByItem(GraphicItemBase* item)
{
  for (int i = 0; i < boundbox_vec_.size(); i++)
  {
    if (boundbox_vec_[i].item_base == item)
    {
      return boundbox_vec_[i].bound_line->getId();
     }
  }
  return -1;
}

int GraphicCreator::addCube(const glm::vec3& center, float length, float width, float height,
  const glm::vec4& color, GraphicItemBase*& item, bool is_in_thread)
{
  std::string texture_path = "";
  GraphicItemCube* cube_item = new GraphicItemCube(center, length, width, height,
    color);
  cube_item->setTexturePath(texture_path);
  if (!is_in_thread)
  {
    cube_item->initVAOVBO();
  }
  item = cube_item;
  scene_->appendItem(cube_item);
  int id = createId();
  cube_item->setId(id);
  cube_item->setType(display_utils::ITEM_CUBE);
  return id;
}

int GraphicCreator::addRingDefault(const float r, const int sector_count, const float* color, GraphicItemBase*& item, bool is_in_thread)
{
  glm::vec4 clr = { 1.0f, 1.0f, 1.0f, 1.0f };

  if (color)
  {
    clr = { color[0], color[1], color[2], color[3] };
  }
  else
  {
    std::cout << "addRing color is null !" << std::endl;
  }

  GraphicItemRing* ring_item = new GraphicItemRing(clr);
  ring_item->setRadius(r);
  ring_item->setsector_count(sector_count);

  //设置内存布局
  std::vector<display_utils::BufferLayout> layouts;
  BufferLayout lay_1 = { BufferDataType::BUFFER_FLOAT3, "a_position", 0, 0, 0, true };
  layouts.push_back(lay_1);
  ring_item->setBufferLayout(layouts);
  if (!is_in_thread)
  {
    ring_item->initVAOVBO();
  }
  item = ring_item;
  scene_->appendItem(ring_item);
  int id = createId();
  ring_item->setId(id);
  ring_item->setType(display_utils::ITEM_RING);
  return id;
}

int GraphicCreator::addRingWithNormal(const float* center, const float r, const int sector_count,
  const float* normal, const float* color, GraphicItemBase*& item, bool is_in_thread)
{
  int id = addRingDefault(r, sector_count, color, item, is_in_thread);

  float new_center[3] = { 0.0f, 0.0f, 0.0f };

  if (center)
  {

    new_center[0] = center[0];
    new_center[1] = center[1];
    new_center[2] = center[2];
  }

  scene_->moveObject(id, new_center);

  scene_->transformByNormal(id, normal);

  if (item)
  {
    item->setInitModelMatrix(item->getModelMatrix());
  }

  return id;
}

int GraphicCreator::addSectorDefault(const float r, const int sector_count, const float sector_angle,
  const float* color, GraphicItemBase*& item, bool is_in_thread)
{
  glm::vec4 clr = { 1.0f, 1.0f, 1.0f, 1.0f };

  if (color)
  {
    clr = { color[0], color[1], color[2], color[3] };
  }
  else
  {
    std::cout << "addRing color is null !" << std::endl;
  }

  GraphicItemSector* sector_item = new GraphicItemSector(clr);
  sector_item->setRadius(r);
  sector_item->setScanAngle(sector_angle);
  sector_item->setsector_count(sector_count);

  //设置内存布局
  std::vector<display_utils::BufferLayout> layouts;
  BufferLayout lay_1 = { BufferDataType::BUFFER_FLOAT3, "a_position", 0, 0, 0, true };
  layouts.push_back(lay_1);
  sector_item->setBufferLayout(layouts);
  if (!is_in_thread)
  {
    sector_item->initVAOVBO();
  }
  item = sector_item;
  scene_->appendItem(sector_item);
  int id = createId();
  sector_item->setId(id);
  sector_item->setType(display_utils::ITEM_SECTOR);
  return id;
}

int GraphicCreator::addSectorWithNormal(const float* center, const float r, const int sector_count,
  const float sector_angle, const float* normal, const float* color, GraphicItemBase*& item, bool is_in_thread)
{
  int id = addSectorDefault(r, sector_count, sector_angle, color, item, is_in_thread);

  scene_->moveObject(id, center);

  scene_->transformByNormal(id, normal);

  if (item)
  {
    item->setInitModelMatrix(item->getModelMatrix());
  }

  return id;
}

int GraphicCreator::addCircleDefault(const float r, const int sector_count, const float* normal,
  const float* color, GraphicItemBase*& item, bool is_in_thread )
{
  glm::vec3 ctr = { 0.0f, 0.0f, 0.0f };
  glm::vec4 clr = { 1.0f, 1.0f, 1.0f, 1.0f };
  glm::vec3 nmal = { 0.0f, 0.0f, 1.0f };

  if (color)
  {
    clr = { color[0], color[1], color[2], color[3] };
  }
  else
  {
    std::cout << "addCircle color is null !" << std::endl;
  }

  if (normal)
  {
    nmal = { normal[0], normal[1], normal[2] };
  }

  GraphicItemCircle* circle_item = new GraphicItemCircle(r, sector_count, clr);
  item = circle_item;
  scene_->appendItem(circle_item);
  if (!is_in_thread)
  {
    circle_item->initVAOVBO();
  }
  int id = createId();
  circle_item->setId(id);
  circle_item->setType(display_utils::ITEM_CIRCLE);
  return id;
}

int GraphicCreator::addCircleWithNormal(const float* center, const float r, const int sector_count,
  const float* normal, const float* color, GraphicItemBase*& item, bool is_in_thread)
{
  int id = addCircleDefault(r, sector_count, normal, color, item,is_in_thread);

  float new_center[3] = { 0.0f, 0.0f, 0.0f };
  if (is_in_thread)
  {
    //记录特殊点
    getFeaturePoints(item, new_center, 3);
  }
  if (center)
  {
    new_center[0] = center[0];
    new_center[1] = center[1];
    new_center[2] = center[2];
  }

  scene_->transformByNormal(id, normal);

  scene_->moveObject(id, new_center);

  if (item)
  {
    item->setInitModelMatrix(item->getModelMatrix());
  }

  return id;
}


int GraphicCreator::addArcWithPose(const Rp3dPosef* pose, const float r, const float angle,
  const int sector_count, const float* color, GraphicItemBase*& item, bool is_in_thread)
{
  if (!pose)
  {
    std::cout << "pos is nullptr!" << std::endl;
    return -1;
  }

  int id = addArcDefault(r, angle, sector_count, color, item, is_in_thread);

  glm::vec3 axis_x(pose->axis_x.x, pose->axis_x.y, pose->axis_x.z);
  axis_x = glm::normalize(axis_x);
  glm::vec3 axis_y(pose->axis_y.x, pose->axis_y.y, pose->axis_y.z);
  axis_y = glm::normalize(axis_y);
  auto axis_z = glm::cross(axis_x, axis_y);
  axis_z = glm::normalize(axis_z);

  glm::mat4 plane
  {
    axis_x.x, axis_x.y, axis_x.z, 0.0f,
    axis_y.x, axis_y.y, axis_y.z, 0.0f,
    axis_z.x, axis_z.y, axis_z.z, 0.0f,
    pose->origin.x, pose->origin.y, pose->origin.z, 1.0f
  };

  if (item)
  {
    glm::mat4 model_matrix = item->getModelMatrix();
    auto t = plane * model_matrix;
    item->setModelmatrix(t);
    item->setInitModelMatrix(t);
  }

  return id;
}

int GraphicCreator::addArcDefault(const float r, const float angle, const int sector_count,
  const float* color, GraphicItemBase*& item, bool is_in_thread)
{
  glm::vec4 clr = { 1.0f, 1.0f, 1.0f, 1.0f };

  if (color)
  {
    clr = { color[0], color[1], color[2], color[3] };
  }
  else
  {
    std::cout << "addRing color is null !" << std::endl;
  }

  GraphicItemArc* arc_item = new GraphicItemArc(clr);
  arc_item->setRadius(r);
  arc_item->setAngle(angle);
  arc_item->setsector_count(sector_count);

  //设置内存布局
  std::vector<display_utils::BufferLayout> layouts;
  BufferLayout lay_1 = { BufferDataType::BUFFER_FLOAT3, "a_position", 0, 0, 0, true };
  layouts.push_back(lay_1);
  arc_item->setBufferLayout(layouts);
  if (!is_in_thread)
  {
    arc_item->initVAOVBO();
  }
  item = arc_item;
  scene_->appendItem(arc_item);
  int id = createId();
  arc_item->setId(id);
  arc_item->setType(display_utils::ITEM_ARC);
  return id;
}

int GraphicCreator::addConeDefault(const float r, const int sector_count, const float* color,
  GraphicItemBase*& item, bool is_in_thread, const float height)
{
  glm::vec3 ctr = { 0.0f, 0.0f, 0.0f };
  glm::vec4 clr = { 1.0f, 1.0f, 1.0f, 1.0f };

  if (color)
  {
    clr = { color[0], color[1], color[2], color[3] };
  }
  else
  {
    std::cout << "addCircle color is null !" << std::endl;
  }

  GraphicItemCone* cone_item = new GraphicItemCone(clr);
  cone_item->setRadius(r);
  cone_item->setHeight(height);
  cone_item->setsector_count(sector_count);
  cone_item->setOrgin(ctr);

  //设置内存布局
  std::vector<display_utils::BufferLayout> layouts;
  BufferLayout lay_1 = { BufferDataType::BUFFER_FLOAT3, "a_position", 0, 0, 0, true };
  BufferLayout lay_2 = { BufferDataType::BUFFER_FLOAT3, "a_normal", 0, 0, 0, true };
  layouts.push_back(lay_1);
  layouts.push_back(lay_2);
  cone_item->setBufferLayout(layouts);
  cone_item->buildCircleFaceVertices();
  if (!is_in_thread)
  {
    cone_item->initVAOVBO();
  }
  item = cone_item;
  scene_->appendItem(cone_item);
  int id = createId();
  cone_item->setId(id);
  cone_item->setType(display_utils::ITEM_CONE);
  return id;
}


int GraphicCreator::addConeWithNormal(const float* center, const float r, const int sector_count,
  const float height, const float* normal, const float* color, GraphicItemBase*& item, bool is_in_thread)
{
  int id = addConeDefault(r, sector_count, color, item, is_in_thread, height);

  float new_center[3] = { 0.0f, 0.0f, 0.0f };

  if (center)
  {
    new_center[0] = center[0];
    new_center[1] = center[1];
    new_center[2] = center[2];
  }

  glm::vec3 offset = { new_center[0],new_center[1],new_center[2] };
  glm::mat4 translate = glm::translate(glm::mat4(1.0f), offset);
  item->setModelmatrix(translate);
  item->setInitModelMatrix(translate);

  scene_->transformByNormal(id, normal);

  if (item)
  {
    item->setInitModelMatrix(item->getModelMatrix());
  }
  if (is_in_thread)
  {
    std::vector<float> feature_data = { 0,0,0 - height / 2 ,
                                        0,0,0,
                                        0,0,0 + height / 2 };
    //记录特殊点
    getFeaturePoints(item, feature_data.data(), feature_data.size());
  }

  return id;
}

int GraphicCreator::addCylinderDefault(const float r, const int sector_count, const float* color, GraphicItemBase*& item, bool is_in_thread, const float height)
{
  glm::vec3 ctr = { 0.0f, 0.0f, 0.0f };
  glm::vec4 clr = { 1.0f, 1.0f, 1.0f, 1.0f };

  if (color)
  {
    clr = { color[0], color[1], color[2], color[3] };
  }
  else
  {
    std::cout << "addCircle color is null !" << std::endl;
  }

  GraphicItemCylinder* cylinder_item = new GraphicItemCylinder(clr);
  cylinder_item->setRadius(r);
  cylinder_item->setHeight(height);
  cylinder_item->setsector_count(sector_count);
  cylinder_item->setOrgin(ctr);

  //设置内存布局
  std::vector<display_utils::BufferLayout> layouts;
  BufferLayout lay_1 = { BufferDataType::BUFFER_FLOAT3, "a_position", 0, 0, 0, true };
  BufferLayout lay_2 = { BufferDataType::BUFFER_FLOAT3, "a_normal", 0, 0, 0, true };
  layouts.push_back(lay_1);
  layouts.push_back(lay_2);
  cylinder_item->setBufferLayout(layouts);
  cylinder_item->buildCircleFaceVertices();
  if (!is_in_thread)
  {
    cylinder_item->initVAOVBO();
  }
  item = cylinder_item;
  scene_->appendItem(cylinder_item);
  int id = createId();
  cylinder_item->setId(id);
  cylinder_item->setType(display_utils::ITEM_CYLINDER);
  return id;
}

int GraphicCreator::addCylinder(const float* center, const float r, const int sector_count, const float* color, GraphicItemBase*& item, bool is_in_thread, const float height)
{
  float new_center[3] = { 0.0f, 0.0f, 0.0f };

  if (center)
  {
    new_center[0] = center[0];
    new_center[1] = center[1];
    new_center[2] = center[2];
  }
  int id = addCylinderDefault(r, sector_count, color, item, is_in_thread, height);
  glm::vec3 offset = {new_center[0],new_center[1],new_center[2]};
  glm::mat4 translate = glm::translate(glm::mat4(1.0f), offset);
  item->setModelmatrix(translate);
  item->setInitModelMatrix(translate);
  if (is_in_thread)
  {
    std::vector<float> feature_data = { 0,0,0 - height / 2,
                              0,0,0, 
                              0,0,0 + height / 2 };
    //记录特殊点
    getFeaturePoints(item, feature_data.data(), feature_data.size());
  }
  return id;
}

int GraphicCreator::addArrowDefault(const float* center, const float r, const int sector_count, const float* color, GraphicItemBase*& item, bool is_in_thread, const float height)
{
  glm::vec3 ctr = { 0.0f, 0.0f, 0.0f };
  glm::vec4 clr = { 1.0f, 1.0f, 1.0f, 1.0f };

  if (color)
  {
    clr = { color[0], color[1], color[2], color[3] };
  }
  else
  {
    std::cout << "addCircle color is null !" << std::endl;
  }

  GraphicItemArrow* arrow_item = new GraphicItemArrow(clr);
  arrow_item->setRadius(r);
  arrow_item->setHeight(height);
  arrow_item->setsector_count(sector_count);
  arrow_item->setOrgin(ctr);

  //设置内存布局
  std::vector<display_utils::BufferLayout> layouts;
  BufferLayout lay_1 = { BufferDataType::BUFFER_FLOAT3, "a_position", 0, 0, 0, true };
  BufferLayout lay_2 = { BufferDataType::BUFFER_FLOAT3, "a_normal", 0, 0, 0, true };
  layouts.push_back(lay_1);
  layouts.push_back(lay_2);
  arrow_item->setBufferLayout(layouts);
  arrow_item->buildCircleFaceVertices();
  if (!is_in_thread)
  {
    arrow_item->initVAOVBO();
  }
  item = arrow_item;
  scene_->appendItem(arrow_item);
  int id = createId();
  arrow_item->setId(id);
  arrow_item->setType(display_utils::ITEM_ARROW);
  return id;
}

int GraphicCreator::addArrow(const float* start, const float* end, const float r, const int sector_count, const float* color, GraphicItemBase*& item, bool is_in_thread)
{
  if (!start || !end)
  {
    LOG_RPENGINE_ERROR("addArrow start or end parameter is null,check it out");
    return RP3D_INTERFACE_DATA_INVALID;
  }
  else if(start == end)
  {
    LOG_RPENGINE_ERROR("addArrow(): parameter start equal to end ,check it out");
    return RP3D_INTERFACE_DATA_INVALID;
  }
  float height = glm::length(glm::vec3(end[0] - start[0], end[1] - start[1], end[2] - start[2]));
  int id = addArrowDefault(start,r, sector_count, color, item, is_in_thread, height);

  float new_center[3] = { 0.0f, 0.0f, 0.0f };

  if (start)
  {
    new_center[0] = start[0];
    new_center[1] = start[1];
    new_center[2] = start[2];
  }

  float normal[3] = { end[0] - start[0], end[1] - start[1], end[2] - start[2] };

  scene_->moveObject(id, new_center);

  scene_->transformByNormal(id, normal);

  if (item)
  {
    item->setInitModelMatrix(item->getModelMatrix());
  }
  if (is_in_thread)
  {
    std::vector<float> data = { 0,0,0,
                                0,0,height/2,
                                0,0,height };
    //记录特殊点
    getFeaturePoints(item, data.data(), data.size());
  }
  return id;
}

int GraphicCreator::addText(const char* text_str, int str_len, int screen_x, int screen_y, float size, const float* color, GraphicItemBase*& item, bool is_in_thread)
{
  GraphicItemText* s = new GraphicItemText(
    glm::vec4(color[0], color[1],
      color[2], color[3]));

  if (!is_in_thread)
  {
    s->loadFacesByASCII();
    s->initVAOVBO();
  }
  item = s;
  int id = createId();
  s->setId(id);
  s->setType(display_utils::ITEM_TEXT);
  s->setTransparency(color[3]);
  int width = 1960, height = 1080;
  scene_->getScreenWidthAndHeight(width, height);
  s->setWindowSize(width, height);
  s->setAscIIText(text_str);
  s->setOriginPos(screen_x, screen_y);
  s->setScale(size);

  scene_->appendItem(s);

  return id;
}

int GraphicCreator::addText(const wchar_t* text_str, int str_len, int screen_x, int screen_y, float size, const float* color, GraphicItemBase*& item, bool is_in_thread)
{
  GraphicItemText* s = new GraphicItemText(
    glm::vec4(color[0], color[1],
      color[2], color[3]));
  s->setUnicodeText(text_str, str_len);
  if (!is_in_thread)
  {
    s->loadFacesByUnicode();
    s->initVAOVBO();
  }
  item = s;
  int id = createId();
  s->setId(id);
  s->setType(display_utils::ITEM_TEXT);
  s->setTransparency(color[3]);
  int width = 1960, height = 1080;
  scene_->getScreenWidthAndHeight(width, height);
  s->setWindowSize(width, height);
  s->setOriginPos(screen_x, screen_y);
  s->setScale(size);
  scene_->appendItem(s);

  return id;
}

int GraphicCreator::addModel(const char* package_path, const char* urdf_path,
  display_utils::ModelType type)
{
  int id = -1;
  glm::vec3 position = { 0.0f, 0.0f, 0.0f };
  glm::vec3 rpy = { 0.0f, 0.0f, 0.0f };
  std::string package_dir = package_path;

  switch (type)
  {
  case display_utils::MODEL_STL:
  {
    GraphicUrdfModel* urdf_model = new GraphicUrdfModel(type);
    urdf_model->setPackageDir(package_dir);
    urdf_model->setBasePosition(position, rpy);
    urdf_model->loadModel(urdf_path);
    urdf_model->setType(display_utils::ITEM_URDF_MODEL);
    glm::mat4 model = glm::translate(glm::mat4(1.0f), position);
    urdf_model->setModelmatrix(model);
    urdf_model->setInitModelMatrix(model);


#if 1
    //测试动画数据
    std::multimap<int, std::vector<urdf::AnimationNodeInfo>>  animation_series;

    for (int i = 1; i <= 360; i++)
    {
      std::vector<urdf::AnimationNodeInfo> node_vec;
      urdf::AnimationNodeInfo node_info;
      node_info.node_name = "Link1";
      node_info.rotate_angle = glm::radians(0.5 * i);
      node_vec.push_back(node_info);

      node_info.node_name = "Link4";
      node_info.rotate_angle = glm::radians(0.4 * i);
      node_vec.push_back(node_info);

      //animation_series.insert(std::make_pair(i * 180, node_vec));
      animation_series.insert(std::make_pair(i * 360, node_vec));
    }

    urdf_model->setAnimationActionSeries(animation_series, 2, 4);
#endif
#if 0
    //指定关节位置
    std::map<std::string, float> name_angle_map;
    //float angle = (float)glm::radians(30);
    name_angle_map.insert(std::make_pair("link_1", 0.5));
    name_angle_map.insert(std::make_pair("link_2", 0.5));
    name_angle_map.insert(std::make_pair("link_3", 0.5));
    name_angle_map.insert(std::make_pair("link_4", 0.5));
    name_angle_map.insert(std::make_pair("link_5", 0.5));
    name_angle_map.insert(std::make_pair("link_6", 0.5));
    urdf_model->driveLinkNodesMove(name_angle_map);
#endif

    for (int i = 0; i < urdf_model->getStlVec().size(); i++)
    {
      scene_->appendItem(urdf_model->getStlVec()[i]);
      urdf_model->getStlVec()[i]->setId(createId());

      scene_->configureMessage(nullptr, urdf_model->getStlVec()[i]);
    }

    scene_->appendModel(urdf_model);
    id = createId();
    urdf_model->setId(id);
    urdf_model->setChildBelongId();
  }
  break;

  case display_utils::MODEL_OBJ:

    break;

  case display_utils::MODEL_NONE:
    break;

  default:
    break;
  }

  return id;
}

int GraphicCreator::addStl(const char* stl_path, GraphicItemBase*& item, bool is_in_thread, float scale)
{
  glm::vec4 color = { 0.4f, 0.3f, 0.5f, 1.0f };
  GraphicItemStl* stl_item = new GraphicItemStl(color);
  stl_item->setType(display_utils::ITEM_SINGLE_STL);

  if (scale < 0)
  {
    scale = 1;
  }

  glm::vec3 scale_0 = { scale, scale, scale };
  stl_item->setScale(scale_0);
  std::vector<display_utils::BufferLayout> layouts;
  display_utils::BufferLayout lay_1 = { display_utils::BufferDataType::BUFFER_FLOAT3, "a_Position", 0, 0, 0, true };
  display_utils::BufferLayout lay_2 = { display_utils::BufferDataType::BUFFER_FLOAT3, "a_Normal", 0, 0, 0, true };
  layouts.push_back(lay_1);
  layouts.push_back(lay_2);
  stl_item->setBufferLayout(layouts);
  stl_item->setTransparency(1.0);
  stl_item->setStlFilePath(stl_path);
  stl_item->parseData();
  stl_item->setInitModelMatrix(stl_item->getModelMatrix());
  if (!is_in_thread)
  {
    stl_item->initVAOVBO();
  }
  item = stl_item;
  scene_->appendItem(stl_item);

  int id = createId();

  stl_item->setId(id);

  return id;
}

int GraphicCreator::addNurbsCurve(const Rp3dVec3f* control_points, int control_points_len,
  const float* weights, int weights_len, const float* knots, int knots_len, int degree,
  const Rp3dVec4f* color, GraphicItemBase*& item, bool is_in_thread)
{
  tinynurbs::RationalCurve<float> crv;

  for (int i = 0; i < control_points_len; i++)
  {
    crv.control_points.push_back(glm::vec3(control_points[i].x, control_points[i].y,
      control_points[i].z));
    crv.weights.push_back(weights[i]);
  }

  for (int i = 0; i < knots_len; i++)
  {
    crv.knots.push_back(knots[i]);
  }

  crv.degree = degree;

  if (!tinynurbs::curveIsValid(crv))
  {
    std::cout << "nurbs is invaid" << std::endl;
    return RP3D_FAILED;
  }

  std::vector<float> data;

  for (float i = knots[0]; i <= knots[knots_len - 1]; i += (knots[knots_len - 1] - knots[0]) * 0.001f)
  {
    glm::vec3 pt = tinynurbs::curvePoint(crv, i);
    data.push_back(pt.x);
    data.push_back(pt.y);
    data.push_back(pt.z);
  }

  std::vector<float> color_vec{ color->x, color->y, color->z, color->a };

  return addPolyline(data.data(), data.size(), color_vec.data(), false, 1, item, is_in_thread);
}

int GraphicCreator::addBezier(const Rp3dVec3f* control_points, int control_points_len,
  int degree, const Rp3dVec4f* color, GraphicItemBase*& item, bool is_in_thread)
{
  std::vector<glm::vec3> control_points_vec;

  for (int i = 0; i < control_points_len; i++)
  {
    control_points_vec.push_back(glm::vec3(control_points[i].x, control_points[i].y,
      control_points[i].z));
  }

  auto points = geometry_math_.getBezierCurvePoints(control_points_vec, degree);

  std::vector<float> points_3f;

  for (int i = 0; i < points.size(); i++)
  {
    points_3f.push_back(points[i].x);
    points_3f.push_back(points[i].y);
    points_3f.push_back(points[i].z);
  }

  std::vector<float> color_vec{ color->x, color->y, color->z, color->a };

  return addPolyline(points_3f.data(), points_3f.size(), color_vec.data(), false, 1, item, is_in_thread);
}

int GraphicCreator::addLocalCoordinate(
  const float* origin,
  const float* axis_x,
  const float* axis_y,
  const float scale,
  const bool is_mouse_create,
  bool is_in_thread,
  const int parent_id
)
{
  glm::vec3 origin_0 = { 0.0f, 0.0f, 0.0f };
  glm::vec3 axis_x_0 = { 1.0f, 0.0f, 0.0f };
  glm::vec3 axis_y_0 = { 0.0f, 1.0f, 0.0f };

  if (origin)
  {
    origin_0 = { origin[0], origin[1], origin[2] };
  }

  if (axis_x)
  {
    axis_x_0 = { axis_x[0], axis_x[1], axis_x[2] };
  }


  if (axis_y)
  {
    axis_y_0 = { axis_y[0], axis_y[1], axis_y[2] };
  }

  GraphicLocalCoor* coor = new GraphicLocalCoor(origin_0, axis_x_0, axis_y_0,
    scale, is_mouse_create);

  //将坐标系组件送入item_vec容器
  for (int i = 0; i < coor->getLineVec().size(); i++)
  {
    scene_->appendItem(coor->getLineVec()[i]);
    coor->getLineVec()[i]->setId(createId());
    if (is_in_thread)
    {
      scene_->configureMessage(nullptr, coor->getLineVec()[i]);
    }
    else
    {
      coor->getLineVec()[i]->initVAOVBO();
    }
  }

  if (coor->getBasePoint())
  {
    scene_->appendItem(coor->getBasePoint());
    coor->getBasePoint()->setId(createId());
    if (is_in_thread)
    {
      scene_->configureMessage(nullptr, coor->getBasePoint());
    }
    else
    {
      coor->getBasePoint()->initVAOVBO();
    }
  }

  int id = createId();
  coor->setId(id);
  coor->setParentID(parent_id);
  //设置坐标系每条线所属父id
  coor->setChildBelongId();
  scene_->appendCoor(coor);

  if (scene_->getIsAdsordEnable())//若打开吸附开关
  {
    coor->setBasePointVisible(true);
  }
  coor->setType(display_utils::ITEM_CUSTOM_COOR);
  return id;
}