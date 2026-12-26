#include "painterEngine/PainterViewer.h"

PainterViewer::PainterViewer() :camera_(glm::vec3(0.0f, 2.0f, 10.0f)), camera_front_(glm::vec3(0.0f,
  2.0f, 10.0f)), camera_top_(glm::vec3(0.0f, 2.0f, 10.0f)), camera_right_(glm::vec3(0.0f, 2.0f,
    10.0f))
{

}

PainterViewer::~PainterViewer()
{
}

void PainterViewer::leftView()
{

  glm::vec3 cmera_position, cmera_target, cmera_up;

  cmera_up[0] = 0;
  cmera_up[1] = 1;
  cmera_up[2] = 0;

  cmera_position[0] = -10;
  cmera_position[1] = 0;
  cmera_position[2] = 0;

  cmera_target[0] = 1;
  cmera_target[1] = 0;
  cmera_target[2] = 0;

  camera_.setCameraView(cmera_position, cmera_target, cmera_up);
}

void PainterViewer::bottomView()
{

  glm::vec3 cmera_position, cmera_target, cmera_up;

  cmera_up[0] = 0;
  cmera_up[1] = 0;
  cmera_up[2] = 1;

  cmera_position[0] = 0;
  cmera_position[1] = -10;
  cmera_position[2] = 0;

  cmera_target[0] = 0;
  cmera_target[1] = 1;
  cmera_target[2] = 0;

  camera_.setCameraView(cmera_position, cmera_target, cmera_up);
}

void PainterViewer::backView()
{

  glm::vec3 cmera_position, cmera_target, cmera_up;
  camera_.getCamera(cmera_position, cmera_target, cmera_up);

  cmera_up[0] = 0;
  cmera_up[1] = 1;
  cmera_up[2] = 0;

  cmera_position[0] = 0;
  cmera_position[1] = 0;
  cmera_position[2] = -10;

  cmera_target[0] = 0;
  cmera_target[1] = 0;
  cmera_target[2] = 1;

  camera_.setCameraView(cmera_position, cmera_target, cmera_up);
}

void PainterViewer::topView()
{
  camera_top_.setIsDisplayOrtho(true);
  glm::vec3 cmera_position, cmera_target, cmera_up;

  cmera_up[0] = 0;
  cmera_up[1] = 0;
  cmera_up[2] = -1;

  cmera_position[0] = 0;
  cmera_position[1] = 10;
  cmera_position[2] = 0;

  cmera_target[0] = 0;
  cmera_target[1] = -1;
  cmera_target[2] = 0;
  camera_top_.setCameraView(cmera_position, cmera_target, cmera_up);
  current_active_view_ = display_utils::VIEW_TOP;
}

void PainterViewer::rightView()
{
  camera_right_.setIsDisplayOrtho(true);
  glm::vec3 cmera_position, cmera_target, cmera_up;

  cmera_up[0] = 0;
  cmera_up[1] = 1;
  cmera_up[2] = 0;

  cmera_position[0] = 10;
  cmera_position[1] = 0;
  cmera_position[2] = 0;

  cmera_target[0] = -1;
  cmera_target[1] = 0;
  cmera_target[2] = 0;

  camera_right_.setCameraView(cmera_position, cmera_target, cmera_up);
  current_active_view_ = display_utils::VIEW_RIGHT;
}

void PainterViewer::frontView()
{
  camera_front_.setIsDisplayOrtho(true);
  glm::vec3 cmera_position, cmera_target, cmera_up;

  cmera_up[0] = 0;
  cmera_up[1] = 1;
  cmera_up[2] = 0;

  cmera_position[0] = 0;
  cmera_position[1] = 0;
  cmera_position[2] = 10;

  cmera_target[0] = 0;
  cmera_target[1] = 0;
  cmera_target[2] = -1;

  camera_front_.setCameraView(cmera_position, cmera_target, cmera_up);
  current_active_view_ = display_utils::VIEW_FRONT;
}

void PainterViewer::perspectiveView()
{
  camera_.setIsDisplayOrtho(false);
  glm::vec3 camera_position, camera_target, camera_up;
  camera_up[0] = 0;
  camera_up[1] = 1;
  camera_up[2] = 0;

  camera_position[0] = 10;
  camera_position[1] = 6;
  camera_position[2] = -10;

  camera_target[0] = 0;
  camera_target[1] = 0;
  camera_target[2] = 0;

  camera_.setCameraView(camera_position, camera_target, camera_up);
  current_active_view_ = display_utils::VIEW_PERSPECTIVE;
  camera_.Pitch = atan(abs(camera_position[1] / sqrt(camera_position[0] * camera_position[0] + camera_position[2] * camera_position[2])));
  camera_.Yaw = atan(abs(camera_position[0] / camera_position[2])) + PI / 2;
}

