#include "painterEngine/GraphicUrdfModel.h"
#include "painterEngine/GraphicItemStl.h"
#include <iostream>
#include <string>
#include <fstream>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <tuple>

GraphicUrdfModel::GraphicUrdfModel(display_utils::ModelType type)
  : GraphicModel(type)
{

}


GraphicUrdfModel::~GraphicUrdfModel()
{

  for (int i = 0; i < stl_vec_.size(); i++)
  {
    if (stl_vec_[i])
    {
      delete stl_vec_[i];
      stl_vec_[i] = nullptr;
    }
  }

  for (int i = 0; i < node_vec_.size(); i++)
  {
    if (node_vec_[i])
    {
      delete node_vec_[i];
      node_vec_[i] = nullptr;
    }
  }
}

void GraphicUrdfModel::loadModel(std::string file_path)
{
  char* path = (char*)file_path.c_str();
  std::string xmlstr = readFileIntoString(path);

  UrdfParser::getInstance().parseUrdf(xmlstr, robot_model_);

  for (int i = 0; i < robot_model_.link_array.size(); i++)
  {
    //std::cout << "link name is -----------" << model_.link_array[i].name << std::endl;

#if 0
    std::vector<urdf::Collision> collision_array = model_.link_array[i].collision_array;

    for (int c = 0; c < collision_array.size(); c++)
    {
      std::string colorStr = collision_array[c].material.color;
      glm::vec3 color = { 1.0f, 1.0f, 1.0f };
      float alpha = 1.0f;
      getColorAndAphaFromString(colorStr, color, alpha);

      GraphicItemStl* stlItem = new GraphicItemStl(vs_path, fs_path, color);
      glm::mat4 model = glm::mat4(1.0f);
      model = glm::translate(model, glm::vec3(-5.0f + 1.0f * i, 3.0f, 0.0f));
      stlItem->setLightColor(glm::vec3(1.0f, 0.1f, 0.0f));
      stlItem->setLightPos(glm::vec3(10.0f, 4.0f, 0.0f));
      stlItem->setModelmatrix(model);
      std::string replaceStr = "package://";


      int length = collision_array[c].geometry.mesh.filename.length();
      std::string filePath = collision_array[c].geometry.mesh.filename.substr(replaceStr.size(), length);
      std::string resultPath = package_dir_ + filePath;
      stlItem->setStlFilePath(resultPath);
      stlItem->initVAOVBO();
      stl_vec_.push_back(stlItem);
      stl_name_map_.insert(make_pair(stlItem, model_.link_array[i].name));

    }

#endif
    std::vector<urdf::Visual> visual_array = robot_model_.link_array[i].visual_array;

    for (int v = 0; v < visual_array.size(); v++)
    {
      std::string color_str = visual_array[v].material.color;

      glm::vec3 color = { 1.0f, 1.0f, 1.0f };
      float alpha = 1.0f;
      getColorAndAphaFromString(color_str, color, alpha);

      GraphicItemStl* stl_item = new GraphicItemStl(glm::vec4(color, alpha));
      glm::mat4 model = glm::mat4(1.0f);
      model = glm::translate(model, glm::vec3(-5.0f + 1.0f * i, 1.0f, 0.0f));
      stl_item->setModelmatrix(model);
      stl_item->setType(display_utils::ITEM_LINK_STL);
      stl_item->setTransparency(1.0);
      std::string replace_str = "package://";
      int length = visual_array[v].geometry.mesh.filename.length();
      std::string mesh_path = visual_array[v].geometry.mesh.filename.substr(replace_str.size(), length);
#if 1
      std::vector<std::string> mesh_str_vec;
      stringSplit(mesh_path, "/", mesh_str_vec);

      std::vector<std::string> urdf_str_vec;
      stringSplit(file_path, "/", urdf_str_vec);
      //查找模型路径
      int index = -1;

      for (int i = 0; i < urdf_str_vec.size(); i++)
      {
        if (mesh_str_vec.size() > 0 && (urdf_str_vec[i] == mesh_str_vec[0]))
        {
          index = i;
          break;
        }
      }

      package_dir_ = "";

      if (index >= 0)
      {
        for (int i = 0; i < index; i++)
        {
          package_dir_ += urdf_str_vec[i] + "/";
        }
      }

#endif
      std::string result_path = package_dir_ + mesh_path;
      stl_item->setStlFilePath(result_path);
      glm::vec3 scale = { 1.0f, 1.0f, 1.0f };
      getVec3FromString(visual_array[v].geometry.mesh.scaleStr, scale);
      stl_item->setName(robot_model_.link_array[i].name);
      stl_item->setScale(scale);
      stl_item->parseData();
      std::vector<display_utils::BufferLayout> layouts;

      display_utils::BufferLayout lay_1 = { display_utils::BufferDataType::BUFFER_FLOAT3, "a_Position", 0, 0, 0, true };
      display_utils::BufferLayout lay_2 = { display_utils::BufferDataType::BUFFER_FLOAT3, "a_Normal", 0, 0, 0, true };
      layouts.push_back(lay_1);
      layouts.push_back(lay_2);
      stl_item->setBufferLayout(layouts);
      stl_vec_.push_back(stl_item);
      stl_name_map_.insert(make_pair(stl_item, robot_model_.link_array[i].name));
    }

  }

  //组装机械臂
  //1.求各个机械臂的矩阵
  std::map< GraphicItemBase*, std::string>::iterator iter = stl_name_map_.begin();

  createTreeNodes();

  root_ = createTFTree();

  for (; iter != stl_name_map_.end(); iter++)
  {
    std::stack<urdf::TFTreeNodeData*> stack;
    getPathNodesByKey(root_, iter->second, stack);
    glm::mat4 trans = glm::mat4(1.0f);
    getNodeMatrix(trans, stack);

    glm::vec3 rotateAxis = { 0.0f, 0.0f, 0.0f };
    getNodeRotateAxis(root_, iter->second, rotateAxis);

    dynamic_cast<GraphicItemBase*>(iter->first)->setRotateAxis(rotateAxis);

    //获取旋转轴
    dynamic_cast<GraphicItemBase*>(iter->first)->setModelmatrix(trans);
    dynamic_cast<GraphicItemBase*>(iter->first)->setInitModelMatrix(trans);

    dynamic_cast<GraphicItemBase*>(iter->first)->setVisible(true);
  }

}

