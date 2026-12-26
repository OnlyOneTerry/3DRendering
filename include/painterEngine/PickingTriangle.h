#include <glad/glad.h>
#include <iostream>

class PickingTriangle
{
public :
  PickingTriangle() {}
  ~PickingTriangle() {}

  void init(unsigned int windowWidth,unsigned int windowHeight);
  void release();

  void EnableWriting();
  void DisableWriting();

  struct PixelInfo
  {
    unsigned int ObjectId = 0;
    unsigned int DrawId = 0;
    unsigned int PrimId = 0;
  };

  PixelInfo ReadPixel(unsigned int x,unsigned int y);

private:
  GLuint fbo_ = 0;
  GLuint picking_texture_ = 0;
  GLuint depth_texture_ = 0;
};
