#include "painterEngine/Operator3D.h"
#include "painterEngine/PainterScene.h"
#include "painterEngine/GraphicItemBase.h"
#include "painterEngine/GraphicItemSector.h"
#include "painterEngine/GraphicItemRing.h"
#include "painterEngine/GraphicItemText.h"
#include "painterEngine/GraphicItemSphere.h"
#include "painterEngine/GraphicItemLine.h"
#include "painterEngine/GraphicCreator.h"

Operator3D::Operator3D()
{

}

Operator3D::~Operator3D()
{

}

bool Operator3D::init(std::string stl_path)
{
  if (graphic_creator)
  {
#if 1
    GraphicItemBase* item = nullptr;
    int id = graphic_creator->addStl(stl_path.c_str(),item,false, 0.1);

    id_direction_map_.insert(std::make_pair(id, display_utils::DIRECTION_Y_AXIS));

    if (item)
    {
      item_map_.insert(std::make_pair(item, display_utils::DIRECTION_Y_AXIS));
      item->setType(display_utils::ITEM_3DOPERATOR_STL);
    }

    id = graphic_creator->addStl(stl_path.c_str(),item,false, 0.1);
    float axis_Z[3] = { 0.0f, 0.0f, 1.0f };
    scene_->rotateObject(id, axis_Z, -1.57);
    id_direction_map_.insert(std::make_pair(id, display_utils::DIRECTION_X_AXIS));

    if (item)
    {
      item_map_.insert(std::make_pair(item, display_utils::DIRECTION_X_AXIS));
      item->setType(display_utils::ITEM_3DOPERATOR_STL);
    }

    id = graphic_creator->addStl(stl_path.c_str(),item,false, 0.1);
    float aixs_X[3] = { 2.0f, 0.0f, 0.0f };
    scene_->rotateObject(id, aixs_X, 1.57);
    id_direction_map_.insert(std::make_pair(id, display_utils::DIRECTION_Z_AXIS));

    if (item)
    {
      item_map_.insert(std::make_pair(item, display_utils::DIRECTION_Z_AXIS));
      item->setType(display_utils::ITEM_3DOPERATOR_STL);
    }

#endif

    //创建圆球
    float color_sphere[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
    float center_sphere[3] = { 0.0f, 0.0f, 0.0f };

    id = graphic_creator->addSphere(center_sphere, 0.05, color_sphere,item);
    id_direction_map_.insert(std::make_pair(id, display_utils::DIRECTION_ORIGIN));

    if (item)
    {
      item_map_.insert(std::make_pair(item, display_utils::DIRECTION_ORIGIN));
      item->setType(display_utils::ITEM_3DOPERATOR_SPHERE);
    }

    //画面
#if 1
    float off_set = 0.2f;
    float  color_plane_1[4] = { 1.0f, 0.0f, 0.0f, 1.0f };
    float center_1[3] = { off_set, 0.0f, off_set };
    float normal_1[3] = { 0.0f, 1.0f, 0.0f };
    id = graphic_creator->addPlaneWithNormal(center_1, 0.1f, 0.1f, "", normal_1, color_plane_1,item);
    id_direction_map_.insert(std::make_pair(id, display_utils::DIRECTION_XOZ_PLANE));

    if (item)
    {
      item_map_.insert(std::make_pair(item, display_utils::DIRECTION_XOZ_PLANE));
      item->setType(display_utils::ITEM_3DOPERATOR_PLANE);
    }

    float color_plane_2[4] = { 0.0f, 1.0f, 0.0f, 1.0f };
    float center_2[3] = { off_set, off_set, 0.0f };
    float normal_2[3] = { 0.0f, 0.0f, 1.0f };
    id = graphic_creator->addPlaneWithNormal(center_2, 0.1f, 0.1f, "", normal_2, color_plane_2,item);
    id_direction_map_.insert(std::make_pair(id, display_utils::DIRECTION_XOY_PLANE));

    if (item)
    {
      item_map_.insert(std::make_pair(item, display_utils::DIRECTION_XOY_PLANE));
      item->setType(display_utils::ITEM_3DOPERATOR_PLANE);
    }

    float color_plane3[4] = { 0.0f, 0.0f, 1.0f, 1.0f };
    float center_3[3] = { 0.0f, off_set, off_set };
    float normal_3[3] = { 1.0f, 0.0f, 0.0f };
    id = graphic_creator->addPlaneWithNormal(center_3, 0.1f, 0.1f, "", normal_3, color_plane3,item);
    id_direction_map_.insert(std::make_pair(id, display_utils::DIRECTION_YOZ_PLANE));

    if (item)
    {
      item_map_.insert(std::make_pair(item, display_utils::DIRECTION_YOZ_PLANE));
      item->setType(display_utils::ITEM_3DOPERATOR_PLANE);
    }

#endif
    //画圆环
    float ring_color_1[4] = { 1.0f, 0.0f, 0.0f, 1.0f };
    float ring_center_1[3] = { 0.0f, 0.0f, 0.0f };
    float ring_normal[3] = { 0.0f, 1.0f, 0.0f };
    id = graphic_creator->addRingWithNormal(ring_center_1, 0.8, 90, ring_normal, ring_color_1,item);
    id_direction_map_.insert(std::make_pair(id, display_utils::DIRECTION_RING_Y));

    if (item)
    {
      item_map_.insert(std::make_pair(item, display_utils::DIRECTION_RING_Y));
      item->setType(display_utils::ITEM_3DOPERATOR_RING);
    }

    float ring_color_2[4] = { 0.0f, 1.0f, 0.0f, 1.0f };
    float ring_center_2[3] = { 0.0f, 0.0f, 0.0f };
    float ring_normal_2[3] = { 0.0f, 0.0f, 1.0f };
    id = graphic_creator->addRingWithNormal(ring_center_2, 0.8, 90, ring_normal_2, ring_color_2,item);
    id_direction_map_.insert(std::make_pair(id, display_utils::DIRECTION_RING_Z));

    if (item)
    {
      item_map_.insert(std::make_pair(item, display_utils::DIRECTION_RING_Z));
      item->setType(display_utils::ITEM_3DOPERATOR_RING);
    }

    float ring_color_3[4] = { 0.0f, 0.0f, 1.0f, 1.0f };
    float ring_center3[3] = { 0.0f, 0.0f, 0.0f };
    float ring_norma_3[3] = { 1.0f, 0.0f, 0.0f };
    id = graphic_creator->addRingWithNormal(ring_center3, 0.8, 90, ring_norma_3, ring_color_3,item);
    id_direction_map_.insert(std::make_pair(id, display_utils::DIRECTION_RING_X));

    if (item)
    {
      item_map_.insert(std::make_pair(item, display_utils::DIRECTION_RING_X));
      item->setType(display_utils::ITEM_3DOPERATOR_RING);
    }

    //画扇面
    float sector_center[3] = { 0.0f, 0.0f, 0.0f };
    float sector_normal[3] = { 0.0f, 0.0f, 1.0f };
    float sector_color[4] = { 0.0f, 1.0f, 0.0f, 0.4f };
    id = graphic_creator->addSectorWithNormal(sector_center, 0.8, 30, 0.0, sector_normal, sector_color,item);
    id_direction_map_.insert(std::make_pair(id, display_utils::DIRECTION_SECTOR_Z));
    sector_z_ = dynamic_cast<GraphicItemSector*>(scene_->searchItemById(id));

    if (item)
    {
      item_map_.insert(std::make_pair(item, display_utils::DIRECTION_SECTOR_Z));
      item->setType(display_utils::ITEM_3DOPERATOR_SECTOR);
      item->setItemColor({ 0.0,1.0,0.0 });
    }

    float sector_center_2[3] = { 0.0f, 0.0f, 0.0f };
    float sector_normal_2[3] = { 0.0f, 1.0f, 0.0f };
    float sector_color_2[4] = { 1.0f, 0.0f, 0.0f, 0.4f };
    id = graphic_creator->addSectorWithNormal(sector_center_2, 0.8, 30, 0.0, sector_normal_2, sector_color_2,item);
    id_direction_map_.insert(std::make_pair(id, display_utils::DIRECTION_SECTOR_Y));
    sector_y_ = dynamic_cast<GraphicItemSector*>(scene_->searchItemById(id));

    if (item)
    {
      item_map_.insert(std::make_pair(item, display_utils::DIRECTION_SECTOR_Y));
      item->setType(display_utils::ITEM_3DOPERATOR_SECTOR);
      item->setItemColor({ 1.0,0.0,0.0 });
    }

    float sector_center_3[3] = { 0.0f, 0.0f, 0.0f };
    float sector_normal_3[3] = { 1.0f, 0.0f, 0.0f };
    float sector_color_3[4] = { 0.0f, 0.0f, 1.0f, 0.4f };
    id = graphic_creator->addSectorWithNormal(sector_center_3, 0.8, 30, 0.0, sector_normal_3, sector_color_3,item);
    id_direction_map_.insert(std::make_pair(id, display_utils::DIRECTION_SECTOR_X));
    sector_x_ = dynamic_cast<GraphicItemSector*>(scene_->searchItemById(id));

    if (item)
    {
      item_map_.insert(std::make_pair(item, display_utils::DIRECTION_SECTOR_X));
      item->setType(display_utils::ITEM_3DOPERATOR_SECTOR);
      item->setItemColor({ 0.0,0.0,1.0 });
    }

    float txt_color[4] = { 1.0,1.0,1.0,1.0 };
    id = graphic_creator->addText("+10°", 3, 500, 500, 0.5, txt_color,item);
    operator_text_ = dynamic_cast<GraphicItemText*>(scene_->searchItemById(id));
    if (operator_text_)
    {
      operator_text_->setType(display_utils::ITEM_3DOPERATOR_TEXT);
    }

    float indicator_start_color[4] = { 0.0f, 1.0f, 0.0f, 0.3f };
    float indicator_line_color[4] = { 0.0f, 1.0f, 1.0f, 0.3f };
    float indicator_move_center[3] = { 0.0f, 0.0f, 0.0f };

    id = graphic_creator->addSphere(indicator_move_center, 0.05, indicator_start_color,item);
    indicator_move_origin_ = dynamic_cast<GraphicItemSphere*>(scene_->searchItemById(id));
    float vertice_data[3] = { 0.0,0.0,0.0 };

    id = graphic_creator->addPolyline(vertice_data, 1 * 3, indicator_line_color, 0, 3,item);
    indicator_move_line_ = dynamic_cast<GraphicItemLine*>(scene_->searchItemById(id));
    indicator_move_line_->setIsDotted(true);
    return true;
  }

  return false;
}

void Operator3D::setPainterScene(PainterScene* scene)
{
  scene_ = scene;
}

void Operator3D::setGraphicCreator(GraphicCreator* creator)
{
  graphic_creator = creator;
}

void Operator3D::updatePosition(glm::vec3& pos, display_utils::DirectionType type)
{
  if (scene_)
  {

    std::map<int, display_utils::DirectionType>::iterator iter = id_direction_map_.begin();

    for (; iter != id_direction_map_.end(); iter++)
    {
      switch (type)
      {
      case display_utils::DIRECTION_X_AXIS:
        scene_->moveObjectXYZ(iter->first, pos.x, 0, 0);
        break;

      case display_utils::DIRECTION_Y_AXIS:
        scene_->moveObjectXYZ(iter->first, 0, pos.y, 0);
        break;

      case display_utils::DIRECTION_Z_AXIS:
        scene_->moveObjectXYZ(iter->first, 0, 0, pos.z);
        break;

      case display_utils::DIRECTION_XOZ_PLANE:
        scene_->moveObjectXYZ(iter->first, pos.x, 0, pos.z);
        break;

      case display_utils::DIRECTION_XOY_PLANE:
        scene_->moveObjectXYZ(iter->first, pos.x, pos.y, 0);
        break;

      case display_utils::DIRECTION_YOZ_PLANE:
        scene_->moveObjectXYZ(iter->first, 0, pos.y, pos.z);
        break;

      case display_utils::DIRECTION_ORIGIN:
        scene_->moveObjectXYZ(iter->first, pos.x, pos.y, pos.z);
        break;

      default:
        break;
      }
    }

    //更新操作器坐标位置，以原点作为操作器的空间坐标
    switch (type)
    {
    case display_utils::DIRECTION_X_AXIS:
      position_ += glm::vec3(pos.x, 0, 0);
      break;

    case display_utils::DIRECTION_Y_AXIS:
      position_ += glm::vec3(0, pos.y, 0);
      break;

    case display_utils::DIRECTION_Z_AXIS:
      position_ += glm::vec3(0, 0, pos.z);
      break;

    case display_utils::DIRECTION_XOZ_PLANE:
      position_ += glm::vec3(pos.x, 0, pos.z);
      break;

    case display_utils::DIRECTION_XOY_PLANE:
      position_ += glm::vec3(pos.x, pos.y, 0);
      break;

    case display_utils::DIRECTION_YOZ_PLANE:
      position_ += glm::vec3(0.0f, pos.y, pos.z);
      break;

    case display_utils::DIRECTION_ORIGIN:
      position_ += pos;
      break;

    default:
      break;
    }

  }

  if (indicator_move_line_)
  {
    std::vector<float> vertex_data;
    vertex_data.push_back(move_start_point_.x);
    vertex_data.push_back(move_start_point_.y);
    vertex_data.push_back(move_start_point_.z);
    vertex_data.push_back(position_.x);
    vertex_data.push_back(position_.y);
    vertex_data.push_back(position_.z);
    indicator_move_line_->update(vertex_data.data(), vertex_data.size());
  }

  if (indicator_move_origin_&&mode_==display_utils::Operator3dMode::OPERATOR_MOVE)
  {
    indicator_move_origin_->setVisible(true);
  }
}

void Operator3D::updateRotation(glm::vec3& pos, display_utils::DirectionType type)
{
  delta_pos_ += pos;

  switch (type)
  {
  case display_utils::DIRECTION_RING_X:
    if (sector_x_)
    {
      if (scene_ && scene_->getViewIndex() == 3)
      {
        sector_x_->updateAngle(delta_pos_.x * 10);
      }
      else
      {
        sector_x_->updateAngle(delta_pos_.z * 10);
      }
    }
    break;

  case display_utils::DIRECTION_RING_Y:
    if (sector_y_)
    {
      if (scene_ && scene_->getViewIndex() == 3)
      {
        sector_y_->updateAngle(delta_pos_.y * 10);

      }
      else
      {
        sector_y_->updateAngle(delta_pos_.z * 10);
      }
    }
    break;

  case display_utils::DIRECTION_RING_Z:
    if (sector_z_)
    {
      if (scene_ && scene_->getViewIndex() == 3)
      {
        sector_z_->updateAngle(delta_pos_.z * 10 * 2);

      }
      else
      {
        sector_z_->updateAngle(delta_pos_.y * 10);
      }
    }
    break;
  }

  if (operator_text_)
  {
    operator_text_->setVisible(true);
  }
}

void Operator3D::updateTextPosition(glm::vec2& pos)
{
  if (operator_text_)
  {
    operator_text_->setOriginPos(pos.x + 20, pos.y - 40);
  }
}

void Operator3D::updateMoveIndicator()
{
  setMoveStartPoint(position_);
  if (indicator_move_line_)
  {
    std::vector<float> vertex_data;
    vertex_data.push_back(move_start_point_.x);
    vertex_data.push_back(move_start_point_.y);
    vertex_data.push_back(move_start_point_.z);
    indicator_move_line_->update(vertex_data.data(), vertex_data.size());
  }

  if (indicator_move_origin_)
  {
    indicator_move_origin_->setVisible(false);
  }
}

void Operator3D::setVisible(bool visible)
{
  if (visible)
  {
    switchMode(mode_);
  }
  else
  {
    std::map<GraphicItemBase*, display_utils::DirectionType>::iterator iter = item_map_.begin();

    for (; iter != item_map_.end(); iter++)
    {
      iter->first->setVisible(false);
    }
    if (operator_text_)
    {
      operator_text_->setVisible(false);
    }

    if (indicator_move_origin_)
    {
      indicator_move_origin_->setVisible(false);
    }
  }

  visibility_ = visible;
  //如果操作器当前模式无,隐藏
  if (mode_ == display_utils::OPERATOR_NONE ||
    mode_ == display_utils::OPERATOR_SCALE)
  {
    std::map<GraphicItemBase*, display_utils::DirectionType>::iterator iter = item_map_.begin();

    for (; iter != item_map_.end(); iter++)
    {
      iter->first->setVisible(false);
    }
    visibility_ = false;
    if (operator_text_)
    {
      operator_text_->setVisible(false);
    }

    if (indicator_move_origin_)
    {
      indicator_move_origin_->setVisible(false);
    }
  }
}

bool Operator3D::getVisibility()
{
  return visibility_;
}

bool Operator3D::isPartofOperator(int id, display_utils::DirectionType& type)
{
  type = display_utils::DIRECTION_NONE;
  std::map<int, display_utils::DirectionType>::iterator iter = id_direction_map_.begin();

  for (; iter != id_direction_map_.end(); iter++)
  {
    if (iter->first == id)
    {
      type = iter->second;
      return true;
    }
  }

  if (operator_text_->getId() == id)
  {
    return true;
  }

  if (indicator_move_line_->getId() == id)
  {
    return true;
  }

  if (indicator_move_origin_->getId() == id)
  {
    return true;
  }

  return false;
}

bool Operator3D::isPartofOperator(int id)
{
  std::map<int, display_utils::DirectionType>::iterator iter = id_direction_map_.begin();

  for (; iter != id_direction_map_.end(); iter++)
  {
    if (iter->first == id)
    {
      return true;
    }
  }

  if (operator_text_->getId() == id)
  {
    return true;
  }

  if (indicator_move_line_->getId() == id)
  {
    return true;
  }

  if (indicator_move_origin_->getId() == id)
  {
    return true;
  }

  return false;
}

bool Operator3D::isPartofOperator(GraphicItemBase* item)
{
  if (!item)return false;
  if (item->getType() == display_utils::ITEM_3DOPERATOR_STL ||
    item->getType() == display_utils::ITEM_3DOPERATOR_RING ||
    item->getType() == display_utils::ITEM_3DOPERATOR_SECTOR ||
    item->getType() == display_utils::ITEM_3DOPERATOR_SPHERE ||
    item->getType() == display_utils::ITEM_3DOPERATOR_TEXT ||
    item->getType() == display_utils::ITEM_3DOPERATOR_PLANE)
  {
    return true;
  }

  if (item == indicator_move_origin_ ||
    item == indicator_move_line_ ||
    item == operator_text_)
  {
    return true;
  }

  return false;
}

glm::vec3 Operator3D::getPosition()
{
  return position_;
}

void Operator3D::setPosition(glm::vec3& pos)
{
  position_ = pos;
}

void Operator3D::setScale(float scale)
{
  std::map<int, display_utils::DirectionType>::iterator iter = id_direction_map_.begin();

  for (; iter != id_direction_map_.end(); iter++)
  {
    float scale_axis[3] = { scale, scale, scale };
    scene_->scaleObject(iter->first, scale_axis);
  }

  off_set_ *= scale;
  std::map<GraphicItemBase*, display_utils::DirectionType>::iterator item_map_iter = item_map_.begin();
  for (; item_map_iter != item_map_.end(); item_map_iter++)
  {
    glm::vec3 position = item_map_iter->first->getItemPosition();
    glm::mat4 back_to_origin = glm::translate(glm::mat4(1.0f), -position);
    glm::vec3 off_pos = { 0.0 ,0.0, 0.0 };
    glm::mat4 trans = glm::mat4(1.0f);
    glm::mat4 modeMatrix = glm::mat4(1.0f);

    switch (item_map_iter->second)
    {
    case DIRECTION_XOZ_PLANE:
      off_pos = { off_set_ ,0.0, off_set_ };
      break;
    case DIRECTION_XOY_PLANE:
      off_pos = { off_set_ , off_set_ , 0.0 };
      break;
    case DIRECTION_YOZ_PLANE:
      off_pos = { 0.0, off_set_ , off_set_ };
      break;
    default:
      break;
    }

    off_pos += position_;
    trans = glm::translate(glm::mat4(1.0f), off_pos);
    modeMatrix = trans * back_to_origin * item_map_iter->first->getModelMatrix();
    item_map_iter->first->setModelmatrix(modeMatrix);
  }
}

void Operator3D::reset()
{
  if (sector_x_)
  {
    sector_x_->updateAngle(0);
  }

  if (sector_y_)
  {
    sector_y_->updateAngle(0);
  }

  if (sector_z_)
  {
    sector_z_->updateAngle(0);
  }

  delta_pos_ = { 0.0f, 0.0f, 0.0f };

  if (operator_text_)
  {
    operator_text_->setVisible(false);
  }

  if (indicator_move_origin_)
  {
    indicator_move_origin_->setVisible(false);
  }

  resetDistance();

  updateMoveIndicator();
}

void Operator3D::switchMode(display_utils::Operator3dMode mode)
{
  mode_ = mode;

  switch (mode)
  {
  case OPERATOR_MOVE:
    moveMode();
    break;

  case OPERATOR_SCALE:
    scaleMode();
    break;

  case OPERATOR_ROTATION:
    rotateMode();
    break;
  case OPERATOR_NONE:

    break;
  default:
    break;
  }
}

float Operator3D::getRotateAngle(display_utils::DirectionType type)
{
  switch (type)
  {
  case display_utils::DIRECTION_SECTOR_X:
    if (sector_x_)
    {
      return sector_x_->getCurrentAngle();
    }

    break;

  case display_utils::DIRECTION_SECTOR_Y:
    if (sector_y_)
    {
      return sector_y_->getCurrentAngle();
    }

    break;

  case display_utils::DIRECTION_SECTOR_Z:
    if (sector_z_)
    {
      return sector_z_->getCurrentAngle();
    }

    break;

  default:
    break;
  }

  return 0.0f;
}

void Operator3D::followedBy3DOperator(int id, const glm::vec3& off_position, display_utils::DirectionType type)
{
  if (!scene_)
  {
    LOG_RPENGINE_ERROR("scene_ is null");
    return;
  }
  glm::vec3 move_pos = { 0.0f, 0.0f, 0.0f };
  //更新操作器坐标位置，以原点作为操作器的空间坐标
  bool is_move = false;

  switch (type)
  {
  case display_utils::DIRECTION_X_AXIS:
    move_pos += glm::vec3(off_position.x, 0, 0);
    is_move = true;
    break;

  case display_utils::DIRECTION_Y_AXIS:
    move_pos += glm::vec3(0, off_position.y, 0);
    is_move = true;
    break;

  case display_utils::DIRECTION_Z_AXIS:
    move_pos += glm::vec3(0, 0, off_position.z);
    is_move = true;
    break;

  case display_utils::DIRECTION_XOZ_PLANE:
    move_pos += glm::vec3(off_position.x, 0, off_position.z);
    is_move = true;
    break;

  case display_utils::DIRECTION_XOY_PLANE:
    move_pos += glm::vec3(off_position.x, off_position.y, 0);
    is_move = true;
    break;

  case display_utils::DIRECTION_YOZ_PLANE:
    move_pos += glm::vec3(0.0f, off_position.y, off_position.z);
    is_move = true;
    break;

  case display_utils::DIRECTION_ORIGIN:
    move_pos += off_position;
    is_move = true;
    break;

  default:
    break;
  }

  if (is_move)
  {
    float move_pos_vec[3] = { move_pos.x, move_pos.y, move_pos.z };
    scene_->moveObject(getFollowedItemId(), move_pos_vec);
    return;
  }

  float rotate_angle = 0.0f;
  //旋转物体
  switch (type)
  {
  case display_utils::DIRECTION_RING_X:
  {

    if (scene_->getViewIndex() == 3)
    {
      rotate_angle = -off_position.x * 10;

      if (-delta_pos_.x * 10 >= 2 * PI)
      {
        rotate_angle = 2 * PI;
      }
      else if (-delta_pos_.x * 10 <= -2 * PI)
      {
        rotate_angle = -2 * PI;
      }

    }
    else
    {
      rotate_angle = -off_position.z * 10;

      if (-delta_pos_.z * 10 >= 2 * PI)
      {
        rotate_angle = 2 * PI;
      }
      else if (-delta_pos_.z * 10 <= -2 * PI)
      {
        rotate_angle = -2 * PI;
      }
    }

    float axis[3] = { 1.0f, 0.0f, 0.0f };
    scene_->rotateObject(getFollowedItemId(), axis, rotate_angle);

    //std::cout << "------rotate object---x--" << rotate_angle <<"index :"<<scene_->getViewIndex()<< std::endl;
    one_press_rotated_angle_ += rotate_angle;

    if (one_press_rotated_angle_ >= 2 * PI)
    {
      one_press_rotated_angle_ = 2 * PI;
    }
    else if (one_press_rotated_angle_ <= -2 * PI)
    {
      one_press_rotated_angle_ = -2 * PI;
    }

    std::string angle = std::to_string(one_press_rotated_angle_ / 3.14159 * 180).substr(0, 6) + "°";
    operator_text_->setAscIIText(angle);
    break;
  }

  case display_utils::DIRECTION_RING_Y:
  {
    if (scene_->getViewIndex() == 3)
    {
      rotate_angle = -off_position.y * 10;

      if (-delta_pos_.y * 10 >= 2 * PI)
      {
        rotate_angle = 2 * PI;
      }
      else if (-delta_pos_.y * 10 < -2 * PI)
      {
        rotate_angle = -2 * PI;
      }
    }
    else
    {
      rotate_angle = -off_position.z * 10;

      if (-delta_pos_.z * 10 >= 2 * PI)
      {
        rotate_angle = 2 * PI;
      }
      else if (-delta_pos_.z * 10 <= -2 * PI)
      {
        rotate_angle = -2 * PI;
      }
    }

    float axis[3] = { 0.0f, 1.0f, 0.0f };
    scene_->rotateObject(getFollowedItemId(), axis, rotate_angle);

    one_press_rotated_angle_ += rotate_angle;

    if (one_press_rotated_angle_ >= 2 * PI)
    {
      one_press_rotated_angle_ = 2 * PI;
    }
    else if (one_press_rotated_angle_ <= -2 * PI)
    {
      one_press_rotated_angle_ = -2 * PI;
    }
    std::string angle = std::to_string(one_press_rotated_angle_ / 3.14159 * 180).substr(0, 6) + "°";
    operator_text_->setAscIIText(angle);
    break;
  }

  case display_utils::DIRECTION_RING_Z:
  {
    if (scene_->getViewIndex() == 3)
    {
      rotate_angle = -off_position.z * 20;

      if (-delta_pos_.z * 20 >= 2 * PI)
      {
        rotate_angle = 2 * PI;
      }
      else if (-delta_pos_.z * 20 < -2 * PI)
      {
        rotate_angle = -2 * PI;
      }

    }
    else
    {
      rotate_angle = -off_position.y * 10;

      if (-delta_pos_.y * 10 >= 2 * PI)
      {
        rotate_angle = 2 * PI;
      }
      else if (-delta_pos_.y * 10 < -2 * PI)
      {
        rotate_angle = -2 * PI;
      }
    }
    float axis[3] = { 0.0f, 0.0f, 1.0f };
    scene_->rotateObject(getFollowedItemId(), axis, rotate_angle);

    one_press_rotated_angle_ += rotate_angle;

    //std::cout << "------rotate object--z---" << rotate_angle << scene_->getViewIndex() << std::endl;
    if (one_press_rotated_angle_ >= 2 * PI)
    {
      one_press_rotated_angle_ = 2 * PI;
    }
    else if (one_press_rotated_angle_ <= -2 * PI)
    {
      one_press_rotated_angle_ = -2 * PI;
    }
    std::string angle = std::to_string(one_press_rotated_angle_ / 3.14159 * 180).substr(0, 6) + "°";
    operator_text_->setAscIIText(angle);
    break;
  }

  default:
    break;
  }
}

float Operator3D::getOnePressRoateAngle()
{
  return one_press_rotated_angle_;
}

void Operator3D::setOnePressRoateAngle(float angle)
{
  one_press_rotated_angle_ = angle;
}

void Operator3D::setWindowSize(int width, int height)
{
  if (operator_text_)
  {
    operator_text_->setWindowSize(width, height);
  }
}

void Operator3D::setDistanceText(const glm::vec3& off_set)
{
  distance_sum_.x += off_set.x;
  distance_sum_.y += off_set.y;
  distance_sum_.z += off_set.z;
  float distance = sqrt(distance_sum_.x * distance_sum_.x + distance_sum_.y * distance_sum_.y + distance_sum_.z * distance_sum_.z);
  std::string dis = std::to_string(distance).substr(0, 6);
  operator_text_->setAscIIText(dis);
}

void Operator3D::resetDistance()
{
  distance_sum_.x = 0;
  distance_sum_.y = 0;
  distance_sum_.z = 0;
}

void Operator3D::setMoveStartPoint(const glm::vec3& start)
{
  glm::vec3 off_set = start - move_start_point_;
  move_start_point_ = start;

  if (indicator_move_origin_)
  {
    glm::mat4 trans = glm::translate(glm::mat4(1.0f), off_set);
    indicator_move_origin_->setModelmatrix(trans * indicator_move_origin_->getModelMatrix());
  }
}

void Operator3D::moveMode()
{
  std::map<GraphicItemBase*, display_utils::DirectionType>::iterator iter = item_map_.begin();

  for (; iter != item_map_.end(); iter++)
  {
    if (iter->second == DIRECTION_X_AXIS ||
      iter->second == DIRECTION_Y_AXIS ||
      iter->second == DIRECTION_Z_AXIS ||
      iter->second == DIRECTION_XOZ_PLANE ||
      iter->second == DIRECTION_XOY_PLANE ||
      iter->second == DIRECTION_YOZ_PLANE ||
      iter->second == DIRECTION_ORIGIN
      )
    {
      iter->first->setVisible(true);
    }
    else
    {
      iter->first->setVisible(false);
    }
  }
}

void Operator3D::scaleMode()
{

}

void Operator3D::rotateMode()
{
  std::map<GraphicItemBase*, display_utils::DirectionType>::iterator iter = item_map_.begin();

  for (; iter != item_map_.end(); iter++)
  {
    if (iter->second == DIRECTION_RING_X ||
      iter->second == DIRECTION_RING_Y ||
      iter->second == DIRECTION_RING_Z ||
      iter->second == DIRECTION_SECTOR_X ||
      iter->second == DIRECTION_SECTOR_Y ||
      iter->second == DIRECTION_SECTOR_Z
      )
    {
      iter->first->setVisible(true);
    }
    else
    {
      iter->first->setVisible(false);
    }
  }

  if (indicator_move_origin_)
  {
    indicator_move_origin_->setVisible(false);
  }
}