void GraphicUrdfModel::stringSplit(const std::string& str, const std::string& splits,
                                   std::vector<std::string>& res)
{
  if (str == "")
  {
    return;
  }

  //在字符串末尾也加入分隔符，方便截取最后一段
  std::string strs = str + splits;
  size_t pos = strs.find(splits);
  int step = splits.size();

  // 若找不到内容则字符串搜索函数返回 npos
  while (pos != strs.npos)
  {
    std::string temp = strs.substr(0, pos);
    res.push_back(temp);
    //去掉已分割的字符串,在剩下的字符串中进行分割
    strs = strs.substr(pos + step, strs.size());
    pos = strs.find(splits);
  }
}

void GraphicUrdfModel::getColorAndAphaFromString(std::string clr_str, glm::vec3& color,
    float& alpha)
{
  std::vector<std::string> res_str_vec;
  stringSplit(clr_str, " ", res_str_vec);
  float r = 1.0f;
  float g = 1.0f;
  float b = 1.0f;
  alpha = 1.0f;

  if (res_str_vec.size() >= 4)
  {
    r = atof(res_str_vec[0].c_str());
    g = atof(res_str_vec[1].c_str());
    b = atof(res_str_vec[2].c_str());
    alpha = atof(res_str_vec[3].c_str());
  }

  color = glm::vec3(r, g, b);
}

void GraphicUrdfModel::getVec3FromString(std::string clr_str, glm::vec3& value)
{
  if (clr_str.empty())
  {
    value = glm::vec3(0, 0, 0);
    return;
  }

  std::vector<std::string> res_str_vec;
  stringSplit(clr_str, " ", res_str_vec);
  float r = 1.0f;
  float g = 1.0f;
  float b = 1.0f;

  if (res_str_vec.size() >= 3)
  {
    r = atof(res_str_vec[0].c_str());
    g = atof(res_str_vec[1].c_str());
    b = atof(res_str_vec[2].c_str());
  }

  value = glm::vec3(r, g, b);
}


std::string GraphicUrdfModel::readFileIntoString(const char* file_name)
{
  std::ifstream ifile(file_name);
  //将文件读取到ostringstream对象buf中
  std::ostringstream buf;
  char ch;

  while (buf && ifile.get(ch))
  {
    buf.put(ch);
  }

  //返回与流对象buf关联的字符串
  return buf.str();
}

std::string GraphicUrdfModel::findBaseLinkName()
{
  std::string base_name;

  std::vector<std::string> link_name_vec;
  std::vector<std::string> joint_child_name_vec;

  for (int i = 0; i < robot_model_.link_array.size(); i++)
  {
    link_name_vec.push_back(robot_model_.link_array[i].name);
  }

  for (int j = 0; j < robot_model_.joint_array.size(); j++)
  {
    joint_child_name_vec.push_back(robot_model_.joint_array[j].child_link_name);
  }

  for (int k = 0; k < link_name_vec.size(); k++)
  {
    std::string name = link_name_vec[k];
    bool is_exist = false;

    for (int m = 0; m < joint_child_name_vec.size(); m++)
    {
      if (name == joint_child_name_vec[m])
      {
        is_exist = true;
        break;
      }
    }

    if (!is_exist)
    {
      base_name = name;
    }
  }

  return base_name;
}

urdf::TFTreeNodeData* GraphicUrdfModel::createTFTree()
{
  //最后一个添加的即是基座
  if (0 == node_vec_.size())
  {
    return nullptr;
  }

  urdf::TFTreeNodeData* root = node_vec_.back();

  for (int i = 0; i < node_vec_.size(); i++)
  {
    for (int j = 0; j < node_vec_.size(); j++)
    {
      if (node_vec_[i]->name == node_vec_[j]->parent_name)
      {
        node_vec_[i]->child_node_datas.push_back(node_vec_[j]);
      }
    }
  }

  return root;
}

