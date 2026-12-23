#pragma once
#include "common/commonDef.h"
class GraphicObject
{
public:
  GraphicObject();
  virtual~GraphicObject();
  void setId(int id);
  int getId();

  void bindItem(int id);

  void unbindItem(int id);

  void clearBind();

  const std::vector<int>& getBindItemIds();

  void setType(display_utils::ItemType type);
  display_utils::ItemType getType();
  void setVisible(bool visible);
  bool getVisible();
  void setItemPosition(const glm::vec3& pos);
  void setRenderAble(bool enable);
  bool getRenderAble();
  glm::vec3 getItemPosition();//真实空间中的位置
  virtual void setPose(display_utils::Posef& pose);
  virtual display_utils::Posef getPose();
  virtual float getTransparency();
  virtual void  setTransparency(float transparency);
  virtual void setDynamicTransparency(float transparency);
  virtual void setStaticTransparency(float transparency);
  float   getStaticTransparency();
  float   getDynamicTransparency();
  virtual void setIsSelected(bool is_selected);
  virtual bool getIsSelected();
  virtual void setHighLightState(bool highlight);
  void setHighLightColor(const glm::vec3& color);
  glm::vec3 getItemColor();
  virtual void setItemColor(const glm::vec3& color);
  virtual void setParentID(int parent_id);
  virtual int  getParentID();
  virtual void setIsEnableSelected(bool is_enable_selected);
  bool getIsEnableSelected();
  virtual void transformByMatrix(const glm::mat4& trans);
  glm::mat4 getModelMatrix();
  virtual void setModelmatrix(const glm::mat4& model);
  void setName(std::string name);
  std::string getName();
  glm::mat4 getInitModelMatrix();

  void setInitModelMatrix(const glm::mat4& init_model_matrix);

  void setBaseID(int base_id);
  int getBaseID();

  bool getIsAdsordable();
  void setIsAdsordable(bool is_adsordable);

  bool getIsSurfaceCaptureable();
  void setIsSurfaceCaptureable(bool able);

  void setToBaseTransform(const glm::mat4& trans);
  glm::mat4 getToBaseTransform();

  void setToParentTransform(const glm::mat4& trans);
  glm::mat4 getToParentTransform();

  glm::mat4 computeScaleMatrix(const glm::mat4& trans);
  glm::mat4 getScaleMatrix();
  
  void setSelectable(bool able);
  bool getIsSelectable();
  void setFeaturePoints(const std::vector<glm::vec3>& points);
  std::vector<glm::vec3>& getFeaturePoints();
  void updateFeaturePoints();
protected:
  int id_;
  display_utils::ItemType item_type_;
  bool visible_ = true;
  glm::vec3 position_ = { 0.0f, 0.0f, 0.0f };
  display_utils::Posef pose_;
  float transparentcy_ = 1.0f;
  float static_transparency_ = 1.0f;
  float dynamic_transparency_ = 1.0f;
  bool is_selected_ = false;
  std::string name_;
  // 高亮
  bool is_high_light_ = false;
  glm::vec3 high_light_color_ = { 1.0f, 1.0f, 0.0f };
  glm::vec3 un_high_light_color_ = { 1.0f, 1.0f, 1.0f };
  glm::vec3 item_color_ = { 1.0f, 0.0f, 0.0f };
  int parent_id_ = -1;//所属对象id
  int base_id_ = -1;//主id 用于绑定时指定
  glm::mat4 model_matrix_ = glm::mat4(1.0f);
  glm::mat4 init_model_matrix_ = glm::mat4(1.0f);
  std::vector<int> bind_item_id_vec_;
  bool is_enable_selected_ = true;
  bool is_adsordable_ = true;//是否可吸附
  glm::mat4 to_base_transform_ = glm::mat4(1.0f);//相对base_item的变换矩阵
  glm::mat4 to_parent_transform_ = glm::mat4(1.0f);//相对parent_item的变换矩阵
  bool is_surface_capatureable_ = true;//是否可进行捕捉
  bool is_renderable_ = true; //是否可进行渲染
  glm::mat4 scale_matrix_ = glm::mat4(1.0);//单独记录缩放矩阵
  bool is_selectable_ = true;//是否可以被选中
      //记录特征点，顶点，线段端点等
  std::vector<glm::vec3> feature_points_;
  std::vector<glm::vec3> transform_feature_points_;
};