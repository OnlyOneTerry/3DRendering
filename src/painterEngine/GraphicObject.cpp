#include"painterEngine/GraphicObject.h"
#include<glm/gtc/matrix_transform.hpp>
#include <iostream>
GraphicObject::GraphicObject()
{
}

GraphicObject::~GraphicObject()
{
}

void GraphicObject::setId(int id)
{
  id_ = id;
  base_id_ = id;//默认base_id 与 自身id 相等
}

int GraphicObject::getId()
{
  return id_;
}

void GraphicObject::setType(display_utils::ItemType type)
{
  item_type_ = type;
}

display_utils::ItemType GraphicObject::getType()
{

  return item_type_;
}

void GraphicObject::setVisible(bool visible)
{
  visible_ = visible;
}

bool GraphicObject::getVisible()
{
  return visible_;
}

void GraphicObject::setItemPosition(const glm::vec3& pos)
{
  position_ = pos;
}

void GraphicObject::setRenderAble(bool enable)
{
  is_renderable_ = enable;
}

bool GraphicObject::getRenderAble()
{
  return is_renderable_;
}

glm::vec3 GraphicObject::getItemPosition()
{
  return position_;
}

void GraphicObject::setPose(display_utils::Posef& pose)
{
  pose_.origin = pose.origin;
  pose_.axis_x = pose.axis_x;
  pose_.axis_y = pose.axis_y;
}

display_utils::Posef GraphicObject::getPose()
{
  return pose_;
}

float GraphicObject::getTransparency()
{
  return transparentcy_;
}

void GraphicObject::setTransparency(float transparency)
{
  transparentcy_ = transparency;
  static_transparency_ = transparency;
}

void GraphicObject::setDynamicTransparency(float transparency)
{
  dynamic_transparency_ = transparency;
  transparentcy_ = transparency;
}

void GraphicObject::setStaticTransparency(float transparency)
{
  static_transparency_ = transparency;
  transparentcy_ = transparency;
}

float GraphicObject::getStaticTransparency()
{
  return static_transparency_;
}

float GraphicObject::getDynamicTransparency()
{
  return dynamic_transparency_;
}

void GraphicObject::setIsSelected(bool is_selected)
{
  is_selected_ = is_selected;
}

bool GraphicObject::getIsSelected()
{
  return is_selected_;
}

void GraphicObject::setHighLightState(bool highlight)
{
  is_high_light_ = highlight;

  if (is_high_light_)
  {
    item_color_ = high_light_color_;
  }
  else
  {
    item_color_ = un_high_light_color_;
  }
}

void GraphicObject::setHighLightColor(const glm::vec3& color)
{
  high_light_color_ = color;
}

glm::vec3 GraphicObject::getItemColor()
{
  return item_color_;
}

void GraphicObject::setItemColor(const glm::vec3& color)
{
  item_color_ = color;
  un_high_light_color_ = color;
}

void GraphicObject::setParentID(int pid)
{
  parent_id_ = pid;
}

int GraphicObject::getParentID()
{
  return parent_id_;
}

void GraphicObject::setIsEnableSelected(bool is_enable_selected)
{
  is_enable_selected_ = is_enable_selected;
}

bool GraphicObject::getIsEnableSelected()
{
  return is_enable_selected_;
}

void GraphicObject::transformByMatrix(const glm::mat4& trans)
{

}

glm::mat4 GraphicObject::getModelMatrix()
{
  return model_matrix_;
}

void GraphicObject::setModelmatrix(const glm::mat4& model)
{
  model_matrix_ = model;
  //只取平移的部分
  position_ = glm::vec3(model_matrix_[3][0], model_matrix_[3][1], model_matrix_[3][2]);

}

void GraphicObject::setName(std::string name)
{

}

std::string GraphicObject::getName()
{
  return std::string();
}

glm::mat4 GraphicObject::getInitModelMatrix()
{
  return init_model_matrix_;
}

void GraphicObject::setInitModelMatrix(const glm::mat4& init_model_matrix)
{
  init_model_matrix_ = init_model_matrix;
}

void GraphicObject::setBaseID(int base_id)
{
  base_id_ = base_id;
}

int GraphicObject::getBaseID()
{
  return base_id_;
}

bool GraphicObject::getIsAdsordable()
{
  return is_adsordable_;
}

