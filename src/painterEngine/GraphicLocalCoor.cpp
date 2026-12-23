#include "painterEngine/GraphicLocalCoor.h"
#include "painterEngine/GraphicItemLine.h"
#include "painterEngine/GraphicItemSphere.h"

GraphicLocalCoor::GraphicLocalCoor(const glm::vec3& origin, const glm::vec3& axis_x,
                                   const glm::vec3 axis_y, const float scale,
                                   bool is_mouse_create)
{

  glm::vec3 axis_z = { 0.0f, 0.0f, 1.0f };
  crossProduct(axis_x, axis_y, axis_z);
  is_mouse_created_ = is_mouse_create;

  if (scale <= 0)
  {
    scale_ = 1;
  }
  else
  {
    scale_ = scale;
  }

  //std::cout << "axis_z is :" << axis_z.x << " " << axis_z.y << " "<< axis_z.z << std::endl;
  //画三个轴
  //x 轴
  glm::vec3 normlize_x = glm::normalize(axis_x);
  glm::vec3 normlize_y = glm::normalize(axis_y);
  glm::vec3 normlize_z = glm::normalize(axis_z);
  addLine(origin, glm::vec3(origin.x + normlize_x.x,
                            origin.y + normlize_x.y,
                            origin.z + normlize_x.z),
          glm::vec4(1.0f, 0.0f, 0.0f, 1.0f), 3);
  //y
  addLine(origin, glm::vec3(origin.x + normlize_y.x,
                            origin.y + normlize_y.y,
                            origin.z + normlize_y.z),
          glm::vec4(0.0f, 1.0f, 0.0f, 1.0f), 3);
  //z
  addLine(origin, glm::vec3(origin.x + normlize_z.x,
                            origin.y + normlize_z.y,
                            origin.z + normlize_z.z),
          glm::vec4(0.0f, 0.0f, 1.0f, 1.0f), 3);


  position_ = origin;
  //添加原点
  addBasePoint(origin);

  setBasePointVisible(false);

  {
    glm::vec3 origin_0 = origin;

    //计算矩阵
    model_matrix_[0][0] = normlize_x.x;
    model_matrix_[1][0] = normlize_x.y;
    model_matrix_[2][0] = normlize_x.z;
    model_matrix_[3][0] = origin_0.x;

    model_matrix_[0][1] = normlize_y.x;
    model_matrix_[1][1] = normlize_y.y;
    model_matrix_[2][1] = normlize_y.z;
    model_matrix_[3][1] = origin_0.y;

    model_matrix_[0][2] = normlize_z.x;
    model_matrix_[1][2] = normlize_z.y;
    model_matrix_[2][2] = normlize_z.z;
    model_matrix_[3][2] = origin_0.z;

    model_matrix_[0][3] = 0;
    model_matrix_[1][3] = 0;
    model_matrix_[2][3] = 0;
    model_matrix_[3][3] = 1;

  }
  
  init_model_matrix_ = model_matrix_;
}

GraphicLocalCoor::~GraphicLocalCoor()
{

}

void GraphicLocalCoor::createLocalCoordinate(const glm::vec3& origin)
{
  //x
  addLine(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.0f, 0.0f, 0.0f),
          glm::vec4(0.0f, 0.0f, 1.0f, 1.0f), 3);

  //y
  addLine(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f),
          glm::vec4(0.0f, 1.0f, 0.0f, 1.0f), 3);

  //z
  addLine(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f),
          glm::vec4(1.0f, 0.0f, 0.0f, 1.0f), 3);
}

