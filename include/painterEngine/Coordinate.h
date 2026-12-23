#ifndef COORDINATE_H
#define COORDINATE_H

#include <map>
#include <string>
#include "common/commonDef.h"
#include "geometryMath/GeometryMath.h"
#include "painterEngine/GraphicItemBase.h"
#include "learnopengl/camera.h"

using namespace display_utils;

class PainterScene;
class GraphicCreator;
class GraphicItemText;
class Coordinate
{
public:
  Coordinate();
  ~Coordinate();

  void initCoordinate();

  void setPainterScene(PainterScene* scene)
  {
    scene_ = scene;
  }

  void setGraphicCreator(GraphicCreator* creator)
  {
    graphic_creator_ = creator;
  }

  void setCamera(Camera* camera)
  {
    camera_ = camera;
  }

  void recordCurrentYawPitch()
  {
    old_yaw_ = camera_->Yaw;
    old_pitch_ = camera_->Pitch;
  }

  void createCoordinateSystem();

  void createLeftAxis();

  void createRightAxis();

  void createTopAxis();

  void createBackAxis();

  void createFrontAxis();

  void createBottomAxis();

  void createAxisText(std::string axis_tag,
    int x_pos,
    int y_pos,
    float scale,
    glm::vec4 color,
    GraphicItemBase*& txt_item);

  void setAxisVisible(ViewType view_type);

  void roatateCoordinateSystem(bool is_init = false);

  void update3dText();

  void updateAxisText(GraphicItemBase* axis, GraphicItemText* aixs_txt);

  void setWidthAndHeight(int width, int height);

  glm::vec2 ndcToScreen(float x,float y);

private:
  PainterScene* scene_ = nullptr;
  GraphicCreator* graphic_creator_ = nullptr;

  std::map<GraphicItemBase*, ViewType> axis_name_item_map_;

  float old_yaw_ = 0.0f, old_pitch_ = 0.0f;

  Camera* camera_ = nullptr;

  GeometryMath geometry_math_;

  GraphicItemBase* x_ = nullptr;
  GraphicItemBase* y_ = nullptr;
  GraphicItemBase* z_ = nullptr;
  GraphicItemText* x_txt_ = nullptr;
  GraphicItemText* y_txt_ = nullptr;
  GraphicItemText* z_txt_ = nullptr;

  int scr_width_ = 0;
  int scr_height_ = 0;
};

#endif //COORDINATE_H