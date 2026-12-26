#pragma once
#include <glad/glad.h>
#include <vector>
#include <iostream>
class PickingTexture
{
public:
  struct PixelInfo
  {
    float red;
    float green;
    float blue;
    PixelInfo()
    {
      red = 0.0f;
      green = 0.0f;
      blue = 0.0f;
    }

    PixelInfo(const PixelInfo& pix)
    {
      red = pix.red;
      green = pix.green;
      blue = pix.blue;
    }
  };
  struct RGBColor
  {
    char B;
    char R;
    char G;
  };
public:
  PickingTexture();

  ~PickingTexture();

  bool init(unsigned int window_width, unsigned int window_height);
  void release();

  void enableWriting();

  void disableWriting();

  PixelInfo readPixel(unsigned int x, unsigned int y);

  std::vector<PixelInfo> readRectanglePixels(unsigned int x_min, unsigned int y_min,
      unsigned int width, unsigned int height);
  std::vector<PixelInfo> readPointPixel(unsigned int x_min, unsigned int y_min);
private:    
  unsigned int fbo_ = 0;

  unsigned int rbo_ = 0;
  unsigned int picking_texture_ = 0;
  int screen_width_ = 1920;
  int screen_height_ = 1080;
};