void GraphicUrdfModel::createTreeNodes()
{
  node_vec_.clear();

  for (int i = 0; i < robot_model_.joint_array.size(); i++)
  {
    urdf::TFTreeNodeData* node = new urdf::TFTreeNodeData;
    node->name = robot_model_.joint_array[i].child_link_name;
    node->parent_name = robot_model_.joint_array[i].parent_link_name;

    glm::vec3 axis = { 0.0f, 0.0f, 0.0f };
    getVec3FromString(robot_model_.joint_array[i].axis, axis);
    node->axis = axis;
    glm::mat4 model = glm::mat4(1.0f);
    glm::vec3 coordinate = model * glm::vec4(base_coordinate_, 1.0f);
    node->coordinate = coordinate;
    glm::vec3 rpy = { 0.0f, 0.0f, 0.0f };
    getVec3FromString(robot_model_.joint_array[i].origin.rotation_str, rpy);
    glm::vec3 position = { 0.0f, 0.0f, 0.0f };
    getVec3FromString(robot_model_.joint_array[i].origin.xyz_str, position);
    //std::cout << "link name is ----"<< node->name << std::endl;
    //std::cout << "rpy is ----"<< rpy.x<<" "<<rpy.y <<" "<<rpy.z<< std::endl;
    //std::cout << "position is ----"<< position.x<<" "<< position.y <<" "<< position.z<< std::endl;

    calcTransformMatrix(model, rpy, coordinate, position);
    glm::vec3 rotate_axis = { 1.0f, 0.0f, 0.0f };
    getVec3FromString(robot_model_.joint_array[i].axis, rotate_axis);
    node->axis = rotate_axis;

    node->mat_matrix = model;
    node->limit = robot_model_.joint_array[i].limit;
    node_vec_.push_back(node);
  }

  //创建基座节点
  std::vector<int> indexVec;
  std::string baseName = findBaseLinkName();

  for (int i = 0; i < robot_model_.joint_array.size(); i++)
  {
    if (robot_model_.joint_array[i].parent_link_name == baseName)
    {
      urdf::TFTreeNodeData* node = new urdf::TFTreeNodeData;
      node->name = robot_model_.joint_array[i].parent_link_name;
      glm::vec3 axis = { 1.0f, 1.0f, 1.0f };
      getVec3FromString(robot_model_.joint_array[i].axis, axis);
      node->axis = axis;
      glm::mat4 model = glm::mat4(1.0f);
      glm::vec3 coordinate = model * glm::vec4(base_coordinate_, 1.0f);
      node->coordinate = coordinate;

      glm::vec3 rpy = base_rpy_;
      glm::vec3 position = base_position_;
      calcTransformMatrix(model, rpy, coordinate, position);

      node->mat_matrix = model;
      node->limit = robot_model_.joint_array[i].limit;
      node_vec_.push_back(node);
      break;
    }

  }

  //计算visual局部坐标
  for (int i = 0; i < node_vec_.size(); i++)
  {
    urdf::TFTreeNodeData* node = node_vec_[i];

    for (int j = 0; j < robot_model_.link_array.size(); j++)
    {
      for (int k = 0; k < robot_model_.link_array[j].visual_array.size(); k++)
      {
        if (node->name == robot_model_.link_array[j].name)
        {
          glm::mat4 model = glm::mat4(1.0f);
          glm::vec3 coordinate = model * glm::vec4(base_coordinate_, 1.0f);
          node->coordinate = coordinate;
          glm::vec3 rpy = { 0.0f, 0.0f, 0.0f };
          getVec3FromString(robot_model_.link_array[j].visual_array[k].origin.rotation_str, rpy);

          glm::mat4 rotate_x = glm::mat4(1.0f);
          rotate_x = glm::rotate(rotate_x, rpy.x, glm::vec3(coordinate.x, 0, 0));
          glm::mat4 rotate_y = glm::mat4(1.0f);
          rotate_y = glm::rotate(rotate_y, rpy.y, glm::vec3(0, coordinate.y, 0));
          glm::mat4 rotate_z = glm::mat4(1.0f);
          rotate_z = glm::rotate(rotate_z, rpy.z, glm::vec3(0, 0, coordinate.z));
          glm::mat4 rotate = rotate_x * rotate_y * rotate_z;
          node_vec_[i]->mat_matrix *= rotate;


          glm::vec3 position = { 0.0f, 0.0f, 0.0f };
          getVec3FromString(robot_model_.link_array[j].visual_array[k].origin.xyz_str, position);
          model = glm::translate(model, position);

          node_vec_[i]->mat_matrix *= model;
        }
      }
    }
  }
}

