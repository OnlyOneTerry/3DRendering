#pragma once

#include<glad/glad.h>
#include<GLFW/glfw3.h>
#include <learnopengl/shader.h>
#include <learnopengl/camera.h>
#include <iostream>
//#include <assimp/scene.h>
//#include <assimp/Importer.hpp>
//#include <assimp/postprocess.h>
#include <list>
#include <ctime>
#include <map>
#include <vector>
#include <set>
#include <deque>
#include <future>
#include "PickingTexture.h"
#include "PickingTriangle.h"
#include "../common/urdfDef.h"
#include "../common/commonDef.h"
#include "../geometryMath/GeometryMath.h"
#include "../rp_3d_plugin_interface_types.h"

#include <iostream>
#include<mutex>
#include<condition_variable>
#include<queue>
#include<thread>
#include<functional>

using namespace display_utils;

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
class GraphicCreator;
class GraphicItemLine;
class GraphicUrdfModel;
class GraphicItemPoint;
class CapturePointManager;
class RenderModeManager;
template<class T>
class MessageQueue
{
public:
  void push(const T& msg)
  {
    std::unique_lock<std::mutex> lck(mtx_);

    while (queue_.size() > 3000)
    {
      produce_.wait(lck);
    }
    queue_.push(msg);
    cv_.notify_one();
  }
  
  bool poll(T& msg)
  {
    std::unique_lock<std::mutex> lck(mtx_);

    if (queue_.size())
    {
      msg = queue_.front();
      queue_.pop();
      return true;
    }

    return false;
  }

  void wait(T& msg)
  {
    std::unique_lock<std::mutex> lck(mtx_);

    while(!queue_.size())
    {
      cv_.wait(lck);
    }
  }

  size_t size()
  {
    std::unique_lock<std::mutex> lck(mtx_);
    return queue_.size();
  }

public:
  std::queue<T> queue_;
  std::mutex  mtx_;
  std::condition_variable cv_;
  std::condition_variable produce_;
};

class MyMessage
{
public:
  MyMessage()
  {
    future_obj_ = promise_obj_.get_future();
  }
  void wait()
  {
    future_obj_.get();
  }
  int id_ = -1;
  std::promise<int> promise_obj_;
  std::future<int> future_obj_;
  std::function<int()> fun_;
  GraphicItemBase* item_ = nullptr;
};

class PainterScene
{
public:
  PainterScene();
  ~PainterScene();
  void initScene();
  void initLogConfig();
  void configureViewer();
  void configureShaders();
  void run();
  void createCoordinate();
  void createDefaultGrid();
  void create3DOperator();
  void createFrameRateText();
  void initPointCapture();
  void createRenderModeManager();
  void initCursorFollowedCoor();
  void displayFrameRate();
  void displayGridByType(display_utils::GridType type);
  void updateBy3DOperator(glm::vec3& off_set);
  void keep3DOperatorSize(int index_view=3);
  void update3DOperatorText();
  void updateCoorToBaseOrToParentMatrix(GraphicLocalCoor* coor);
  void updateItemToBaseOrToParentMatrix(GraphicObject* item);
  void selectNoneToResetStatue();
  void move3DOperatorToClickedPoint();
  glm::vec3 updateCursorPointInWorld();
  glm::vec3 updateCursorPointInWorld(std::vector<display_utils::ItemType> filter_types);
  glm::vec2 worldPosToScreenPos(glm::vec3 world_pos, const glm::mat4& view, const glm::mat4& projection, glm::mat4 model);
  void updateViewAndProjectionParameter();
  void showHorizonGridAndCornerCoorByViewType(int index_view);
  void renderByViewType(int index_view);
  void appendItem(GraphicItemBase* item);
  void appendModel(GraphicUrdfModel* model);
  void appendCoor(GraphicLocalCoor* coor);
  void appendGrid(GraphicGrid* grid,display_utils::GridType type);
  void getGrid(std::vector<GraphicGrid*>& grid_vec, display_utils::GridType type);
  //事件
  void framebuffer_size_callback(GLFWwindow* window, int width, int height);
  void mouse_callback(GLFWwindow* window, double x_pos, double y_pos);
  void mouse_button_callback(GLFWwindow* window, int button, int action, int modes);
  void scroll_callback(GLFWwindow* window, double x_offset, double y_offset);
  void processInput(GLFWwindow* window);
  void key_callback(GLFWwindow* window, int key, int scan_code, int action, int mods);
  void window_focus_callback(GLFWwindow* window, int focused);
  void point_select_callback_exc();
  void multi_select_callback_exc(std::set<int>& ids);
  void mouse_button_callback_exc(display_utils::MouseEventType type, int obj_id);
  void rotate_callback_exc();
  void surface_capture_callback_exc();
  //鼠标创建接口
  void createCustomCoorByMouseClick();
  void adjustCoorAccordingToCursorNormal(GraphicLocalCoor* coor, double x_pos, double y_pos);
  
