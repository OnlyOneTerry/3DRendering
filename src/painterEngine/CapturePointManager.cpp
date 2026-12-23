#include"painterEngine/CapturePointManager.h"
#include "common/commonDef.h"
#include "utilTools/LogUtils.h"
#include "painterEngine/GraphicItemPoint.h"
#include "painterEngine/GraphicItemLine.h"
#include "painterEngine/GraphicCreator.h"
#include "painterEngine/PainterScene.h"
#include "painterEngine/GraphicHorizonGrid.h"

CapturePointManager::CapturePointManager(PainterScene* scene, GraphicCreator* graphic_creator)
{
  scene_ = scene;
  graphic_creator_ = graphic_creator;
  scene_->getScreenWidthAndHeight(scr_width_, scr_height_);
}

CapturePointManager::~CapturePointManager()
{

}

void CapturePointManager::initCaptureMarks()
{
  CHECK_NULL(scene_, "scene_##");
  if (!captured_mark_point_)
  {
    float pos[3] = { 0,0,0 };
    float color[3] = { 1.0,0.3,0.5 };
    GraphicItemBase* item = nullptr;
    graphic_creator_->addPoint(pos, color, item);
    captured_mark_point_ = dynamic_cast<GraphicItemPoint*>(item);
    captured_mark_point_->setVisible(false);
    captured_mark_point_->setPointSize(10);
  }

  if (!captured_mark_point_)
  {
    float pos[3] = { 0,0,0 };
    float color[3] = { 1.0,0.3,0.5 };
    GraphicItemBase* item = nullptr;
    graphic_creator_->addPoint(pos, color, item);
    captured_mark_point_ = dynamic_cast<GraphicItemPoint*>(item);
    captured_mark_point_->setVisible(false);
    captured_mark_point_->setPointSize(10);
  }

  if (!captured_mark_point_x_)
  {
    float pos[3] = { 0,0,0 };
    float color[3] = { 1.0,1.0,1.0 };
    GraphicItemBase* item = nullptr;
    graphic_creator_->addPoint(pos, color, item);
    captured_mark_point_x_ = dynamic_cast<GraphicItemPoint*>(item);
    captured_mark_point_x_->setVisible(false);
    captured_mark_point_x_->setPointSize(10);
  }

  if (!captured_mark_point_y_)
  {
    float pos[3] = { 0,0,0 };
    float color[3] = { 1.0,1.0,1.0 };
    GraphicItemBase* item = nullptr;
    graphic_creator_->addPoint(pos, color, item);
    captured_mark_point_y_ = dynamic_cast<GraphicItemPoint*>(item);
    captured_mark_point_y_->setVisible(false);
    captured_mark_point_y_->setPointSize(10);
  }

  if (!captured_mark_line_x_)
  {
    GraphicItemBase* item = nullptr;
    float start[3] = { -10,0,0 };
    float end[3] = { 10,0,0 };
    float color[4] = { 0.5,0.7,1.0,1.0 };
    graphic_creator_->addLine(start, end, color, 1, item);
    item->setType(display_utils::ITEM_COOR_LINE_CORNER);
    captured_mark_line_x_ = dynamic_cast<GraphicItemLine*>(item);
    captured_mark_line_x_->setVisible(false);
    captured_mark_line_x_->setLinewidth(2);
  }

  if (!captured_mark_line_y_)
  {
    GraphicItemBase* item = nullptr;
    float start[3] = { 0,-10,0 };
    float end[3] = { 0,10,0 };
    float color[4] = { 0.5,0.7,1.0,1.0 };
    graphic_creator_->addLine(start, end, color, 1, item);
    item->setType(display_utils::ITEM_COOR_LINE_CORNER);
    captured_mark_line_y_ = dynamic_cast<GraphicItemLine*>(item);
    captured_mark_line_y_->setVisible(false);
    captured_mark_line_y_->setLinewidth(2);
  }
}

