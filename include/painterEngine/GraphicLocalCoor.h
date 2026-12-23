#pragma once
#include <iostream>
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "GraphicObject.h"

class  GraphicItemBase;
class  GraphicItemSphere;
class GraphicLocalCoor : public GraphicObject
{
public:
  GraphicLocalCoor(const glm::vec3& origin,
                   const glm::vec3& axis_x, const glm::vec3 axis_y, const float scale, bool is_mouse_create = false);
  ~GraphicLocalCoor();
  void createLocalCoordinate(const glm::vec3& origin);

  void addLine(const glm::vec3& begin_point, const glm::vec3& end_point,
               glm::vec4 color, int line_width = 1,
               display_utils::ItemType type = display_utils::ITEM_COOR_LINE_CUSTOM);

  void crossProduct(const glm::vec3 vector_A, const glm::vec3 vector_B, glm::vec3& vector_result);

  std::vector<GraphicItemBase*> getLineVec();
  GraphicItemBase* getBasePoint();
  void setChildBelongId();

  void setVisible(bool visible);

  void clear();

  void addBasePoint(const glm::vec3& position);

  void setBasePointVisible(bool visible);

  void setCoorLineVisible(bool visible);

  void updatePosition(const glm::vec3& position);

  void moveCoor(const glm::vec3& position);

  void transformByMatrix(const glm::mat4& trans);

  void setModelMatrix(const glm::mat4& trans);

  void transformByMatrixInWorld(const glm::mat4& trans);

  void setCanBeAdsorded(bool is_can);

  bool getIsCanbeAdsorded();

  void setRenderAble(bool enable);
private:
  std::vector<GraphicItemBase*> line_vec_;
  GraphicItemSphere* base_point_item_ = nullptr;
  int parent_id_ = -1;//-1表示世界坐标系
  float scale_ = 1;
  bool is_mouse_created_ = false;
  bool is_can_be_adsorded_ = true;//是否可被吸附
};