  //渲染函数
  void renderItems(const std::vector<GraphicItemBase*>& item_vec, const glm::mat4& view,
                   const glm::mat4& projection, const glm::vec3& view_point);
  void renderItem(GraphicItemBase* item,const  glm::mat4& view,const glm::mat4& projection, const glm::vec3& view_point);
  void setDrawFrameRate(int rate);
  bool getThreadIsEnd()
  {
    return thread_is_end_;
  }
  //设置近平面远平面
  void setNear(float near_dis);
  void setFar(float far_dis);
  void caculateFrustumCorners(glm::mat4& view, glm::mat4& projection, std::vector<glm::vec3>& corners);
  //初始化窗口
  GLFWwindow* initWindow();
  GLFWwindow* getWindow();
  //退出清理
  void exitToClear();
  //加载opengl函数指针
  bool  loadOpenglFun();
  int getLastestId();
  int setParentId(int child_id, int parent_id);
  int getParentId(int child_id);
  int getRootId(int base_id);
  void update3DOperatorPosition(const glm::vec3& pos);
  void set3DOperatorMode(display_utils::Operator3dMode mode);
  void set3DOperatorVisible(bool visible);
  void setBindObjectSelected(GraphicItemBase* obj);
  void getScreenWidthAndHeight(int& width, int& height);
  int screenShot(const std::string dir_path, const std::string name, SnapImgType type);
  void updateTextWhenWindowSizeChange();
  bool getIsSceneInited();
  //-----------------对外接口----------------------------------
  /*
  * @brief 创建点
  * @param vertex_data 点坐标
  * @param color  颜色
  * @param return 点id
  */

  int addPointThread(const float* position,
                     const float* color);

  int addPointsThread(const float* vertex_data, int len, const float* color);

  int setRefPose(int id, const Rp3dPosef* ref_pos);

  int getRefPose(int id, Rp3dPosef* ref_pose);
  /**
  * @brief 设置点的大小
  * @param [in] id 物件的ID
  * @param [in] size 点的大小
  * @return 0 成功 -1 失败
  */
  int setPointSize(int id, int size);

  /*
  * @brief 创建立方体
  * @param x,y,z 立方体中心点
  * @param length  长
  * @param width   宽
  * @param height  高
  * @param return 立方体id
  */

  int addCubeThread(
    const float* center,
    float length,
    float width,
    float height,
    const float* color);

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
  int addArcWithPoseThread(
    const Rp3dPosef* pose,
    const float r,
    const float angle,
    const int sector_count,
    const float* color);


  int setTextPosition(int id, int screen_x, int screen_y);

  int setTextString(int id, const char* text_str);

  int setTextSize(int id, float size);

  /*
  * @brief 移动模型
  * @param obj_id  模型id
  * @param return 错误码
  */
  int moveModel(int obj_id, const glm::vec3&  pos);

  /*
  * @brief 修改对象的颜色
  * @param obj_id 对象id
  * @param color  颜色每个通道值在0-1范围
  * @param return 成功 0 其他失败
  */
  int setObjectColor(
    int obj_id,
    const glm::vec4& color);

  int setObjectColor(
    int obj_id,
    const float* color);
  /*
  * @brief 修改对象的颜色
  * @param obj_id 对象id
  * @param r,g,b  颜色每个通道值在0-1范围
  * @param return 成功 0 其他失败
  */
  int setObjectColor(
    int obj_id,
    float r,
    float g,
    float b,
    float a);

  /**
  * @brief 批量修改颜色
  * @param ids 要修改的对象id集合
  * @param colors 颜色集合对应于每一个对象colors[0],colors[1],colors[2],color[3]对应第一个对象的颜色x,y,z,apha，以此类推
  * @return 0 成功 -1 失败
  */
  int setObjectsColor(const int* ids, const float* colors, int len);

  int getObjectColor(int obj_id, float* color);

  /*
   * @brief 设置指定对象显示模式
   * @param obj_id 对象id
   * @param mode 1:线框模式 2:填充模式
   * @param return 成功为0
   */
  int setObjDisplayMode(int obj_id, display_utils::DisplayMode mode);

  void setMeshPolylineVisible(GraphicObject* obj, bool mesh_visible, bool polyline_visible);

  /*
  * @brief 设置机器人轴值，角度
  * @param robot_id 要设置的机器人ID
  * @param joints 每个轴的角度 如：{10, 20, 30, 40, 50, 60}
  * @param joint_len 轴数组的长度
  * @param return 成功为0
  */
  int setRobotJoint(int robot_id, const float* joints, int joint_len);

  /*
  * @brief 隐藏对象
  * @param obj_id 要设置的机器人ID
  * @param visiable 是否显示
  * @param return 成功为0
  */

  int setObjectVisible(int obj_id, bool visible);