void GraphicLocalCoor::addLine(const glm::vec3& begin_point, const glm::vec3& end_point,
                               glm::vec4 color, int line_width,
                               display_utils::ItemType type)
{
  std::vector<float> vertex_data;
  vertex_data.push_back(begin_point.x);
  vertex_data.push_back(begin_point.y);
  vertex_data.push_back(begin_point.z);
  vertex_data.push_back(end_point.x);
  vertex_data.push_back(end_point.y);
  vertex_data.push_back(end_point.z);

  GraphicItemLine* line_item = new GraphicItemLine(color);
  line_item->setvertex_data(vertex_data);
  line_item->setLinewidth(line_width);
  //设置内存布局
  std::vector<display_utils::BufferLayout> layouts;
  display_utils::BufferLayout lay_1 = { display_utils::BufferDataType::BUFFER_FLOAT3, "a_position", 0, 0, 0, true };
  layouts.push_back(lay_1);
  line_item->setBufferLayout(layouts);
  //line_item->setVisible(is_mouse_created_);
  //平移到原点--->缩放--->平移
  glm::mat4 model = glm::mat4(1.0f);
  glm::mat4 trans_origin = glm::translate(model, -begin_point);
  glm::mat4 trans_back = glm::translate(model, begin_point);
  glm::mat4 scale = glm::scale(model, glm::vec3(scale_));

  model = trans_back * scale * trans_origin;
  line_item->setItemPosition(begin_point);
  line_item->setModelmatrix(model);
  line_item->setInitModelMatrix(model);
  line_item->setType(type);
  line_item->setIsDotted(false);
  line_vec_.push_back(line_item);
}

void GraphicLocalCoor::crossProduct(const glm::vec3 vector_A, const glm::vec3 vector_B,
                                    glm::vec3& vector_result)
{
  vector_result.x = vector_A.y * vector_B.z - vector_A.z * vector_B.y;
  vector_result.y = vector_A.z * vector_B.x - vector_A.x * vector_B.z;
  vector_result.z = vector_A.x * vector_B.y - vector_A.y * vector_B.x;
}

std::vector<GraphicItemBase*> GraphicLocalCoor::getLineVec()
{
  return line_vec_;
}

GraphicItemBase* GraphicLocalCoor::getBasePoint()
{
  return base_point_item_;
}

void GraphicLocalCoor::setChildBelongId()
{
  for (int i = 0; i < line_vec_.size(); i++)
  {
    line_vec_[i]->setParentID(id_);
  }

  if (base_point_item_)
  {
    base_point_item_->setParentID(id_);
  }
}

void GraphicLocalCoor::setVisible(bool visible)
{
  for (int i = 0; i < line_vec_.size(); i++)
  {
    line_vec_[i]->setVisible(visible);
  }
}

void GraphicLocalCoor::clear()
{
  std::vector<GraphicItemBase*>::iterator iter = line_vec_.begin();

  for (; iter != line_vec_.end();)
  {
    auto item = *iter;
    delete item;
    item = nullptr;
    iter = line_vec_.erase(iter);
  }

  if (base_point_item_)
  {
    delete base_point_item_;
    base_point_item_ = nullptr;
  }
}

void GraphicLocalCoor::addBasePoint(const glm::vec3& position)
{
  glm::vec4 color = { 1.0f, 1.0f, 1.0f, 1.0f };
  //创建线上的节点
  base_point_item_ = new GraphicItemSphere(color);
  base_point_item_->setOrigin(position);
  base_point_item_->setRadius(0.05);
  base_point_item_->setTransparency(1.0);

  glm::mat4 model = glm::mat4(1.0f);
  model = glm::translate(model, position);
  base_point_item_->setModelmatrix(model);
  base_point_item_->setInitModelMatrix(model);

  //设置内存布局
  std::vector<display_utils::BufferLayout> layouts;
  display_utils::BufferLayout lay_1 = { display_utils::BufferDataType::BUFFER_FLOAT3, "a_position", 0, 0, 0, true };
  display_utils::BufferLayout lay_2 = { display_utils::BufferDataType::BUFFER_FLOAT3, "a_normal", 0, 0, 0, true };
  layouts.push_back(lay_1);
  layouts.push_back(lay_2);
  base_point_item_->setBufferLayout(layouts);
  base_point_item_->setType(display_utils::ITEM_COOR_SPHERE_CUSTOM);
}

