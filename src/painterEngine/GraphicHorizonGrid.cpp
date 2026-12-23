#include "painterEngine/GraphicHorizonGrid.h"
#include "painterEngine/GraphicItemLine.h"
#include "common/commonDef.h"
#include "painterEngine/PainterScene.h"
#include <ctime>
#include "utilTools/TimerTool.h"

GraphicHorizonGrid::GraphicHorizonGrid(float width, float height, unsigned int row,
  unsigned int col, const glm::vec3& origin,
  const glm::vec4& color, int show_coordinate, display_utils::ItemType type) :GraphicGrid()
{
  glm::vec4 color_0 = { 0.4, 0.4, 0.4, 1.0 };
  subsidiary_grid_line_ = initHorizonGridByPoints(width, height, width, height, 
    origin,
    color_0,
    type);
  base_grid_line_ = initHorizonGridByPoints(width, height, row, col, origin, color,
    type,
    1, 5);
  //更新捕捉点
  updateFeaturePoints(width, width, 1);
  position_ = origin;
}

GraphicHorizonGrid::~GraphicHorizonGrid()
{
  for (int i = 0; i < line_vec_.size(); i++)
  {
    if (line_vec_[i])
    {
      delete line_vec_[i];
      line_vec_[i] = nullptr;
    }
  }

  //由于上面已经释放直接置为null即可
  base_grid_line_ = nullptr;
  subsidiary_grid_line_ = nullptr;
}

