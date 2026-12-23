#include "painterEngine/Coordinate.h"
#include "painterEngine/PainterScene.h"
#include "painterEngine/GraphicCreator.h"
#include "painterEngine/GraphicItemText.h"

Coordinate::Coordinate()
{
}

Coordinate::~Coordinate()
{
}

void Coordinate::initCoordinate()
{
  createCoordinateSystem();
  createLeftAxis();
  createRightAxis();
  createTopAxis();
  createBackAxis();
  createFrontAxis();
  createBottomAxis();
  setAxisVisible(ViewType::VIEW_PERSPECTIVE);
}

void Coordinate::createCoordinateSystem()
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");
  CHECK_NULL(scene_, "scene_##");
  // 使用NDC坐标绘制
  //x
  auto x_axis_id = graphic_creator_->addLine(glm::vec3(0, 0, 0), glm::vec3(0.06f, 0, 0), glm::vec4(1.0f, 0.0f,
    0.0f, 1.0f), display_utils::ITEM_COOR_LINE_CORNER);
  scene_->moveObject(x_axis_id, glm::vec3(-0.9, -0.9, 0));
  axis_name_item_map_.insert(std::make_pair(scene_->searchItemById(x_axis_id),
    ViewType::VIEW_PERSPECTIVE));
  x_ = scene_->searchItemById(x_axis_id);
  //y
  auto y_axis_id = graphic_creator_->addLine(glm::vec3(0, 0, 0), glm::vec3(0, 0, -0.06), glm::vec4(0.0f, 1.0f,
    0.0f, 1.0f), display_utils::ITEM_COOR_LINE_CORNER);
  scene_->moveObject(y_axis_id, glm::vec3(-0.9, -0.9, 0));
  y_ = scene_->searchItemById(y_axis_id);
  axis_name_item_map_.insert(std::make_pair(scene_->searchItemById(y_axis_id),
    ViewType::VIEW_PERSPECTIVE));

  //z
  auto z_axis_id = graphic_creator_->addLine(glm::vec3(0, 0, 0), glm::vec3(0, 0.1, 0.0), glm::vec4(0.0f, 0.0f,
    1.0f, 1.0f), display_utils::ITEM_COOR_LINE_CORNER);
  scene_->moveObject(z_axis_id, glm::vec3(-0.9f, -0.9, 0));
  z_ = scene_->searchItemById(z_axis_id);
  axis_name_item_map_.insert(std::make_pair(scene_->searchItemById(z_axis_id),
    ViewType::VIEW_PERSPECTIVE));

  std::string x_tag = "x";
  std::string y_tag = "y";
  std::string z_tag = "z";
  GraphicItemBase* item = nullptr;
  createAxisText(x_tag, 0, 0, 0.5, glm::vec4(1.0, 0.0, 0.0, 1.0), item);
  x_txt_ = dynamic_cast<GraphicItemText*>(item);

  createAxisText(y_tag, 0, 0, 0.5, glm::vec4(0.0, 1.0, 0.0, 1.0), item);
  y_txt_ = dynamic_cast<GraphicItemText*>(item);

  createAxisText(z_tag, 0, 0, 0.5, glm::vec4(0.0, 0.0, 1.0, 1.0), item);
  z_txt_ = dynamic_cast<GraphicItemText*>(item);

  axis_name_item_map_.insert(std::make_pair(x_txt_, ViewType::VIEW_PERSPECTIVE));
  axis_name_item_map_.insert(std::make_pair(y_txt_, ViewType::VIEW_PERSPECTIVE));
  axis_name_item_map_.insert(std::make_pair(z_txt_, ViewType::VIEW_PERSPECTIVE));
}

