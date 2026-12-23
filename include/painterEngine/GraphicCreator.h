#pragma once
#include"common/commonDef.h"
#include "../geometryMath/GeometryMath.h"
#include "../rp_3d_plugin_interface_types.h"

class PainterScene;
class GraphicItemBase;
class GraphicModel;
class GraphicItemToolPoint;
class Operator3D;
class GraphicGrid;
class Coordinate;
class MultipleComponentItem;
class GraphicObject;
class GraphicLocalCoor;
class MeasureLengthTool;
class AbsordLine;
class GraphicItemText;
class PainterViewer;
class MeasureTool;
class GrahicItemCylinder;
class GraphicCreator
{
public:
  struct BoundboxObj
  {
    GraphicItemBase* item_base;
    GraphicItemBase* bound_line;
  };

  struct TagObj
  {
    GraphicItemBase* item_base;
    GraphicItemBase* tag;
  };
public:
  GraphicCreator(PainterScene* sene);
  ~GraphicCreator();
  /*
  * @brief 创建点
  * @param vertex_data 点坐标
  * @param color  颜色
  * @param return 点id
  */

  int addPoint(const float* position,
    const float* color, GraphicItemBase*& item, bool is_in_thread = false);

  int addPoints(const float* vertex_data, int len, const float* color, GraphicItemBase*& item, bool is_in_thread = false);

  /*
  * @brief 创建线
  * @param startPos 起点
  * @param endPos   终点
  * @param color  颜色
  * @param return 线id
  */
  int addLine(
    const float* start_pos,
    const float* end_pos,
    const float* color,
    float line_width,
    GraphicItemBase*& item,
    bool is_in_thread = false
  );

  int addLine(
    const glm::vec3 start_pos,
    const glm::vec3 end_pos,
    const glm::vec4 color, display_utils::ItemType type);
  /*
  * @brief 创建多条曲线
  * @param vertex_data 点集
  * @param color  颜色
  * @param return 线id
  */
  int addPolyline(
    const float* vertex_data,
    int len,
    const float* color,
    bool is_closed,
    float line_width,
    GraphicItemBase*& item,
    bool is_in_thread = false
  );
  /*
  * @brief 创建三角形
  * @param p1,p2,p3 三角形顶点坐标
  * @param color  颜色
  * @param return 三角形id
  */

  int addTriangle(
    const float* p1,
    const float* p2,
    const float* p3,
    const float* color,
    GraphicItemBase*& item,
    bool is_in_thread = false);

  int addTriangle(
    const float* p1,
    int len,
    const float* color,
    GraphicItemBase*& item,
    bool is_in_thread = false
  );

  int addTriangleWithNormal(
    const float* p1,
    int len,
    const float* color,
    const float* normal,
    GraphicItemBase*& item,
    bool is_in_thread = false
  );
  /*
* @brief 创建三角形中心法线
* @param p1三角形顶点数组
* @param len 定点数组长度
* @param color  颜色
* @param return 法线id
*/
  int addTriangleFaceNormal(
    const float* p1,
    int len,
    const float* color,
    GraphicItemBase*& item,
    float scale = 1.0,
    bool is_in_thread = false
  );
  /*
  * @brief 创建平面
  * @param p1 平面中心点坐标数组每个顶点包含x,y,z
  * @param texture_path 贴图路径
  * @param color  颜色
  * @param return id
  */
  int addPlaneWithNormal(
    const float* center,
    float length,
    float width,
    const char* texture_path,
    const float* normal,
    const float* color,
    GraphicItemBase*& item,
    bool is_in_thread = false
  );

  int addPlaneWithNormalAndAixs(
    const float* center,
    float length,
    float width,
    const char* texture_path,
    const float* normal,
    const float* axis,
    const float* color,
    GraphicItemBase*& item,
    bool is_in_thread = false
  );

