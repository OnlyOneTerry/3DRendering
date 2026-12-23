#pragma once
#include<glm/glm.hpp>
#include<vector>

class GraphicItemBase;
class PainterScene;
class GraphicItemPoint;
class GraphicItemLine;
class GraphicCreator;

class CapturePointManager
{
public:
  struct point_axis_direction
  {
    glm::vec2 x_direction;
    glm::vec2 y_direction;
  };
  CapturePointManager(PainterScene* scene,GraphicCreator* graphic_creator);
  ~CapturePointManager();
  void initCaptureMarks();
  void updateCapturePoints(const glm::mat4& view, const glm::mat4& projection,const std::vector<GraphicItemBase*>& item_vec,int current_id);
  void capturePointsTranslation(const glm::mat4& view,const glm::mat4& projection,const glm::vec3& operator_pos);
  void getScreenBorderPoint(glm::vec2 p1, glm::vec2 p2, glm::vec2& start, glm::vec2& end);
  void udpateMarks(GraphicItemBase* current_item, int operator_follow_id);
  bool isCapturePointMark(GraphicItemBase* item);
  void getCapturePointMarks(std::vector<GraphicItemBase*>& marks);
  void updateScreenWidthandHeight(int width,int height);
private:
  PainterScene* scene_ = nullptr;
  GraphicCreator* graphic_creator_ = nullptr;
  std::vector<glm::vec3> capture_point_w_;//世界坐标
  std::vector<glm::vec2> capture_point_s_;//屏幕坐标
  std::vector<point_axis_direction> capture_point_screen_direction_;//特征点空间x,y轴向量在屏幕空间向量
  GraphicItemPoint* captured_mark_point_ = nullptr;
  GraphicItemPoint* captured_mark_point_x_ = nullptr;
  GraphicItemPoint* captured_mark_point_y_ = nullptr;
  GraphicItemLine* captured_mark_line_x_ = nullptr;
  GraphicItemLine* captured_mark_line_y_ = nullptr;

  glm::vec3 mark_line_x_pos_ = { 0,0,0 };
  glm::vec3 mark_line_y_pos_ = { 0,0,0 };

  int scr_width_ = 1000;
  int scr_height_ = 800;
};