void GraphicLocalCoor::setBasePointVisible(bool visible)
{
  if (base_point_item_)
  {
    base_point_item_->setVisible(visible);
  }
}

void GraphicLocalCoor::setCoorLineVisible(bool visible)
{
  for (int i = 0; i < line_vec_.size(); i++)
  {
    line_vec_[i]->setVisible(visible);
  }
}

void GraphicLocalCoor::updatePosition(const glm::vec3& position)
{
  glm::mat4 trans = glm::translate(glm::mat4(1.0f), position);

  for (int i = 0; i < line_vec_.size(); i++)
  {
    line_vec_[i]->setModelmatrix(trans);
  }

  base_point_item_->setModelmatrix(trans);

  model_matrix_ = trans ;

  position_ = { model_matrix_[3][0], model_matrix_[3][1], model_matrix_[3][2] };


  //std::vector<GraphicItemBase*> coor_items_vec = getLineVec();
  //coor_items_vec.push_back(getBasePoint());

  //for (int i = 0; i < coor_items_vec.size(); i++)
  //{
  //  auto coor_item = coor_items_vec[i];
  //  glm::vec3 center = coor_item->getItemPosition();
  //  glm::vec3 cur_position = position;
  //  glm::vec3 off_set = cur_position - center;

  //  glm::mat4 trans = glm::translate(glm::mat4(1.0f), off_set);
  //  trans = trans * coor_item->getModelMatrix();
  //  coor_item->setModelmatrix(trans);
  //}
}

void GraphicLocalCoor::moveCoor(const glm::vec3& position)
{
  glm::mat4 trans = glm::translate(glm::mat4(1.0f), position);

  transformByMatrix(trans);
}

void GraphicLocalCoor::transformByMatrix(const glm::mat4& trans)
{
  for (int i = 0; i < line_vec_.size(); i++)
  {
    line_vec_[i]->setModelmatrix(trans * line_vec_[i]->getModelMatrix());
  }

  base_point_item_->setModelmatrix(trans * base_point_item_->getModelMatrix());

  model_matrix_ = trans * model_matrix_;

  position_ = glm::vec3(trans * glm::vec4(position_, 1.0f));
}

void GraphicLocalCoor::setModelMatrix(const glm::mat4& trans)
{
  for (int i = 0; i < line_vec_.size(); i++)
  {
    glm::mat4 translate = base_point_item_->getInitModelMatrix();
    line_vec_[i]->setModelmatrix(trans*glm::inverse(translate));
  }

  base_point_item_->setModelmatrix(trans);

  model_matrix_ = trans;
}

void GraphicLocalCoor::transformByMatrixInWorld(const glm::mat4& trans)
{
  for (int i = 0; i < line_vec_.size(); i++)
  {
    line_vec_[i]->setModelmatrix(trans * line_vec_[i]->getInitModelMatrix());
  }

  base_point_item_->setModelmatrix(trans * getInitModelMatrix());

  model_matrix_ = trans * getInitModelMatrix();

  position_ = { model_matrix_[3][0], model_matrix_[3][1], model_matrix_[3][2] };
}

void GraphicLocalCoor::setCanBeAdsorded(bool is_can)
{
  is_can_be_adsorded_ = is_can;

  if (!is_can_be_adsorded_)
  {
    setBasePointVisible(false);
  }
}

bool GraphicLocalCoor::getIsCanbeAdsorded()
{
  return is_can_be_adsorded_;
}

void GraphicLocalCoor::setRenderAble(bool enable)
{
  is_renderable_ = enable;
  for (int i = 0; i < line_vec_.size(); i++)
  {
    glm::mat4 translate = base_point_item_->getInitModelMatrix();
    line_vec_[i]->setRenderAble(enable);
  }

  base_point_item_->setRenderAble(enable);
}
