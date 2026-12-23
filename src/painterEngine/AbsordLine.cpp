#include"painterEngine/AbsordLine.h"
#include "painterEngine/GraphicItemLine.h"

AbsordLine::AbsordLine(const std::string& shader_path)
{
  if (shader_path.empty())
  {
    LOG_RPENGINE_ERROR("shader_path is empty,failed to create absordline");
    return;
  }

  glm::vec4 color = {1.0f, 1.0f, 1.0f, 1.0f};
  std::vector<float> data_line;
  //创建线
  line_ = new GraphicItemLine(color);
  line_->setvertex_data(data_line);
  line_->setTransparency(1.0);
  //设置内存布局
  std::vector<display_utils::BufferLayout> layouts1;
  display_utils::BufferLayout lay = { display_utils::BufferDataType::BUFFER_FLOAT3, "a_position", 0, 0, 0, true };
  layouts1.push_back(lay);
  line_->setBufferLayout(layouts1);
  line_->setClosed(false);
  line_->setLinewidth(2);
  line_->initVAOVBO();
  line_->setType(display_utils::ITEM_LINE);
}

AbsordLine::~AbsordLine()
{

}

void AbsordLine::update(const glm::vec3& start_point, const glm::vec3& end_point)
{
  std::vector<float> data_line;
  data_line.push_back(start_point.x);
  data_line.push_back(start_point.y);
  data_line.push_back(start_point.z);
  data_line.push_back(end_point.x);
  data_line.push_back(end_point.y);
  data_line.push_back(end_point.z);

  //创建线
  if (!line_)
  {
    LOG_RPENGINE_ERROR("absord_line is null");
    return;
  }

  line_->setvertex_data(data_line);
  line_->setTransparency(1.0);
  //设置内存布局
  std::vector<display_utils::BufferLayout> layouts;
  display_utils::BufferLayout lay = { display_utils::BufferDataType::BUFFER_FLOAT3, "a_position", 0, 0, 0, true };
  layouts.push_back(lay);
  line_->setBufferLayout(layouts);
  line_->setClosed(false);
  line_->setLinewidth(2);
  line_->initVAOVBO();
}

void AbsordLine::clear()
{
  if (line_)
  {
    delete line_;
    line_ = nullptr;
  }
}

GraphicItemBase* AbsordLine::getAbsordLine()
{
  return   line_;
}

void AbsordLine::setVisible(bool visible)
{
  if (line_)
  {
    line_->setVisible(visible);
  }
}

void AbsordLine::setId(int id)
{
  id_ = id;

  if (line_)
  {
    line_->setParentID(id_);
  }
}

int AbsordLine::getId()
{
  return id_;
}