  /*
  * @brief 移动物体到指定的位置
  * @param obj_id 要移动的物体ID
  * @param position 目标位置点
  * @param return 成功为0
  */
  int moveObject(int obj_id, const glm::vec3 position);
  int moveObject(int obj_id, const float* position);
  int moveObjectXYZ(int obj_id, float x, float y, float z);
  void moveChildren(int parent_id, const glm::vec3& position);
  /**
  * @brief 通过参考位置，移动到指定位置，需要参考点参与运算
  * @param [in] obj_id 对象id
  * @param [in] position 目标位置点相对的坐标位置 包含x,y,z
  * @return
  */
  int moveObjectRef(OBJ_ID obj_id, const Rp3dVec3f* position);

  /*
  * @brief 旋转物体到指定的位置
  * @param obj_id 要移动的物体ID
  * @param axis 旋转轴
  * @param angle 旋转角度
  * @param isRotation 是否是自转
  * @param return 成功为0
  */
  int rotateObject(int obj_id, const glm::vec3& axis, float angle, bool is_rotation = true);
  int rotateObject(int obj_id, const float* axis, float angle, bool is_rotation = true);
  int rotateObjectX(int obj_id, float angle, bool is_rotation = true);
  int rotateObjectY(int obj_id, float angle, bool is_rotation = true);
  int rotateObjectZ(int obj_id, float angle, bool is_rotation = true);
  /*
  * @brief 旋转物体到指定的位置
  * @param obj_id 对象id
  * @param axis 旋转轴数组，相对于ref 包含x,y,z，
  * @param angle 旋转角度
  * @param return 成功为0
  */
  int rotateObjectRef(int obj_id, const float* axis, float angle);

  /*
  * @brief 缩放物体
  * @param obj_id 要移动的物体ID
  * @param axis_scale 每个轴对应的缩放比例
  * @param return 成功为0
  */
  int scaleObject(int obj_id, const glm::vec3& axis_scale);
  int scaleObject(int obj_id, float* axis);

  int setObjectName(int obj_id, const char* name);
  int getObjectName(int obj_id, char* name);
  /*
   * @brief 物体变换接口
   * @param obj_id 要移动的物体ID
   * @param matrix4x4 变换矩阵
   * @param return 成功为0
   */
  int transformObject(int obj_id, const float* matrix4x4,
                      TRANSFORM_TYPE transform_type = TRANSFORM_TYPE::LOCAL_TRANSFORM);

  int transformObject(int obj_id, const glm::mat4& trans);

  /*
  * @brief 获取物体当前变换矩阵
  * @param obj_id 物体ID
  * @param return 成功为0
  */
  int getTranformMatrix(int obj_id, float* matrix4x4);

  int mat4ToMatrix4x4(const glm::mat4& model_matrix, float* matrix4x4);
  int matrix4x4ToMat4(glm::mat4& model_matrix, const float* matrix4x4);
  /*
   * @brief 物体变换接口
   * @param obj_id 要移动的物体ID
   * @param translate 变换矩阵
   * @param return 成功为0
   */
  int transformObjectRef(int obj_id, const float* matrix4x4);

  /*
  * @brief 物体变换接口
  * @param obj_id 要设置的物体ID
  * @param transparenty 透明度
  */
  int setTransparency(int obj_id, float transparency);

  int getTransparency(int obj_id, float* transparency);
  /*
  * @brief 设置相机视场角
  * @param zoom 视场角
  */
  void setCameraZoom(float zoom);

  void getCameraZoom(float* zoom);

  /*
  * @brief 设置相机上向量
  * @param up 上向量数组包含x,y,z
  */
  void setCameraUp(const float* up);

  void setCameraPosition(const float* position);

  void getCameraPosition(float* position);

  void setCameraTarget(const float* target);

  void getCameraTarget(float* target);

  void setCameraPositionMatrix(const float* matrix_4x4, int len);

  void getCameraPositionMatrix(float* matrix_4x4, int* len);
  /*
  * @brief 设置动画数据
  * @param model_id 要执行动画的模型ID
  * @param translate 变换矩阵
  * @param return 成功为0
  */
  int setAnimationSeries(int obj_id,
                         std::multimap<int, std::vector<urdf::AnimationNodeInfo>> animation_series, int interplation,
                         int rate);

  glm::mat4 getNormalTransformMatrix(const float* normal);

  glm::mat4 getAxisXTransformMatrix(const float* axis_X);

  glm::mat4 getAxisTransformMatrixByAxisType(const float* target_axis, AxisType type );

  void transformByNormal(int id, const float* normal);

  void transformByAxisX(int id, const float* normal);

  int setLineWidth(int id, float width);

  int setLineDotted(int id, bool dotted);

  //修改场景背景色
  void setBackgourndColor(const glm::vec4& color);
  void setBackgourndColor(float r, float g, float b, float a);