void Coordinate::createLeftAxis()
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");
  CHECK_NULL(scene_, "scene_##");
  GraphicItemBase* z_axis = nullptr;
  auto id = graphic_creator_->addLine(glm::vec3(0, 0, 0), glm::vec3(0.1f, 0, 0), glm::vec4(0.0f, 0.0f,
    1.0f, 1.0f), display_utils::ITEM_COOR_LINE_CORNER);
  scene_->moveObject(id, glm::vec3(-0.9, -0.9, 0));
  z_axis = scene_->searchItemById(id);
  axis_name_item_map_.insert(std::make_pair(z_axis,ViewType::VIEW_LEFT));
  GraphicItemBase* y_axis = nullptr;
    id = graphic_creator_->addLine(glm::vec3(0, 0, 0), glm::vec3(0, 0.1, 0), glm::vec4(0.0f, 1.0f,
    0.0f, 1.0f), display_utils::ITEM_COOR_LINE_CORNER);
  y_axis = scene_->searchItemById(id);
  scene_->moveObject(id, glm::vec3(-0.9, -0.9, 0));

  axis_name_item_map_.insert(std::make_pair(y_axis,ViewType::VIEW_LEFT));

  std::string y_tag = "y";
  std::string z_tag = "z";
  GraphicItemBase* txt = nullptr;

  createAxisText(y_tag, 0, 0, 0.5, glm::vec4(0.0, 1.0, 0.0, 1.0), txt);
  axis_name_item_map_.insert(std::make_pair(txt,ViewType::VIEW_LEFT));
  updateAxisText(y_axis, dynamic_cast<GraphicItemText*>(txt));

  createAxisText(z_tag, 0, 0, 0.5, glm::vec4(0.0, 0.0, 1.0, 1.0), txt);
  axis_name_item_map_.insert(std::make_pair(txt,ViewType::VIEW_LEFT));
  updateAxisText(z_axis, dynamic_cast<GraphicItemText*>(txt));

}

void Coordinate::createRightAxis()
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");
  CHECK_NULL(scene_, "scene_##");
  auto id = graphic_creator_->addLine(glm::vec3(0, 0, 0), glm::vec3(0, 0.1, 0), glm::vec4(0.0f, 0.0f,
    1.0f, 1.0f), display_utils::ITEM_COOR_LINE_CORNER);
  scene_->moveObject(id, glm::vec3(-0.9, -0.9, 0));
  GraphicItemBase*  z_axis = scene_->searchItemById(id);
  axis_name_item_map_.insert(std::make_pair(z_axis,ViewType::VIEW_RIGHT));

  id = graphic_creator_->addLine(glm::vec3(0, 0, 0), glm::vec3(0.06f, 0.0, 0), glm::vec4(0.0f,
    1.0f, 0.0f, 1.0f), display_utils::ITEM_COOR_LINE_CORNER);
  scene_->moveObject(id, glm::vec3(-0.9, -0.9, 0));
  GraphicItemBase* y_axis = scene_->searchItemById(id);
  axis_name_item_map_.insert(std::make_pair(y_axis,ViewType::VIEW_RIGHT));

  std::string y_tag = "y";
  std::string z_tag = "z";
  GraphicItemBase* txt = nullptr;

  createAxisText(y_tag, 0, 0, 0.5, glm::vec4(0.0, 1.0, 0.0, 1.0), txt);
  axis_name_item_map_.insert(std::make_pair(txt, ViewType::VIEW_RIGHT));
  updateAxisText(y_axis, dynamic_cast<GraphicItemText*>(txt));

  createAxisText(z_tag, 0, 0, 0.5, glm::vec4(0.0, 0.0, 1.0, 1.0), txt);
  axis_name_item_map_.insert(std::make_pair(txt, ViewType::VIEW_RIGHT));
  updateAxisText(z_axis, dynamic_cast<GraphicItemText*>(txt));
}

void Coordinate::createTopAxis()
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");
  CHECK_NULL(scene_, "scene_##");
  auto id = graphic_creator_->addLine(glm::vec3(0, 0, 0), glm::vec3(0.06f, 0.0f, 0), glm::vec4(1.0f,
    0.0f, 0.0f, 1.0f), display_utils::ITEM_COOR_LINE_CORNER);
  scene_->moveObject(id, glm::vec3(-0.9, -0.9, 0));
  GraphicItemBase* x_axis =  scene_->searchItemById(id);
  axis_name_item_map_.insert(std::make_pair(x_axis, ViewType::VIEW_TOP));

   id = graphic_creator_->addLine(glm::vec3(0, 0, 0), glm::vec3(0, 0.1f, 0), glm::vec4(0.0f, 1.0f,
    0.0f, 1.0f), display_utils::ITEM_COOR_LINE_CORNER);
  scene_->moveObject(id, glm::vec3(-0.9, -0.9, 0));
  GraphicItemBase* y_axis = scene_->searchItemById(id);
  axis_name_item_map_.insert(std::make_pair(y_axis, ViewType::VIEW_TOP));

  std::string y_tag = "y";
  std::string x_tag = "x";
  GraphicItemBase* txt = nullptr;

  createAxisText(y_tag, 0, 0, 0.5, glm::vec4(0.0, 1.0, 0.0, 1.0), txt);
  axis_name_item_map_.insert(std::make_pair(txt, ViewType::VIEW_TOP));
  updateAxisText(y_axis, dynamic_cast<GraphicItemText*>(txt));

  createAxisText(x_tag, 0, 0, 0.5, glm::vec4(1.0, 0.0, 0.0, 1.0), txt);
  axis_name_item_map_.insert(std::make_pair(txt, ViewType::VIEW_TOP));
  updateAxisText(x_axis, dynamic_cast<GraphicItemText*>(txt));
}