GraphicItemBase* GraphicHorizonGrid::initHorizonGridByPoints(float width, float height, unsigned int row,
  unsigned int col,glm::vec3 origin, glm::vec4 color,
  display_utils::ItemType type, int line_width, int density)
{
  horizon_grid_density_ = density;
  std::vector<float> line_vertices;
  generateHorizonGridPoints(width, height, density, line_vertices);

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

void GraphicHorizonGrid::transformByMatrix(const glm::mat4& transform)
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

void GraphicHorizonGrid::transformByMatrixInWorld(const glm::mat4& transform)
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

void GraphicHorizonGrid::setInitModelMatrix()
{
  for (int i = 0; i < line_vec_.size(); i++)
  {
    line_vec_[i]->setInitModelMatrix(line_vec_[i]->getModelMatrix());
  }

  init_model_matrix_ = model_matrix_;
}


void GraphicHorizonGrid::transformByNormal(int id, const float* normal)
{
  glm::mat4 transform = getNormalTransformMatrix(normal);
  normal_tranform_matrix_ = transform;
  transformByMatrix(transform);
}

void GraphicHorizonGrid::transformByAxisX(int id, const float* normal)
{
  glm::mat4 transform = getAxisXTransformMatrix(normal);

  transformByMatrix(transform);
}

void GraphicHorizonGrid::setHighLightState(bool is_highted)
{
  for (int i = 0; i < line_vec_.size(); i++)
  {
    line_vec_[i]->setHighLightState(is_highted);
  }
}

void GraphicHorizonGrid::setIsSelected(bool is_selected)
{
  for (int i = 0; i < line_vec_.size(); i++)
  {
    line_vec_[i]->setIsSelected(is_selected);
  }

  is_selected_ = is_selected;
}

void GraphicHorizonGrid::setChildBelongId()
{
  for (int i = 0; i < line_vec_.size(); i++)
  {
    line_vec_[i]->setParentID(getId());
  }
}

void GraphicHorizonGrid::setVisible(bool visible)
{
  for (int i = 0; i < line_vec_.size(); i++)
  {
    line_vec_[i]->setVisible(visible);
  }

  visible_ = visible;
}

void GraphicHorizonGrid::setGridType(display_utils::GridType type)
{
  grid_type_ = type;
}

display_utils::GridType GraphicHorizonGrid::getGridType()
{
  return grid_type_;
}

int GraphicHorizonGrid::translate(const glm::vec3& pos)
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

void GraphicHorizonGrid::setTransparency(float transparency)
{
  for (int i = 0; i < line_vec_.size(); i++)
  {
    line_vec_[i]->setTransparency(transparency);
  }

  transparentcy_ = transparency;
}

void GraphicHorizonGrid::setIsEnableSelected(bool is_enable_selected)
{
  GraphicObject::setIsEnableSelected(is_enable_selected);

  for (int i = 0; i < line_vec_.size(); i++)
  {
    line_vec_[i]->setIsEnableSelected(is_enable_selected);
  }
}

void GraphicHorizonGrid::updateHorizonGridSize(int num, float density)
{
  num = ceil((float)num / 5.0) * 5;
  horizon_grid_density_ = density;
  float width = num * density;
  // TimerTool timer("GraphicGrid::updateSize()");
  updateBaseGridSize(width, width, density * 5);
  updatesubsidiaryGridSize(width, width, density);

  //更新捕捉点
  updateFeaturePoints(width, width, density);
}

void GraphicHorizonGrid::updateBaseGridSize(float width, float height, float density)
{
  //TimerTool timer("GraphicGrid::updateSize()");
  std::vector<float> points;

  if (base_grid_line_)
  {
    generateHorizonGridPoints(width, height, density, points);
    base_grid_line_->setvertex_data(points);
    base_grid_line_->initVAOVBO();
  }
}

void GraphicHorizonGrid::updatesubsidiaryGridSize(float width, float height, float density)
{
  std::vector<float> points;

  if (subsidiary_grid_line_)
  {
    generateHorizonGridPoints(width, height, density, points);
    subsidiary_grid_line_->setvertex_data(points);
    subsidiary_grid_line_->initVAOVBO();
    dynamic_cast<GraphicItemLine*>(subsidiary_grid_line_)->setLinewidth(1);
  }
}

void GraphicHorizonGrid::generateHorizonGridPoints(float width, float height, float density,
  std::vector<float>& points)
{
  //1.生成所有网格边上的关键点
  std::vector<glm::vec3> key_points;
  key_points.push_back({ 0.0f, 0.0f, 0.0f });

  glm::vec3 temp_1 = { 0.0, 0.0, 0.0 };
  if (density <= 0)density = 1;
  int size = height / density;

  for (int i = 0; i <= size; i++)
  {
    temp_1 = { (float)(-width / 2.0), (float)(height / 2.0) - i * density, 0.0 };
    key_points.push_back(temp_1);
  }

  glm::vec3 temp_2 = { 0.0, 0.0, 0.0 };
  size = width / density;

  for (int i = 1; i <= size; i++)
  {
    temp_2 = { (float)(-width / 2.0) + i * density, temp_1.y, 0.0 };
    key_points.push_back(temp_2);
  }

  glm::vec3 temp_3 = { 0.0, 0.0, 0.0 };
  size = height / density;

  for (int i = 1; i <= size; i++)
  {
    temp_3 = { temp_2.x, (float)(-height / 2.0) + i * density, 0.0 };
    key_points.push_back(temp_3);
  }

  glm::vec3 temp_4 = { 0.0, 0.0, 0.0 };
  size = width / density;

  for (int i = 1; i <= size - 1; i++)
  {
    temp_4 = { temp_3.x - i * density, temp_3.y, 0.0 };
    key_points.push_back(temp_4);
  }

  //std::cout << "generateGridPointsTest points size is :" << key_points.size() << std::endl;
  //2.创建网格边上的点的序号
  std::vector<int> points_index;
  size = width / density;

  for (int i = 1; i <= 4 * size; i++)
  {
    points_index.push_back(i);
  }

  //std::cout << "generateGridPointsTest ---index-- size is :" << points_index.size() << std::endl;
  //3.生成网格对应的点索引集合
  std::vector<int> grid_pints_index;
  //4*n
  //1  --------------- 3*n+1
  //   |      |      |
  //   |      |      |
  //   ---------------
  //   |      |      |
  //   |      |      |
  //n+1  --------------- 2*n+1

  int n = height / density;
  height = height / density;

  //纵向
  for (int i = 0; i < n; i++)
  {
    grid_pints_index.push_back(1);
    grid_pints_index.push_back(height + 1 - i);
    grid_pints_index.push_back(2 * height + 1 + i);
    grid_pints_index.push_back(3 * height + 1);
  }

  //横向
  for (int i = 0; i < n - 1; i++)
  {
    grid_pints_index.push_back(4 * height - i);
    grid_pints_index.push_back(height + 1 + 1 + i);
    grid_pints_index.push_back(2 * height + 1);
    grid_pints_index.push_back(3 * height + 1);
  }

  grid_pints_index.push_back(1);

  for (int i = 0; i < grid_pints_index.size(); i++)
  {
    points.push_back(key_points[grid_pints_index.at(i)].x);
    points.push_back(key_points[grid_pints_index.at(i)].y);
    points.push_back(key_points[grid_pints_index.at(i)].z);

  }
}

void GraphicHorizonGrid::setFeaturePoints(const std::vector<glm::vec3>& points)
{

}

std::vector<glm::vec3>& GraphicHorizonGrid::getFeaturePoints()
{
  return feature_points_;
}

void GraphicHorizonGrid::updateFeaturePoints(float width, float height, float density)
{
  feature_points_.clear();
  float row = width / density;
  float col = height / density;

  for (int i = 0; i <= row; i++)
  {
    for (int j = 0; j <= col; j++)
    {
      feature_points_.push_back(glm::vec3(-row / 2.0+density*i, -col/ 2.0+density*j, 0));
    }
  }
}

void GraphicHorizonGrid::setItemColor(const glm::vec4& color)
{
  for (int i = 0; i < line_vec_.size(); i++)
  {
    line_vec_[i]->setItemColor(glm::vec3(color));
    line_vec_[i]->setTransparency(color.a);
  }

  item_color_ = color;
}


int GraphicHorizonGrid::roateObjectByAxis(float angle, const glm::vec3& axis, bool is_rotation)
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

int GraphicHorizonGrid::roateObjectByAxis(float angle, display_utils::DirectionType axis_type,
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

glm::mat4 GraphicHorizonGrid::getNormalTransformMatrix(const float* normal)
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

glm::mat4 GraphicHorizonGrid::getAxisXTransformMatrix(const float* axis_X)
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