void GraphicUrdfModel::createMovingTreeNodes(std::map<std::string, float>& nameAngleMap)
{
  node_vec_.clear();

  for (int i = 0; i < robot_model_.joint_array.size(); i++)
  {
    urdf::TFTreeNodeData* node = new urdf::TFTreeNodeData;
    node->name = robot_model_.joint_array[i].child_link_name;
    node->parent_name = robot_model_.joint_array[i].parent_link_name;

    glm::vec3 axis = { 0.0f, 0.0f, 0.0f };
    getVec3FromString(robot_model_.joint_array[i].axis, axis);
    node->axis = axis;
    glm::mat4 model = glm::mat4(1.0f);
    glm::vec3 Coordinate = model * glm::vec4(base_coordinate_, 1.0f);
    node->coordinate = Coordinate;
    glm::vec3 rpy = { 0.0f, 0.0f, 0.0f };
    getVec3FromString(robot_model_.joint_array[i].origin.rotation_str, rpy);
    glm::vec3 position = { 0.0f, 0.0f, 0.0f };
    getVec3FromString(robot_model_.joint_array[i].origin.xyz_str, position);

    calcTransformMatrix(model, rpy, Coordinate, position);
    glm::vec3 rotate_axis = { 1.0f, 0.0f, 0.0f };
    getVec3FromString(robot_model_.joint_array[i].axis, rotate_axis);
    node->axis = rotate_axis;
    //根据给定的旋转角度计算对应关节的变换矩阵
    std::map<std::string, float>::iterator iter = nameAngleMap.begin();

    for (; iter != nameAngleMap.end(); iter++)
    {
      if (iter->first == node->name)
      {
        //std::cout << "link name is : " << iter->first << std::endl;
        //model = glm::rotate(model,glm::radians(iter->second), rotate_axis);
        model = glm::rotate(model, iter->second, rotate_axis);//弧度
      }
    }

    node->mat_matrix = model;
    node->limit = robot_model_.joint_array[i].limit;
    node_vec_.push_back(node);
  }

  //创建基座节点
  std::vector<int> index_vec;
  std::string base_name = findBaseLinkName();

  for (int i = 0; i < robot_model_.joint_array.size(); i++)
  {
    if (robot_model_.joint_array[i].parent_link_name == base_name)
    {
      urdf::TFTreeNodeData* node = new urdf::TFTreeNodeData;
      node->name = robot_model_.joint_array[i].parent_link_name;
      glm::vec3 axis = { 1.0f, 1.0f, 1.0f };
      getVec3FromString(robot_model_.joint_array[i].axis, axis);
      node->axis = axis;
      glm::mat4 model = glm::mat4(1.0f);
      glm::vec3 coordinate = model * glm::vec4(base_coordinate_, 1.0f);
      node->coordinate = coordinate;

      glm::vec3 rpy = base_rpy_;
      glm::vec3 position = base_position_;
      calcTransformMatrix(model, rpy, coordinate, position);

      node->mat_matrix = model;
      node->limit = robot_model_.joint_array[i].limit;
      node_vec_.push_back(node);
      break;
    }

  }

  //计算visual局部坐标
  for (int i = 0; i < node_vec_.size(); i++)
  {
    urdf::TFTreeNodeData* node = node_vec_[i];

    for (int j = 0; j < robot_model_.link_array.size(); j++)
    {
      for (int k = 0; k < robot_model_.link_array[j].visual_array.size(); k++)
      {
        if (node->name == robot_model_.link_array[j].name)
        {
          glm::mat4 model = glm::mat4(1.0f);
          glm::vec3 coordinate = model * glm::vec4(base_coordinate_, 1.0f);
          node->coordinate = coordinate;
          glm::vec3 rpy = { 0.0f, 0.0f, 0.0f };
          getVec3FromString(robot_model_.link_array[j].visual_array[k].origin.rotation_str, rpy);

          glm::mat4 rotate_x = glm::mat4(1.0f);
          rotate_x = glm::rotate(rotate_x, rpy.x, glm::vec3(coordinate.x, 0, 0));
          glm::mat4 rotate_y = glm::mat4(1.0f);
          rotate_y = glm::rotate(rotate_y, rpy.y, glm::vec3(0, coordinate.y, 0));
          glm::mat4 rotate_z = glm::mat4(1.0f);
          rotate_z = glm::rotate(rotate_z, rpy.z, glm::vec3(0, 0, coordinate.z));
          glm::mat4 rotate = rotate_x * rotate_y * rotate_z;
          node_vec_[i]->mat_matrix *= rotate;


          glm::vec3 position = { 0.0f, 0.0f, 0.0f };
          getVec3FromString(robot_model_.link_array[j].visual_array[k].origin.xyz_str, position);
          model = glm::translate(model, position);

          node_vec_[i]->mat_matrix *= model;
        }
      }
    }
  }
}

void GraphicUrdfModel::calcTransformMatrix(glm::mat4& model, const glm::vec3& rpy,
    const glm::vec3& coor,
    const glm::vec3& position)
{
  glm::mat4 rotate_x = glm::mat4(1.0f);
  rotate_x = glm::rotate(rotate_x, rpy.x, glm::vec3(coor.x, 0, 0));
  glm::mat4 rotate_y = glm::mat4(1.0f);
  rotate_y = glm::rotate(rotate_y, rpy.y, glm::vec3(0, coor.y, 0));
  glm::mat4 rotate_z = glm::mat4(1.0f);
  rotate_z = glm::rotate(rotate_z, rpy.z, glm::vec3(0, 0, coor.z));
  glm::mat4 rotate = rotate_x * rotate_y * rotate_z;
  model = glm::translate(model, position);
  model = model * rotate;

}

void GraphicUrdfModel::getNodeMatrix(glm::mat4& model, std::stack<urdf::TFTreeNodeData*> stack)
{
  while (!stack.empty())
  {
    model = stack.top()->mat_matrix * model;
    stack.pop();
  }
}

void GraphicUrdfModel::getNodeRotateAxis(urdf::TFTreeNodeData* root, std::string target_name,
    glm::vec3& axis)
{
  if (root->name == "base_link")
  {
    for (int i = 0; i < root->child_node_datas.size(); i++)
    {
      getNodeRotateAxis(root->child_node_datas[i], target_name, axis);
    }
  }
  else if (root->name == target_name)
  {
    axis = root->axis;
    //std::cout << "name is -------" << targetname << "    rotateAxis is ----" << axis.x << " " << axis.y << " " << axis.z << std::endl;
    return;
  }
  else
  {
    for (int i = 0; i < root->child_node_datas.size(); i++)
    {
      getNodeRotateAxis(root->child_node_datas[i], target_name, axis);
    }
  }
}


std::vector<GraphicItemBase*>& GraphicUrdfModel::getStlVec()
{
  return stl_vec_;
}

void GraphicUrdfModel::setPackageDir(std::string dir)
{
  package_dir_ = dir;
}