void Coordinate::createBackAxis()
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");
  CHECK_NULL(scene_, "scene_##");
  auto back_x_axis = graphic_creator_->addLine(glm::vec3(0, 0, 0), glm::vec3(-0.1f, 0, 0), glm::vec4(1.0f, 0.0f,
    0.0f, 1.0f), display_utils::ITEM_COOR_LINE_CORNER);
  scene_->moveObject(back_x_axis, glm::vec3(-0.9, -0.9, 0));

  axis_name_item_map_.insert(std::make_pair(scene_->searchItemById(back_x_axis),
    ViewType::VIEW_BACK));

  auto back_y_axis = graphic_creator_->addLine(glm::vec3(0, 0, 0), glm::vec3(0, 0.1, 0), glm::vec4(0.0f, 1.0f,
    0.0f, 1.0f), display_utils::ITEM_COOR_LINE_CORNER);
  scene_->moveObject(back_y_axis, glm::vec3(-0.9, -0.9, 0));

  axis_name_item_map_.insert(std::make_pair(scene_->searchItemById(back_y_axis),
    ViewType::VIEW_BACK));

}

void Coordinate::createFrontAxis()
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");
  CHECK_NULL(scene_, "scene_##");
  auto id = graphic_creator_->addLine(glm::vec3(0, 0, 0), glm::vec3(0.06f, 0, 0), glm::vec4(1.0f, 0.0f,
    0.0f, 1.0f), display_utils::ITEM_COOR_LINE_CORNER);
  scene_->moveObject(id, glm::vec3(-0.9, -0.9, 0));
  GraphicItemBase* x_axis = scene_->searchItemById(id);
  axis_name_item_map_.insert(std::make_pair(x_axis, ViewType::VIEW_FRONT));

  id = graphic_creator_->addLine(glm::vec3(0, 0, 0), glm::vec3(0, 0.1, 0), glm::vec4(0.0f, 0.0f,
    1.0f, 1.0f), display_utils::ITEM_COOR_LINE_CORNER);
  scene_->moveObject(id, glm::vec3(-0.9, -0.9, 0));
  GraphicItemBase* z_axis = scene_->searchItemById(id);
  axis_name_item_map_.insert(std::make_pair(z_axis,ViewType::VIEW_FRONT));

  std::string z_tag = "z";
  std::string x_tag = "x";
  GraphicItemBase* txt = nullptr;

  createAxisText(z_tag, 0, 0, 0.5, glm::vec4(0.0, 1.0, 0.0, 1.0), txt);
  axis_name_item_map_.insert(std::make_pair(txt, ViewType::VIEW_FRONT));
  updateAxisText(z_axis, dynamic_cast<GraphicItemText*>(txt));

  createAxisText(x_tag, 0, 0, 0.5, glm::vec4(1.0, 0.0, 0.0, 1.0), txt);
  axis_name_item_map_.insert(std::make_pair(txt, ViewType::VIEW_FRONT));
  updateAxisText(x_axis, dynamic_cast<GraphicItemText*>(txt));
}

