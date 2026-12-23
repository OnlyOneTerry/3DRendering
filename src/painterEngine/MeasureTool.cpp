#include "painterEngine/MeasureTool.h"
#include "painterEngine/GraphicItemLine.h"
#include "painterEngine/GraphicItemSphere.h"
#include "painterEngine/GraphicItemPoint.h"
#include "painterEngine/GraphicItemText.h"
#include "geometryMath/GeometryMath.h"
#include "common/commonDef.h"

#ifdef _MSC_VER
#include <direct.h>
#else
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#endif

MeasureTool::MeasureTool(const glm::vec3& start_point,
  const std::string& shader_path) : GraphicObject()
{
  shader_base_dir_ = shader_path;

  if (shader_base_dir_.empty())
  {
    LOG_RPENGINE_ERROR("shader dir is empty");
  }

  //创建线上的节点
  appendLengthControlPoint(addNodePoint(start_point));

  glm::vec4 color = { 1.0f, 1.0f, 1.0f, 1.0f };
  std::vector<float> data_line;
  data_line.push_back(start_point.x);
  data_line.push_back(start_point.y);
  data_line.push_back(start_point.z);
  line_data_.start_pos = start_point;
  //创建线
  line_ = addLine(data_line, color);
  //创建文本对象

  length_text_ = addText("",color);
  
  color.r = 1;
  color.g = 0;
  color.b = 0;
  line_x_ = addLine(data_line, color,true);
  length_text_x_ = addText("", color);

  color.r = 0;
  color.g = 1;
  color.b = 0;
  line_y_ = addLine(data_line, color,true);
  length_text_y_ = addText("", color);

  color.r = 0;
  color.g = 0;
  color.b = 1;
  line_z_ = addLine(data_line, color,true);
  length_text_z_ = addText("", color);

}

MeasureTool::~MeasureTool()
{
  clear();
}

void MeasureTool::initUpdateLine(const glm::vec3& cursor_point,
  const int screen_x,
  const int screen_y)
{
  std::vector<float> data;

  for (int i = 0; i < length_point_vec_.size(); i++)
  {
    glm::vec3 point = length_point_vec_[i]->getItemPosition();
    data.push_back(point.x);
    data.push_back(point.y);
    data.push_back(point.z);
  }
  
  if (!is_finished_)
  {
    data.push_back(cursor_point.x);
    data.push_back(cursor_point.y);
    data.push_back(cursor_point.z);
  }

  line_data_.end_pos = cursor_point;
  if (!line_)
  {
    LOG_RPENGINE_ERROR("line is null");
    return;
  }

  line_->setvertex_data(data);
  line_->setTransparency(1.0);
  //设置内存布局
  std::vector<display_utils::BufferLayout> layouts;
  display_utils::BufferLayout lay_1 = { display_utils::BufferDataType::BUFFER_FLOAT3, "a_position", 0, 0, 0, true };
  layouts.push_back(lay_1);
  line_->setBufferLayout(layouts);
  line_->setClosed(false);
  line_->setLinewidth(2);
  line_->initVAOVBO();

  if (!length_text_)
  {
    LOG_RPENGINE_ERROR("text is null");
    return;
  }

  caculateLength(screen_x,screen_y,cursor_point);

}

void MeasureTool::updateLengthLine()
{
  updateLineAxis(line_x_, 0);
  updateLineAxis(line_y_, 1);
  updateLineAxis(line_z_, 2);
  updateLineAxis(line_, 3);
}

