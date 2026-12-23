#include "painterEngine/GraphicGrid.h"
#include "painterEngine/GraphicItemLine.h"
#include "common/commonDef.h"
#include "painterEngine/PainterScene.h"
#include <ctime>
#include "utilTools/TimerTool.h"

GraphicGrid::GraphicGrid(float width, float height, unsigned int row, unsigned int col, const glm::vec3& origin, const glm::vec4& color,
  int show_coordinate,
  display_utils::ItemType type)
{

  if (1 == show_coordinate)
  {
    createLocalCoordinate(origin);
  }
  else if (2 == show_coordinate)
  {
    ordinary_grid_line_ = initGridByPoints(width, height, row, col,origin, color,type, 2);
  }
  else
  {
    createLocalCoordinate(origin);

    ordinary_grid_line_ = initGridByPoints(width, height, row, col,origin, color,type, 2);
  }

  position_ = origin;
}

GraphicGrid::~GraphicGrid()
{
  for (int i = 0; i < line_vec_.size(); i++)
  {
    if (line_vec_[i])
    {
      delete line_vec_[i];
      line_vec_[i] = nullptr;
    }
  }
}

GraphicItemBase* GraphicGrid::initGridByPoints(float width, float height, unsigned int row,
  unsigned int col, glm::vec3 origin, glm::vec4 color,
  display_utils::ItemType type, int line_width)
{
  std::vector<float> line_vertices;
  generateGridPoints(width, height, row, col, line_vertices);

  GraphicItemLine* line_item = new GraphicItemLine(color);
  line_item->setvertex_data(line_vertices);

  //设置内存布局
  std::vector<display_utils::BufferLayout> layouts;
  display_utils::BufferLayout lay_1 = { display_utils::BufferDataType::BUFFER_FLOAT3, "a_position", 0, 0, 0, true };
  layouts.push_back(lay_1);
  line_item->setBufferLayout(layouts);

  glm::mat4 model = glm::mat4(1.0f);
  model = glm::translate(model, origin);

  line_item->setModelmatrix(model);
  line_item->setInitModelMatrix(model);
  line_item->setLinewidth(line_width);
  line_item->setType(type);
  line_vec_.push_back(line_item);
  return line_item;
}

void GraphicGrid::createLocalCoordinate(const glm::vec3& origin)
{
  //x
  addLine(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.0f, 0.0f, 0.0f), origin,
    glm::vec4(0.0f, 0.0f, 1.0f, 1.0f), 3);

  //y
  addLine(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f), origin,
    glm::vec4(0.0f, 1.0f, 0.0f, 1.0f), 3);

  //z
  addLine(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f), origin,
    glm::vec4(1.0f, 0.0f, 0.0f, 1.0f), 3);

}


std::vector<GraphicItemBase*>& GraphicGrid::getLineVec()
{
  return line_vec_;
  // TODO: 在此处插入 return 语句
}

void GraphicGrid::addLine(const glm::vec3& begin_point, const glm::vec3& end_point,
  const glm::vec3& origin,glm::vec4 color, int line_width,
  display_utils::ItemType type)
{
  std::vector<float> vertex_data;
  vertex_data.push_back(begin_point.x);
  vertex_data.push_back(begin_point.y);
  vertex_data.push_back(begin_point.z);
  vertex_data.push_back(end_point.x);
  vertex_data.push_back(end_point.y);
  vertex_data.push_back(end_point.z);

  GraphicItemLine* line_item = new GraphicItemLine(color);
  line_item->setvertex_data(vertex_data);
  line_item->setLinewidth(line_width);
  //设置内存布局
  std::vector<display_utils::BufferLayout> layouts;
  display_utils::BufferLayout lay_1 = { display_utils::BufferDataType::BUFFER_FLOAT3, "a_position", 0, 0, 0, true };
  layouts.push_back(lay_1);
  line_item->setBufferLayout(layouts);

  glm::mat4 model = glm::mat4(1.0f);
  model = glm::translate(model, origin);

  line_item->setModelmatrix(model);
  line_item->setInitModelMatrix(model);
  line_item->setType(type);
  line_vec_.push_back(line_item);
}

void GraphicGrid::transformByMatrix(const glm::mat4& transform)
{
  for (int i = 0; i < line_vec_.size(); i++)
  {
    glm::vec3 position = line_vec_[i]->getItemPosition();
    glm::mat4 model = line_vec_[i]->getModelMatrix();
    model = transform * model;
    line_vec_[i]->setModelmatrix(model);
  }

  model_matrix_ = transform * model_matrix_;

}