void PainterViewer::configureFourView()
{
  std::string vertex_path = shader_base_dir_ + "texture.vs";
  std::string fragment_path = shader_base_dir_ + "texture.fs";
  four_view_shader_ = new Shader(vertex_path.c_str(), fragment_path.c_str());

  //设置顶点数据(和缓冲区)和配置顶点属性
  float vertices1[] =
  {
    // positions         // texture coords
    -1.0f, -1.0f, 0.0f,  0.0f, 0.0f,
      1.0f, -1.0f, 0.0f,  1.0f, 0.0f,
      1.0f,  1.0f, 0.0f,  1.0f, 1.0f,
      1.0f,  1.0f, 0.0f,  1.0f, 1.0f,
      -1.0f,  1.0f, 0.0f,  0.0f, 1.0f,
      -1.0f, -1.0f, 0.0f,  0.0f, 0.0f,
  };

  glGenVertexArrays(1, &four_view_vao_);
  glGenBuffers(1, &four_view_vbo_);
  glBindVertexArray(four_view_vao_);
  glBindBuffer(GL_ARRAY_BUFFER, four_view_vbo_);
  glBufferData(GL_ARRAY_BUFFER, sizeof(vertices1), vertices1, GL_STATIC_DRAW);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
  glEnableVertexAttribArray(1);

  // 初始化帧缓冲
  for (int i = 0; i < 4; ++i)
  {
    tex_[i] = 0;
    fbo_[i] = 0;
    rbo_[i] = 0;
  }

  createFourViewTexture();
  topView();
  rightView();
  frontView();
}

void PainterViewer::createFourViewTexture()
{
  releaseFourViewTextures();
  if (scr_width_ <= 0 || scr_height_ <= 0) return;

  for (int i = 0; i < 4; i++)
  {
    glGenTextures(1, &tex_[i]);
    glBindTexture(GL_TEXTURE_2D, tex_[i]);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, scr_width_, scr_height_, 0, GL_RGBA, GL_UNSIGNED_BYTE,
      nullptr);
    glBindTexture(GL_TEXTURE_2D, 0);

    glGenRenderbuffers(1, &rbo_[i]);
    glBindRenderbuffer(GL_RENDERBUFFER, rbo_[i]);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT, scr_width_, scr_height_);
    glBindRenderbuffer(GL_RENDERBUFFER, 0);

    glGenFramebuffers(1, &fbo_[i]);
    glBindFramebuffer(GL_FRAMEBUFFER, fbo_[i]);
    glBindTexture(GL_TEXTURE_2D, tex_[i]);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, tex_[i], 0);

    glBindRenderbuffer(GL_RENDERBUFFER, rbo_[i]);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, rbo_[i]);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
    {
      std::cout << "Fbo failed :" << i << std::endl;
      glBindFramebuffer(GL_FRAMEBUFFER, 0);
      releaseFourViewTextures();
      return;
    }

    glBindTexture(GL_TEXTURE_2D, GL_NONE);
    glBindFramebuffer(GL_FRAMEBUFFER, GL_NONE);
    glBindRenderbuffer(GL_RENDERBUFFER, GL_NONE);
    //std::cout << "i :" << i << " Fbo: " << fbo_[i] << " tex :" << tex_[i] << std::endl;
  } 
}

void PainterViewer::releaseFourViewTextures()
{
  // 重建前同时释放颜色纹理、深度缓冲和帧缓冲。
  glDeleteFramebuffers(4, fbo_);
  glDeleteRenderbuffers(4, rbo_);
  glDeleteTextures(4, tex_);
  for (int i = 0; i < 4; ++i)
    tex_[i] = fbo_[i] = rbo_[i] = 0;
}

void PainterViewer::setViewPortSize(int screen_x, int screen_y)
{
  scr_width_ = screen_x;
  scr_height_ = screen_y;
}

void PainterViewer::setBaseShaderPath(std::string shader_dir)
{
  shader_base_dir_ = shader_dir;
}

void PainterViewer::setNear(float near_dis)
{
  near_ = near_dis;
}

void PainterViewer::setFar(float far_dis)
{
  far_ = far_dis;
}