  /*
  * @brief 创建平面 默认平面中心在原点，法向为0,1,0的平面
  * @param texture_path 贴图路径
  * @param color  颜色
  * @param return id
  */
  int addPlaneDefault(
    float length,
    float width,
    const char* texture_path,
    const float* color,
    GraphicItemBase*& item,
    bool is_in_thread = false
  );

  /*
  * @brief 创建立方体
  * @param center 立方体中心点
  * @param length  长
  * @param width   宽
  * @param height  高
  * @param return 立方体id
  */
  int addCube(
    const glm::vec3& center,
    float length,
    float width,
    float height,
    const glm::vec4& color,
    GraphicItemBase*& item,
    bool is_in_thread = false
  );
  /*
  * @brief 创建立方体
  * @param x,y,z 立方体中心点
  * @param length  长
  * @param width   宽
  * @param height  高
  * @param return 立方体id
  */
  int addCube(
    const float* center,
    float length,
    float width,
    float height,
    const float* color,
    GraphicItemBase*& item,
    bool is_in_thread = false
  );

  /*
  * @brief 创建球
  * @param center 球心点坐标
  * @param r      球半径
  * @param color  颜色
  * @param return 球id
  */

  int addSphere(
    const float* center,
    const float r,
    const float* color,
    GraphicItemBase*& item,
    bool is_in_thread = false);

  /*
  * @brief 创建默认圆环
  * @param center 圆心点坐标
  * @param int sector_count 圆由多少个三角形组成
  * @param r      半径
  * @param color  颜色
  * @param normal 法向
  * @param return 球id
  */
  int addRingDefault(
    const float r,
    const int sector_count,
    const float* color,
    GraphicItemBase*& item,
    bool is_in_thread = false
  );

  /*
  * @brief 创建圆环
  * @param center 圆心点坐标
  * @param int sector_count 圆由多少个三角形组成
  * @param r      半径
  * @param color  颜色
  * @param normal 法向
  * @param return 球id
  */
  int addRingWithNormal(
    const float* center,
    const float r,
    const int sector_count,
    const float* normal,
    const float* color,
    GraphicItemBase*& item,
    bool is_in_thread = false
  );


  /*
  * @brief 创建默认扇面
  * @param center 圆心点坐标
  * @param int sector_count 圆由多少个三角形组成
  * @param r      半径
  * @param sector_angle      扇面角度弧度制
  * @param color  颜色
  * @param return 球id
  */
  int addSectorDefault(
    const float r,
    const int sector_count,
    const float sector_angle,
    const float* color,
    GraphicItemBase*& item,
    bool is_in_thread = false
  );

  /*
  * @brief 创建扇面
  * @param center 圆心点坐标
  * @param int sector_count 圆由多少个三角形组成
  * @param r      半径
  * @param color  颜色
  * @param sector_angle  扫过的角度（弧度）
  * @param normal 法向
  * @param return 球id
  */
  int addSectorWithNormal(
    const float* center,
    const float r,
    const int sector_count,
    const float sector_angle,
    const float* normal,
    const float* color,
    GraphicItemBase*& item,
    bool is_in_thread = false
  );
  /*
  * @brief 创建默认圆 圆心在原点 法向0,1,0
  * @param int sector_count 圆由多少个三角形组成
  * @param r      半径
  * @param color  颜色
  * @param return 球id
  */
  int addCircleDefault(
    const float r,
    const int sector_count,
    const float* normal,
    const float* color,
    GraphicItemBase*& item,
    bool is_in_thread = false);

  /*
  * @brief 创建圆
  * @param center 圆心
  * @param r      半径
  * @param int sector_count 圆由多少个三角形组成
  * @param normal 法向
  * @param color  颜色
  * @param return 球id
  */
  int addCircleWithNormal(
    const float* center,
    const float r,
    const int sector_count,
    const float* normal,
    const float* color,
    GraphicItemBase*& item,
    bool is_in_thread = false);

