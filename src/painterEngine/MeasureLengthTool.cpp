#include "painterEngine/MeasureLengthTool.h"
#include "painterEngine/GraphicItemLine.h"
#include "painterEngine/GraphicItemSphere.h"
#include "painterEngine/GraphicItemText.h"
#include "common/commonDef.h"

#ifdef _MSC_VER
#include <direct.h>
#else
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#endif

MeasureLengthTool::MeasureLengthTool(const glm::vec3& start_point,
                                     const std::string& shader_path): GraphicObject()
{
  shader_base_dir_ = shader_path;

  if (shader_base_dir_.empty())
  {
    LOG_RPENGINE_ERROR("shader dir is empty");
  }

  //创建线上的节点
  addNodePoint(start_point);

  glm::vec4 color = { 1.0f, 1.0f, 1.0f, 1.0f };
  std::vector<float> data_line;
  data_line.push_back(start_point.x);
  data_line.push_back(start_point.y);
  data_line.push_back(start_point.z);

  //创建线
  line_ = new GraphicItemLine(color);
  line_->setvertex_data(data_line);
  line_->setTransparency(1.0);
  //设置内存布局
  std::vector<display_utils::BufferLayout> layouts1;
  display_utils::BufferLayout lay_3 = { display_utils::BufferDataType::BUFFER_FLOAT3, "a_position", 0, 0, 0, true };
  layouts1.push_back(lay_3);
  line_->setBufferLayout(layouts1);
  line_->setClosed(false);
  line_->setLinewidth(1);
  line_->initVAOVBO();
  line_->setType(display_utils::ITEM_MEASURE_LENGTH_COMPONENT_LINE);
  //创建文本对象

  length_text_ = new GraphicItemText( glm::vec4(color[0], color[1],
                                  color[2], color[3]));

  length_text_->loadFacesByASCII();
  length_text_->initVAOVBO();

  length_text_->setType(display_utils::ITEM_TEXT);
  length_text_->setTransparency(1);
  length_text_->setScale(0.3);

}

MeasureLengthTool::~MeasureLengthTool()
{
  clear();
}

void MeasureLengthTool::updateLine(const glm::vec3& cursor_point,
                                   const int screen_x,
                                   const int screen_y)
{
  std::vector<float> data;

  for (int i = 0; i < node_point_vec_.size(); i++)
  {
    glm::vec3 point = node_point_vec_[i]->getOrigin();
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
  line_->setLinewidth(1);
  line_->initVAOVBO();

  if (!length_text_)
  {
    LOG_RPENGINE_ERROR("text is null");
    return;
  }

  length_ = 0;

  //计算距离
  if (1 == node_point_vec_.size())
  {
    length_ = glm::distance(node_point_vec_[0]->getOrigin(), cursor_point);
  }
  else if (node_point_vec_.size() > 1)
  {

    if (node_point_vec_.size() % 2 == 0)
    {
      for (int i = 0; i < node_point_vec_.size();)
      {
        length_ += glm::distance(node_point_vec_[i]->getOrigin(), node_point_vec_[i + 1]->getOrigin());
        i += 2;
      }

      int size = node_point_vec_.size();
      length_ += glm::distance(node_point_vec_[size - 1]->getOrigin(), cursor_point);
    }
    else
    {
      for (int i = 0; i < node_point_vec_.size() - 1;)
      {
        length_ += glm::distance(node_point_vec_[i]->getOrigin(), node_point_vec_[i + 1]->getOrigin());
        i += 2;
      }

      int size = node_point_vec_.size();
      length_ += glm::distance(node_point_vec_[size - 1]->getOrigin(), cursor_point);
    }
  }

  length_ = roundf(length_ * 100.0) / 100.0f;
  length_text_->setAscIIText(std::to_string(length_));
  length_text_->setOriginPos(screen_x, screen_y);

}

void MeasureLengthTool::addNodePoint(const glm::vec3& node_point)
{
  glm::vec4 color = { 0.0f, 0.0f, 1.0f, 1.0f };
  //创建线上的节点
  GraphicItemSphere* sphere_item = new GraphicItemSphere(color);
  new_add_sphere_item_ = sphere_item;
  node_point_vec_.push_back(sphere_item);
  sphere_item->setOrigin(node_point);
  sphere_item->setRadius(0.01);
  sphere_item->setTransparency(1.0);

  glm::mat4 model = glm::mat4(1.0f);
  model = glm::translate(model, node_point);
  sphere_item->setModelmatrix(model);
  sphere_item->setType(display_utils::ITEM_MEASURE_LENGTH_COMPONENT_SPHERE);
  //设置内存布局
  std::vector<display_utils::BufferLayout> layouts;
  display_utils::BufferLayout lay_1 = { display_utils::BufferDataType::BUFFER_FLOAT3, "a_position", 0, 0, 0, true };
  display_utils::BufferLayout lay_2 = { display_utils::BufferDataType::BUFFER_FLOAT3, "a_normal", 0, 0, 0, true };
  layouts.push_back(lay_1);
  layouts.push_back(lay_2);
  sphere_item->setBufferLayout(layouts);
  sphere_item->initVAOVBO();
}

void MeasureLengthTool::clear()
{
  for (int i = 0; i < node_point_vec_.size(); i++)
  {
    auto temp = node_point_vec_[i];

    if (temp)
    {
      delete temp;
      temp = nullptr;
    }
  }

  new_add_sphere_item_ = nullptr;

  node_point_vec_.clear();

  if (line_)
  {
    delete line_;
    line_ = nullptr;
  }

  if (length_text_)
  {
    delete length_text_;
    length_text_ = nullptr;
  }
}

std::vector<GraphicItemBase*> MeasureLengthTool::getComponentItems()
{
  std::vector<GraphicItemBase*> items;
  items.insert(items.begin(), node_point_vec_.begin(), node_point_vec_.end());

  if (line_)
  {
    items.push_back(line_);
  }

  if (length_text_)
  {
    items.push_back(length_text_);
  }

  return items;
}

GraphicItemSphere* MeasureLengthTool::getNewAddNodePointItem()
{
  return new_add_sphere_item_;
}

void MeasureLengthTool::setIsFinished(bool finished)
{
  is_finished_ = finished;
  std::cout << "setIsFinished  ------" << finished << std::endl;

  if (is_finished_)
  {
    //最后一个点的屏幕坐标

    updateLine(glm::vec3(0.0f, 0.0f, 0.0f), 200, 200);
  }
}

void MeasureLengthTool::setWindowSize(int width, int height)
{
  if (length_text_)
  {
    length_text_->setWindowSize(width, height);
  }
}