void GraphicGrid::transformByMatrixInWorld(const glm::mat4& transform)
{
  for (int i = 0; i < line_vec_.size(); i++)
  {
    glm::vec3 position = line_vec_[i]->getItemPosition();
    glm::mat4 model = line_vec_[i]->getInitModelMatrix();
    model = transform * model;
    line_vec_[i]->setModelmatrix(model);
  }
  model_matrix_ = transform * model_matrix_;
}

void GraphicGrid::setInitModelMatrix()
{
  for (int i = 0; i < line_vec_.size(); i++)
  {
    line_vec_[i]->setInitModelMatrix(line_vec_[i]->getModelMatrix());
  }

  init_model_matrix_ = model_matrix_;
}


void GraphicGrid::transformByNormal(int id, const float* normal)
{
  glm::mat4 transform = getNormalTransformMatrix(normal);
  normal_tranform_matrix_ = transform;
  transformByMatrix(transform);
}

void GraphicGrid::transformByAxisX(int id, const float* normal)
{
  glm::mat4 transform = getAxisXTransformMatrix(normal);

  transformByMatrix(transform);
}

void GraphicGrid::setHighLightState(bool is_highted)
{
  for (int i = 0; i < line_vec_.size(); i++)
  {
    line_vec_[i]->setHighLightState(is_highted);
  }
}

void GraphicGrid::setIsSelected(bool is_selected)
{
  for (int i = 0; i < line_vec_.size(); i++)
  {
    line_vec_[i]->setIsSelected(is_selected);
  }

  is_selected_ = is_selected;
}

void GraphicGrid::setChildBelongId()
{
  for (int i = 0; i < line_vec_.size(); i++)
  {
    line_vec_[i]->setParentID(getId());
  }
}

void GraphicGrid::setVisible(bool visible)
{
  for (int i = 0; i < line_vec_.size(); i++)
  {
    line_vec_[i]->setVisible(visible);
  }

  visible_ = visible;
}

void GraphicGrid::setGridType(display_utils::GridType type)
{
  grid_type_ = type;
}

display_utils::GridType GraphicGrid::getGridType()
{
  return grid_type_;
}

int GraphicGrid::translate(const glm::vec3& pos)
{
  for (int i = 0; i < line_vec_.size(); i++)
  {
    glm::mat4 model = line_vec_[i]->getModelMatrix();
    glm::mat4 trans = glm::mat4(1.0f);
    trans = glm::translate(trans, pos);
    model = trans * model;
    line_vec_[i]->setModelmatrix(model);
  }

  position_ += pos;

  glm::mat4 trans = glm::mat4(1.0);
  trans = glm::translate(trans, pos);
  model_matrix_ = trans * model_matrix_;

  return 0;
}

void GraphicGrid::setPose(display_utils::Posef& pose)
{
  for (int i = 0; i < line_vec_.size(); i++)
  {
    line_vec_[i]->setPose(pose);
  }

  GraphicObject::setPose(pose);
}

void GraphicGrid::setTransparency(float transparency)
{
  for (int i = 0; i < line_vec_.size(); i++)
  {
    line_vec_[i]->setTransparency(transparency);
  }

  transparentcy_ = transparency;
}

void GraphicGrid::setIsEnableSelected(bool is_enable_selected)
{
  GraphicObject::setIsEnableSelected(is_enable_selected);

  for (int i = 0; i < line_vec_.size(); i++)
  {
    line_vec_[i]->setIsEnableSelected(is_enable_selected);
  }
}

void GraphicGrid::updateOrdinaryGridSize(float width, float height, int row, int col)
{
  //TimerTool timer("GraphicGrid::updateSize()");
  std::vector<float> points;

  if (ordinary_grid_line_)
  {
    generateGridPoints(width, height, row, col, points);
    ordinary_grid_line_->setvertex_data(points);
    ordinary_grid_line_->initVAOVBO();
  }

}

