#pragma once
#include<iostream>
#include<vector>
#include<glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

namespace urdf
{

struct Material
{
  std::string name;
  std::string color;
  std::string texture_filename;
};

struct Origin
{
  std::string xyz_str;
  std::string rotation_str;
};

struct Mesh
{
  std::string filename;
  std::string scaleStr;
};

struct Geometry
{
  Mesh mesh;
};


struct Collision
{
  Material material;
  Geometry geometry;
  Origin   origin;
};

struct Visual
{
  Material material;
  Geometry geometry;
  Origin origin;
};

struct Link
{
  std::string name;
  std::vector<Collision> collision_array;
  std::vector<Visual> visual_array;
};

enum  JointType
{
  PLANAR,
  FLOATING,
  REVOLUTE,
  CONTINUOUS,
  PRISMATIC,
  FIXED
};

struct JointLimits
{
  double effort;
  double lower;
  double upper;
  double velocity;
};

struct Joint
{
  std::string name;
  JointType type;
  Origin  origin;
  std::string parent_link_name;
  std::string child_link_name;
  std::string axis;
  JointLimits  limit;
};

struct RobotModel
{
  std::vector<Link> link_array;
  std::vector<Joint> joint_array;
};

class STLDocument
{
public:
  class STLPoint
  {
  public:
    double x;
    double y;
    double z;
    explicit STLPoint()
    {
      x = y = z = 0;
    }
    explicit STLPoint(float* p_Array)
    {
      x = p_Array[0];
      y = p_Array[1];
      z = p_Array[2];
    }
    STLPoint& operator=(float* p_Array)
    {
      x = p_Array[0];
      y = p_Array[1];
      z = p_Array[2];
      return *this;
    }
  };

  class STLFacet
  {
  public:
    STLPoint point_list[3];//三个顶点
    STLPoint normal;//法向量
  };

  std::vector<STLPoint> vertex_list;
  std::vector<STLFacet> face_list;

  void clear()
  {
    vertex_list.clear();
    face_list.clear();
  };  //清除数据
};

struct TFTreeNodeData
{
  std::string name;
  std::string parent_name;
  JointType type = CONTINUOUS;//关节类型
  glm::vec3 axis = { 1.0f, 1.0f, 1.0f }; //旋转轴
  glm::vec3 position = { 0.0f, 0.0f, 0.0f }; //位置
  glm::vec3 rpy = { 0.0f, 0.0f, 0.0f }; //欧拉角
  glm::vec3 coordinate = { 1.0f, 1.0f, 1.0f }; //坐标系
  glm::mat4 mat_matrix = glm::mat4(1.0f);//当前节点变换矩阵
  JointLimits  limit; //限制
  std::vector<TFTreeNodeData*> child_node_datas;
};

struct AnimationNodeInfo
{
  std::string node_name;
  float rotate_angle;
};
};