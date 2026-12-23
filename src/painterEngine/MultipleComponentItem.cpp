#include "painterEngine/MultipleComponentItem.h"

MultipleComponentItem::MultipleComponentItem()
{
}

MultipleComponentItem::~MultipleComponentItem()
{
  for (auto item_map : item_component_map_)
  {
    if (item_map.second)
    {
      delete item_map.second;
      item_map.second = nullptr;
    }
  }
}

void MultipleComponentItem::addComponentItem(int id, GraphicItemBase* item)
{
  item_component_map_.insert(std::make_pair(id, item));
}

void MultipleComponentItem::setItemColor(const glm::vec3& color)
{
  for (auto item_map : item_component_map_)
  {
    if (item_map.second)
    {
      item_map.second->setShaderVec3("color", color);
      item_map.second->setItemColor(color);
    }
  }
}

void MultipleComponentItem::setIsSelected(bool is_selected)
{
  for (auto item_map : item_component_map_)
  {
    if (item_map.second)
    {
      item_map.second->setIsSelected(is_selected);
    }
  }
}

void MultipleComponentItem::setHighLightState(bool highlight)
{
  for (auto item_map : item_component_map_)
  {
    if (item_map.second)
    {
      item_map.second->setHighLightState(highlight);
    }
  }
}

void MultipleComponentItem::setPose(display_utils::Posef& pose)
{
  for (auto item_map : item_component_map_)
  {
    if (item_map.second)
    {
      item_map.second->setPose(pose);
    }
  }
}

void MultipleComponentItem::setTransparency(float transparency)
{
  for (auto item_map : item_component_map_)
  {
    if (item_map.second)
    {
      item_map.second->setTransparency(transparency);
    }
  }

  transparentcy_ = transparency;
}

void MultipleComponentItem::moveRef(glm::vec3& ref_pos)
{
  for (auto item_map : item_component_map_)
  {
    if (item_map.second)
    {
      glm::mat4 ref_model = item_map.second->getRefMatrix();
      glm::mat4 model = item_map.second->getModelMatrix();
      glm::mat4 trans = glm::mat4(1.0f);
      glm::mat4 result_model = model * glm::inverse(ref_model);
      trans = glm::translate(trans, ref_pos);
      result_model = result_model * trans;
      result_model = result_model * ref_model;
      item_map.second->setModelmatrix(model);
    }
  }
}

void MultipleComponentItem::rotateRef(const glm::vec3& axis, float angle)
{
  for (auto item_map : item_component_map_)
  {
    if (item_map.second)
    {
      glm::mat4 ref_model = item_map.second->getRefMatrix();
      glm::mat4 model = item_map.second->getModelMatrix();
      glm::mat4 result_model = model * glm::inverse(ref_model);
      glm::mat4 trans = glm::mat4(1.0f);
      trans = glm::rotate(trans, angle, axis);
      result_model = result_model * trans;
      result_model = result_model * ref_model;
      item_map.second->setModelmatrix(model);
    }
  }
}

int MultipleComponentItem::translate(const glm::vec3& offset)
{
  for (auto item_map : item_component_map_)
  {
    if (item_map.second)
    {
      glm::mat4 model = item_map.second->getModelMatrix();
      glm::mat4 trans = glm::mat4(1.0f);
      trans = glm::translate(trans, offset);
      model = trans * model;
      item_map.second->setModelmatrix(model);
    }
  }

  return 0;
}

void MultipleComponentItem::setVisible(bool visible)
{
  for (auto item_map : item_component_map_)
  {
    if (item_map.second)
    {
      item_map.second->setVisible(visible);
    }
  }

  visible_ = visible;
}

void MultipleComponentItem::setIsEnableSelected(bool is_enable_selected)
{
  GraphicObject::setIsEnableSelected(is_enable_selected);

  for (auto item_map : item_component_map_)
  {
    if (item_map.second)
    {
      item_map.second->setIsEnableSelected(is_enable_selected);
    }
  }
}

int MultipleComponentItem::roateObjectByAxis(float angle, const glm::vec3& axis, bool is_rotation)
{
  for (auto item_map : item_component_map_)
  {
    if (item_map.second)
    {
      glm::vec3 position = item_map.second->getItemPosition();

      glm::mat4 model = item_map.second->getModelMatrix();

      if (is_rotation)
      {
        model[3][0] = 0;
        model[3][1] = 0;
        model[3][2] = 0;
      }

      glm::mat4 rotate = glm::rotate(rotate, angle, glm::vec3(axis.x, axis.y, axis.z));
      model = rotate * model;

      if (is_rotation)
      {
        model[3][0] = position.x;
        model[3][1] = position.y;
        model[3][2] = position.z;
      }

      item_map.second->setModelmatrix(model);
    }
  }

  return 0;
}

int MultipleComponentItem::roateObjectByAxis(float angle, display_utils::DirectionType axis_type,
    bool is_rotation)
{
  for (auto item_map : item_component_map_)
  {
    if (item_map.second)
    {
      glm::vec3 position = item_map.second->getItemPosition();

      glm::mat4 model = item_map.second->getModelMatrix();

      if (is_rotation)
      {
        model[3][0] = 0;
        model[3][1] = 0;
        model[3][2] = 0;
      }

      glm::vec3 axis = { 0, 0, 1 };

      switch (axis_type)
      {
        case display_utils::DirectionType::DIRECTION_X_AXIS:
          axis = { 1, 0, 0 };
          break;
        case display_utils::DirectionType::DIRECTION_Y_AXIS:
          axis = { 0, 1, 0 };
          break;
        case display_utils::DirectionType::DIRECTION_Z_AXIS:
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

      item_map.second->setModelmatrix(model);
    }
  }

  return 0;
}

void MultipleComponentItem::transformByMatrix(const glm::mat4& transform)
{
  for (auto item_map : item_component_map_)
  {
    if (item_map.second)
    {
      glm::mat4 model = item_map.second->getModelMatrix();
      model = transform * model;
      item_map.second->setModelmatrix(model);
    }
  }

  model_matrix_ = transform * model_matrix_;
}

void MultipleComponentItem::transformByMatrixInWorld(const glm::mat4& transform)
{
  for (auto item_map : item_component_map_)
  {
    if (item_map.second)
    {
      glm::mat4 model = item_map.second->getInitModelMatrix();
      model = transform * model;
      item_map.second->setModelmatrix(model);
    }
  }

  model_matrix_ = transform * getInitModelMatrix();
}

void MultipleComponentItem::scale(const float* scale)
{
  for (auto item_map : item_component_map_)
  {
    if (item_map.second)
    {
      glm::mat4 model = item_map.second->getModelMatrix();
      glm::vec3 axs = { scale[0], scale[1], scale[2] };
      model = glm::scale(model, axs);
      item_map.second->setModelmatrix(model);
    }
  }
}
