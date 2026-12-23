#pragma once
#include "GraphicObject.h"
#include <iostream>

class GraphicItemSphere;
class GraphicItemPoint;
class GraphicItemLine;
class GraphicItemText;
class GraphicItemBase;
class MeasureTool : public GraphicObject
{
public:
  struct LineData
  {
    glm::vec3 start_pos = {0,0,0};
    glm::vec3 end_pos = {0,0,0};

    float getDistance(int view_type)
    {
      switch(view_type)
      {
      case display_utils::VIEW_BOTTOM:
      case display_utils::VIEW_TOP:
        start_pos.z = 0;
        end_pos.z = 0;
        break;
      case display_utils::VIEW_FRONT:
      case display_utils::VIEW_BACK:
        start_pos.y = 0;
        end_pos.y = 0;
        break;
      case display_utils::VIEW_LEFT:
      case display_utils::VIEW_RIGHT:
        start_pos.x= 0;
        end_pos.x = 0;
        break;
      default:
        break;
      }
      return glm::distance(start_pos, end_pos);
    }
  };
public:
  MeasureTool(const glm::vec3& start_point, const std::string& shader_path);
  ~MeasureTool();
  //初始化创建更新
  void initUpdateLine(const glm::vec3& cursor_point, const int screen_x,
    const int screen_y); //鼠标移动时执行
  void updateLengthLine();
  void updateLineAxis(GraphicItemLine* line,int type);
  void updateAngleLine();
  GraphicItemPoint* addNodePoint(const glm::vec3& node_point);//鼠标点击时执行
  GraphicItemLine* addLine(const std::vector<float>& data_line,const glm::vec4& color,bool is_dotted = false);
  GraphicItemText* addText(std::string text,const glm::vec4& color);
  int getLengthPointSize();
  std::vector<GraphicItemPoint*> getLengthPoints();
  //设置父子关系
  void updateRelationship();
  void clear();
  std::vector<GraphicItemBase*> getComponentItems();
  void setIsFinished(bool finished);
  //更新窗口大小用于更新文字
  void setWindowSize(int width, int height);
  void updateTextPosition(int x,int y);
  void updateAngleTextPosition(int x,int y);
  void updateTextPosition(GraphicItemText* text_item,int x,int y);
  void caculateLength(const int screen_x, const int screen_y,const glm::vec3& cursor_point);
  float caculateAngle();
  void caculateAxisLength();
  void setCurrentViewType(int view_type);
  int  getCurrentViewType();
  void setVisible(bool visible);
  void setActivePoint(GraphicItemBase* point);
  GraphicItemBase* getActivePoint();
  void initAngleComponents();
  void appendLengthControlPoint(GraphicItemPoint* p);
  void setLengthComponentVisible(bool visible);
  void setAngleComponentVisible(bool visible);
  std::vector<GraphicItemBase*> getAngleComponts();
  void setMeasureMode(display_utils::MeasureToolType type);
  display_utils::MeasureToolType getMeasureMode();
  bool isAngleCenterControlPoint(GraphicItemBase* item);
  GraphicItemPoint* getAngleCenterControlPoint();
  //切换长度和角度测量时重置控制点
  void resetComponents(bool is_angle);
  //获取角度弧线关键控制点用于绘制弧线
  void getAlphaArcControlPoints(std::vector<float>& control_points);
private:
  std::vector<GraphicItemPoint*>  length_point_vec_;//长度测量控制点
  std::vector<GraphicItemBase*>  component_vec_;
  float length_ = 0.0;
  float length_x_ = 0.0;
  float length_y_ = 0.0;
  float length_z_ = 0.0;
  std::string shader_base_dir_;
  bool is_finished_ = false;
  int view_type_ = display_utils::VIEW_PERSPECTIVE;

  GraphicItemLine* line_ = nullptr;
  GraphicItemLine* line_x_ = nullptr;
  GraphicItemLine* line_y_ = nullptr;
  GraphicItemLine* line_z_ = nullptr;

  GraphicItemText* length_text_ = nullptr;
  GraphicItemText* length_text_x_ = nullptr;
  GraphicItemText* length_text_y_ = nullptr;
  GraphicItemText* length_text_z_ = nullptr;

  LineData line_data_x_;
  LineData line_data_y_;
  LineData line_data_z_;
  LineData line_data_;

  GraphicItemBase* active_point_ = nullptr;
  //角度测量控制点和角度
  std::vector<GraphicItemPoint*>  angle_point_vec_;
  std::vector<GraphicItemBase*>  angle_component_vec_;
  GraphicItemPoint* angle_center_control_point_ = nullptr;//中间控制点
  GraphicItemText* angle_text_ = nullptr;
  GraphicItemLine* angle_line_ = nullptr;
  GraphicItemLine* alpha_line_ = nullptr;

  display_utils::MeasureToolType measure_mode_ = display_utils::MeasureToolType::MEASURE_LENGTH;
};