  /*
   * @brief 删除物体
   * @param id  物体id
   * @param return 错误码
   */
  int deleteObj(int id);

  int deleteObjs(std::vector<int> ids);

  int deleteModel(int model_id);

  int deleteGrid(int grid_id);

  int deleteAll();

  int deleteCustomCoordinate(int coor_id);

  int deleteMeasureTool(int measure_id);
  /*
   * @brief 获取当前选中物体id
   * @param return id或错误码
   */
  int getCurrentItemId();

  /*
   * @brief 获取物体位置
   * @param id  物体id
   * @param pos 返回物体坐标 x,y,z
   * @param return 错误码
   */
  int getItemPosition(OBJ_ID id, float pos[3]);

  /*
   * @brief 获取物体显示或者隐藏
   * @param id  物体id
   * @param return 0隐藏 1显示 其他错误码
   */
  int getItemVisibility(OBJ_ID id);

  /*
   * @brief 设置地平面网格显示隐藏
   * @param visibility  显示属性
   * @param return
   */
  void setHorizonGridVisible(bool visibility);

  bool getHorizonGridVisibility();

  /*
  * @brief 设置物体当前是否是选中状态
  * @param id  物体id
  * @param return 0正确 其他未找到
  */
  int  setSelected(OBJ_ID id, bool selected);

  /*
  * @brief 获取物体当前是否是选中状态
  * @param id  物体id
  * @param return 0正确 其他未找到
  */
  int  getSelected(OBJ_ID id, int* selected);
  /*
  * @brief 清空所有选中状态
  */
  void clearSelected();

  std::set<int>& getSelectObjects();

  int getSelectedObjectsNum();

  glm::vec3 calcuateFrameSelectCenter();

  int getObjectPoints(int id, std::vector<Rp3dVec3f>& points);
  //-----------------对外接口----------------------------------
  // 三视图
  void setView(display_utils::ViewType type);

  void setViewType(unsigned int type);

  void setPerspectiveMode(int mode);

  void drawFrameSelectRectangle();

  void frameSelect();

  void pointSelect();

  int multiSelect();

  bool selectTriangleoffScreenRender();

  void renderForPickingTriangle(GraphicItemBase* item, const Shader& picking_shader, const glm::vec3& camera_point);

  void pointSelectTriangle();

  int pickByPos(int screen_x, int screen_y);

  void setCoorLineAndGridLineVisible(bool visible);

  bool offScreenRender(const std::vector<int>& filter_ids = std::vector<int>());

  void renderForPicking(GraphicItemBase* item,const Shader& picking_shader,const glm::vec3& camera_point);

  void idGenerateRGB(int id, glm::vec3& rgb_color);

  void readObjectId(float x, float y, float width, float height, std::set<int>& id_set);

  void generateMinusOneToOnePos(double screen_x, double screen_y, glm::vec4& point_cout);
  void mouseLeftButtonReleased();

  // 模型操作相关
  float getWInWorld();
  glm::vec3 coordinateTransformation(bool is_need_rotate = true);
  glm::vec3 coordinateTransformation(float z_value,bool is_need_rotate = true);
  void modelTranslation();
  void captureTranslation(int x_pos,int y_pos);
  glm::vec3 getObjPositionById(int id);
  // 设置旋转点
  void setCameraRotationPoint();
  void setCameraRotationPoint(float x, float y, float z);

  void changeCameraPropertyZoomPositonTarget(int zoom_type);

  void leftMousePressed();

  void adsordModel(int src_id, int target_id);

  void adsordModelTranform(int id, const glm::mat4& target_model_matrix);

  void combinedObjectstranform(int id, const glm::mat4& target_model_matrix);

  //zoom_type为0的时候即为考虑所有，非零即为考虑选择到的
  void changeZoom(int zoom_type);

  void caculateItemsMiddlePoint(glm::vec3& middle_point, GraphicItemBase* selected_item,
                                bool is_selectd_items = true);

  GraphicItemBase* searchItemById(OBJ_ID id);

  GraphicGrid* searchGridById(OBJ_ID id);

  GraphicModel* searchModelById(OBJ_ID id);

  GraphicLocalCoor* searchCoorById(OBJ_ID id);

  bool bindObjThread(OBJ_ID first_id, OBJ_ID second_id, OBJ_ID base_id);

  bool bindObj(OBJ_ID first_id, OBJ_ID second_id, OBJ_ID base_id);

  bool appendBindObj(OBJ_ID id, OBJ_ID base_id);

  bool romoveBindObj(OBJ_ID id, OBJ_ID base_id);

  bool unbindObj(OBJ_ID first_id, OBJ_ID second_id);

  int unBindObjByBaseId(OBJ_ID base_id);

  GraphicObject* searchAllGraphicObject(OBJ_ID id);

  bool setObjectType(OBJ_ID id, display_utils::ItemType obj_type);