bool GraphicUrdfModel::getPathNodesByKey(urdf::TFTreeNodeData* root, std::string target_name,
    std::stack<urdf::TFTreeNodeData*>& stack)
{
  bool b = false;

  if (root != nullptr)
  {
    /*std::cout << "push name -------" << root->name << std::endl;*/
    stack.push(root);

    if (root->name == target_name)
    {
      return true;
    }

    std::vector<urdf::TFTreeNodeData*> childrens = root->child_node_datas;

    for (int i = 0; i < childrens.size(); i++)
    {
      b = getPathNodesByKey(childrens[i], target_name, stack);

      if (b)
      {
        break;
      }
    }

    if (!b)
    {
      stack.pop();
    }
  }

  return b;
}

void GraphicUrdfModel::setBasePosition(const glm::vec3& position, const glm::vec3& rpy)
{
  base_position_ = position;
  base_rpy_ = rpy;
  position_ = position;
}

void GraphicUrdfModel::setBasePosition(const glm::vec3& position)
{
  base_position_ = position;
  position_ = position;
}

void GraphicUrdfModel::setBaseRPY(const glm::vec3& rpy)
{
  base_rpy_ = rpy;
}

void GraphicUrdfModel::driveLinkNodesMove(std::map<std::string, float> name_angle_map)
{
  //1.求各个机械臂的矩阵
  std::map< GraphicItemBase*, std::string>::iterator iter = stl_name_map_.begin();
  //计算运动过程中各个关节的矩阵
  createMovingTreeNodes(name_angle_map);
  //获取运动过程中的关节矩阵树
  root_ = createTFTree();

  for (; iter != stl_name_map_.end(); iter++)
  {
    std::stack<urdf::TFTreeNodeData*> stack;
    getPathNodesByKey(root_, iter->second, stack);
    glm::mat4 trans = glm::mat4(1.0f);
    //计算每个关节相对于父节点的变换矩阵
    getNodeMatrix(trans, stack);
    //std::cout << "link name is -----------" << iter->second << std::endl;
    glm::vec3 rotate_axis = { 0.0f, 1.0f, 0.0f };
    getNodeRotateAxis(root_, iter->second, rotate_axis);

    dynamic_cast<GraphicItemBase*>(iter->first)->setRotateAxis(rotate_axis);

    dynamic_cast<GraphicItemBase*>(iter->first)->setModelmatrix(trans);

  }
}

void GraphicUrdfModel::driveLinkNodesMove(const float* joint_array, int len)
{
  std::map<std::string, float> name_angle_map;

  if (joint_array)
  {
    for (int i = 0; i < len; i++)
    {
      //std::cout << "line name is :" << model_.joint_array[i].child_link_name << " rotate angle is:" << joint_array[i] << std::endl;
      name_angle_map.insert(std::make_pair(robot_model_.joint_array[i].child_link_name, joint_array[i]));
    }
  }

  if (0 == name_angle_map.size())
  {
    return;
  }

  //1.求各个机械臂的矩阵
  std::map< GraphicItemBase*, std::string>::iterator iter = stl_name_map_.begin();
  //计算运动过程中各个关节的矩阵
  createMovingTreeNodes(name_angle_map);
  //获取运动过程中的关节矩阵树
  root_ = createTFTree();

  for (; iter != stl_name_map_.end(); iter++)
  {
    std::stack<urdf::TFTreeNodeData*> stack;
    getPathNodesByKey(root_, iter->second, stack);
    glm::mat4 trans = glm::mat4(1.0f);
    //计算每个关节相对于父节点的变换矩阵
    getNodeMatrix(trans, stack);
    //std::cout << "link name is -----------" << iter->second << std::endl;
    glm::vec3 rotate_axis = { 0.0f, 1.0f, 0.0f };
    getNodeRotateAxis(root_, iter->second, rotate_axis);

    dynamic_cast<GraphicItemBase*>(iter->first)->setRotateAxis(rotate_axis);

    dynamic_cast<GraphicItemBase*>(iter->first)->setModelmatrix(trans);

  }
}

void GraphicUrdfModel::excuteModelAnimation(int time)
{
  std::map<int, std::vector<urdf::AnimationNodeInfo>>::iterator timeIter =
        time_nameAngle_map_map_.begin();

  for (; timeIter != time_nameAngle_map_map_.end(); timeIter++)
  {
    if (timeIter->first == time)
    {
      //std::cout << "frame index is ---------" << time << std::endl;
      //std::cout << "excute tick is ---------" << timeIter->first << std::endl;
      std::map<std::string, float> name_angle_map;

      std::vector<urdf::AnimationNodeInfo> animationVec = timeIter->second;

      for (int i = 0; i < animationVec.size(); i++)
      {
        name_angle_map.insert(std::make_pair(animationVec[i].node_name, animationVec[i].rotate_angle));
        //std::cout << "angle is -------------" << animationVec[i].rotateAngle << std::endl;
      }

      driveLinkNodesMove(name_angle_map);
    }
  }
}

