#pragma once
#include "GraphicModel.h"
#include "GraphicItemStl.h"
#include "../common/urdfDef.h"
#include "../urdfParse/UrdfParser.h"
#include <vector>
#include <map>
#include <stack>

class GraphicUrdfModel : public GraphicModel
{
public:
  GraphicUrdfModel(display_utils::ModelType type);
  virtual~GraphicUrdfModel();

  void loadModel(std::string file_path);
  std::vector<GraphicItemBase*>& getStlVec();
  void setPackageDir(std::string dir);
  void setBasePosition(const glm::vec3& position, const glm::vec3& rpy);
  void setBasePosition(const glm::vec3& position);
  void setBaseRPY(const glm::vec3& rpy);
  void stringSplit(const std::string& str, const std::string& splits, std::vector<std::string>& res);
  void getColorAndAphaFromString(std::string clr_str, glm::vec3& color, float& alpha);
  void getVec3FromString(std::string clr_str, glm::vec3& value);
  std::string readFileIntoString(const char* file_name);
  std::string findBaseLinkName();
  //创建tf多叉树
  urdf::TFTreeNodeData* createTFTree();
  //计算TF树所有节点信息保存到节点容器中
  void createTreeNodes();
  //计算TF树运动时节点信息保存到节点容器中
  void createMovingTreeNodes(std::map<std::string, float>& name_angle_map);
  //根据rpy欧拉角，位置，坐标系计算关节矩阵
  void calcTransformMatrix(glm::mat4& model, const glm::vec3& rpy, const glm::vec3& coor,
                           const glm::vec3& position);
  //计算节点相对父节点坐标下的变换矩阵
  void getNodeMatrix(glm::mat4& model, std::stack<urdf::TFTreeNodeData*> stack);
  //计算节点的旋转轴坐标
  void getNodeRotateAxis(urdf::TFTreeNodeData* root, std::string target_name, glm::vec3& axis);
  //计算当前节点在tf树中的搜索路径
  bool getPathNodesByKey(urdf::TFTreeNodeData* node, std::string target_name,
                         std::stack<urdf::TFTreeNodeData*>& stack);
  //指定关节及运动的角度
  void driveLinkNodesMove(std::map<std::string, float> name_angle_map);
  void driveLinkNodesMove(const float* joint_array = NULL, int len = 6);
  //设置运动参数序列
  void setAnimationActionSeries(std::multimap<int, std::vector<urdf::AnimationNodeInfo>>&
                                animation_series, int ipolation_num = 1, int rate = 1);
  std::multimap<int, std::vector<urdf::AnimationNodeInfo>>& getAnimationActionSeries();
  void transfromTimeToFrame(int fps = 60);//时间对应的指令转换到帧
  //执行动画
  void excuteModelAnimation(int time);
  //控制速度
  void setSpeedRate(int rate);
  //复位
  void reset();
  //插值
  void interpolation(int num);

  void translate(glm::vec3 position);

  void scale(const glm::vec3 axis);

  // 通过基类接口改色时同步更新模型的子图元。
  void setItemColor(const glm::vec3& color) override;

  void setItemColor(const glm::vec4& color);

  void setTransparency(float transparency);

  void setDisplayMode(int mode);

  void setChildBelongId();

  void setVisible(bool visible);

  void moveRef(const glm::vec3& refPos);
  virtual void transformByMatrix(const glm::mat4& transform);
  void transformByMatrixInWorld(const glm::mat4& transform);
  int roateObjectByAxis(float angle, display_utils::DirectionType axis_type, bool is_rotation = true);
  int roateObjectByAxis(float angle, const glm::vec3& axis, bool is_rotation = true);
  void setHighLightState(bool is_highlight);
  void setIsSelected(bool selected);
  void applyMatrixToAllLinks(const glm::mat4& transform);
  void applyMatrixToAllLinks2(const glm::mat4& transform);
  void adsordObj(const glm::mat4& transform);
  void adsordApplyMatrixToAllLinks(const glm::mat4& transform);
private:
  urdf::RobotModel robot_model_;
  std::vector<GraphicItemBase*> stl_vec_;
  std::map< GraphicItemBase*, std::string> stl_name_map_;
  glm::vec3 base_coordinate_ = { 1.0f, 1.0f, 1.0f }; //基座坐标系；
  std::vector<urdf::TFTreeNodeData*> node_vec_;//tf树节点
  std::string package_dir_;
  glm::vec3 base_position_ = { 0.0f, 0.0f, 0.0f }; //基座位置
  glm::vec3 base_rpy_ = { 0.0f, 0.0f, 0.0f }; //基座位置
  urdf::TFTreeNodeData* root_ = nullptr;//tf树根节点
  std::multimap<int, std::vector<urdf::AnimationNodeInfo>>  time_nameAngle_map_map_;
};
