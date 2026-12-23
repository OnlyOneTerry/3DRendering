#pragma once
#include <iostream>
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "GraphicGrid.h"

class GraphicItemBase;
class PainterScene;

class GraphicHorizonGrid : public GraphicGrid
{
public:
  GraphicHorizonGrid(float width, float height, unsigned int row, unsigned int col,const glm::vec3& origin, const glm::vec4& color, int show_coordinate,
    display_utils::ItemType type = display_utils::ITEM_GRID_LINE);
  ~GraphicHorizonGrid();

  GraphicItemBase* initHorizonGridByPoints(float width, float height, unsigned int row,
    unsigned int col,
    glm::vec3 origin, glm::vec4 color,
    display_utils::ItemType type = display_utils::ITEM_GRID_LINE,
    int line_width = 1, int density = 1);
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
  void  setTransparency(float transparency);
  void setItemColor(const glm::vec4& color);
  void setIsEnableSelected(bool is_enable_selected) override;
  void updateHorizonGridSize(int num, float density);
  void updateBaseGridSize(float width, float height, float density);
  void updatesubsidiaryGridSize(float width, float height, float density);
  void generateHorizonGridPoints(float width, float height, float density, std::vector<float>& points);
  void setFeaturePoints(const std::vector<glm::vec3>& points);
  std::vector<glm::vec3>& getFeaturePoints();
  void updateFeaturePoints(float width ,float height,float density);
private:
  GraphicItemBase* base_grid_line_ = nullptr;
  GraphicItemBase* subsidiary_grid_line_ = nullptr;
  int horizon_grid_density_ = 1;
  int horizon_width_ = 200;
};