void CapturePointManager::updateCapturePoints(const glm::mat4& view, const glm::mat4& projection, const std::vector<GraphicItemBase*>& item_vec, int current_id)
{
  CHECK_NULL(scene_, "scene_##");
  capture_point_w_.clear();
  capture_point_s_.clear();

#if 0
  //更新网格的捕捉点信息
  std::vector<GraphicGrid*> horizon_grid_vec;
  scene_->getGrid(horizon_grid_vec, display_utils::GRID_TOP_BOTTOM);
  for (int i = 0; i < horizon_grid_vec.size(); i++)
  {
    auto horizon = dynamic_cast<GraphicHorizonGrid*>(horizon_grid_vec[i]);
    capture_point_w_.insert(capture_point_w_.end(), horizon->getFeaturePoints().begin(), horizon->getFeaturePoints().end());
  }
#endif
  //更新图元关键点信息的捕捉点信息
  for (int i = 0; i < item_vec.size(); i++)
  {
    //过滤掉当前操作的item对象
    if (item_vec[i]->getId() == current_id)continue;
    item_vec[i]->updateFeaturePoints();
    if (item_vec[i]->getFeaturePoints().size() == 0)continue;
    capture_point_w_.insert(capture_point_w_.end(), item_vec[i]->getFeaturePoints().begin(), item_vec[i]->getFeaturePoints().end());
  }

  capture_point_screen_direction_.clear();
  //求每个特征点的轴向量在屏幕空间的向量
  for (int i = 0; i < capture_point_w_.size(); i++)
  {
    glm::vec3 p = capture_point_w_[i];

    glm::vec2 scr_p = scene_->worldPosToScreenPos(capture_point_w_[i], view, projection, glm::mat4(1.0));

    capture_point_s_.push_back(scr_p);
    //x轴

    
    glm::vec3 p_x = glm::vec3(capture_point_w_[i].x + 100, capture_point_w_[i].y, capture_point_w_[i].z);

    glm::vec2 scr_p_x = scene_->worldPosToScreenPos(p_x, view, projection, glm::mat4(1.0f));

    //y轴
    glm::vec3 p_y = glm::vec3(capture_point_w_[i].x , capture_point_w_[i].y + 100, capture_point_w_[i].z);

    glm::vec2 scr_p_y = scene_->worldPosToScreenPos(p_y, view, projection, glm::mat4(1.0f));
 
    point_axis_direction direction;
    direction.x_direction = glm::normalize(scr_p - scr_p_x);
    direction.y_direction = glm::normalize(scr_p - scr_p_y);
    capture_point_screen_direction_.push_back(direction);
  
  }
}

