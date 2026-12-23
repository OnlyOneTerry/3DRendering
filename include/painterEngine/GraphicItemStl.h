#pragma once
#include "GraphicItemBase.h"
#include"../common/urdfDef.h"
const int STL_LABEL_SIZE = 80;
class GraphicItemStl : public GraphicItemBase
{
public:
  GraphicItemStl(glm::vec4 color = glm::vec4(1.0f, 0.5f, 0.2f, 1.0f));
  ~GraphicItemStl();
  void initVAOVBO();
  void drawCall();
  bool parseData();
  void setStlFilePath(std::string path);
  void setScale(glm::vec3 scale);
  //解析stl模型数据
  bool openBinary(const std::string& p_fileName, urdf::STLDocument& p_STL_document);
  virtual bool RayHit(glm::vec3 ray_origin, glm::vec3 ray_vector, float ray_radius, glm::vec3& hit,
                      float& param);

private:
  std::string file_path_;//stl模型路径
  glm::vec3 scale_ = { 1.0f, 1.0f, 1.0f }; //缩放比例

};

