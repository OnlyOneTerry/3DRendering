#pragma once
#include <iostream>
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "GraphicObject.h"

class GraphicItemBase;
class PainterScene;
class GraphicGrid : public GraphicObject
{
public:
  GraphicGrid() {};
  GraphicGrid(float width, float height, unsigned int row, unsigned int col,
              const glm::vec3& origin, const glm::vec4& color, int show_coordinate,
              display_utils::ItemType type = display_utils::ITEM_GRID_LINE);
  ~GraphicGrid();

  GraphicItemBase* initGridByPoints(float width, float height, unsigned int row, unsigned int col, glm::vec3 origin, glm::vec4 color,
                                    display_utils::ItemType type = display_utils::ITEM_GRID_LINE,
                                    int line_width = 1);
  void createLocalCoordinate(const glm::vec3& origin);

  std::vector<GraphicItemBase*>& getLineVec();
  void addLine(const glm::vec3& begin_point, const glm::vec3& end_point, const glm::vec3& origin,
               glm::vec4 color, int line_width = 1,
               display_utils::ItemType type = display_utils::ITEM_GRID_LINE);
  glm::mat4 getAxisXTransformMatrix(const float* normal);
  void transformByNormal(int id, const float* normal);
  void transformByAxisX(int id, const float* normal);
  glm::mat4 getNormalTransformMatrix(const float* normal);
  void transformByMatrix(const glm::mat4& transform);
  void transformByMatrixInWorld(const glm::mat4& transform);
  void setInitModelMatrix();
  void setHighLightState(bool is_highlight);
  void setIsSelected(bool is_selected);
  void setChildBelongId();
  int roateObjectByAxis(float angle, display_utils::DirectionType axis_type, bool is_rotation = true);
  int roateObjectByAxis(float angle, const glm::vec3& axis, bool is_rotation = true);
  void setVisible(bool visible);
  void setGridType(display_utils::GridType type);
  display_utils::GridType getGridType();
  int translate(const glm::vec3& offset);
  void setPose(display_utils::Posef& pose);
  void moveRef(glm::vec3& ref_pos);
  void rotateRef(glm::vec3& axis, float angle);
  void setTransparency(float transparency);
  void setItemColor(const glm::vec4& color);
  void setIsEnableSelected(bool is_enable_selected) override;
  void updateOrdinaryGridSize(float width, float height, int row, int col);
  void generateGridPoints(float width, float height, int row, int col, std::vector<float>& points);
  void adsordObj(const glm::mat4& transform);
  virtual   void updateHorizonGridSize(int num, int density) {};
protected:
  std::vector<GraphicItemBase*> line_vec_;
  display_utils::GridType grid_type_ = display_utils::GRID_ORDINARY;
  glm::mat4 normal_tranform_matrix_ = glm::mat4(1.0f);
  GraphicItemBase* ordinary_grid_line_ = nullptr;
};