void GraphicGrid::generateGridPoints(float width, float height, int row, int col,
  std::vector<float>& points)
{
  //TimerTool timer("GraphicGrid::generateGridPoints()");
  std::vector<glm::vec3> point_test;

  glm::vec3 p1 = { 0, 0, 0 };
  glm::vec3 p2 = { 0, -1, 0 };
  glm::vec3 p3 = { 1, -1, 0 };
  glm::vec3 p4 = { 1, 0, 0 };

  //水平构建
  float delta_x = (float)width / col;
  float delta_y = (float)height / row;

  float start_x = -(float)width / 2.0;
  float start_y = (float)height / 2.0;


  for (int m = 1; m <= row; m++)
  {
    if (1 == m % 2)//奇数行
    {
      for (int i = 0; i < col; i++)
      {
        p1 = { (float)start_x + i * delta_x,            start_y - (float)(m - 1) * delta_y, 0 };
        p2 = { (float)start_x + i * delta_x,            start_y - delta_y - (float)(m - 1) * delta_y, 0 };
        p3 = { (float)(start_x + delta_x) + i * delta_x, start_y - delta_y - (float)(m - 1) * delta_y, 0 };
        p4 = { (float)(start_x + delta_x) + i * delta_x, start_y - (float)(m - 1) * delta_y, 0 };
        point_test.push_back(p1);
        point_test.push_back(p2);
        point_test.push_back(p3);
        point_test.push_back(p4);
        point_test.push_back(p1);
        point_test.push_back(p4);
      }

      point_test.push_back(p3);
    }
    else//偶数行
    {
      for (int i = 0; i < col; i++)
      {
        p1 = { (float)col * delta_x + start_x - i * delta_x,          start_y - (float)(m - 1) * delta_y, 0 };
        p2 = { (float)col * delta_x + start_x - i * delta_x,          start_y - delta_y - (float)(m - 1) * delta_y, 0 };
        p3 = { (float)col * delta_x + start_x - delta_x - i * delta_x, start_y - delta_y - (float)(m - 1) * delta_y, 0 };
        p4 = { (float)col * delta_x + start_x - delta_x - i * delta_x, start_y - (float)(m - 1) * delta_y, 0 };

        point_test.push_back(p1);
        point_test.push_back(p2);
        point_test.push_back(p3);
        point_test.push_back(p4);
        point_test.push_back(p1);
        point_test.push_back(p4);
      }

      point_test.push_back(p3);
    }

  }

  for (auto p : point_test)
  {
    points.push_back(p.x);
    points.push_back(p.y);
    points.push_back(p.z);
  }
}

void GraphicGrid::adsordObj(const glm::mat4& transform)
{
  for (int i = 0; i < line_vec_.size(); i++)
  {
    line_vec_[i]->setModelmatrix(line_vec_[i]->getInitModelMatrix() * transform);
  }

  glm::mat4 trans = getInitModelMatrix() * transform;

  setModelmatrix(trans);
}

void GraphicGrid::setItemColor(const glm::vec4& color)
{
  for (int i = 0; i < line_vec_.size(); i++)
  {
    line_vec_[i]->setItemColor(glm::vec3(color));
    line_vec_[i]->setTransparency(color.a);
  }

  item_color_ = color;
}


void GraphicGrid::rotateRef(glm::vec3& axis, float angle)
{
  for (int i = 0; i < line_vec_.size(); i++)
  {
    glm::mat4 ref_model = line_vec_[i]->getRefMatrix();
    glm::mat4 model = line_vec_[i]->getModelMatrix();
    glm::mat4 result_model = glm::inverse(ref_model) * model;

    glm::vec3 axs = { axis[0], axis[1], axis[2] };
    glm::mat4 rotate_2 = glm::rotate(rotate_2, angle, glm::vec3(axs.x, axs.y, axs.z));
    result_model = rotate_2 * result_model;
    result_model = ref_model * result_model;
    line_vec_[i]->setModelmatrix(result_model);
  }
}

void GraphicGrid::moveRef(glm::vec3& ref_pos)
{
  for (int i = 0; i < line_vec_.size(); i++)
  {
    glm::mat4 ref_model = line_vec_[i]->getRefMatrix();
    glm::mat4 model = line_vec_[i]->getModelMatrix();
    glm::mat4 result_model = glm::inverse(ref_model) * model;

    glm::vec3  pos = { ref_pos.x, ref_pos.y, ref_pos.z };
    glm::mat4 matrix = glm::mat4(1.0f);
    matrix = glm::translate(matrix, pos);
    result_model = matrix * result_model;
    result_model = ref_model * result_model;
    line_vec_[i]->setModelmatrix(result_model);
  }
}