void GraphicObject::setIsAdsordable(bool is_adsordable)
{
  is_adsordable_ =  is_adsordable;
}

bool GraphicObject::getIsSurfaceCaptureable()
{
  return is_surface_capatureable_;
}

void GraphicObject::setIsSurfaceCaptureable(bool able)
{
  is_surface_capatureable_ = able;
}

void GraphicObject::setToBaseTransform(const glm::mat4& trans)
{
  to_base_transform_ = trans;
}

glm::mat4 GraphicObject::getToBaseTransform()
{
  return to_base_transform_;
}

void GraphicObject::setToParentTransform(const glm::mat4& trans)
{
  to_parent_transform_ = trans;
}

glm::mat4 GraphicObject::getToParentTransform()
{
  return to_parent_transform_;
}

glm::mat4 GraphicObject::computeScaleMatrix(const glm::mat4& trans)
{
  //用于分解
  auto split_matrix = glm::transpose(trans);

  //剔除平移部分
  for (int i = 0; i < 3; ++i)
  {
    split_matrix[i][3] = split_matrix[3][i] = 0.0f;
  }

  split_matrix[3][3] = 1.0f;

  //拆出旋转部分
  auto rotation_matrix = split_matrix;
  float  norm = 0;
  int count = 0;
  do
  {
    glm::mat4 rotation_matrix_next;
    glm::mat4 rit = glm::inverse(glm::transpose(rotation_matrix));

    for (int i = 0; i < 4; i++)
    {
      for (int j = 0; j < 4; j++)
      {
        rotation_matrix_next[i][j] = 0.5f * (rotation_matrix[i][j] + rit[i][j]);
      }
    }


    for (int i = 0; i < 3; i++)
    {
      float n = std::abs(
        rotation_matrix[i][0] - rotation_matrix_next[i][0] +
        rotation_matrix[i][1] - rotation_matrix_next[i][1] +
        rotation_matrix[i][2] - rotation_matrix_next[i][2]
      );
      norm = std::max(norm, n);
    }

    rotation_matrix = rotation_matrix_next;

  } while (++count < 100 && norm > 0.0001f);

  //计算出scale matrix
  glm::mat4 scale_matrix = glm::inverse(rotation_matrix) * split_matrix;

  scale_matrix = glm::transpose(scale_matrix);

  scale_matrix_= scale_matrix;

  return scale_matrix_;
}

glm::mat4 GraphicObject::getScaleMatrix()
{
  return scale_matrix_;
}

void GraphicObject::setSelectable(bool able)
{
  is_selectable_ = able;
}

bool GraphicObject::getIsSelectable()
{
  return is_selectable_;
}

void GraphicObject::bindItem(int id)
{
  //如果是父子关系绑定后变为兄弟关系，二者互斥选其一
  if (parent_id_ == id)
  {
    parent_id_ = -1;
  }

  bind_item_id_vec_.push_back(id);
}

void GraphicObject::unbindItem(int id)
{
  for (auto iter = bind_item_id_vec_.begin(); iter != bind_item_id_vec_.end();)
  {
    if (*iter == id)
    {
      iter = bind_item_id_vec_.erase(iter);
    }
    else
    {
      iter++;
    }
  }
}

void GraphicObject::clearBind()
{
  bind_item_id_vec_.clear();
  base_id_ = id_;
}

const std::vector<int>& GraphicObject::getBindItemIds()
{
  return bind_item_id_vec_;
}

void GraphicObject::setFeaturePoints(const std::vector<glm::vec3>& points)
{
  feature_points_ = points;
}

std::vector<glm::vec3>& GraphicObject::getFeaturePoints()
{
  return transform_feature_points_;
}

void GraphicObject::updateFeaturePoints()
{
  transform_feature_points_.clear();
  for (int i = 0; i < feature_points_.size(); i++)
  {
    //线平移到原点
    glm::mat4 temp_matrix = this->model_matrix_;
    glm::vec3 temp_move = this->getItemPosition();
    temp_matrix[3][0] = 0;
    temp_matrix[3][1] = 0;
    temp_matrix[3][2] = 0;
    glm::mat4 transform_to_origin = glm::translate(glm::mat4(1.0f), temp_move);
    glm::vec4 lastest_pos = transform_to_origin * temp_matrix * glm::vec4(feature_points_[i], 1.0f);
    transform_feature_points_.push_back(glm::vec3(lastest_pos));
  }
}