void MeasureTool::updateLineAxis(GraphicItemLine* line, int type)
{
  if (!line)return;
  std::vector<float> data;
  glm::vec3 A  = length_point_vec_[0]->getItemPosition();
  glm::vec3 B  = length_point_vec_[1]->getItemPosition();
  glm::vec3 A0 = {A.x,B.y,A.z};
  glm::vec3 A1 = {A.x,B.y,B.z};
  
    if (type == 0)
    {
      data.push_back(A1.x);
      data.push_back(A1.y);
      data.push_back(A1.z);

      data.push_back(B.x);
      data.push_back(B.y);
      data.push_back(B.z);

      line_data_x_.start_pos = A1;
      line_data_x_.end_pos = B;
    }
    else if (type == 1)
    {
      data.push_back(A.x);
      data.push_back(A.y);
      data.push_back(A.z);

      data.push_back(A0.x);
      data.push_back(A0.y);
      data.push_back(A0.z);

      line_data_y_.start_pos = A;
      line_data_y_.end_pos = A0;
    }
    else if (type == 2)
    {
      data.push_back(A0.x);
      data.push_back(A0.y);
      data.push_back(A0.z);

      data.push_back(A1.x);
      data.push_back(A1.y);
      data.push_back(A1.z);

      line_data_z_.start_pos = A0;
      line_data_z_.end_pos = A1;
    }
    else if (type == 3)
    {
      data.push_back(A.x);
      data.push_back(A.y);
      data.push_back(A.z);

      data.push_back(B.x);
      data.push_back(B.y);
      data.push_back(B.z);
      line_data_.start_pos  = A;
      line_data_.end_pos = B;
    }

  if (!line)
  {
    LOG_RPENGINE_ERROR("line is null");
    return;
  }

  line->setvertex_data(data);
  line->setTransparency(1.0);
  //设置内存布局
  std::vector<display_utils::BufferLayout> layouts;
  display_utils::BufferLayout lay_1 = { display_utils::BufferDataType::BUFFER_FLOAT3, "a_position", 0, 0, 0, true };
  layouts.push_back(lay_1);
  line->setBufferLayout(layouts);
  line->setClosed(false);
  line->setLinewidth(1);
  line->initVAOVBO();
}

void MeasureTool::updateAngleLine()
{
  if (!angle_line_)return;
  std::vector<float> data;
  glm::vec3 A = angle_point_vec_[0]->getItemPosition();
  glm::vec3 B = angle_point_vec_[1]->getItemPosition();
  glm::vec3 C = angle_point_vec_[2]->getItemPosition();

  data.push_back(A.x);
  data.push_back(A.y);
  data.push_back(A.z);

  data.push_back(B.x);
  data.push_back(B.y);
  data.push_back(B.z);

  data.push_back(C.x);
  data.push_back(C.y);
  data.push_back(C.z);

  if (!angle_line_)
  {
    LOG_RPENGINE_ERROR("line is null");
    return;
  }

  angle_line_->setvertex_data(data);
  angle_line_->initVAOVBO();
 
  //弧线
  data.clear();
  getAlphaArcControlPoints(data);
  alpha_line_->setvertex_data(data);
  alpha_line_->initVAOVBO();
}

GraphicItemPoint* MeasureTool::addNodePoint(const glm::vec3& node_point)
{
  glm::vec4 color = { 0.0f, 0.0f, 1.0f, 1.0f };
  //创建线上的节点
  GraphicItemPoint* sphere_item = new GraphicItemPoint(color);
  glm::mat4 translate = glm::translate(glm::mat4(1.0f), node_point);
  sphere_item->setModelmatrix(translate);
  sphere_item->setInitModelMatrix(translate); 
  sphere_item->setPointSize(10);
  sphere_item->setTransparency(1.0);
  std::vector<float> vertex_data;
  vertex_data.push_back(0);
  vertex_data.push_back(0);
  vertex_data.push_back(0);
  sphere_item->setvertex_data(vertex_data);
  sphere_item->setType(display_utils::ITEM_MEASURE_LENGTH_COMPONENT_SPHERE);
  //设置内存布局
  std::vector<display_utils::BufferLayout> layouts;
  display_utils::BufferLayout lay_1 = { display_utils::BufferDataType::BUFFER_FLOAT3, "a_position", 0, 0, 0, true };
  layouts.push_back(lay_1);
  sphere_item->setBufferLayout(layouts);
  sphere_item->initVAOVBO();

  component_vec_.push_back(sphere_item);
  return sphere_item;
}

GraphicItemLine* MeasureTool::addLine(const std::vector<float>& data_line,const glm::vec4& color,bool is_dotted)
{
  //创建线
  GraphicItemLine* line = new GraphicItemLine(color);
  line->setvertex_data(data_line);
  line->setTransparency(1.0);
  //设置内存布局
  std::vector<display_utils::BufferLayout> layouts1;
  display_utils::BufferLayout lay_3 = { display_utils::BufferDataType::BUFFER_FLOAT3, "a_position", 0, 0, 0, true };
  layouts1.push_back(lay_3);
  line->setBufferLayout(layouts1);
  line->setClosed(false);
  line->setLinewidth(1);
  line->initVAOVBO();
  line->setType(display_utils::ITEM_MEASURE_LENGTH_COMPONENT_LINE);
  line->setIsDotted(is_dotted);

  component_vec_.push_back(line);
  return line;
}