  bool getObjectType(OBJ_ID id, display_utils::ItemType* obj_type);

  void pointSelectCallFun(POINT_SELECT_CALLBACK* callback, void* p);

  void frameSelectCallFun(FRAME_SELECT_CALLBACK* callback, void* p);

  void mouseButtonCallFun(MOUSE_BUTTON_CALLBACK* callback, void* p);

  void rotateCallFun(ROTATE_CALLBACK* callback, void* p);

  void surfaceCaptureCallFun(SURFACE_CAPTURE_CALLBACK* callback, void* p);
  /*
  * @brief 渲染循环使能
  */
  void enableRenderLoop(bool loopable);
  /*
  * @brief 退出程序
  */
  int exitWindow();

  int configureMessage(std::function<int()> fun, GraphicItemBase* item = nullptr);

  ////////////////////////////////////////////
  ///////////////子线程调用///////////////////
  ///////////////////////////////////////////

  /*
  * @brief 删除物体
  */
  int deleteObjThread(int obj_id);
  int deleteObjsThread(std::vector<int> ids);
  int deleteObjBoundingBox(std::vector<int> obj_ids);
  int deleteObjTag(std::vector<int> obj_ids);
  /*
  * @brief 调整最佳视角
  */
  void zoomExtentsThread();

  /*
  * @brief 创建多条曲线
  * @param vertex_data 点集
  * @param color  颜色
  * @param return 线id
  */
  int addPolylineThread(
    const float* vertex_data,
    int len,
    const float* color,
    bool is_closed,
    float line_width
  );

  /*
  * @brief 创建线
  * @param startPos 起点
  * @param endPos   终点
  * @param color  颜色
  * @param line_width  线宽
  * @param return 线id
  */
  int addLineThread(
    const float* start_pos,
    const float* end_pos,
    const float* color,
    float line_width
  );

  /*
* @brief 创建线
* @param startPos 起点
* @param endPos   终点
* @param color  颜色
* @param line_width  线宽
* @param item  生成的对象指针
* @param return 线id
*/
  int addLineThread(
    const float* start_pos,
    const float* end_pos,
    const float* color,
    float line_width,
    GraphicItemBase*& line_item
  );

  /*
* @brief 更新线
* @param id 起点
* @param points  点集
* @param return 线id
*/
  int updateLineThread(int id, const float* points,int data_len);

  /*
* @brief 更新data
* @param id 起点
* @param points  点集
* @param return 线id
*/
  int updateDataThread(int id, const float* points,int data_len);

  /*
  * @brief 创建球
  * @param center 球心点坐标
  * @param r      球半径
  * @param color  颜色
  * @param return 球id
  */
  int addSphereThread(
    const float* center,
    const float r,
    const float* color);


  /*
  * @brief 创建圆
  * @param center 圆心
  * @param r      半径
  * @param int sector_count 圆由多少个三角形组成
  * @param normal 法向
  * @param color  颜色
  * @param return id
  */
  int addCircleWithNormalThread(
    const float* center,
    const float r,
    const int sector_count,
    const float* normal,
    const float* color);

  /*
* @brief 创建圆环
* @param center 圆心
* @param r      半径
* @param int sector_count 圆环由多少个三角形组成
* @param normal 法向
* @param color  颜色
* @param return id
*/
  int addRingWithNormalThread(
    const float* center,
    const float r,
    const int sector_count,
    const float* normal,
    const float* color
  );

  /*
* @brief 创建扇面接口
* @param center 圆心
* @param r      半径
* @param int sector_count 圆环由多少个三角形组成
* @param normal 法向
* @param color  颜色
* @param return id
*/
  int addSectorWithNormalThread(
    const float* center,
    const float r,
    const int sector_count,
    const float sector_angle,
    const float* normal,
    const float* color
  );

  /*
  * @brief 修改对象的颜色
  * @param obj_id 对象id
  * @param color  颜色每个通道值在0-1范围
  * @param return 成功 0 其他失败
  */
  int setObjectColorThread(
    int obj_id,
    float r,
    float g,
    float b,
    float a);

  /*
  * @brief 修改多个对象的颜色
  * @param obj_id 对象id
  * @param color  颜色每个通道值在0-1范围
  * @param return 成功 0 其他失败
  */
  int setObjectsColorThread(std::vector<int> obj_ids, std::vector<float> colors);

  /*
  * @brief 物体变换接口
  * @param obj_id 要设置的物体ID
  * @param transparenty 透明度
  */
  int setTransparencyThread(int obj_id, float transparency);