void GraphicUrdfModel::setSpeedRate(int rate)
{
  if (rate <= 1)
  {
    return;
  }

  std::multimap<int, std::vector<urdf::AnimationNodeInfo>> filter_map;
  //设置控制速率
  std::multimap<int, std::vector<urdf::AnimationNodeInfo>>::iterator iter =
        time_nameAngle_map_map_.begin();
  int index = 0;

  //筛选执行的帧序列
  for (iter = time_nameAngle_map_map_.begin(); iter != time_nameAngle_map_map_.end(); iter++)
  {
    //std::cout << "frame index is :" << iter->first << std::endl;
    if (0 == index)
    {
      //filterMap.insert(std::make_pair(iter->first, iter->second));
      //std::cout << "first frame index is :" << iter->first << std::endl;
    }
    else if (index < time_nameAngle_map_map_.size() - 1)
    {
      if (index % rate == 0)
      {
        filter_map.insert(std::make_pair(iter->first, iter->second));
        //std::cout << "middle frame index is :" << iter->first << std::endl;
      }
    }
    else if (index == time_nameAngle_map_map_.size() - 1)
    {
      filter_map.insert(std::make_pair(iter->first, iter->second));
      //std::cout << "last frame index is :" << iter->first<< std::endl;
    }

    index++;
  }

  int count = filter_map.size();
  std::vector<int> frame_index_vec;
  int frame_index = 0;
  //重新设置执行的帧序列
  std::multimap<int, std::vector<urdf::AnimationNodeInfo>>::iterator iter1 =
        time_nameAngle_map_map_.begin();

  for (; iter1 != time_nameAngle_map_map_.end(); iter1++)
  {
    if (frame_index >= count)
    {
      break;
    }

    frame_index_vec.push_back(iter1->first);
    frame_index++;
  }

  //将帧序列应用到筛选出来的指令序列
  std::multimap<int, std::vector<urdf::AnimationNodeInfo>> resultMap;
  frame_index = 0;
  std::multimap<int, std::vector<urdf::AnimationNodeInfo>>::iterator iter2 = filter_map.begin();

  for (; iter2 != filter_map.end(); iter2++)
  {
    if (frame_index > frame_index_vec.size() - 1)
    {
      break;
    }

    resultMap.insert(std::make_pair(frame_index_vec[frame_index], iter2->second));
    frame_index++;
  }

  std::swap(time_nameAngle_map_map_, resultMap);
}

void GraphicUrdfModel::setAnimationActionSeries(
  std::multimap<int, std::vector<urdf::AnimationNodeInfo>>& animation_series, int ipolation_num,
  int rate)
{
  time_nameAngle_map_map_ = animation_series;
  interpolation(ipolation_num);
  transfromTimeToFrame();
  setSpeedRate(rate);
}

std::multimap<int, std::vector<urdf::AnimationNodeInfo>>&
    GraphicUrdfModel::getAnimationActionSeries()
{
  return time_nameAngle_map_map_;
}

void GraphicUrdfModel::transfromTimeToFrame(int fps)
{
  std::multimap<int, std::vector<urdf::AnimationNodeInfo>> after_transform_map;

  std::multimap<int, std::vector<urdf::AnimationNodeInfo>>::iterator  iter =
        time_nameAngle_map_map_.begin();

  for (; iter != time_nameAngle_map_map_.end(); iter++)
  {
    //计算当前时间对应的帧数 ms
    int frameNum = 1000 / fps;
    int frameIndex = iter->first / fps;
    //std::cout << "frame Index is ----" << frameIndex << std::endl;
    after_transform_map.insert(std::make_pair(frameIndex, iter->second));
  }

  std::swap(time_nameAngle_map_map_, after_transform_map);

}

void GraphicUrdfModel::reset()
{

  std::map<std::string, float> name_angle_map;
  std::map< GraphicItemBase*, std::string>::iterator iter = stl_name_map_.begin();

  for (; iter != stl_name_map_.end(); iter++)
  {
    name_angle_map.insert(std::make_pair(iter->second, 0));
  }

  driveLinkNodesMove(name_angle_map);
}

void GraphicUrdfModel::interpolation(int num)
{
  if (num <= 1)
  {
    return;
  }


  struct TempAngleInfo
  {
    float delta_angle;
    float cur_angle;
    std::string name;
  };


  std::multimap<int, std::vector<urdf::AnimationNodeInfo>> after_interpolation_map;

  int pre_time = 0;

  int cur_time = 0;

  std::vector<urdf::AnimationNodeInfo> pre_animation_node_info;

  std::vector<urdf::AnimationNodeInfo> cur_animation_node_info;

  std::multimap<int, std::vector<urdf::AnimationNodeInfo>>::iterator iter =
        time_nameAngle_map_map_.begin();

  for (; iter != time_nameAngle_map_map_.end(); iter++)
  {
    if (iter == time_nameAngle_map_map_.begin())
    {
      //1.对时间插值
      cur_time = iter->first;
      after_interpolation_map.insert(std::make_pair(cur_time, iter->second));
      cur_animation_node_info = iter->second;
    }
    else
    {
      pre_time = cur_time;
      cur_time = iter->first;

      pre_animation_node_info = cur_animation_node_info;
      cur_animation_node_info = iter->second;

      int deltTime = (cur_time - pre_time) / num;
      int time = pre_time;

      std::vector<TempAngleInfo> temp_angle_vec;

      for (int i = 0; i < cur_animation_node_info.size(); i++)
      {
        TempAngleInfo angle_Info;
        angle_Info.delta_angle = (cur_animation_node_info[i].rotate_angle -
                                  pre_animation_node_info[i].rotate_angle) /
                                 num;
        angle_Info.cur_angle = pre_animation_node_info[i].rotate_angle;
        angle_Info.name = cur_animation_node_info[i].node_name;

        temp_angle_vec.push_back(angle_Info);
      }

      for (int i = 0; i < num; i++)
      {
        time += deltTime;
        std::vector<urdf::AnimationNodeInfo> after_interpolation_node_info_vec;

        for (int j = 0; j < temp_angle_vec.size(); j++)
        {
          urdf::AnimationNodeInfo nodeInfo;
          temp_angle_vec[j].cur_angle += temp_angle_vec[j].delta_angle;
          nodeInfo.rotate_angle = temp_angle_vec[j].cur_angle;
          nodeInfo.node_name = temp_angle_vec[j].name;
          after_interpolation_node_info_vec.push_back(nodeInfo);
        }

        after_interpolation_map.insert(std::make_pair(time, after_interpolation_node_info_vec));
      }

    }
  }

  std::swap(time_nameAngle_map_map_, after_interpolation_map);
}

