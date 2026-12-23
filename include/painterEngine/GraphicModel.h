#pragma once
#include "../common/commonDef.h"
#include <string>
#include "GraphicObject.h"
#include <map>
class GraphicModel : public GraphicObject
{
public:
  GraphicModel(display_utils::ModelType m_type);
  virtual ~GraphicModel();
  virtual void loadModel(const std::string file_path) = 0;
  display_utils::ModelType getModelType();
  virtual int roateObjectByAxis(float angle, display_utils::DirectionType axis_type,
                                bool is_rotation = true);
  virtual int roateObjectByAxis(float angle, const glm::vec3& axis, bool is_rotation = true);
  virtual void transformByMatrix(glm::mat4& transform);
  virtual void excuteModelAnimation(int time)=0;
  virtual void driveLinkNodesMove(std::map<std::string, float> name_angle_map)=0;
protected:
  display_utils::ModelType model_type_ = display_utils::ModelType::MODEL_NONE;
};