int GraphicGrid::roateObjectByAxis(float angle, const glm::vec3& axis, bool is_rotation)
{

  for (int i = 0; i < line_vec_.size(); i++)
  {
    glm::vec3 position = line_vec_[i]->getItemPosition();

    glm::mat4 model = line_vec_[i]->getModelMatrix();

    if (is_rotation)
    {
      model[3][0] = 0;
      model[3][1] = 0;
      model[3][2] = 0;
    }

    //将旋转轴进行变换映射到z轴朝上坐标系
    glm::mat4 rotate = glm::rotate(glm::mat4(1.0f), angle, glm::vec3(axis.x, axis.y, axis.z));
    model = rotate * model;

    if (is_rotation)
    {
      model[3][0] = position.x;
      model[3][1] = position.y;
      model[3][2] = position.z;
    }

    line_vec_[i]->setModelmatrix(model);
  }

  return 0;
}

int GraphicGrid::roateObjectByAxis(float angle, display_utils::DirectionType axis_type,
  bool is_rotation)
{
  for (int i = 0; i < line_vec_.size(); i++)
  {
    glm::vec3 position = line_vec_[i]->getItemPosition();

    glm::mat4 model = line_vec_[i]->getModelMatrix();

    if (is_rotation)
    {
      model[3][0] = 0;
      model[3][1] = 0;
      model[3][2] = 0;
    }

    glm::vec3 axis = { 0, 0, 1 };

    switch (axis_type)
    {
    case DIRECTION_X_AXIS:
      axis = { 1, 0, 0 };
      break;
    case DIRECTION_Y_AXIS:
      axis = { 0, 1, 0 };
      break;
    case DIRECTION_Z_AXIS:
      axis = { 0, 0, 1 };
      break;
    }

    glm::mat4 rotate = glm::mat4(1.0f);
    rotate = glm::rotate(rotate, angle, axis);
    model = rotate * model;

    if (is_rotation)
    {
      model[3][0] = position.x;
      model[3][1] = position.y;
      model[3][2] = position.z;
    }

    line_vec_[i]->setModelmatrix(model);

  }

  return 0;
}

glm::mat4 GraphicGrid::getNormalTransformMatrix(const float* normal)
{
  //根据法线做变换 TODO
  float normal_X = 0.0;
  float normal_Y = 0.0;
  float normal_Z = 1.0;


  if (!normal)
  {
    std::cout << "normal is invalid" << std::endl;
  }
  else
  {
    normal_X = normal[0];
    normal_Y = normal[1];
    normal_Z = normal[2];
  }

  glm::vec3 normal_1 = { normal_X, normal_Y, normal_Z };

  glm::mat4 model = glm::mat4(1.0);
  glm::vec3 center_normal = { 0.0f, 0.0f, 1.0f };

  center_normal = glm::normalize(center_normal);
  normal_1 = glm::normalize(normal_1);

  if (center_normal == -normal_1)
  {
    glm::vec3 rotate_axis = glm::vec3(1.0, 0.0, 0.0);
    model = glm::rotate(model, glm::radians(-180.0f), rotate_axis);
    return model;
  }
  else if (center_normal != normal_1)
  {
    glm::vec3 rotate_axis = glm::cross(center_normal, normal_1);
    float angle = glm::acos(glm::dot(center_normal, normal_1));
    model = glm::rotate(model, angle, rotate_axis);
    return model;
  }

  return glm::mat4(1.0f);
}

glm::mat4 GraphicGrid::getAxisXTransformMatrix(const float* axis_X)
{
  //根据X轴做变换
  float axisX_X = 1.0;
  float axisX_Y = 0.0;
  float axisX_Z = 0.0;


  if (!axis_X)
  {
    std::cout << "normal is invalid" << std::endl;
  }
  else
  {
    axisX_X = axis_X[0];
    axisX_Y = axis_X[1];
    axisX_Z = axis_X[2];
  }

  glm::vec3 axis_1 = { axisX_X, axisX_Y, axisX_Z };

  glm::mat4 model = glm::mat4(1.0);
  glm::vec3 origin_axis = { 1.0f, 0.0f, .0f };

  //将法线变换矩阵作用到x轴
  glm::vec4 temp_origin = normal_tranform_matrix_ * glm::vec4(origin_axis, 1.0f);
  glm::vec4 temp_axis = normal_tranform_matrix_ * glm::vec4(axis_1, 1.0f);

  origin_axis = glm::normalize(glm::vec3(temp_origin));
  axis_1 = glm::normalize(glm::vec3(temp_axis));

  if (origin_axis != axis_1)
  {
    glm::vec3 rotateAxis = glm::cross(origin_axis, axis_1);
    float angle = glm::acos(glm::dot(origin_axis, axis_1));
    model = glm::rotate(model, angle, rotateAxis);

    return model;
  }

  return glm::mat4(1.0f);
}