void GraphicUrdfModel::translate(glm::vec3 position)
{
  //更新基座位置坐标
  base_position_.x += position.x;
  base_position_.y += position.y;
  base_position_.z += position.z;
  //记录机器人位置，将基座位置作为机器人位置
  position_ = base_position_;
  //std::cout<<"translate position is :"<< position_.x<<" "<<position_.y<<" "<< position_.z<<std::endl;
  //更新机器人位置
  glm::mat4 base_model = glm::mat4(1.0);
  base_model = glm::translate(base_model, position);
  //更新各个机械臂的矩阵
  applyMatrixToAllLinks(base_model);
  model_matrix_ = base_model * model_matrix_;
}


void GraphicUrdfModel::scale(const glm::vec3 axis)
{
  glm::mat4 scale_mat = glm::mat4(1.0f);
  scale_mat = glm::scale(scale_mat, axis);

  for (int i = 0; i < stl_vec_.size(); i++)
  {
    glm::mat4 trans = stl_vec_[i]->getModelMatrix() * scale_mat;
    stl_vec_[i]->setModelmatrix(trans);
  }

  //更新机器人位置
  std::map<std::string, float> name_angle_map;
  driveLinkNodesMove(name_angle_map);
}

void GraphicUrdfModel::setItemColor(const glm::vec3 color)
{
  for (int i = 0; i < stl_vec_.size(); i++)
  {
    stl_vec_[i]->setShaderVec3("color", color);
    stl_vec_[i]->setItemColor(color);
  }

  item_color_ = color;
}

void GraphicUrdfModel::setItemColor(const glm::vec4& color)
{
  for (int i = 0; i < stl_vec_.size(); i++)
  {
    //stl_vec_[i]->setShaderVec3("color", glm::vec3(color));
    stl_vec_[i]->setItemColor(glm::vec3(color));
    stl_vec_[i]->setTransparency(color.a);
  }

  item_color_ = color;
}

void GraphicUrdfModel::setTransparency(float transparency)
{
  for (int i = 0; i < stl_vec_.size(); i++)
  {
    stl_vec_[i]->setTransparency(transparency);
  }

  transparentcy_ = transparency;
}

void GraphicUrdfModel::setDisplayMode(int mode)
{
  if (mode < 0)
  {
    return;
  }

  for (int i = 0; i < stl_vec_.size(); i++)
  {
    stl_vec_[i]->setDisplayMode((display_utils::DisplayMode)mode);
  }
}

void GraphicUrdfModel::setChildBelongId()
{
  for (int i = 0; i < stl_vec_.size(); i++)
  {
    stl_vec_[i]->setParentID(getId());
    stl_vec_[i]->setBaseID(getId());
  }
}

void GraphicUrdfModel::setVisible(bool visible)
{
  visible_ = visible;

  for (int i = 0; i < stl_vec_.size(); i++)
  {
    stl_vec_[i]->setVisible(visible);
  }
}

void GraphicUrdfModel::moveRef(const glm::vec3& refPos)
{
  //TODO:update BasePosition

  //TODO:update baseRpy
}

void GraphicUrdfModel::transformByMatrix(const glm::mat4& transform)
{
  glm::mat4 temp_mat = transform * getModelMatrix();

  //更新基座位置坐标
  glm::vec4 position = glm::vec4(base_position_, 1.0f);
  position = temp_mat * position;
  base_position_ = glm::vec3(position);
  //记录机器人位置，将基座位置作为机器人位置
  position_ = base_position_;
  //更新机器人位置
  glm::mat4 baseModel = glm::mat4(1.0);
  baseModel = temp_mat;
  //更新各个机械臂的矩阵
  applyMatrixToAllLinks(baseModel);
  model_matrix_ *= temp_mat;

  ////更新基座位置坐标
  //glm::vec4 position = glm::vec4(base_position_, 1.0f);
  //position = transform * position;
  //base_position_ = glm::vec3(position);
  ////记录机器人位置，将基座位置作为机器人位置
  //position_ = base_position_;
  ////更新机器人位置
  //glm::mat4 baseModel = glm::mat4(1.0);
  //baseModel = transform;
  ////更新各个机械臂的矩阵
  //applyMatrixToAllLinks(baseModel);
  //model_matrix_ *= transform;
}

void GraphicUrdfModel::transformByMatrixInWorld(const glm::mat4& transform)
{
  glm::mat4 temp_mat = getInitModelMatrix() * transform * glm::inverse(getInitModelMatrix());

  //更新基座位置坐标
  glm::vec4 position = glm::vec4(base_position_, 1.0f);
  position = temp_mat * position;
  base_position_ = glm::vec3(position);
  //记录机器人位置，将基座位置作为机器人位置
  position_ = base_position_;
  //更新机器人位置
  glm::mat4 baseModel = glm::mat4(1.0);
  baseModel = temp_mat;
  //更新各个机械臂的矩阵

  applyMatrixToAllLinks(temp_mat);
  model_matrix_ = temp_mat * model_matrix_;

}

