#pragma once
#include <vector>
#include <glm/glm.hpp>
#include <map>
#include "common/commonDef.h"

class PainterScene;
class GraphicItemSector;
class GraphicItemRing;
class GraphicItemBase;
class GraphicItemText;
class GraphicItemSphere;
class GraphicItemLine;
class GraphicCreator;
class Operator3D
{
public:
  Operator3D();
  ~Operator3D();
  bool init(std::string stl_path);
  void setPainterScene(PainterScene* scene);
  void setGraphicCreator(GraphicCreator* creator);
  void updatePosition(glm::vec3& pos, display_utils::DirectionType type);
  void updateRotation(glm::vec3& pos, display_utils::DirectionType type);
  void updateTextPosition(glm::vec2& pos);
  void updateMoveIndicator();
  void setVisible(bool visible);
  bool getVisibility();
  bool isPartofOperator(int id, display_utils::DirectionType& type);
  bool isPartofOperator(int id);
  bool isPartofOperator(GraphicItemBase* item);
  glm::vec3 getPosition();
  void setPosition(glm::vec3& pos);
  void setFollowedItemId(int id)
  {
    followed_id_ = id;
  }
  int  getFollowedItemId()
  {
    return followed_id_;
  }
  void setScale(float scale);
  void reset();
  void switchMode(display_utils::Operator3dMode mode);
  float getRotateAngle(display_utils::DirectionType type);
  display_utils::Operator3dMode getMode() 
  {
    return mode_;
  }
  void followedBy3DOperator(int id, const glm::vec3& off_position, display_utils::DirectionType type);
  float getOnePressRoateAngle();
  void  setOnePressRoateAngle(float angle);
  void setWindowSize(int width, int height);
  void setDistanceText(const glm::vec3& off_set);
  void resetDistance();
  void setMoveStartPoint(const glm::vec3& start);
private:
  void moveMode();
  void scaleMode();
  void rotateMode();
private:
  std::map<int, display_utils::DirectionType> id_direction_map_;
  PainterScene* scene_ = nullptr;
  GraphicCreator* graphic_creator = nullptr;
  glm::vec3 position_ = { 0.0f, 0.0f, 0.0f };
  int followed_id_ = -100;//被跟随的对象id
  GraphicItemSector* sector_x_ = nullptr;
  GraphicItemSector* sector_y_ = nullptr;
  GraphicItemSector* sector_z_ = nullptr;
  GraphicItemSphere* indicator_move_origin_ = nullptr;
  GraphicItemLine* indicator_move_line_ = nullptr;
  std::map<GraphicItemBase*, display_utils::DirectionType> item_map_;//3D操作器相关组件

  display_utils::Operator3dMode mode_ = display_utils::OPERATOR_NONE;
  glm::vec3 delta_pos_ = { 0.0f, 0.0f, 0.0f }; //
  bool visibility_ = false;
  float one_press_rotated_angle_ = 0.0f;
  float off_set_ = 0.2f;
  GraphicItemText* operator_text_ = nullptr;
  glm::vec3 distance_sum_ = { 0,0,0 };
  glm::vec3 move_start_point_ = { 0,0,0 };
};