GraphicItemText* MeasureTool::addText(std::string text, const glm::vec4& color)
{
  GraphicItemText* item_text = new GraphicItemText(glm::vec4(color[0], color[1],
    color[2], color[3]));

  item_text->loadFacesByASCII();
  item_text->initVAOVBO();

  item_text->setType(display_utils::ITEM_MEASURE_LENGTH_COMPONENT_TEXT);
  item_text->setTransparency(1);
  item_text->setScale(0.5);
  component_vec_.push_back(item_text);

  return item_text;
}

int MeasureTool::getLengthPointSize()
{
  return length_point_vec_.size();
}

std::vector<GraphicItemPoint*> MeasureTool::getLengthPoints()
{
  return length_point_vec_;
}

void MeasureTool::updateRelationship()
{
  for (int i = 0; i < component_vec_.size(); i++)
  {
    component_vec_[i]->setParentID(getId());
  }
}

void MeasureTool::clear()
{
  for (int i = 0; i < component_vec_.size(); i++)
  {
    auto temp = component_vec_[i];

    if (temp)
    {
      delete temp;
      temp = nullptr;
    }
  }

  length_point_vec_.clear();
}

std::vector<GraphicItemBase*> MeasureTool::getComponentItems()
{
  return component_vec_;
}

void MeasureTool::setIsFinished(bool finished)
{
  is_finished_ = finished;
}

void MeasureTool::setWindowSize(int width, int height)
{
  if (length_text_)
  {
    length_text_->setWindowSize(width, height);
  }

  if (length_text_x_)
  {
    length_text_x_->setWindowSize(width, height);
  }

  if (length_text_y_)
  {
    length_text_y_->setWindowSize(width, height);
  }

  if (length_text_z_)
  {
    length_text_z_->setWindowSize(width, height);
  }

  if (angle_text_)
  {
    angle_text_->setWindowSize(width, height);
  }

}

void MeasureTool::updateTextPosition(int x, int y)
{
  updateTextPosition(length_text_,   x+10, y + 5);
  updateTextPosition(length_text_x_, x+10, y + 30);
  updateTextPosition(length_text_y_, x+10, y + 55);
  updateTextPosition(length_text_z_, x+10, y + 80);
}

void MeasureTool::updateAngleTextPosition(int x, int y)
{
  updateTextPosition(angle_text_, x+10, y);
}

void MeasureTool::updateTextPosition(GraphicItemText* text_item, int x, int y)
{
  if (text_item)
  {
    text_item->setOriginPos(x, y);
  }
}

void MeasureTool::caculateLength(const int screen_x,const int screen_y,const glm::vec3& cursor_point)
{
  length_ = line_data_.getDistance(view_type_);
  length_text_->setAscIIText(std::to_string(length_).substr(0, 4));
  length_text_->setOriginPos(screen_x, screen_y);
}

float MeasureTool::caculateAngle()
{
  float angle = 0.0f;
  glm::vec3 CA = glm::normalize(angle_point_vec_[0]->getItemPosition() - angle_point_vec_[1]->getItemPosition());
  glm::vec3 CB = glm::normalize(angle_point_vec_[2]->getItemPosition() - angle_point_vec_[1]->getItemPosition());
  angle = 180*acos(glm::dot(CA, CB))/PI;
  angle_text_->setAscIIText(std::to_string(angle).substr(0, 5));
  angle_text_->setVisible(true);
  return angle;
}

void MeasureTool::caculateAxisLength()
{
  length_x_ = line_data_x_.getDistance(view_type_);
  length_y_ = line_data_y_.getDistance(view_type_);
  length_z_ = line_data_z_.getDistance(view_type_);
  length_text_x_->setAscIIText(std::to_string(length_x_).substr(0, 4));
  length_text_y_->setAscIIText(std::to_string(length_y_).substr(0, 4));
  length_text_z_->setAscIIText(std::to_string(length_z_).substr(0, 4));
}