void PainterViewer::getViewParameterByViewType(glm::mat4& view_trans, glm::mat4& projection_trans, glm::vec3& view_pos, int type)
{
  float aspect = ((float)scr_width_ / (float)scr_height_);

  switch (type)
  {
  case V_T_:
  {
    view_trans = camera_top_.GetViewMatrix();
    projection_trans = glm::ortho<float>(-aspect * ortho_top_zoom_, aspect * ortho_top_zoom_,
      -ortho_top_zoom_, ortho_top_zoom_, -10.0f, far_);
    view_pos = camera_top_.Position;
  }
  break;

  case V_F_:
  {
    view_trans = camera_front_.GetViewMatrix();
    projection_trans = glm::ortho<float>(-aspect * ortho_front_zoom_, aspect * ortho_front_zoom_,
      -ortho_front_zoom_, ortho_front_zoom_, -10.0f, far_);
    view_pos = camera_front_.Position;

  }
  break;

  case V_R_:
  {
    view_trans = camera_right_.GetViewMatrix();
    projection_trans = glm::ortho<float>(-aspect * ortho_right_zoom_, aspect * ortho_right_zoom_,
      -ortho_right_zoom_, ortho_right_zoom_, -10.0f, far_);
    view_pos = camera_right_.Position;
  }
  break;

  case V_P_:
  {
    view_trans = camera_.GetViewMatrix();
    if (camera_.getIsDisplayOrtho())
    {
      projection_trans = glm::ortho<float>(-aspect * ortho_p_zoom_, aspect * ortho_p_zoom_,
        -ortho_p_zoom_, ortho_p_zoom_, -far_, far_);
    }
    else
    {
      projection_trans = glm::perspective(glm::radians(camera_.Zoom), aspect, near_, far_);
    }

    view_pos = camera_.Position;
  }
  break;

  default:
    break;
  }
}

void PainterViewer::displayView(int index_view)
{
  if (!four_view_shader_)
  {
    return;
  }

  four_view_shader_->use();

  switch (index_view)
  {
  case 0:
  {
    four_view_shader_->setInt("index_view", 0);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, tex_[0]);
    four_view_shader_->setInt("texture0", 0);
  }
  break;

  case 1:
  {
    glActiveTexture(GL_TEXTURE0);
    four_view_shader_->setInt("index_view", 1);
    glBindTexture(GL_TEXTURE_2D, tex_[1]);
    four_view_shader_->setInt("texture0", 0);
  }
  break;

  case 2:
  {
    four_view_shader_->setInt("index_view", 2);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, tex_[2]);
    four_view_shader_->setInt("texture0", 0);
  }
  break;

  case 3:
  {
    four_view_shader_->setInt("index_view", 3);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, tex_[3]);
    four_view_shader_->setInt("texture0", 0);
  }
  break;

  case 4:
  {
    // 在相应的纹理单元上绑定纹理
    four_view_shader_->setInt("index_view", 4);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, tex_[0]);
    four_view_shader_->setInt("texture0", 0); //top
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, tex_[1]);//front
    four_view_shader_->setInt("texture1", 1);
    glActiveTexture(GL_TEXTURE2);
    glBindTexture(GL_TEXTURE_2D, tex_[2]);//right
    four_view_shader_->setInt("texture2", 2);
    glActiveTexture(GL_TEXTURE3);
    glBindTexture(GL_TEXTURE_2D, tex_[3]);//p
    four_view_shader_->setInt("texture3", 3);
  }
  break;

  default:
    break;
  }

  // render plane
  glBindVertexArray(four_view_vao_);
  glDrawArrays(GL_TRIANGLES, 0, 6);
}

void PainterViewer::setCameraRotationPoint(float x, float y, float z)
{
  glm::vec3 target_position = { x, y, z };

  camera_.setTarget(target_position);

  camera_.Position -= camera_.Target;
  camera_.Position.x = camera_.R * sin(camera_.Yaw) * cos(camera_.Pitch);
  camera_.Position.y = camera_.R * sin(camera_.Pitch);
  camera_.Position.z = camera_.R * cos(camera_.Yaw) * cos(camera_.Pitch);
  camera_.Position += camera_.Target;
  camera_.Front = glm::normalize(camera_.Target - camera_.Position);

}

void PainterViewer::resetCamera()
{
  camera_top_.Position = { 0.0f, 0.0f, 0.0f };
  camera_right_.Position = { 0.0f, 0.0f, 0.0f };
  camera_front_.Position = { 0.0f, 0.0f, 0.0f };

  camera_top_.reset();
  camera_right_.reset();
  camera_front_.reset();

  ortho_top_zoom_ = 5.0f;
  ortho_right_zoom_ = 5.0f;
  ortho_front_zoom_ = 5.0f;
}

void PainterViewer::set3DViewIsOrhoDisplay(bool is_ortho)
{
  camera_.setIsDisplayOrtho(is_ortho);
}

bool PainterViewer::get3DViewIsDisplayOrtho()
{
  return camera_.getIsDisplayOrtho();
}
