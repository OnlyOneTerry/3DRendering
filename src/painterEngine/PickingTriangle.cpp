#include "./painterEngine/PickingTriangle.h"

void PickingTriangle::init(unsigned int windowWidth, unsigned int windowHeight)
{
  release();
  if (windowWidth == 0 || windowHeight == 0) return;
  //create the fbo
  glGenFramebuffers(1, &fbo_);
  glBindFramebuffer(GL_FRAMEBUFFER, fbo_);

  //create the texture object for the primitive information buffer
  // 颜色附件是纹理，必须使用纹理对象生成接口。
  glGenTextures(1,&picking_texture_);
  glBindTexture(GL_TEXTURE_2D, picking_texture_);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB32UI, windowWidth, windowHeight, 0, GL_RGB_INTEGER, GL_UNSIGNED_INT, NULL);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
  glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, picking_texture_, 0);

  //create the texture object for the depth buffer
  glGenTextures(1,&depth_texture_);
  glBindTexture(GL_TEXTURE_2D,depth_texture_);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, windowWidth, windowHeight, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
  glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depth_texture_, 0);

  //Verify that the fbo is correct
  GLenum  status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
  if (status != GL_FRAMEBUFFER_COMPLETE)
  {
    std::cout << "fbo error,status:0x%x\n" << status << std::endl;
    exit(1);
  }

  //Restore the default farmebuffer
  glBindTexture(GL_TEXTURE_2D,0);
  glBindFramebuffer(GL_FRAMEBUFFER,0);
}

void PickingTriangle::release()
{
  glDeleteFramebuffers(1, &fbo_);
  glDeleteTextures(1, &picking_texture_);
  glDeleteTextures(1, &depth_texture_);
  fbo_ = picking_texture_ = depth_texture_ = 0;
}

void PickingTriangle::EnableWriting()
{
  glBindFramebuffer(GL_DRAW_FRAMEBUFFER,fbo_);
}

void PickingTriangle::DisableWriting()
{
  glBindFramebuffer(GL_DRAW_FRAMEBUFFER,0);
}

PickingTriangle::PixelInfo PickingTriangle::ReadPixel(unsigned int x, unsigned int y)
{
  glBindFramebuffer(GL_READ_FRAMEBUFFER, fbo_);

  glReadBuffer(GL_COLOR_ATTACHMENT0);

  PixelInfo Pixel;
  glReadPixels(x, y, 1, 1, GL_RGB_INTEGER, GL_UNSIGNED_INT, &Pixel);

  glReadBuffer(GL_NONE);

  glBindFramebuffer(GL_READ_FRAMEBUFFER, 0);

  return Pixel;
}