  /*
  * @brief 根据局部坐标创建圆弧
  * @param pose 局部坐标
  * @param r      半径
  * @param int sector_count 圆弧由多少根线
  * @param color  颜色
  * @param sector_angle  扫过的角度
  * @param normal 法向
  * @param return 球id
  */
  int addArcWithPose(
    const Rp3dPosef* pose,
    const float r,
    const float angle,
    const int sector_count,
    const float* color,
    GraphicItemBase*& item,
    bool is_in_thread = false
  );

  /*
  * @brief 创建默认圆弧
  * @param r 圆弧半径
  * @param angle 圆弧对应的弧度制角度
  * @param int sector_count 圆弧多少个线组成
  * @param color  颜色
  */
  int addArcDefault(
    const float r,
    const float angle,
    const int sector_count,
    const float* color,
    GraphicItemBase*& item,
    bool is_in_thread = false
  );

  /*
  * @brief 创建默认圆锥 圆锥心在原点 法向0,1,0
  * @param int sector_count 圆由多少个三角形组成
  * @param r      半径
  * @param color  颜色
  * @param return 球id
  */
  int addConeDefault(
    const float r,
    const int sector_count,
    const float* color, GraphicItemBase*& item,
    bool is_in_thread = false, const float height = 1.0f);

  /*
  * @brief 创建圆锥
  * @param center 圆心
  * @param r      半径
  * @param  sector_count 圆由多少个三角形组成
  * @param  height 圆锥高度
  * @param normal 法向
  * @param color  颜色
  * @param return 球id
  */
  int addConeWithNormal(
    const float* center,
    const float r,
    const int sector_count,
    const float height,
    const float* normal,
    const float* color,
    GraphicItemBase*& item,
    bool is_in_thread = false
  );

  /*
  * @brief 创建默认圆柱
  * @param int sector_count 圆由多少个三角形组成
  * @param r      半径
  * @param color  颜色
  * @param height  圆柱高
  * @param return 球id
  */
  int addCylinderDefault(
    const float r,
    const int sector_count,
    const float* color, GraphicItemBase*& item,
    bool is_in_thread = false, const float height = 1.0f);

  int addCylinder(
    const float* center,
    const float r,
    const int sector_count,
    const float* color, GraphicItemBase*& item,
    bool is_in_thread = false, const float height = 1.0f);

  /*
  * @brief 创建圆锥
  * @param int sector_count 圆由多少个三角形组成
  * @param r      半径
  * @param color  颜色
  * @param height  圆柱高
  * @param return 球id
  */
  int addArrowDefault(
    const float* center,
    const float r,
    const int sector_count,
    const float* color, GraphicItemBase*& item,
    bool is_in_thread = false, const float height = 1.0f);

  int addArrow(
    const float* start,
    const float* end,
    const float r,
    const int sector_count,
    const float* color, GraphicItemBase*& item,
    bool is_in_thread = false);

  /*
   * @brief 添加2D文字 基于ASCII码
   * @param text_str 文字字符串
   * @param str_len  文字字符串长度
   * @param (screen_x, screen_y) 屏幕坐标
   * @param  size  文字大小
   * @param  color 文字颜色
   * @param return 物件ID
   */
  int addText(
    const char* text_str,
    int str_len,
    int screen_x,
    int screen_y,
    float size,
    const float* color,
    GraphicItemBase*& item,
    bool is_in_thread = false
  );
  //基于unicode码中文
  int addText(
    const wchar_t* text_str,
    int str_len,
    int screen_x,
    int screen_y,
    float size,
    const float* color,
    GraphicItemBase*& item,
    bool is_in_thread = false
  );

  /*
  * @brief 创建模型
  * @param package_path  urdf文件中stl文件对应的package路径
  * @param urdf_path  urdf路径
  * @param type       模型类型
  * @param return 模型id
  */

  int addModel(
    const char* package_path,
    const char* urdf_path,
    display_utils::ModelType type);

