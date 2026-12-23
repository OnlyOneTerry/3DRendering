#pragma once

#include<glm/glm.hpp>
#include<vector>
#include<string>

namespace display_utils
{

struct vec2
{
  float x;
  float y;
};

struct RVertex
{
  glm::vec3 Position;
  glm::vec3 Normal;
};

struct RMesh
{
  std::vector<float> vertices;
};

enum ViewType
{
  VIEW_TOP = 0,//单窗顶视图
  VIEW_FRONT,//单窗主视图
  VIEW_RIGHT,//单窗右视图
  VIEW_PERSPECTIVE,//单窗透视图
  VIEW_FOUR,//表示四视图模式
  //以下模式有所调整功能暂时注释掉
  VIEW_LEFT,
  VIEW_BOTTOM,
  VIEW_BACK
};

enum ModelType
{
  MODEL_STL,
  MODEL_OBJ,
  MODEL_NONE
};

enum ItemType
{
  ITEM_LINK_STL,//机械臂模型上的link模型
  ITEM_SINGLE_STL,//独立的stl模型
  ITEM_3DOPERATOR_STL,//3D操作器的stl模型
  ITEM_URDF_MODEL,//机械臂类型
  ITEM_LINE,
  ITEM_SINGLE_POINT,//单点类型
  ITEM_MULTI_POINT,//多点类型（比如点云）
  ITEM_CIRCLE,
  ITEM_CONE,
  ITEM_CYLINDER,
  ITEM_ARROW,
  ITEM_RING,
  ITEM_3DOPERATOR_RING,
  ITEM_SECTOR,
  ITEM_ARC,
  ITEM_3DOPERATOR_SECTOR,
  ITEM_GRID,//网格
  ITEM_GRID_LINE,//普通网格线
  ITEM_HORIZON_GRID_LINE,//地平面网格线
  ITEM_CUBE,
  ITEM_TRIANGLE,
  ITEM_SPHERE,
  ITEM_SPHERE_POINT,//球型点
  ITEM_3DOPERATOR_SPHERE,
  ITEM_BEIZER,
  ITEM_PLANE,
  ITEM_3DOPERATOR_PLANE,
  ITEM_COOR_LINE_CORNER,
  ITEM_COOR_LINE_WORLD,
  ITEM_COOR_LINE_CUSTOM,
  ITEM_COOR_SPHERE_CUSTOM,
  ITEM_CUSTOM_COOR,//自定义坐标系
  ITEM_MESH,
  ITEM_TRIANGLE_NORMAL,
  ITEM_TEXT,//公开文本类型由外部创建
  ITEM_COORDINATE_TEXT,//私有文本类型由引擎内部创建，在程序没有退出前不允许被删除
  ITEM_3DOPERATOR_TEXT,//私有文本类型由引擎内部创建，在程序没有退出前不允许被删除
  ITEM_MEASURE_LENGTH_COMPONENT_LINE,
  ITEM_MEASURE_ANGLE_COMPONENT_LINE,
  ITEM_MEASURE_LENGTH_COMPONENT_SPHERE,
  ITEM_MEASURE_ANGLE_COMPONENT_SPHERE,
  ITEM_MEASURE_LENGTH_COMPONENT_TEXT,
  ITEM_MEASURE_ANGLE_COMPONENT_TEXT,
  ITEM_FRAME_SELECT_RECT,
  ITEM_BOUNDING_BOX
};

enum BufferDataType
{
  BUFFER_FLOAT,
  BUFFER_FLOAT2,
  BUFFER_FLOAT3,
  BUFFER_FLOAT4,
  BUFFER_INT,
  BUFFER_INT2,
  BUFFER_INT3,
  BUFFER_INT4,
  BUFFER_MAT3,
  BUFFER_MAT4,
  BUFFER_BOOL
};

struct BufferLayout
{
  BufferDataType type;
  std::string name;
  int size;
  int offset;
  int stride;
  bool normalized;

  BufferLayout( BufferDataType type1, std::string name1, int size1, int offset1, int stride1,
                bool normalized1)
    : type(type1), name(name1), size(size1), offset(offset1), stride(stride1), normalized(normalized1)
  {

  }

};

enum DirectionType
{
  DIRECTION_X_AXIS,
  DIRECTION_Y_AXIS,
  DIRECTION_Z_AXIS,
  DIRECTION_XOZ_PLANE,
  DIRECTION_XOY_PLANE,
  DIRECTION_YOZ_PLANE,
  DIRECTION_ORIGIN,
  DIRECTION_RING_X,
  DIRECTION_RING_Y,
  DIRECTION_RING_Z,
  DIRECTION_SECTOR_X,
  DIRECTION_SECTOR_Y,
  DIRECTION_SECTOR_Z,
  DIRECTION_NONE
};

enum Operator3dMode
{
  OPERATOR_MOVE = 0,
  OPERATOR_ROTATION,
  OPERATOR_SCALE,
  OPERATOR_NONE
};

#define PI 3.141592f

struct Posef
{
  glm::vec3 origin = {0.0f, 0.0f, 0.0f};
  glm::vec3 axis_x = {1.0f, 0.0f, 0.0f};
  glm::vec3 axis_y = {0.0f, 1.0f, 0.0f};

  Posef()
  {
    origin = { 0.0f, 0.0f, 0.0f };
    axis_x = { 1.0f, 0.0f, 0.0f };
    axis_y = { 0.0f, 1.0f, 0.0f };
  }

  Posef(const Posef& data)
  {
    origin = data.origin;
    axis_x = data.axis_x;
    axis_y = data.axis_y;
  }
};

enum DisplayMode
{
  DISPLAY_FILL,
  DISPLAY_LINE,
  DISPLAY_TRANSPARENT
};

enum GridType
{
  GRID_FRONT_BACK,
  GRID_LEFT_RIGHT,
  GRID_TOP_BOTTOM,
  GRID_ORDINARY,
  GRID_NONE
};

struct Character
{
  int     TextureID;  // 字形纹理的ID
  glm::ivec2 Size;       // 字形大小
  glm::ivec2 Bearing;    // 从基准线到字形左部/顶部的偏移值
  int     Advance;    // 原点距下一个字形原点的距离
};

enum class MeasureToolType
{
  MEASURE_LENGTH = 0,
  MEASURE_ANGLE,
  MEASURE_NONE
};

enum class MouseEventType
{
  MOUSE_BUTTON_LEFT_PRESS = 0,
  MOUSE_BUTTON_LEFT_RELEASE,
  MOUSE_BUTTON_RIGHT_PRESS,
  MOUSE_BUTTON_RIGHT_RELEASE
};

enum class AxisType
{
  AXIS_X = 0,
  AXIS_Y,
  AXIS_Z
};

enum class SnapImgType
{
  IMG_PNG=0,
  IMG_JPG=1,
  IMG_BMP=2
};

enum class RenderMode
{
  RENDER_ORDINARY,//普通模式
  RENDER_DEPTH,//深度图模式
  RENDER_XRAY,//xray模式
  RENDER_GLASS//玻璃模式
};

};

#define V_T_ 0 //视口索引
#define V_F_ 1
#define V_R_ 2
#define V_P_ 3
#define V_FOUR_ 4

#define CHECK_NULL(ptr,name) \
 do{\
     if((ptr)==nullptr){\
      LOG_RPENGINE_ERROR(name" is null");\
      throw std::runtime_error("null pointer detected");\
     }\
 }while(0)