int GraphicUrdfModel::roateObjectByAxis(float angle, display_utils::DirectionType axis_type,
                                        bool is_rotation)
{
  glm::vec3 axis = { 0, 0, 1 };

  switch (axis_type)
  {
    case display_utils::DIRECTION_X_AXIS:
      axis = { 1, 0, 0 };
      break;
    case display_utils::DIRECTION_Y_AXIS:
      axis = { 0, 1, 0 };
      break;
    case display_utils::DIRECTION_Z_AXIS:
      axis = { 0, 0, 1 };
      break;
  }

  roateObjectByAxis(angle, axis, false);
  return 0;
}

int GraphicUrdfModel::roateObjectByAxis(float angle, const glm::vec3& axis, bool is_rotation)
{
#if 1

  if (is_rotation)
  {
    //先整体移动到原点
    glm::mat4 trans = glm::mat4(1.0);
    trans = glm::translate(trans, glm::vec3(-position_.x, -position_.y, -position_.z));
    //更新各个机械臂的矩阵
    applyMatrixToAllLinks(trans);
  }

  //将旋转轴进行变换映射到z轴朝上坐标系
  glm::mat4 rotate = glm::rotate(glm::mat4(1.0f), angle, axis);
  //更新各个机械臂的矩阵
  applyMatrixToAllLinks(rotate);

  if (is_rotation)
  {
    //再整体移动到目标点
    glm::mat4 trans = glm::mat4(1.0);
    trans = glm::translate(trans, position_);
    //更新各个机械臂的矩阵
    applyMatrixToAllLinks(trans);
  }

#else
  std::map< GraphicItemBase*, std::string>::iterator iter = stl_name_map_.begin();

  if (!root_)
  {
    return -1;
  }

  //将旋转轴进行变换映射到z轴朝上坐标系
  glm::mat4 rotate1 = glm::mat4(1.0f);
  rotate1 = glm::rotate(rotate1, glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
  glm::vec4 mapAxis = rotate1 * glm::vec4(axis, 1.0f);

  glm::mat4 rotate = glm::mat4(1.0f);
  rotate = glm::rotate(rotate, angle, glm::vec3(mapAxis));

  root_->matMatrix = rotate * root_->matMatrix;

  for (; iter != stl_name_map_.end(); iter++)
  {
    std::stack<urdf::TFTreeNodeData*> stack;
    getPathNodesByKey(root_, iter->second, stack);
    glm::mat4 trans = glm::mat4(1.0f);
    getNodeMatrix(trans, stack);
    //获取旋转轴
    dynamic_cast<GraphicItemBase*>(iter->first)->setModelmatrix(trans);
    dynamic_cast<GraphicItemBase*>(iter->first)->setVisible(true);
  }

#endif
  return 0;
}

void GraphicUrdfModel::setHighLightState(bool is_highlight)
{
  is_high_light_ = is_highlight;

  for (int i = 0; i < stl_vec_.size(); i++)
  {
    stl_vec_[i]->setHighLightState(is_highlight);
  }
}

void GraphicUrdfModel::setIsSelected(bool selected)
{
  is_selected_ = selected;

  for (int i = 0; i < stl_vec_.size(); i++)
  {
    stl_vec_[i]->setIsSelected(selected);
  }
}

void GraphicUrdfModel::applyMatrixToAllLinks(const glm::mat4& transform)
{
  //1.求各个机械臂的矩阵
  std::map< GraphicItemBase*, std::string>::iterator iter = stl_name_map_.begin();

  for (; iter != stl_name_map_.end(); iter++)
  {
    glm::mat4 model = glm::mat4(1.0);

    model = transform * (iter->first)->getModelMatrix();

    dynamic_cast<GraphicItemBase*>(iter->first)->setModelmatrix(model);
  }
}

void GraphicUrdfModel::applyMatrixToAllLinks2(const glm::mat4& transform)
{
  //1.求各个机械臂的矩阵
  std::map< GraphicItemBase*, std::string>::iterator iter = stl_name_map_.begin();

  for (; iter != stl_name_map_.end(); iter++)
  {
    glm::mat4 model = glm::mat4(1.0);

    model = transform * (iter->first)->getInitModelMatrix();

    dynamic_cast<GraphicItemBase*>(iter->first)->setModelmatrix(model);
  }
}

void GraphicUrdfModel::adsordObj(const glm::mat4& transform)
{
  glm::mat4 temp_mat = transform * glm::inverse(getModelMatrix());

  //更新各个机械臂的矩阵
  adsordApplyMatrixToAllLinks(transform);
  model_matrix_ = temp_mat * model_matrix_;

  //更新基座位置坐标
  glm::vec4 position = glm::vec4(base_position_, 1.0f);
  base_position_ = glm::vec3(temp_mat * position);
  //记录机器人位置，将基座位置作为机器人位置
  position_ = base_position_;
  //std::cout << "adsord postion is :" << position_.x << " " << position_.y << " " << position_.z << std::endl;
}

void GraphicUrdfModel::adsordApplyMatrixToAllLinks(const glm::mat4& transform)
{
  //1.求各个机械臂的矩阵
  std::map< GraphicItemBase*, std::string>::iterator iter = stl_name_map_.begin();

  for (; iter != stl_name_map_.end(); iter++)
  {
    glm::mat4 model = glm::mat4(1.0);

    model = transform * (iter->first)->getInitModelMatrix();

    dynamic_cast<GraphicItemBase*>(iter->first)->setModelmatrix(model);
  }
}