void Coordinate::createBottomAxis()
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");
  CHECK_NULL(scene_, "scene_##");
  auto bottom_x_axis = graphic_creator_->addLine(glm::vec3(0, 0, 0), glm::vec3(0.1f, 0, 0), glm::vec4(1.0f,
    0.0f, 0.0f, 1.0f), display_utils::ITEM_COOR_LINE_CORNER);
  scene_->moveObject(bottom_x_axis, glm::vec3(-0.9, -0.9, 0));

  axis_name_item_map_.insert(std::make_pair(scene_->searchItemById(bottom_x_axis),
    ViewType::VIEW_BOTTOM));

  auto bottom_z_axis = graphic_creator_->addLine(glm::vec3(0, 0, 0), glm::vec3(0, 0.1, 0), glm::vec4(0.0f, 0.0f,
    1.0f, 1.0f), display_utils::ITEM_COOR_LINE_CORNER);
  scene_->moveObject(bottom_z_axis, glm::vec3(-0.9, -0.9, 0));

  axis_name_item_map_.insert(std::make_pair(scene_->searchItemById(bottom_z_axis),
    ViewType::VIEW_BOTTOM));
  float x_color[4] = { 1.0,0.0,0.0,1.0 };
}


void Coordinate::createAxisText(std::string axis_tag, int x_pos, int y_pos, float scale, glm::vec4 color, GraphicItemBase*& txt_item)
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");
  CHECK_NULL(scene_, "scene_##");
  float axis_color[4] = { color.x,color.y,color.z,color.a };
  graphic_creator_->addText(axis_tag.c_str(), axis_tag.size(), x_pos, y_pos, scale, axis_color, txt_item);
  txt_item->setType(display_utils::ITEM_COORDINATE_TEXT);
}

void Coordinate::setAxisVisible(ViewType view_type)
{
  auto iter = axis_name_item_map_.begin();

  for (; iter != axis_name_item_map_.end(); iter++)
  {
    if (iter->second == view_type)
    {
      if (iter->first)
      {
        iter->first->setVisible(true);
      }
    }
    else
    {
      if (iter->first)
      {
        iter->first->setVisible(false);
      }
    }
  }
}

void Coordinate::roatateCoordinateSystem(bool is_init)
{
  CHECK_NULL(scene_, "scene_##");
  //左右移动绕着y轴旋转,上下移动绕着x轴旋转
  glm::mat4 model1 = geometry_math_.rotateArbitraryLine(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.0f,
    0.0f, 0.0f), old_pitch_) *
    geometry_math_.rotateArbitraryLine(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f),
      -old_yaw_);

  glm::mat4 model2 = geometry_math_.rotateArbitraryLine(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.0f,
    0.0f, 0.0f), camera_->Pitch) *
    geometry_math_.rotateArbitraryLine(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f),
      -camera_->Yaw);

  auto model = glm::inverse(model1) * model2;

  auto iter = axis_name_item_map_.begin();

  for (; iter != axis_name_item_map_.end(); iter++)
  {
    if (iter->second == ViewType::VIEW_PERSPECTIVE)
    {
      if (iter->first)
      {
        if (!is_init)
        {
          scene_->transformObject(iter->first->getId(), model);
        }
        else
        {
          scene_->transformObject(iter->first->getId(), glm::inverse(iter->first->getModelMatrix()));
          scene_->moveObject(iter->first->getId(), glm::vec3(-0.9, -0.9, 0));
        }
      }
    }
  }

  update3dText();
}

void Coordinate::update3dText()
{
  updateAxisText(x_, x_txt_);
  updateAxisText(y_, y_txt_);
  updateAxisText(z_, z_txt_);
}

void Coordinate::updateAxisText(GraphicItemBase* axis, GraphicItemText* axis_txt)
{
  if (!axis || !axis_txt) return;
  std::vector<float>axis_vertex = axis->getFloatVertices();
  glm::vec3 arrow = axis->getModelMatrix() * glm::vec4(axis_vertex[3], axis_vertex[4], axis_vertex[5], 1.0);
  glm::vec2 scr_pos = ndcToScreen(arrow.x, arrow.y);
  axis_txt->setOriginPos(scr_pos.x, scr_pos.y);
}

void Coordinate::setWidthAndHeight(int width, int height)
{
  scr_width_ = width;
  scr_height_ = height;
}

glm::vec2 Coordinate::ndcToScreen(float x, float y)
{
  glm::vec2 screen_pos;

  screen_pos.x = (x + 1) / 2 * scr_width_;
  screen_pos.y = (y + 1) / 2 * scr_height_;

  return screen_pos;
}
