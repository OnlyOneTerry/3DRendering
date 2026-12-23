#pragma once
#include "common/commonDef.h"

class Shader;

class RenderModeManager
{
public:
  RenderModeManager();
  ~RenderModeManager();
  Shader* getRenderDepthShader() { return depth_shader_; };
  Shader* getRenderXrayShader() { return xray_shader_; };
  Shader* getRenderGlassShader() { return glass_shader_; };
  float getRenderDepthFar() { return depth_far_; };
  float getRenderDepthNear() { return depth_near_; };
  float getRenderXrayIntensity() { return intensity_; };
  float getRenderXrayEdgeFallOff() { return edgefalloff_; };
  float getRenderXrayAmbient() { return ambient_; };
  bool  getIsDisplayFill() { return is_fill_; };
  float getRenderGlassSpecularFactor1() { return specular_factor1_; };
  float getRenderGlassSpecularFactor2() { return specular_factor2_; };
  glm::vec3 getRenderGlassSpecularColor1() { return specular_color1_; };
  glm::vec3 getRenderGlassSpecularColor2() { return specular_color2_; };
  void setRenderMode(int mode);
  display_utils::RenderMode  getRenderMode() { return render_mode_;};
  void setRenderDepthParameter(float d_far, float d_near);
  void setRenderXrayParameter(float edgefalloff, float initensity, float ambient);
  void setRenderGlassParameter(float factor1,float factor2);
  void setRenderGlassColor(const glm::vec3& color1, const glm::vec3& color2);
  void setRenderDepthShader( Shader*  d_shader) { depth_shader_ = d_shader; };
  void setRenderXrayShader( Shader*  x_shader) { xray_shader_ = x_shader; };
  void setRenderGlassShader( Shader*  g_shader) { glass_shader_ = g_shader; };
  void setDisplayIsFill(bool is_fill) { is_fill_ = is_fill; };//填充模式
private:
  //渲染模式
  Shader* depth_shader_ = nullptr;
  float depth_far_ = 200.0;
  float depth_near_ = 0.1;

  Shader* xray_shader_ = nullptr;
  float edgefalloff_ = 0.05;
  float intensity_ = 0.3;
  float  ambient_ = 0.05;

  Shader* glass_shader_ = nullptr;
  glm::vec3 specular_color1_ = {1.0,1.0,1.0};
  glm::vec3 specular_color2_ = {1.0,0.0,1.0};
  float specular_factor1_ = 0.3;
  float specular_factor2_ = 4.3;

  display_utils::RenderMode render_mode_ = display_utils::RenderMode::RENDER_ORDINARY;

  bool is_fill_ = true;
};