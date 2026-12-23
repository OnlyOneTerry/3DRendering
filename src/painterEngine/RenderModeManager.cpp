#include"painterEngine/RenderModeManager.h"

RenderModeManager::RenderModeManager()
{

}

RenderModeManager::~RenderModeManager()
{
}

void RenderModeManager::setRenderMode(int mode)
{
  render_mode_ = (display_utils::RenderMode)mode;
}

void RenderModeManager::setRenderDepthParameter(float d_far, float d_near)
{
  if (d_far != -1)
  {
    depth_far_ = d_far;
  }

  if (d_near != -1)
  {
    depth_near_ = d_near;
  }

}

void RenderModeManager::setRenderXrayParameter(float edgefalloff, float intensity, float ambient)
{
  if (edgefalloff != -1)
  {
    edgefalloff_ = edgefalloff;
  }

  if (intensity != -1)
  {
    intensity_ = intensity;
  }

  if (ambient != -1)
  {
    ambient_ = ambient;
  }
}

void RenderModeManager::setRenderGlassParameter(float factor1, float factor2)
{
  specular_factor1_ = factor1;
  specular_factor2_ = factor2;
}

void RenderModeManager::setRenderGlassColor(const glm::vec3& color1, const glm::vec3& color2)
{
  specular_color1_ = color1;
  specular_color2_ = color2;
}