void MeasureTool::setCurrentViewType(int view_type)
{
  view_type_ = view_type;
  if (length_point_vec_.size() < 2)return;
  glm::vec3 start = length_point_vec_[0]->getItemPosition();
  glm::vec3 end = length_point_vec_[1]->getItemPosition();
  glm::vec3 start_off = {0,0,0};
  glm::vec3 end_off = {0,0,0};
  switch (view_type)
  {
  case display_utils::VIEW_LEFT:
  case display_utils::VIEW_RIGHT:
  {
    start_off.x = -start.x;
    start_off.y = 0;
    start_off.z = 0;
  
    end_off.x = -end.x;
    end_off.y = 0;
    end_off.z = 0;
  }
    break;
  case display_utils::VIEW_TOP:
  case display_utils::VIEW_BOTTOM:
  {
    start_off.x = 0;
    start_off.y = 0;
    start_off.z = -start.z;

    end_off.x = 0;
    end_off.y = 0;
    end_off.z = -end.z;
  }
    break;

  case display_utils::VIEW_FRONT:
  case display_utils::VIEW_BACK:
  {
    start_off.x = 0;
    start_off.y = -start.y;
    start_off.z = 0;

    end_off.x = 0;
    end_off.y = -end.y;
    end_off.z = 0;
  }
    break;
  default:
    break;
  }
  glm::mat4 trans = glm::translate(glm::mat4(1.0f), start_off);
  glm::mat4 matrix = trans * length_point_vec_[0]->getModelMatrix();
  length_point_vec_[0]->setModelmatrix(matrix);

  trans = glm::translate(glm::mat4(1.0f), end_off);
  matrix = trans * length_point_vec_[1]->getModelMatrix();
  length_point_vec_[1]->setModelmatrix(matrix);

  updateLengthLine();
  caculateAxisLength();

  //更新角度

  if (view_type_ == 4)
  {
    setVisible(false);
  }
  else
  {

    switch (measure_mode_)
    {
    case display_utils::MeasureToolType::MEASURE_LENGTH:
      setLengthComponentVisible(true);
      setAngleComponentVisible(false);
      break;
    case display_utils::MeasureToolType::MEASURE_ANGLE:
      setLengthComponentVisible(false);
      setAngleComponentVisible(true);
      break;
    }
  }

}

int MeasureTool::getCurrentViewType()
{
  return view_type_;
}

void MeasureTool::setVisible(bool visible)
{
  for (int i = 0; i < component_vec_.size(); i++)
  {
    component_vec_[i]->setVisible(visible);
  }
}

void MeasureTool::setActivePoint(GraphicItemBase* point)
{
  active_point_ = point;
}

GraphicItemBase* MeasureTool::getActivePoint()
{
  return active_point_;
}

void MeasureTool::initAngleComponents()
{
  if (2 == length_point_vec_.size())
  {
    glm::vec3 middle_point = (length_point_vec_[0]->getItemPosition() + length_point_vec_[1]->getItemPosition())/2.0f;
    GraphicItemPoint* item1 = addNodePoint(length_point_vec_[0]->getItemPosition());
    GraphicItemPoint* item2 = addNodePoint(middle_point);
    GraphicItemPoint* item3 = addNodePoint(length_point_vec_[1]->getItemPosition());
    item1->setType(display_utils::ITEM_MEASURE_ANGLE_COMPONENT_SPHERE);
    item2->setType(display_utils::ITEM_MEASURE_ANGLE_COMPONENT_SPHERE);
    item3->setType(display_utils::ITEM_MEASURE_ANGLE_COMPONENT_SPHERE);
    angle_point_vec_.push_back(item1);
    angle_point_vec_.push_back(item2);
    angle_point_vec_.push_back(item3);
    angle_center_control_point_ = item2;
    std::vector<float> data_line;
    for (int i = 0; i < angle_point_vec_.size(); i++)
    {
      glm::vec3 position = angle_point_vec_[i]->getItemPosition();
      data_line.push_back(position.x);
      data_line.push_back(position.y);
      data_line.push_back(position.z);
    }
    glm::vec4 color = {1.0,1.0,1.0,1.0};
    //创建线
    angle_line_ =  addLine(data_line, color);
    angle_line_->setType(display_utils::ITEM_MEASURE_ANGLE_COMPONENT_LINE);
    angle_text_ = addText("", color);
    angle_text_->setType(display_utils::ITEM_MEASURE_ANGLE_COMPONENT_TEXT);

    data_line.clear();
    getAlphaArcControlPoints(data_line);
     
    color.x = 1.0;
    color.y = 1.0;
    color.z = 0.0;
    alpha_line_ = addLine(data_line, color);
    alpha_line_->setType(display_utils::ITEM_MEASURE_ANGLE_COMPONENT_LINE);

    angle_component_vec_.push_back(item1);
    angle_component_vec_.push_back(item2);
    angle_component_vec_.push_back(item3);
    angle_component_vec_.push_back(angle_line_);
    angle_component_vec_.push_back(angle_text_);
    angle_component_vec_.push_back(alpha_line_);
    angle_line_->setIsDotted(true);
    setAngleComponentVisible(false);
  }

}

void MeasureTool::appendLengthControlPoint(GraphicItemPoint* p)
{
  length_point_vec_.push_back(p);
}

