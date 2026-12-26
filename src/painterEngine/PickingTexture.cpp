#include "painterEngine/PickingTexture.h"
#include <string>
#define STB_IMAGE_WRITE_IMPLEMENTATION
#define STBIW_DEFINE_AS_SRGB
#include "stb_image_write.h"

PickingTexture::PickingTexture()
{

}

PickingTexture::~PickingTexture()
{

}

bool PickingTexture::init(unsigned int window_width, unsigned int window_height)
{
  release();
  if (window_width == 0 || window_height == 0) return false;
  screen_width_ = window_width;
  screen_height_ = window_height;
  // Create the FBO
  glGenFramebuffers(1, &fbo_);
  glBindFramebuffer(GL_FRAMEBUFFER, fbo_);

  // Create the texture object for the primitive information buffer
  glGenTextures(1, &picking_texture_);
  glBindTexture(GL_TEXTURE_2D, picking_texture_);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, window_width, window_height,
               0, GL_RGB, GL_FLOAT, NULL);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

  glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D,
                         picking_texture_, 0);

  glGenRenderbuffers(1, &rbo_);
  glBindRenderbuffer(GL_RENDERBUFFER, rbo_);
  glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, window_width,
                        window_height); // use a single renderbuffer object for both a depth AND stencil buffer.
  glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER,
                            rbo_); // now actually attach it

  if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
  {
    std::cout << "ERROR::FRAMEBUFFER:: Framebuffer is not complete!" << std::endl;
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    release();
    return false;
  }

  glBindFramebuffer(GL_FRAMEBUFFER, 0);
  return true;
}

void PickingTexture::release()
{
  // 由持有有效 OpenGL 上下文的调用方执行。
  glDeleteFramebuffers(1, &fbo_);
  glDeleteRenderbuffers(1, &rbo_);
  glDeleteTextures(1, &picking_texture_);
  fbo_ = rbo_ = picking_texture_ = 0;
}

void PickingTexture::enableWriting()
{
  glBindFramebuffer(GL_FRAMEBUFFER, fbo_);
}

void PickingTexture::disableWriting()
{
  glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

PickingTexture::PixelInfo PickingTexture::readPixel(unsigned int x, unsigned int y)
{
  glBindFramebuffer(GL_READ_FRAMEBUFFER, fbo_);
  glReadBuffer(GL_COLOR_ATTACHMENT0);

  PixelInfo pixel;
  glReadPixels(x, y, 1, 1, GL_RGB, GL_FLOAT, &pixel);

  glReadBuffer(GL_NONE);
  glBindFramebuffer(GL_READ_FRAMEBUFFER, 0);

  return pixel;
}

std::vector<PickingTexture::PixelInfo> PickingTexture::readRectanglePixels(unsigned int x_min,
    unsigned int y_min, unsigned int width, unsigned int height)
{
  glBindFramebuffer(GL_READ_FRAMEBUFFER, fbo_);
  glReadBuffer(GL_COLOR_ATTACHMENT0);
  std::vector<PixelInfo> pixels;

  pixels.clear();

  if (width == 0 || height == 0)
  {
    pixels.resize(width + height);
  }
  else
  {
    pixels.resize(width * height);
  }

  glReadPixels(x_min, y_min, width, height, GL_RGB, GL_FLOAT, &pixels[0]);
  glReadBuffer(GL_NONE);
  glBindFramebuffer(GL_READ_FRAMEBUFFER, 0);

  return pixels;
}
std::vector<PickingTexture::PixelInfo> PickingTexture::readPointPixel(unsigned int x_min,
    unsigned int y_min)
{
  glBindFramebuffer(GL_READ_FRAMEBUFFER, fbo_);
  glReadBuffer(GL_COLOR_ATTACHMENT0);
  std::vector<PixelInfo> pixels;

  pixels.resize(9);
  glReadPixels(x_min, y_min, 3, 3, GL_RGB, GL_FLOAT, &pixels[0]);
  glReadBuffer(GL_NONE);
  glBindFramebuffer(GL_READ_FRAMEBUFFER, 0);
  return pixels;
}



