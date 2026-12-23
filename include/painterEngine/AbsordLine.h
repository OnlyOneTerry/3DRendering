#pragma once
#include "common/commonDef.h"
class GraphicItemLine;
class GraphicItemBase;

class AbsordLine
{
public:
  AbsordLine(const std::string& shader_path);
  ~AbsordLine();
  void update(const glm::vec3& start_point, const glm::vec3& end_point);
  void clear();
  GraphicItemBase* getAbsordLine();
  void setVisible(bool visible);
  void setId(int id);
  int getId();
private:
  GraphicItemLine* line_ = nullptr;
  std::string shader_base_dir_;
  int id_ = -1;
};