  /*
  * @brief 创建三角形
  * @param p1 三角形顶点坐标集合
  * @param color  颜色
  * @param return 三角形id
  */
  int addTriangleThread(
    const float* points,
    int len,
    const float* color);
  /*
* @brief 创建三角形中心法线
* @param points三角形顶点分量数组
* @param len 顶点分量聚合数组长度
* @param color  颜色
* @param return 法线id
*/
  int addTriangleFaceNormalThread(
    const float* points,
    int len,
    const float* color,
    float scale);
  /*
  * @brief 创建三角形
  * @param p1 三角形顶点坐标集合
  * @param color  颜色
  * @param return 三角形id
  */
  int addTriangleThread(
    const float* p1,
    const float* p2,
    const float* p3,
    const float* color);

  /*
* @brief 创建三角形
* @param p1 三角形顶点坐标集合
* @param color  颜色
* @param return 三角形id
*/
  int addTriangleWithNormalThread(
    const float* p1,
    int len,
    const float* color,
    const float* normal);

  /*
  * @brief 创建模型
  * @param stlPath  stl文件对应路径
  * @param return 模型id
  */
  int  addStlThread(const char* stlPath,float scale = 1.0);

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
  * @param return id
  */
  int addNurbsCurveThread(const Rp3dVec3f* control_points, int control_points_len,
                          const float* weights, int weights_len, const float* knots, int knots_len, int degree,
                          const Rp3dVec4f* color);

  /*
  * @brief 添加贝塞尔曲线
  * @param control_points     控制点数组
  * @param control_points_len 控制点数组长度
  * @param degrees            阶数
  * @param color              颜色
  * @param return id
  */
  int addBezierThread(const Rp3dVec3f* control_points, int control_points_len,
                      int degree, const Rp3dVec4f* color);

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
  * @return id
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
    int show_coordinate,
    display_utils::ItemType type = display_utils::ITEM_GRID_LINE,
    display_utils::GridType grid_type = display_utils::GRID_ORDINARY);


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
  * @brief 创建圆锥
  * @param center 圆心
  * @param r      半径
  * @param  sector_count 圆由多少个三角形组成
  * @param  height 圆锥高度
  * @param normal 法向
  * @param color  颜色
  * @param return id
  */
  int addConeWithNormalThread(
    const float* center,
    const float r,
    const int sector_count,
    const float height,
    const float* normal,
    const float* color
  );

  /*
* @brief 创建圆柱
* @param center 圆心
* @param r      半径
* @param  sector_count 圆由多少个三角形组成
* @param  height 高度
* @param color  颜色
* @param return id
*/
  int addCylinderThread(
    const float* center,
    const float r,
    const int sector_count,
    const float height,
    const float* color
  );

  /*
* @brief 创建箭头
* @param start 箭头起点
* @param end   箭头末端
* @param r     箭头起点半径
* @param sector_count 圆由多少个三角形组成
* @param color  颜色
* @param return id
*/
  int addArrowThread(
    const float* start,
    const float* end,
    const float r,
    const int sector_count,
    const float* color
  );

  int addLocalCoordinate(
    const float* origin,
    const float* axis_x,
    const float* axix_y,
    const float scale,
    const bool is_mouse_create = false,
    bool is_in_thread = false,
    const int parent_id = -1
  );

  /*
   * @brief 添加2D文字
   * @param text_str 文字字符串
   * @param str_len  文字字符串长度
   * @param (screen_x, screen_y) 屏幕坐标
   * @param  size  文字大小
   * @param  color 文字颜色
   * @param return 物件ID
   */
  int addTextThread(
    const char* text_str,
    int str_len,
    int screen_x,
    int screen_y,
    float size,
    const float* color);

    int addChinaTextThread(
      const wchar_t* text_str,
      int str_len,
      int screen_x,
      int screen_y,
      float size,
      const float* color);

  int setTextPositionThread(int id, int screen_x, int screen_y);

  int setTextStringThread(int id, const char* text_str);

  int setTextSizeThread(int id, float size);
  /*
  * @brief 物体变换接口
  * @param obj_id 要移动的物体ID
  * @param matrix4x4 变换矩阵
  * @param return 成功为0
  */
  int transformObjectByType(int obj_id, const float* matrix4x4, TRANSFORM_TYPE transform_type);

  /**
  * @brief 设置点的大小
  * @param [in] id 物件的ID
  * @param [in] size 点的大小
  * @return 0 成功 -1 失败
  */
  int setPointSizeThread(int obj_id, int size);

  /**
  * @brief 更新网格大小
  * @param [in] id 物件的ID
  * @param [in] size 网格的大小
  * @return 0 成功 -1 失败
  */
  int setGridSizeThread(int obj_id, float width, float height, int row, int col);

  int setGridSize(int obj_id, float width, float height, int row, int col);

  /**
  * @brief 更新地平面网格大小
  * @param [in] num 网格数的一半(参考rhino)
  * @param [in] density 子格线间隔
  * @return 0 成功 -1 失败
  */
  int setHorizonGridSizeThread(int num, float density);

  int setHorizonGridSize(int num, float density);

  int  addPlaneWithNormalThread(
    const float* center,
    float length,
    float width,
    const char* texture_path,
    const float* normal,
    const float* color);

  int  addPlaneWithNormalAndAixsThread(
    const float* center,
    float length,
    float width,
    const char* texture_path,
    const float* normal,
    const float* axis,
    const float* color);

  int screenShotThread(const std::string dir_path, const std::string name, SnapImgType type);
  //内部工具及相关控制
  //测量工具
  int createMeasureTool(const glm::vec3& start_pos);
  void updateMeasureLengthTool(const glm::vec3& cursor_pos, const int screen_x, const int screen_y);
  void clearMeasureTool();
  void setMeasureToolEnableType(int measure_type);
  void updateMeasureToolText();
  MeasureTool* isMeasureComponent(GraphicItemBase* item);
  MeasureTool* searchMeasureToolById(int id);
  void measureToolTranslation(int x_pos,int y_pos,MeasureTool* tool);
  bool switchAngleMeasure(bool enable);
  //吸附线
  void createAdsordLine();
  void updateAdsordLine(glm::vec3 pos1);
  void enableAdsord(bool enable);
  bool getIsAdsordEnable();
  void enableCreateCustomLocalCoor(bool enable);
  void setAdsordDistance(float distance);
  void setAdsordable(int id, bool adsordable);
  void setCoorCanBeAdsorded(int id, bool is_can);
  void setCoorAllCanBeAdsorded(bool is_can);
  bool getAdsordable(int id);
  void adsordExc();

  //捕捉
  void updateSurfaceCaptureObject(GraphicItemBase* item);
  void updateSurfaceCaptureUrdfModel();
  void enableSurfaceCapture(bool enable);
  glm::vec3 getCursorPositionNormal(int screen_x, int screen_y);//获取光标处得法线
  void setSurfaceCaptureAble(int id, bool able);
  void updateFollowCursorCoor(double x_pos, double y_pos);
  void setItemBroAndChidrenTransparency(GraphicObject* item, bool highlight = true,
                                        float transparency = 1.0f);
  void getCombinedIds(GraphicObject* followed_obj, std::vector<int>& ids);

  //四视口相关
  int getViewIndex();
  //控制是否可进行绘制
  void setRenderable(int id, bool enable);
  void setAllRenderable(bool enable);
  //设置是否可以选中
  int setSelectable(int id,bool able);
  //测试求光标发出的射线与相机front垂直的面的交点
  void calculateRayAndPlaneIntersectPoint();
  //控制法线显示隐藏
  void setTriangleNormalVisible(bool visible);
  //设置高亮颜色
  void setHighLightColor(const float* color);
  //开启点捕捉
  void setCapturePointEnable(bool enable);
  void updateCapturePoints();
  void capturePointsTranslation(int xpos,int ypos);
  void getScreenBorderPoint(glm::vec2 p1, glm::vec2 p2,glm::vec2& start,glm::vec2& end);
  void setMeshFeaturePoints(int id ,const std::vector<float>& feature_points);
  //任意点缩放
  void scaleByCursorPoint(int xpos,int ypos);
  //渲染模式 depth,xray,glass
  void setRenderMode(int mode);
  void setRenderDepthParameter(float d_far, float d_near);
  void setRenderXrayParameter(float edgefalloff,float intensity,float ambient);
  void setDisplayType(int type);
  //设置窗口大小和位置
  int setWindowSizeThread(int w, int h);
  int setWindowPosThread(int x, int y);
  //添加包围盒
  int addBoundingBoxThread(int id);
  void setBoundingBoxVisible(bool visible);
  //透视投影与平行投影切换
  void set3DViewDisplayMode(bool is_ortho);
  //添加标签
  int addTagThread(int item_id,const wchar_t* text,int str_len,float size,float* color);
  void setTagVisible(bool visible);
  void updateTagsPos();