  /*
  * @brief 创建平面网格
  * @param width   网格宽
  * @param height  网格长
  * @param row     网格行数
  * @param col     网格列数
  * @param origin  网格中心坐标数组 包含x,y,z
  * @param normal  网格法向坐标
  * @param axisX   网格x轴
  * @param color   网格颜色数组 包含r,g,b 每个通道值在0-1范围
  * @param showCoordinate   是否只显示坐标系 ： 1 显示坐标系 2 显示网格 其他两种同时显示
  */
  int addGrid(
    float width,
    float height,
    unsigned int row,
    unsigned int col,
    const float* origin,
    const float* normal,
    const float* axis,
    const float* color,
    int showCoordinate,
    display_utils::ItemType type = display_utils::ITEM_GRID_LINE,
    display_utils::GridType grid_type = display_utils::GRID_ORDINARY);
  /*
  * @brief 创建模型
  * @param stlPath  stl文件对应路径
  * @param return 模型id
  */
  int  addStl(const char* stlPath, GraphicItemBase*& item, bool is_in_thread = false, float scale = 1);

  /*
  * @brief 添加nurbs curve
  * @param control_points     控制点数组
  * @param control_points_len 控制点数组长度
  * @param weights            权重数组
  * @param weights_len        权重数组长度
  * @param knots              节点数组
  * @param knots_len          节点数组长度
  * @param degrees            nurbs维度（阶数）
  * @param color              nurbs颜色
  * @param return 成功为0
  */
  int addNurbsCurve(const Rp3dVec3f* control_points, int control_points_len,
    const float* weights, int weights_len, const float* knots, int knots_len, int degree,
    const Rp3dVec4f* color, GraphicItemBase*& item, bool is_in_thread = false);

  /*
  * @brief 添加贝塞尔曲线
  * @param control_points     控制点数组
  * @param control_points_len 控制点数组长度
  * @param degrees            阶数
  * @param color              颜色
  * @param return 成功为0
  */
  int addBezier(const Rp3dVec3f* control_points, int control_points_len,
    int degree, const Rp3dVec4f* color, GraphicItemBase*& item, bool is_in_thread = false);

  int addLocalCoordinate(
    const float* origin,
    const float* axis_x,
    const float* axix_y,
    const float scale,
    const bool is_mouse_create = false,
    bool is_in_thread = false,
    const int parent_id = -1
  );

  int createId();
  int getLastestId();
  void setTriangleNormalVisible(bool visible);
  void getFeaturePoints(GraphicItemBase* item, float* vertex_data, int len);

  //添加包围盒
  GraphicItemBase*  addBoundingbox(GraphicItemBase* item,bool is_in_thread);

  bool isBoundingBoxExisted(int id);

  int getBoundingboxIdByItem(GraphicItemBase* item);
  GraphicItemBase* getBoundingboxByItemId(int item_id);
  void setBoundingBoxVisible(bool visible);
  void setBoundingBoxVisible(GraphicItemBase* item, bool visible);
  bool getBoundingBoxVisible();
  void removeBoundbox(int bound_id);

  //添加标签
  GraphicItemBase* addTag(GraphicItemBase* item, const wchar_t* text_str, int str_len, float size,float*color, bool is_in_thread);
  bool isTagExisted(int item_id);//物体是否已存在标签
  void setTagsVisible(bool visible);
  void setTagVisible(GraphicItemBase* item,bool visible);
  bool getTagVisible(GraphicItemBase* item);
  void removeTag(int tag_id);
  GraphicItemBase* getTagByItem(GraphicItemBase* item);
  void updateTagePos(const glm::mat4& view, const glm::mat4& projection,int scr_width,int scr_height);
  bool updateTagText(int item_id, const wchar_t* text_str, int str_len, float scale = 0.3, const glm::vec4& color = {1.0,1.0,1.0,1.0});
private:
  PainterScene* scene_ = nullptr;
  int lastest_id_ = 0;
  // 数学类
  GeometryMath geometry_math_;

  std::vector<GraphicItemBase*> triangle_normal_vec_;//面法线

    //包围盒对象
  std::vector<BoundboxObj> boundbox_vec_;
  std::vector<TagObj> tag_vec_;
  bool is_boundingbox_visible_ = true;
};