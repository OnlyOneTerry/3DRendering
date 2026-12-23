#pragma once

#include "painterEngine/GraphicItemBase.h"
#include <map>

class MultipleComponentItem : public GraphicObject
{
public:

  MultipleComponentItem();

  ~MultipleComponentItem();

  void addComponentItem(int id, GraphicItemBase* item);

  void setItemColor(const glm::vec3& color) override;

  void setIsSelected(bool is_selected) override;

  void setHighLightState(bool highlight) override;

  void setPose(display_utils::Posef& pose) override;

  void setTransparency(float transparency) override;

  void moveRef(glm::vec3& ref_pos);

  void rotateRef(const glm::vec3& axis, float angle);

  int translate(const glm::vec3& offset);

  void setVisible(bool visible);

  void setIsEnableSelected(bool is_enable_selected);

  int roateObjectByAxis(float angle, const glm::vec3& axis, bool is_rotation = true);

  int roateObjectByAxis(float angle, display_utils::DirectionType axis_type, bool is_rotation = true);

  void transformByMatrix(const glm::mat4& transform);

  void transformByMatrixInWorld(const glm::mat4& transform);

  void scale(const float* scale);

private:
  std::map <int, GraphicItemBase*> item_component_map_;
  //GraphicItemBase*
};