private:
  //初始化窗口大小
  int scr_width_ = 1500;
  int scr_height_ = 1000;
  int last_scr_width_ = 1500;
  int last_scr_height_ = 1000;
  double last_x_ = 0.0f;
  double last_y_ = 0.0f;
  float  near_ = 0.01f;
  float  far_ = 100000.0f;
  float delta_time_ = 0.0f;
  float last_frame_ = 0.0f;
  bool first_mouse_right_ = false;
  bool first_mouse_left_ = false;
  GLFWwindow* window_ptr_ = nullptr;
  bool animation_play_ = false;
  glm::mat4 model_ = glm::mat4(1.0f);
  glm::mat4 view_ = glm::mat4(1.0f);
  glm::mat4 projection_ = glm::mat4(1.0f);

  // 鼠标左键点击状态
  bool is_left_mouse_pressed_ = false;
  // 鼠标右键点击状态
  bool is_right_mouse_pressed_ = false;
  // 鼠标左键抬起事件
  bool is_left_mouse_up_ = false;
  //用于线与坐标轴和网格线重合时进行选中操作
  std::vector<GraphicItemBase*> grid_coor_line_vec_;
  // 鼠标点
  double x_hit_ = 0.0;
  double y_hit_ = 0.0;
  double x_release_ = 0.0;
  double y_release_ = 0.0;

  //光照参数
  glm::vec3 light_pos_ = { -1812.0f, 3581.0f, 1558.0f };
  float z_percent_;

  // 模型移动相关
  glm::vec3 model_init_position_ = { 0, 0, 0 };

  // 数学类
  GeometryMath geometry_math_;

  //要渲染的图元
  std::vector<GraphicItemBase*> item_vec_;
  std::vector<GraphicModel*> model_vec_;
  std::vector<GraphicGrid*> grid_vec_;
  std::vector<GraphicGrid*> horizon_grid_vec_;
  std::vector<GraphicLocalCoor*> coor_vec_;
  GraphicLocalCoor* follow_cursor_Coor_ = nullptr;//当打开自定义坐标系时跟随光标移动

  bool is_create_custom_coor_ = false;

  bool is_picked_model_ = false;

  std::string shader_base_dir_;

  std::string resource_base_dir_;

  GraphicItemBase* current_item_ = nullptr;

  Operator3D* operator_ = nullptr;

  //背景色
  glm::vec4 background_ = { 0.2f, 0.3f, 0.3f, 1.0f };
  //参考平面
  GraphicItemBase* horizon_plane_ = nullptr;

  std::map<display_utils::GridType, int> grid_id_map_;

  display_utils::ViewType view_type_ = display_utils::VIEW_PERSPECTIVE;

  Coordinate* coordinate_ = nullptr;

  bool horizon_grid_visibility_ = true;

  std::set<int> selected_id_vec_;//被选中物体id

  bool enable_loop_ = true;//释放退出渲染循环

  bool is_shift_button_pressed_ = false;
