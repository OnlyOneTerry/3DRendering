#pragma once
#include "GraphicItemBase.h"
#include <map>
#include <string>
class GraphicItemText: public GraphicItemBase
{
public:
  GraphicItemText(glm::vec4 color = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f));
  ~GraphicItemText();
  void loadFacesByASCII();
  void loadFacesByUnicode();
  void renderText(Shader& shader, std::string text, float x, float y, float scale, glm::vec3 color);
  void renderText(Shader& shader, const wchar_t* text,int text_len, float x, float y, float scale, glm::vec3 color,glm::vec2 viewport);
  void initVAOVBO();
  void drawCall();
  void setAscIIText(const std::string& txt);
  void setUnicodeText(const wchar_t* text,int size);
  void setOriginPos(float x, float y);
  void setScale(float scale);
  bool RayHit(glm::vec3 ray_origin, glm::vec3 ray_vector, float ray_radius, glm::vec3& hit,
              float& param) override
  {
    return true;
  }
  void setWindowSize(int width,int height);
  wchar_t* getChineseStr();
  int getChineseSize();
private:
  //绘制文本相关
  std::map<GLchar, display_utils::Character> characters_;
  std::vector<display_utils::Character>  ch_characters_;
  std::string text_;//要绘制额文本
  float x_ = 0;
  float y_ = 0;//绘制的起点
  float scale_ = 1;//缩放比例
  int scr_width_ = 800;
  int scr_height_ = 600;
  int ch_size_ = 0;
  wchar_t* ch_txt_=nullptr;
};