void CapturePointManager::capturePointsTranslation(const glm::mat4& view, const glm::mat4& projection, const glm::vec3& operator_pos)
{
  glm::vec2 operator_screen_pos = scene_->worldPosToScreenPos(operator_pos, view, projection, glm::mat4(1.0));

  int min_dis_index = -1;
  float threshhold = 20;
  //在屏幕空间求距离
  for (int i = 0; i < capture_point_s_.size(); i++)
  {
    //求距离
    float dis = glm::distance(capture_point_s_[i], operator_screen_pos);
    if (dis <= threshhold)
    {
      min_dis_index = i;
      break;
    }
  }

  if (min_dis_index >= 0)
  {
    //找到对应的世界坐标
    glm::vec3 destination = capture_point_w_[min_dis_index];
    //显示位置标志点
    captured_mark_point_->setVisible(true);
    glm::vec3 diff = destination - captured_mark_point_->getItemPosition();
    glm::mat4 transform = glm::translate(glm::mat4(1.0f), diff);
    transform = transform * captured_mark_point_->getModelMatrix();
    captured_mark_point_->setModelmatrix(transform);

  }
  else
  {
    captured_mark_point_->setVisible(false);
  }

  if (captured_mark_point_->getVisible())
  {
    captured_mark_line_x_->setVisible(false);
    captured_mark_point_x_->setVisible(false);
    captured_mark_line_y_->setVisible(false);
    captured_mark_point_y_->setVisible(false);
    return;
  }


  for (int i = 0; i < capture_point_s_.size(); i++)
  {
    glm::vec2 line_direction = glm::normalize(capture_point_s_[i] - operator_screen_pos);
    float res = glm::dot(line_direction, capture_point_screen_direction_[i].x_direction);

    if (1 - abs(res) < 0.00001)
    {
      glm::vec3 start = capture_point_w_[i];
      glm::vec3 end = operator_pos;
      mark_line_x_pos_ = capture_point_w_[i];
      //显示x轴标线
      captured_mark_line_x_->setVisible(true);
      glm::vec2 scr_start = capture_point_s_[i];
      glm::vec2 scr_end = operator_screen_pos;
      glm::vec2 border_start = scr_start;
      glm::vec2 border_end = scr_start;
      getScreenBorderPoint(scr_start, scr_end, border_start, border_end);

      glm::vec3 ndc_start = glm::vec3(border_start.x / scr_width_ * 2 - 1, border_start.y / scr_height_ * 2 - 1, 0);
      glm::vec3 ndc_end = glm::vec3(border_end.x / scr_width_ * 2 - 1, border_end.y / scr_height_ * 2 - 1, 0);
      std::vector<float> data_vec;
      data_vec.push_back(ndc_start.x);
      data_vec.push_back(ndc_start.y);
      data_vec.push_back(ndc_start.z);
      data_vec.push_back(ndc_end.x);
      data_vec.push_back(ndc_end.y);
      data_vec.push_back(ndc_end.z);
      captured_mark_line_x_->setvertex_data(data_vec);
      captured_mark_line_x_->initVAOVBO();
      //找到对应的世界坐标
      glm::vec3 destination = capture_point_w_[i];
      //显示位置标志点
      captured_mark_point_x_->setVisible(true);
      glm::vec3 diff = destination - captured_mark_point_x_->getItemPosition();
      glm::mat4 transform = glm::translate(glm::mat4(1.0f), diff);
      transform = transform * captured_mark_point_x_->getModelMatrix();
      captured_mark_point_x_->setModelmatrix(transform);
      break;
    }
    else
    {
      captured_mark_line_x_->setVisible(false);
      captured_mark_point_x_->setVisible(false);
    }

  }

  //捕捉标线
  for (int i = 0; i < capture_point_s_.size(); i++)
  {
    //求斜率
    glm::vec2 line_direction = glm::normalize(capture_point_s_[i] - operator_screen_pos);
    float res = glm::dot(line_direction, capture_point_screen_direction_[i].y_direction);
    if (1 - abs(res) < 0.00001)
    {
      //显示y轴标线
      captured_mark_line_y_->setVisible(true);
      mark_line_y_pos_ = capture_point_w_[i];

      glm::vec2 scr_start = capture_point_s_[i];
      glm::vec2 scr_end = operator_screen_pos;
      glm::vec2 border_start = scr_start;
      glm::vec2 border_end = scr_start;
      getScreenBorderPoint(scr_start, scr_end, border_start, border_end);

      glm::vec3 ndc_start = glm::vec3(border_start.x / scr_width_ * 2 - 1, border_start.y / scr_height_ * 2 - 1, 0);
      glm::vec3 ndc_end = glm::vec3(border_end.x / scr_width_ * 2 - 1, border_end.y / scr_height_ * 2 - 1, 0);
      std::vector<float> data_vec;
      data_vec.push_back(ndc_start.x);
      data_vec.push_back(ndc_start.y);
      data_vec.push_back(ndc_start.z);
      data_vec.push_back(ndc_end.x);
      data_vec.push_back(ndc_end.y);
      data_vec.push_back(ndc_end.z);
      captured_mark_line_y_->setvertex_data(data_vec);
      captured_mark_line_y_->initVAOVBO();
      //找到对应的世界坐标
      glm::vec3 destination = capture_point_w_[i];
      //显示位置标志点
      captured_mark_point_y_->setVisible(true);
      glm::vec3 diff = destination - captured_mark_point_y_->getItemPosition();
      glm::mat4 transform = glm::translate(glm::mat4(1.0f), diff);
      transform = transform * captured_mark_point_y_->getModelMatrix();
      captured_mark_point_y_->setModelmatrix(transform);
      break;
    }
    else
    {
      captured_mark_line_y_->setVisible(false);
      captured_mark_point_y_->setVisible(false);
    }
  }
}