void MeasureTool::setLengthComponentVisible(bool visible)
{
  for (int i = 0; i < length_point_vec_.size(); i++)
  {
    length_point_vec_[i]->setVisible(visible);
  }
  length_text_->setVisible(visible);
  length_text_x_->setVisible(visible);
  length_text_y_->setVisible(visible);
  length_text_z_->setVisible(visible);
  line_->setVisible(visible);
  line_x_->setVisible(visible);
  line_y_->setVisible(visible);
  line_z_->setVisible(visible);
}

void MeasureTool::setAngleComponentVisible(bool visible)
{
  for (int i = 0; i < angle_component_vec_.size(); i++)
  {
      angle_component_vec_[i]->setVisible(visible);
  }
  if (angle_center_control_point_)
  {
    angle_center_control_point_->setVisible(true);
  }
}

std::vector<GraphicItemBase*> MeasureTool::getAngleComponts()
{
  return angle_component_vec_;
}

void MeasureTool::setMeasureMode(display_utils::MeasureToolType type)
{
  measure_mode_ = type;
}

display_utils::MeasureToolType MeasureTool::getMeasureMode()
{
  return measure_mode_;
}

bool MeasureTool::isAngleCenterControlPoint(GraphicItemBase* item)
{
  return angle_center_control_point_ == item;
}

GraphicItemPoint* MeasureTool::getAngleCenterControlPoint()
{
  return angle_center_control_point_;
}

void MeasureTool::resetComponents(bool is_angle)
{
  if (is_angle)
  {
    if (3 != angle_point_vec_.size() && 2 == length_point_vec_.size()) return;
    glm::vec3 end1_point = length_point_vec_[0]->getItemPosition();
    glm::vec3 middle_point = (length_point_vec_[0]->getItemPosition() + length_point_vec_[1]->getItemPosition()) / 2.0f;
    glm::vec3 end2_point = length_point_vec_[1]->getItemPosition();
    angle_point_vec_[0]->setModelmatrix(length_point_vec_[0]->getModelMatrix());
    glm::mat4 matrix = glm::mat4(1.0f);
    matrix = glm::translate(glm::mat4(1.0f), middle_point);
    angle_point_vec_[1]->setModelmatrix(matrix);
    angle_point_vec_[2]->setModelmatrix(length_point_vec_[1]->getModelMatrix());
  }
  else
  {
    if (3 != angle_point_vec_.size() && 2 == length_point_vec_.size()) return;
    glm::vec3 middle_point = (angle_point_vec_[0]->getItemPosition() + angle_point_vec_[2]->getItemPosition()) / 2.0f;
    length_point_vec_[0]->setModelmatrix(angle_point_vec_[0]->getModelMatrix());
    length_point_vec_[1]->setModelmatrix(angle_point_vec_[2]->getModelMatrix());
    glm::mat4 matrix = glm::mat4(1.0f);
    matrix = glm::translate(glm::mat4(1.0f), middle_point);
    angle_point_vec_[1]->setModelmatrix(matrix);
    caculateAxisLength();
  }
  
}

void  MeasureTool::getAlphaArcControlPoints(std::vector<float>& control_points)
{
  if (3 != angle_point_vec_.size())
  {

    return;
  }

  GeometryMath geomotry;
  //计算控制点
  std::vector<glm::vec3> control_points_vec;

  //p1
  glm::vec3 CA = (angle_point_vec_[0]->getItemPosition() - angle_point_vec_[1]->getItemPosition());

  //p3
  glm::vec3 CB = (angle_point_vec_[2]->getItemPosition() - angle_point_vec_[1]->getItemPosition());

  //p2
  glm::vec3 CD = glm::normalize(CA) + glm::normalize(CB);

  float short_len = glm::length(CA) > glm::length(CB) ? glm::length(CB) : glm::length(CA);

  glm::vec3 p1 = angle_point_vec_[1]->getItemPosition() + glm::normalize(CA) * short_len/ 10.0f;
  glm::vec3 p2 = angle_point_vec_[1]->getItemPosition() + glm::normalize(CD) * short_len/ 8.5f;
  glm::vec3 p3 = angle_point_vec_[1]->getItemPosition() + glm::normalize(CB) * short_len/ 10.0f;

  control_points_vec.push_back(p1);
  control_points_vec.push_back(p2);
  control_points_vec.push_back(p3);

  auto points = geomotry.getBezierCurvePoints(control_points_vec, 3);

  for (int i = 0; i < points.size(); i++)
  {
    control_points.push_back(points[i].x);
    control_points.push_back(points[i].y);
    control_points.push_back(points[i].z);
  }

}

