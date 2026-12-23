#include "painterEngine/GraphicItemPlane.h"
#include "stb_image.h"
GraphicItemPlane::GraphicItemPlane(glm::vec4 color) : GraphicItemBase(color)
{
  //shader_->setInt("texture1", texture_1_);
  setTransparency(color.a);
}

GraphicItemPlane::~GraphicItemPlane()
{

}

void GraphicItemPlane::initVAOVBO()
{
  GraphicItemBase::initVAOVBO();

#if 1

  if (!texture_path_.empty())
  {
    initTexture();
  }

#endif
}

void GraphicItemPlane::drawCall()
{
  if (!is_renderable_)
  {
    return;
  }

  if (!visible_)
  {
    return;
  }

  //激活shader
  if (!is_frameBuffer_render_)
  {
    shader_->use();
  }

#if 1

  if (!texture_path_.empty())
  {
    glBindTexture(GL_TEXTURE_2D, texture_1_);
  }

#endif

  glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
  //激活要启用的VAO
  glBindVertexArray(vao_);
  int Num = float_vertices_.size() / 3;
  glDrawArrays(GL_TRIANGLES, 0, Num);
}

bool GraphicItemPlane::RayHit(glm::vec3 ray_origin, glm::vec3 ray_vector, float ray_radius,
                              glm::vec3& hit, float& param)
{
  return false;
}

void GraphicItemPlane::setTexturePath(std::string texture_path)
{
  texture_path_ = texture_path;
}

void GraphicItemPlane::initTexture()
{
  glGenTextures(1, &texture_1_);
  glBindTexture(GL_TEXTURE_2D, texture_1_);

  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

  int width, height, nr_channels;
  stbi_set_flip_vertically_on_load(true);

  unsigned char* data = stbi_load(texture_path_.c_str(), &width, &height, &nr_channels, 0);

  if (data)
  {
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);
  }
  else
  {
    LOG_RPENGINE_INFO("texture_path is empty");
  }

  stbi_image_free(data);
}
