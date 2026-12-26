#pragma once
#include <learnopengl/camera.h>
#include<glad/glad.h>
#include <learnopengl/shader.h>
#include "../common/commonDef.h"

class PainterViewer
{
public:
  PainterViewer();

  ~PainterViewer();

  void leftView();

  void bottomView();

  void backView();

  void topView();

  void rightView();

  void frontView();

  void perspectiveView();

  void configureFourView();

  void createFourViewTexture();
  void releaseFourViewTextures();

  void setViewPortSize(int screen_x, int screen_y);
  void setBaseShaderPath(std::string shader_dir);
  void setNear(float near);
  void setFar(float far);

  void getViewParameterByViewType(glm::mat4& view_trans,glm::mat4& projection_trans,glm::vec3& view_pos, int type);

  void displayView(int index_view);

  void setCameraRotationPoint(float x, float y, float z);

  void resetCamera();

  void set3DViewIsOrhoDisplay(bool is_ortho);
  bool get3DViewIsDisplayOrtho();
public:
  Camera camera_;
  Camera camera_top_;
  Camera camera_front_;
  Camera camera_right_;
public:
  //初始化窗口大小
  int scr_width_ = 1500;
  int scr_height_ = 1000;
  std::string shader_base_dir_;
  float  near_ = 0.1f;
  float  far_ = 1000000.0f;
  // 四视图 帧缓冲相关
  GLuint tex_[4] = {}, fbo_[4] = {}, rbo_[4] = {};
  Shader* four_view_shader_ = nullptr;
  int index_view_ = V_FOUR_;
  GLuint four_view_vbo_ = 0, four_view_vao_ = 0;
  float ortho_top_zoom_ = 5.0f;
  float ortho_right_zoom_ = 5.0f;
  float ortho_front_zoom_ = 5.0f;
  float ortho_p_zoom_ = 5.0f;
  glm::vec3 cursor_point_ = { 0.0f, 0.0f, 0.0f };
  glm::vec3 top_view_cursor_point_ = { 0.0f, 0.0f, 0.0f };
  glm::vec3 right_view_cursor_point_ = { 0.0f, 0.0f, 0.0f };
  glm::vec3 front_view_cursor_point_ = { 0.0f, 0.0f, 0.0f };
  int current_active_view_ = -1;//当前视口


  glm::vec3 origin_pos_top_   = {0,0,0};
  glm::vec3 origin_pos_right_ = {0,0,0};
  glm::vec3 origin_pos_front_ = {0,0,0};
};