void CapturePointManager::getScreenBorderPoint(glm::vec2 p1, glm::vec2 p2, glm::vec2& start, glm::vec2& end)
{
  if (p1.x == p2.x)
  {
    start.x = p1.x;
    start.y = 0;

    end.x = p1.x;
    end.y = scr_height_;
    return;
  }

  if (p1.y == p2.y)
  {
    start.x = 0;
    start.y = p1.y;

    end.x = scr_width_;
    end.y = p1.y;
    return;
  }

  float k = (p1.y - p2.y) / (p1.x - p2.x);
  //斜截式 y = k*x + b
  float b = p1.y - k * p1.x;

  start.x = 0;
  start.y = b;

  end.x = scr_width_;
  end.y = k * scr_width_ + b;
}

void CapturePointManager::udpateMarks(GraphicItemBase* current_item, int operator_follow_id)
{
  if (!current_item) return;
  if (captured_mark_point_->getVisible())
  {
    //位移变换
    glm::vec3 destination = captured_mark_point_->getItemPosition();
    glm::vec3 diff = destination - current_item->getItemPosition();
    scene_->moveObject(operator_follow_id, diff);
    scene_->update3DOperatorPosition(destination);
  }
  else
  {
    if (captured_mark_line_x_->getVisible())
    {
      glm::vec3 previous_position = current_item->getItemPosition();
      //位移变换
      glm::vec3 destination = mark_line_x_pos_;
      glm::vec3 diff = destination - current_item->getItemPosition();
      diff.x = 0;
      scene_->moveObject(operator_follow_id, diff);
      scene_->set3DOperatorVisible(false);
      //////////////////////////////////////
      glm::vec3 after_position = current_item->getItemPosition();
      float  delta_x = previous_position.x - after_position.x;
      scene_->moveObject(operator_follow_id, glm::vec3(delta_x, 0, 0));

    }

    if (captured_mark_line_y_->getVisible())
    {
      glm::vec3 previous_position = current_item->getItemPosition();
      //位移变换
      glm::vec3 destination = mark_line_y_pos_;
      glm::vec3 diff = destination - current_item->getItemPosition();
      diff.y = 0;
      scene_->moveObject(operator_follow_id, diff);
      scene_->set3DOperatorVisible(false);
      //////////////////////////////////////
      glm::vec3 after_position = current_item->getItemPosition();
      float  delta_y = after_position.y - previous_position.y;
      scene_->moveObject(operator_follow_id, glm::vec3(0, delta_y, 0));
    }
  }
  captured_mark_point_->setVisible(false);
  captured_mark_point_x_->setVisible(false);
  captured_mark_point_y_->setVisible(false);
  captured_mark_line_x_->setVisible(false);
  captured_mark_line_y_->setVisible(false);
}

bool CapturePointManager::isCapturePointMark(GraphicItemBase* item)
{
  if (item == captured_mark_point_ ||
    item == captured_mark_point_x_ ||
    item == captured_mark_point_y_)
  {
    return true;
  }
  return false;
}

void CapturePointManager::getCapturePointMarks(std::vector<GraphicItemBase*>& marks)
{
  marks.push_back(captured_mark_point_);
  marks.push_back(captured_mark_point_x_);
  marks.push_back(captured_mark_point_y_);
}

void CapturePointManager::updateScreenWidthandHeight(int width, int height)
{
  scr_width_ = width;
  scr_height_ = height;
}
