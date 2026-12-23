#pragma once
#include "GraphicObject.h"

class GraphicItemSphere;
class GraphicItemLine;
class GraphicItemText;
class GraphicItemBase;
class MeasureLengthTool: public GraphicObject
{
public:
  MeasureLengthTool(const glm::vec3& start_point, const std::string& shader_path);
  ~MeasureLengthTool();
  void updateLine(const glm::vec3& cursor_point, const int screen_x,
                  const int screen_y); //鼠标移动时执行
  void addNodePoint(const glm::vec3& node_point);//鼠标点击时执行
  void clear();
  std::vector<GraphicItemBase*> getComponentItems();
  GraphicItemSphere* getNewAddNodePointItem();
  void setIsFinished(bool finished);
  void setWindowSize(int width,int height);
private:
  std::vector<GraphicItemSphere*>  node_point_vec_;
  GraphicItemSphere* new_add_sphere_item_ = nullptr;
  GraphicItemLine* line_ = nullptr;
  GraphicItemText* length_text_ = nullptr;
  float length_ = 0.0;
  std::string shader_base_dir_ ;
  bool is_finished_ = false;
};