public:
  PickingTexture picking_texture_;
  PickingTexture normal_texture_;
  PickingTexture position_texture_;
  PickingTriangle picking_triangle_;
private:
  int index_view_ = V_FOUR_;
  glm::vec3 cursor_point_ = { 0.0f, 0.0f, 0.0f };
  //回调函数
  POINT_SELECT_CALLBACK point_select_callback_ = nullptr;
  FRAME_SELECT_CALLBACK frame_select_callback_ = nullptr;
  MOUSE_BUTTON_CALLBACK mouse_button_callback_ = nullptr;
  ROTATE_CALLBACK rotate_callback_ = nullptr;
  SURFACE_CAPTURE_CALLBACK surface_capture_callback_ = nullptr;
  void* point_select_pointer_ = nullptr;
  void* frame_select_pointer_ = nullptr;
  void* mouse_button_pointer_ = nullptr;
  void* rotate_pointer_ = nullptr;
  void* surface_capture_pointer_ = nullptr;
  //退出相关
  bool exit_ = false;
  bool thread_is_end_ = true;

  //测量工具
  display_utils::MeasureToolType measure_type_ =
    display_utils::MeasureToolType::MEASURE_NONE;//当前测量类型
  bool is_measure_tool_enable_ = false; 
  glm::vec3 measure_click_position_ = { 0.0f, 0.0f, 0.0f };
  std::vector<MeasureTool*> measure_tools_;
  MeasureTool* current_measure_tool_ = nullptr;//当前尺子
  //吸附
  int target_coor_id_ = -1;
  AbsordLine* adsord_line_ = nullptr;
  bool is_adsord_enabled_ = false;
  float adsord_distance_ = 5.0f;
  //帧率
  GraphicItemText* frame_rate_display_ = nullptr;

  //面捕捉
  bool is_surface_capture_enabled_ = false;
  Shader* normal_shader_ = nullptr;

  glm::vec3 capture_cursor_point_ = glm::vec3(0.0f, 0.0f, 0.0f); //捕捉状态下的光标位置
  bool is_frist_capture_move_ = true;//第一次拖动

  bool is_pressed_up_button_ = false;
  bool is_pressed_down_button_ = false;

  std::vector<int> combined_ids_;
  std::vector<GraphicObject*> combined_objs_;

  //帧率
  int draw_frame_rate_ = 60;//正常

  PainterViewer* painter_viewer_ = nullptr;

  //创建shader
  std::map<display_utils::ItemType, Shader*> shader_map_;

  float clicked_z_buffer_ = 0.0;

  GraphicCreator* graphic_creator_ = nullptr;

  MessageQueue<std::shared_ptr<MyMessage>> g_fun_mq_;//函数调用队列
  //多选
  std::set<int> multi_select_set_;
  bool is_multi_select_mode_ = false;
  //
  bool is_scene_init_ = false;
  //点捕捉
  bool is_point_capture_enabled_ = false;
  CapturePointManager* capturePointManager_ = nullptr;
  //渲染模式
  RenderModeManager* render_manager_ = nullptr;

};
