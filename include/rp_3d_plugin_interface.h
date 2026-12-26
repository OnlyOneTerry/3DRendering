#ifndef RP_3D_PLUGIN_INTERFACE_H_
#define RP_3D_PLUGIN_INTERFACE_H_

#if defined(OS_WIN) || defined(WIN32) || defined(_WIN32) || defined(_MSC_VER)
#if defined(RP_3D_PLUGIN_INTERFACE_EXPORTS) || defined(rp_3d_plugin_EXPORTS)
#define RP_3D_PLUGIN_INTERFACE_API_C extern "C" __declspec(dllexport)
#define RP_3D_PLUGIN_INTERFACE_API __declspec(dllexport)
#else // defined(RP_3D_PLUGIN_INTERFACE_EXPORTS) || defined(rp_3d_plugin_interface_EXPORTS)
#define RP_3D_PLUGIN_INTERFACE_API_C extern "C" __declspec(dllimport)
#define RP_3D_PLUGIN_INTERFACE_API __declspec(dllimport)
#endif // defined(RP_3D_PLUGIN_INTERFACE_EXPORTS) || defined(rp_3d_plugin_interface_EXPORTS)
#else
#define RP_3D_PLUGIN_INTERFACE_API_C extern "C"
#define RP_3D_PLUGIN_INTERFACE_API
#endif // OS_WIN WIN32 _WIN32 _MSC_VER

#include "rp_3d_plugin_interface_types.h"

/*
 * @brief 初始化3d引擎环境
 */
RP_3D_PLUGIN_INTERFACE_API_C
void rpEngineInit3dPlugin();

/*
 * @brief 创建独立窗口运行
 * @param return 窗口指针，NULL为失败，否则成功
 */
RP_3D_PLUGIN_INTERFACE_API_C
Rp3dHandle rpEngineCreateWindow();


RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineCreateWindowLoop();

//子线程创建opengl环境
RP_3D_PLUGIN_INTERFACE_API_C
void rpEngineCreateWindowEnvThread();

//获取窗口句柄
RP_3D_PLUGIN_INTERFACE_API_C
Rp3dHandle  rpEngineGetWindow();

//释放资源
RP_3D_PLUGIN_INTERFACE_API_C
void rpEngineReleaseResource();
/**
 * @brief 更新窗口大小与父窗口一致
 * @param [in] hwnd 父窗口句柄
 * @return 1 结束 0 未结束
 */
RP_3D_PLUGIN_INTERFACE_API_C
int  rpEngineGetThreadIsEnd();

/**
 * @brief 在父窗口上附加一个窗口，目前仅在windows可用
 * @param [in] hwnd 父窗口句柄
 * @return 窗口句柄，NULL为失败，否则成功
 */
RP_3D_PLUGIN_INTERFACE_API_C
Rp3dHandle  rpEngineAttachWindow(RpWindHwnd hwnd);

//子线程创建opengl环境
RP_3D_PLUGIN_INTERFACE_API_C
void rpEngineAttachWindowEnvThread(RpWindHwnd parent_wnd);
/**
 * @brief 更新窗口大小与父窗口一致
 * @param [in] hwnd 父窗口句柄
 * @return 0 成功
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineUpdateWindowSize(RpWindHwnd parent_wnd);

RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetWindowSize(int w, int h);

RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetWindowPos(int x, int y);

RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineGetVersion(char* version, int* len);

/**
 * @brief 更新窗口大小与父窗口一致
 * @param visibility 是否显示属性
 * @return 0 成功
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetWindowVisible(int visibility);

/*
 * @brief 创建单个像素点
 * @param position 点坐标数组 包含x,y,z
 * @param color  颜色数组 包含r,g,b每个通道值在0-1范围
 * @param return 点id
 */
RP_3D_PLUGIN_INTERFACE_API_C
OBJ_ID rpEngineAddSinglePoint(const Rp3dVec3f* position,
                              const Rp3dVec4f* color);

/*
 * @brief 创建单个点
 * @param position 点坐标数组 包含x,y,z
 * @param color  颜色数组 包含r,g,b每个通道值在0-1范围
 * @param type   类型 0 像素点 1 球型
 * @param return 点id
 */
RP_3D_PLUGIN_INTERFACE_API_C
OBJ_ID rpEngineAddSinglePointByType(const Rp3dVec3f* position,
                                    const Rp3dVec4f* color, int type);


RP_3D_PLUGIN_INTERFACE_API_C
OBJ_ID rpEngineAddPointByXYZRGB(float x, float y, float z, float r, float g, float b, float a);
/*
 * @brief 创建任意个点云
 * @param position 点数组 每个点包含x,y,z
 * @param color  颜色数组 包含r,g,b,a每个通道值在0-1范围
 * @param return 点云id
 */
RP_3D_PLUGIN_INTERFACE_API_C
OBJ_ID rpEngineAddPoint(const Rp3dVec3f* position,
                        RP3D_LEN data_len,
                        const Rp3dVec4f* color);

/*
 * @brief 通过文件加载点云
 * @param file_path 点云文件路径
 * @param color  颜色数组 包含r,g,b,a每个通道值在0-1范围
 * @param return 点云id
 */
RP_3D_PLUGIN_INTERFACE_API_C
OBJ_ID rpEngineLoadPointCloud(
  const char* file_path,
  const Rp3dVec4f* color);

/*
 * @brief 创建多个单独像素点
 * @param position 点数组 每个点包含x,y,z
 * @param color  颜色数组 包含r,g,b,a每个通道值在0-1范围
 * @param return 错误码
 */
RP_3D_PLUGIN_INTERFACE_API_C
OBJ_ID rpEngineAddMultiPoint(const Rp3dVec3f* position,
                             RP3D_LEN data_len,
                             const Rp3dVec4f* color);
/*
 * @brief 创建多个单独点
 * @param position 点数组 每个点包含x,y,z
 * @param type   类型 0 像素点 1 球型
 * @param return 错误码
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineAddMultiPointByType(const Rp3dVec3f* position,
                                RP3D_LEN data_len,
                                const Rp3dVec4f* color, int type);

/*
 * @brief 创建线
 * @param startPos 起点点坐标数组 包含x,y,z
 * @param endPos   终点点坐标数组 包含x,y,z
 * @param color  颜色,包含r,g,b每个通道值在0-1.0范围
 * @param return 线id
 */
RP_3D_PLUGIN_INTERFACE_API_C
OBJ_ID rpEngineAddSingleLine(
  const Rp3dVec3f* start_pos,
  const Rp3dVec3f* end_pos,
  const Rp3dVec4f* color);

/*
 * @brief 创建非闭合线段
 * @param point    点坐标数组 包含x,y,z
 * @param data_len 数组长度
 * @param color    颜色,包含r,g,b每个通道值在0-1.0范围
 * @param return   线id
 */
RP_3D_PLUGIN_INTERFACE_API_C
OBJ_ID rpEngineAddLine(
  const Rp3dVec3f* points,
  RP3D_LEN data_len,
  const Rp3dVec4f* color);
/*
 * @brief 创建闭合的线段，首尾相连
 * @param point    点坐标数组 包含x,y,z
 * @param data_len 数组长度
 * @param color    颜色,包含r,g,b每个通道值在0-1.0范围
 * @param return   线id
 */
RP_3D_PLUGIN_INTERFACE_API_C
OBJ_ID rpEngineAddPolyline(
  const Rp3dVec3f* points,
  RP3D_LEN data_len,
  const Rp3dVec4f* color);

/*
 * @brief 更新线
 * @param id     线id
 * @param points 点集
 * @param len    点个数
 * @param return  错误码
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineUpdateLine(OBJ_ID id, Rp3dVec3f* points, RP3D_LEN data_len);

/*
 * @brief 创建三角形
 * @param p1,p2,p3 三角形顶点坐标数组 包含x,y,z
 * @param color 颜色,包含r,g,b每个通道值在0-1.0范围
 * @param return 三角形id
 */
RP_3D_PLUGIN_INTERFACE_API_C
OBJ_ID rpEngineAddSingleTriangle(
  const Rp3dVec3f* p1,
  const Rp3dVec3f* p2,
  const Rp3dVec3f* p3,
  const Rp3dVec4f* color);

/*
 * @brief 创建三角形
 * @param point 三角形顶点坐标数组 每三个点构成一个三角形 包含x,y,z
 * @param data_len 数组长度，要为3的倍数
 * @param color 颜色,包含r,g,b每个通道值在0-1.0范围
 * @param return 三角形id
 */
RP_3D_PLUGIN_INTERFACE_API_C
OBJ_ID rpEngineAddTriangle(
  const Rp3dVec3f* point,
  RP3D_LEN data_len,
  const Rp3dVec4f* color);

/*
 * @brief 创建平面
 * @param center 平面中心点坐标数组 包含x,y,z
 * @param length 平面长
 * @param width  平面宽
 * @param texture_path  贴图路径
 * @param normal 法向量
 * @param color  颜色,包含r,g,b每个通道值在0-1.0范围
 * @param return 平面id
 */
RP_3D_PLUGIN_INTERFACE_API_C
OBJ_ID rpEngineAddSurfaceWithNormal(
  const Rp3dVec3f* center,
  float length,
  float width,
  const char* texture_path,
  const Rp3dVec3f* normal,
  const Rp3dVec4f* color);


/*
 * @brief 创建平面
 * @param center 平面中心点坐标数组 包含x,y,z
 * @param length 平面长
 * @param width  平面宽
 * @param texture_path  贴图路径
 * @param normal 法向量
 * @param axisX  屏幕的x轴
 * @param color  颜色,包含r,g,b每个通道值在0-1.0范围
 * @param return 平面id
 */
RP_3D_PLUGIN_INTERFACE_API_C
OBJ_ID rpEngineAddSurfaceWithNormalAndAxis(
  const Rp3dVec3f* center,
  float length,
  float width,
  const char* texture_path,
  const Rp3dVec3f* normal,
  const Rp3dVec3f* axis_X,
  const Rp3dVec4f* color);

/*
 * @brief 创建立方体
 * @param center 立方体中心点坐标数组 包含x,y,z
 * @param length  长
 * @param width   宽
 * @param height  高
 * @param color   颜色 数组 包含r,g,b每个通道值在0-1范围
 * @param return 立方体id
 */
RP_3D_PLUGIN_INTERFACE_API_C
OBJ_ID rpEngineAddCube(
  const Rp3dVec3f* center,
  float length,
  float width,
  float height,
  const Rp3dVec4f* color);

/*
 * @brief 创建立方体
 * @param x,y,z 立方体中心点坐标数组 包含x,y,z
 * @param length  长
 * @param width   宽
 * @param height  高
 * @param color   颜色数组 包含r,g,b每个通道值在0-1范围
 * @param return 立方体id
 */
RP_3D_PLUGIN_INTERFACE_API_C
OBJ_ID rpEngineAddCubeXYZ(
  float x,
  float y,
  float z,
  float length,
  float width,
  float height,
  const Rp3dVec4f* color);

/*
 * @brief 创建球
 * @param center 球心点坐标数组 包含x,y,z
 * @param r      球半径
 * @param color  颜色数组 包含r,g,b每个通道值在0-1范围
 * @param return 球id
 */
RP_3D_PLUGIN_INTERFACE_API_C
OBJ_ID rpEngineAddSphere(
  const Rp3dVec3f* center,
  const float r,
  const Rp3dVec4f* color);

/*
 * @brief 创建圆
 * @param center 圆心点坐标数组 包含x,y,z
 * @param r      半径
 * @param sector_count 圆由多少个三角形组成
 * @param normal_vector 法向数组 包含x,y,z
 * @param color  颜色数组 包含r,g,b每个通道值在0-1范围
 * @param return id
 */
RP_3D_PLUGIN_INTERFACE_API_C
OBJ_ID rpEngineAddCircleWithNormal(
  const Rp3dVec3f* center,
  const float r,
  const int sector_count,
  const Rp3dVec3f* normal_vector,
  const Rp3dVec4f* color);

/*
 * @brief 创建圆环
 * @param center 圆心点坐标数组 包含x,y,z
 * @param r      半径
 * @param sector_count 圆由多少个三角形组成
 * @param normal_vector 法向数组 包含x,y,z
 * @param color  颜色数组 包含r,g,b每个通道值在0-1范围
 * @param return id
 */
RP_3D_PLUGIN_INTERFACE_API_C
OBJ_ID rpEngineAddRingWithNormal(
  const Rp3dVec3f* center,
  const float r,
  const int sector_count,
  const Rp3dVec3f* normal_vector,
  const Rp3dVec4f* color);

/*
 * @brief 创建扇面
 * @param center 圆心点坐标数组 包含x,y,z
 * @param r      半径
 * @param sector_count 扇面由多少个三角形组成
 * @param sector_angle 扫过的角度（弧度）
 * @param normal_vector 法向数组 包含x,y,z
 * @param color  颜色数组 包含r,g,b每个通道值在0-1范围
 * @param return id
 */
RP_3D_PLUGIN_INTERFACE_API_C
OBJ_ID rpEngineAddSectorWithNormal(
  const Rp3dVec3f* center,
  const float r,
  const int sector_count,
  const float sector_angle,
  const Rp3dVec3f* normal_vector,
  const Rp3dVec4f* color
);

/*
 * @brief 创建圆弧
 * @param pose 局部坐标系（包含移动：origin 和旋转 x_axis, y_axis）
 * @param r   半径
 * @param angle 圆弧对应的弧度制角度
 * @param sector_count 圆弧由多少个三角形组成
 * @param color  颜色数组 包含r,g,b每个通道值在0-1范围
 * @param return id
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineAddArcWithPose(
  const Rp3dPosef* pose,
  const float r,
  const float angle,
  const int sector_count,
  const Rp3dVec4f* color);


/*
 * @brief 创建圆锥
 * @param center 圆心点坐标数组 包含x,y,z
 * @param r      半径
 * @param sector_count 圆由多少个三角形组成
 * @param height 圆锥高度
 * @param normal_vector 法向数组 包含x,y,z
 * @param color  颜色数组 包含r,g,b每个通道值在0-1范围
 * @param return id
 */
RP_3D_PLUGIN_INTERFACE_API_C
OBJ_ID rpEngineAddConeWithNormal(
  const Rp3dVec3f* center,
  const float r,
  const int sector_count,
  const float height,
  const Rp3dVec3f* normal_vector,
  const Rp3dVec4f* color);

/*
 * @brief 创建圆柱
 * @param center 圆心点坐标数组 包含x,y,z
 * @param r      半径
 * @param sector_count 圆由多少个三角形组成
 * @param height 圆锥高度
 * @param color  颜色数组 包含r,g,b每个通道值在0-1范围
 * @param return id
 */
RP_3D_PLUGIN_INTERFACE_API_C
OBJ_ID rpEngineAddCylinder(
  const Rp3dVec3f* center,
  const float r,
  const int sector_count,
  const float height,
  const Rp3dVec4f* color);

/*
* @brief 创建箭头
* @param start 箭头起点
* @param end   箭头末端
* @param r     箭头柱体半径
* @param sector_count 圆由多少个三角形组成
* @param color  颜色
* @param return id
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineAddArrow(
  const Rp3dVec3f* start,
  const Rp3dVec3f* end,
  const float r,
  const int sector_count,
  const Rp3dVec4f* color
);
/*
 * @brief 创建模型
 * @param package_path  urdf文件中stl文件对应的package路径
 * @param urdf_path  urdf路径
 * @param type  模型类型 0:stl类型  1:obj类型  2:无
 * @param return 模型id
 */
RP_3D_PLUGIN_INTERFACE_API_C
OBJ_ID rpEngineAddModel(
  const char* package_path,
  const char* urdf_path,
  int type);

/*
 * @brief 添加stl模型文件
 * @param stlPath stl路径
 * @param return 成功为0
 */
RP_3D_PLUGIN_INTERFACE_API_C
OBJ_ID rpEngineAddStlFile(const char* stl_path,float scale);

RP_3D_PLUGIN_INTERFACE_API_C
OBJ_ID rpEngineAddStl(const char* stl_data, RP3D_LEN data_len);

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
RP_3D_PLUGIN_INTERFACE_API_C
OBJ_ID rpEngineAddNurbsCurve(const Rp3dVec3f* control_points, int control_points_len,
                             const float* weights, int weights_len, const float* knots, int knots_len, int degree,
                             const Rp3dVec4f* color);

/*
 * @brief 添加贝塞尔曲线
 * @param control_points     控制点数组
 * @param control_points_len 控制点数组长度
 * @param degrees            阶数
 * @param color              颜色
 * @param return 成功为0
 */
RP_3D_PLUGIN_INTERFACE_API_C
OBJ_ID rpEngineAddBezierCurve(const Rp3dVec3f* control_points,
                              int control_points_len, int degree, const Rp3dVec4f* color);

RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineGetObjectName(OBJ_ID obj_id, char* name);

/**
 * @brief 显示/隐藏物体名称
 * @param [in] id 物品ID
 * @param [in/out] visible 1：可见，0不可见
 * @return 0 成功 其他失败
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEnginSetObjectNameVisible(OBJ_ID id, int visible);
RP_3D_PLUGIN_INTERFACE_API_C
int rpEnginGetObjectNameVisible(OBJ_ID id, int* visible);

/**
 * @brief 删除某个ID
 * @param [in] obj_id 传-1 删除所有
 * @return 0 成功 其他失败
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineObjectDelete(OBJ_ID obj_id);

/**
 * @brief 删除所有item
 * @return 0 成功 其他失败
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineObjectDeleteAll();
/*
 * @brief 创建地平面网格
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
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineAddGrid(
  float width,
  float height,
  unsigned int row,
  unsigned int col,
  const Rp3dVec3f* origin,
  const Rp3dVec3f* normal,
  const Rp3dVec3f* aixs_X,
  const Rp3dVec4f* color,
  int showCoordinate);

/*
 * @brief 修改    平面网格
 * @param width   网格宽
 * @param height  网格长
 * @param row     网格行数
 * @param col     网格列数
 * @return 0 成功 other 失败
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetGridSize(
  OBJ_ID id,
  float width,
  float height,
  unsigned int row,
  unsigned int col);


/*
 * @brief 修改    地平面网格
 * @param width   网格宽
 * @param density 单格宽度
 * @return 0 成功 other 失败
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetHorizonGridSize(
  float width, float density);

/*
 * @brief 创建局部坐标系
 * @param origin  局部坐标系原点
 * @param axis_x  局部坐标系x轴
 * @param axis_y  局部坐标系y轴
 * @param scale   放大倍率
 * @param parent_id   父id -1表示无父亲
 * @return id 
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineAddCoordinate(
  const Rp3dVec3f* origin,
  const Rp3dVec3f* axis_x,
  const Rp3dVec3f* axis_y,
  const float scale,
  const int parent_id);

/*
 * @brief 加载mesh
 * @param pos_info 点信息 包含{x1,y1,z1,x2,y2,z2,}
 * @param data_len xyzabc为一组，表示有多少组
 * @param return id
 */
RP_3D_PLUGIN_INTERFACE_API_C
OBJ_ID rpEngineLoadMesh(const Rp3dVec3f* pos_info, RP3D_LEN data_len);


/*
 * @brief 创建mesh法线
 * @param pos_info 点信息 包含{x1,y1,z1,x2,y2,z2,}
 * @param data_len xyzabc为一组，表示有多少组
 * @param return id
 */
RP_3D_PLUGIN_INTERFACE_API_C
OBJ_ID rpEngineLoadMeshNormal(const Rp3dVec3f* pos_info, RP3D_LEN data_len,const Rp3dVec4f* color,float scale);

/*
 * @brief 加载mesh
 * @param pos_info 点信息 包含{x1,y1,z1,x2,y2,z2}
 * @param data_len xyzabc为一组，表示有多少组
 * @param index    点的拓扑
 * @param index_len 拓扑的长度
 * @param return id
 */
RP_3D_PLUGIN_INTERFACE_API_C
OBJ_ID rpEngineLoadMeshWithIndex(const Rp3dVec3f* pos_info, RP3D_LEN data_len,
                                 Rp3dVec3i* index, int index_len);

/*
 * @brief 加载mesh
 * @param pos 点位置数组信息 包含{x1,y1,z1,x2,y2,z2....}
 * @param normals 点法线信息 包含{a1,b1,c1,a2,b2,c2....},NULL则自己算法向
 * @param data_len xyz为一组，表示有多少组
 * @param return id
 */
RP_3D_PLUGIN_INTERFACE_API_C
OBJ_ID rpEngineLoadMeshWithNormal(const Rp3dVec3f* points, RP3D_LEN data_len,
                                  const Rp3dVec3f* normals);

/*
 * @brief 添加英文、阿拉伯字母2D文字
 * @param text_str 文字字符串
 * @param str_len  文字字符串长度
 * @param (screen_x, screen_y) 屏幕坐标
 * @param  size  文字大小
 * @param return id
 */
RP_3D_PLUGIN_INTERFACE_API_C
OBJ_ID rpEngineAddText(const char* text_str,
                       RP3D_LEN str_len, int screen_x, int screen_y, float size, Rp3dVec4f* color);

/*
 * @brief 添加中文2D文字
 * @param text_str 文字字符串
 * @param str_len  文字字符串长度
 * @param (screen_x, screen_y) 屏幕坐标
 * @param  size  文字大小
 * @param return id
 */
RP_3D_PLUGIN_INTERFACE_API_C
OBJ_ID rpEngineAddChinaText(const wchar_t* text_str,
  RP3D_LEN str_len, int screen_x, int screen_y, float size, Rp3dVec4f* color);

/*
 * @brief 更新2D文字位置
 * @param id       文字id
 * @param (screen_x, screen_y) 屏幕坐标
 * @param return 0为设置成功。其他为失败
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetTextPosition(OBJ_ID id, int screen_x, int screen_y);

/*
 * @brief 更新2D文字字符串
 * @param id       文字id
 * @param text_str 文字字符串
 * @param return 0为设置成功。其他为失败
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetTextString(OBJ_ID id, const char* text_str);

/*
 * @brief 更新2D文字大小
 * @param id       文字id
 * @param size     文字大小
 * @param return 0为设置成功。其他为失败
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetTextSize(OBJ_ID id, float size);


/**
 * @brief 设置点的大小
 * @param [in] id 物件的ID
 * @param [in] size 点的大小
 * @return 0 成功 其他失败
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetPointSize(OBJ_ID id, int size);

/**
 * @brief 设置线的粗细
 * @param [in] id 要设置的ID
 * @param [in] width 线的粗细
 * @return 0表示成功 其他失败
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetLineThickness(OBJ_ID id, int thickness);

/**
 * @brief 设置线的实虚
 * @param [in] id 要设置的ID
 * @param [in] isDotted 0 虚线 1 实线
 * @return 0表示成功 其他失败
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetLineDotted(OBJ_ID id, int dotted);
/*
* @brief 修改对象的颜色
* @param obj_id 对象id
* @param color  颜色数组 包含r,g,b 每个通道值在0-1.0范围
* @param return 成功 0 其他失败
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetObjectColor(
  OBJ_ID obj_id,
  const Rp3dVec4f* color);

/*
* @brief 修改多个对象的颜色
* @param obj_id 对象id
* @param color  颜色数组 包含r,g,b 每个通道值在0-1.0范围
* @param return 成功 0 其他失败
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetObjectsColor(
  int* obj_id,
  const Rp3dVec4f* color,
  int len);

/**
 * @brief 获取物体颜色
 * @param [in] obj_id 物件ID
 * @param [out] color 物体颜色
 * @return
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineGetObjectColor(
  OBJ_ID obj_id,
  Rp3dVec4f* color
);

/*
 * @brief 修改对象的颜色
 * @param obj_id 对象id
 * @param r,g,b  颜色每个通道值在0-1.0范围
 * @param return 成功 0 其他失败
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetObjectColorRGBA(
  OBJ_ID obj_id,
  float r,
  float g,
  float b,
  float a);

/*
* @brief 切换渲染方式
* @param mode 0:普通 1:深度 2:x光 3:玻璃
* @param return 0 成功 其他失败;
*/

RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetRenderMode(int mode);

/*
 * @brief 设置指定对象显示模式
 * @param obj_id 对象id
 * @param mode 1:线框模式 2:填充模式
 * @param return 成功为0 其他失败
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetObjectRenderMode(OBJ_ID obj_id, int mode);

/*
 * @brief 设置对象透明度
 * @param obj_id 对象id
 * @param transparent 透明度
 * @param return 成功为0
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetTransparency(OBJ_ID obj_id, float transparency);
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineGetTransparency(OBJ_ID obj_id, float* transparency);

/*
 * @brief 隐藏对象
 * @param obj_id 物件的ID
 * @param visible 是否显示 1:显示 0：隐藏
 * @param return 成功为0 其他失败
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetObjectVisible(OBJ_ID obj_id, int visible);
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineGetObjectVisible(OBJ_ID obj_id, int* visible);

/*
 * @brief 世界坐标系移动物体
 * @param obj_id 对象id
 * @param position 三个方向相对运动的变化量 包含x,y,z
 * @param return 成功为0 其他失败
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineMoveObject(OBJ_ID obj_id, const Rp3dVec3f* position);

RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineMoveObjectXYZ(OBJ_ID obj_id, float x, float y, float z);

/**
 * @brief 通过参考位置，移动到指定位置，需要参考点参与运算
 * @param [in] obj_id 对象id
 * @param [in] position 目标位置点相对的坐标位置 包含x,y,z
 * @return
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineMoveObjectRef(OBJ_ID obj_id, const Rp3dVec3f* position);

/**
 * @brief 设置物体的参考系
 * @param [in] obj_id 对象id
 * @param [in] ref_pose 参考系
 * @return
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetRefPose(OBJ_ID obj_id, const Rp3dPosef* ref_pose);

/**
 * @brief 获取物体的参考系
 * @param [in] obj_id 对象id
 * @param [in] ref_pose 参考系
 * @return
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineGetRefPose(OBJ_ID obj_id, Rp3dPosef* ref_pose);

/*
 * @brief 旋转物体到指定的位置
 * @param obj_id 对象id
 * @param axis 旋转轴数组 包含x,y,z
 * @param angle 旋转角度
 * @param return 成功为0 其他失败
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineRotateObject(OBJ_ID obj_id, const Rp3dVec3f* axis, float angle);

/*
 * @brief 旋转物体到指定的位置
 * @param obj_id 对象id
 * @param axis 旋转轴数组，相对于ref 包含x,y,z，
 * @param angle 旋转角度
 * @param return 成功为0 其他失败
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineRotateObjectRef(OBJ_ID obj_id, const Rp3dVec3f* axis, float angle);

/*
 * @brief 绕x轴旋转
 * @param obj_id 对象id
 * @param angle 旋转角度
 * @param return 成功为0
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineRotateObjectX(OBJ_ID obj_id, float angle);

/*
 * @brief 绕Y轴旋转
 * @param obj_id 对象id
 * @param angle 旋转角度
 * @param return 成功为0 其他失败
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineRotateObjectY(OBJ_ID obj_id, float angle);

/*
 * @brief 绕Z轴旋转
 * @param obj_id 对象id
 * @param angle 旋转角度
 * @param return 成功为0 其他失败
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineRotateObjectZ(OBJ_ID obj_id, float angle);

/*
 * @brief 缩放物体
 * @param obj_id 对象id
 * @param axis_scale 轴缩放比例数组 包含x,y,z
 * @param return 成功为0 其他失败
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineObjectScale(OBJ_ID obj_id, const Rp3dVec3f* axis_scale);

/*
 * @brief 获取当前被选中的物体
 * @param [out] selected_array 被选中物体的id数组
 * @param [in/out] selected_len 被选中的物体ID长度，0可用查询需要多长
 * @return
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineGetSelectedObjeId(OBJ_ID* selected_array, int* selected_len);

RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineGetSelectedObjId(OBJ_ID* selected_array, int* selected_len);

/*
 * @brief 设置相机位置
 * @param position 相机位置点数组 包含x,y,z
 */
RP_3D_PLUGIN_INTERFACE_API_C
void rpEngineSetCameraLocation(const Rp3dVec3f* position);

/*
 * @brief 获取相机位置
 * @param return 相机位置点数组 包含x,y,z
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineGetCameraLocation(Rp3dVec3f* position);

/*
 * @brief 设置相机目标位置
 * @param position 目标位置点数组 包含x,y,z
 */
RP_3D_PLUGIN_INTERFACE_API_C
void rpEngineSetCameraTarget(const Rp3dVec3f* position);

/*
 * @brief 获取相机目标位置
 * @param return 目标位置点数组 包含x,y,z
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineGetCameraTarget(Rp3dVec3f* position);
/*
 * @brief 设置相机视场角
 * @param zoom 视场角
 */
RP_3D_PLUGIN_INTERFACE_API_C
void rpEngineSetCameraZoom(float zoom);

/**
 * @brief 获取相机视场角
 * @param [out] zoom 视场角
 * @return
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineGetCameraZoom(float* zoom);

/**
 * @brief 通过矩阵设置相机的位置
 * @param [in] matrix 4x4的相机矩阵
 * @param [in] len 一般是固定的16
 * @return
 */
RP_3D_PLUGIN_INTERFACE_API_C
void rpEngineSetCameraMatrix(const float* matrix_4x4, int len);

/**
 * @brief 获取相机的矩阵
 * @param [out] matrix 相机矩阵
 * @param [in] len  一般是固定的16
 * @return
 */
RP_3D_PLUGIN_INTERFACE_API_C
void rpEngineGetCameraMatrix(float* matrix_4x4, int* len);

/*
 * @brief 设置相机上向量
 * @param up 上向量数组包含x,y,z
 */
RP_3D_PLUGIN_INTERFACE_API_C
void rpEngineSetCameraUp(const Rp3dVec3f* up);

/*
 * @brief 设置视图模式
 * @param camera_id 相机ID
 * @param type 视图类型 参见 RP3D_VIEW_TYPE
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetViewMode(int type);

RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineGetViewMode(int* type);

/**
 * @brief 通过变换矩阵设置位置
 * @param [in] obj_id 物体ID
 * @param [in] matrix4x4 4x4的矩阵
 * @return
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetObjectMatrix(OBJ_ID obj_id, const float* matrix_4x4);


/**
 * @brief 通过变换矩阵和变换类型设置位置
 * @param [in] obj_id 物体ID
 * @param [in] matrix4x4 4x4的矩阵
 * @param [in] type 变换类型，0为world transform，1为local transform, 2为reference transform
 * @return
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetObjectMatrixByType(OBJ_ID obj_id, const float* matrix_4x4, int type);

/**
 * @brief 获取物体的变换矩阵
 * @param [in] obj_id 物体ID
 * @param [out] matrix4x4 4x4的矩阵
 * @return
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineGetObjectMatrix(OBJ_ID obj_id,  float* matrix_4x4);

/**
 * @brief 通过变换矩阵设置位置
 * @param [in] obj_id 物体ID
 * @param [in] ref_matrix4x4 参考矩阵或者叫起始矩阵
 * @param [in] matrix4x4 4x4的矩阵
 * @return
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetObjectMatrixRef(OBJ_ID obj_id, const float* matrix_4x4);

/*
 * @brief 设置近平面
 * @param dis 近平面距离
 */
RP_3D_PLUGIN_INTERFACE_API_C
void rpEnginSetFar(float dis);

/*
 * @brief 设置远平面
 * @param dis 远平面距离
 */
RP_3D_PLUGIN_INTERFACE_API_C
void rpEnginSetNear(float dis);

/*
 * @brief 设置机械臂动画序列信息
 * @param info 动画序列json文本
 * @param interplation 插值倍数
 * @param rate 播放倍率
 */
RP_3D_PLUGIN_INTERFACE_API_C
void rpEngineSetAnimationInfo(const float* info, int interplation, int rate);

/*
 * @brief 设置机器人轴值，角度
 * @param robot_id 要设置的机器人ID
 * @param joints 每个轴的角度 如：{10, 20, 30, 40, 50, 60}
 * @param joint_len 轴数组的长度
 * @param return 成功为0
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetRobotJoint(OBJ_ID robot_id, const float* joints, int joint_len);

RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineResetRobotJoint(OBJ_ID robot_id, const float* joints, int joint_len);

/*
 * @brief 设置全部物体的最佳视场
 * @return
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineZoomExtents();

/*
 * @brief 设置选中物体的最佳视场
 * @return
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineZoomSelected();

/**
 * @brief 设置吸附的距离
 * @param [in] style 1：使用距离吸附，2：使用屏幕像素吸附
 * @param [in] distance 门限值
 * @return
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetSnapDistance(int style, float distance);

/**
 * @brief 设置场景背景色
 * @param color 背景色
 * @return
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetSceneBackgroundColor(Rp3dVec4f* color);

/**
 * @brief 获取场景当前选中的对象 id
 * @return 若当前对象不为空 返回其id ,否则返回错误码
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineGetCurrentItemId();

/**
 * @brief 获取场景当前选中的对象位置
 * @param id 物体id
 * @param pos 物体位置
 * @return 错误码
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineGetObjPosition(OBJ_ID id, Rp3dVec3f* pos);

/**
 * @brief 设置地平面网格显示或隐藏
 * @param visibility 1 显示 非1 隐藏
 * @return 错误码
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetHorizonGridVisibility(int visibility);

/**
 * @brief 获取地平面网格显示或隐藏
 * @param visibility 1 显示 非1 隐藏
 * @return 错误码
 */
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineGetHorizonGridVisibility(int* visibility);


/*
* @brief 设置物体当前是否是选中状态
* @param id  物体id
* @param return 0正确 其他未找到
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetObjectSelected(OBJ_ID id, int selected);

/*
* @brief 获取物体当前是否是选中状态
* @param id  物体id
* @param return 0正确 其他未找到
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineGetObjectSelected(OBJ_ID id, int* selected);
/*
* @brief 清空场景所有物体选中状态
* @param return 0正确
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineClearObjectSelected();

/*
* @brief 根据物体id互相绑定物体
* @param ids  id 数组
* @param id_len  id 数组长度
* @param return 0为成功，其他为错误
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineBindObjs(const OBJ_ID* ids, int ids_len, OBJ_ID base_id);

/*
* @brief 追加绑定
* @param id  
* @param base_id  id 主
* @param return 0为成功，其他为错误
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineAppendBindObj(const OBJ_ID id, OBJ_ID base_id);

/*
* @brief 从组中解除绑定
* @param id 
* @param base_id  id 主
* @param return 0为成功，其他为错误
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineRemoveBindObj(const OBJ_ID id, OBJ_ID base_id);

/*
* @brief 根据物体id互相解绑物体
* @param ids  id 数组
* @param id_len  id 数组长度
* @param return 0为成功，其他为错误
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineUnbindObjs(const OBJ_ID* ids, int ids_len);

/*
* @brief 根据主id互相解绑物体
* @param id  主id
* @param return 0为成功，其他为错误
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineUnbindObjsByBaseId(OBJ_ID base_id);

/*
* @brief 根据物体id获取物体类型
* @param  id 物体id
* @param  obj_type 获取到物体的类型
* @param return 0为成功，其他为错误
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineGetObjType(OBJ_ID id, int* obj_type);

/*
* @brief 根据物体id设置物体类型
* @param  id 物体id
* @param  obj_type 设置物体的类型
* @param return 0为成功，其他为错误
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetObjType(OBJ_ID id, int obj_type);


/*
* @brief 退出窗口程序
* @param return 0为成功，其他为错误
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineExit();


/*
* @brief 渲染循环使能
* @param  enable 1 开启 0 暂停
* @param return 0为成功，其他为错误
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineEnableRenderLoop(int enable);

/*
* @brief 点选回调函数
* @param  callback 回调函数指针
* @param return 0为成功，其他为错误
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEnginePointSelectCallBack(POINT_SELECT_CALLBACK callback, void* p);

/*
* @brief 鼠标释放回调函数
* @param  callback 回调函数指针
* @param return 0为成功，其他为错误
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineMouseButtonCallBack(MOUSE_BUTTON_CALLBACK callback, void* p);

/*
* @brief 旋转回调函数
* @param  callback 回调函数指针
* @param return 0为成功，其他为错误
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineRotateCallback(ROTATE_CALLBACK callback, void* p);

/*
* @brief 面捕捉回调函数
* @param  callback 回调函数指针
* @param return 0为成功，其他为错误
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSurfaceCaptureCallback(SURFACE_CAPTURE_CALLBACK callback, void* p);

/*
* @brief 框选回调函数
* @param  callback 回调函数指针
* @param return 0为成功，其他为错误
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineFrameSelectCallBack(FRAME_SELECT_CALLBACK callback, void* p);

/*
* @brief 设置打开测量工具类型
* @param  measure_type  打开的类型 0 长度 1 角度 2或其他是关闭测量工具
* @param return 0为成功，其他为错误
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetMeasureToolEnableType(int measure_type);


/*
* @brief 指定父亲ID
* @param  child_id
* @param  parent_id
* @param return 0为成功，其他为错误
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetParentId(OBJ_ID child_id, OBJ_ID parent_id);

/*
* @brief 获取父亲ID
* @param  child_id
* @param return 父id，-1表示无父对象
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineGetParentId(OBJ_ID child_id);
/*
* @brief 根据物体id获取物体数据
* @param id 物体id
* @param points 需要获取的数据，以点来表示
* @param point_count 需要获取数据的长度（点个数)
* @param return 当point_count为0时，函数返回数据长度，
*                当point_count不为0时，若返回为0，获取成功，其他为错误
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineGetObjectData(OBJ_ID id, Rp3dVec3f* points, int point_count);

/*
* @brief 开启吸附功能
* @param return 0为成功，其他为错误
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineEnableAdsord(int enable);

/*
* @brief 设置吸附距离
* @param return 0为成功，其他为错误
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetAdsordDistance(float distance);

/*
* @brief 开启鼠标点击创建自定义坐标系
* @param return 0为成功，其他为错误
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineEnableCreateCoordinateSys(int enable);

/*
* @brief 设置物体是否可以进行吸附
* @param id 物体id
* @param enable 1 可以进行吸附 0 不可以
* @param return 0为成功，其他为错误
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetAdsordable(OBJ_ID id, int enable);

/*
* @brief 设置可被吸附的吸附点/坐标系
* @param ids 吸附点/坐标系id
* @param len 吸附点/坐标系个数
* @param enable 1 可以被吸附 0 不可以
* @param return 0为成功，其他为错误
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetCoorCanbeAdsorded(OBJ_ID* ids, int len, int enable);

/*
* @brief 开启/关闭捕捉
* @param enable 0 关闭 1 开启
* @param return 0为成功，其他为错误
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineEnableSurfaceCapture(int enable);

/*
* @brief 设置是否可进行捕捉
* @param id 物体id
* @param enable 1 可以进行捕捉 0 不可以
* @param return 0为成功，其他为错误
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetSurfaceCaptureAble(OBJ_ID* ids, int len, int enable);

/*
* @brief 设置3D操作器显示模式
* @param mode 0 平移 1旋转 2缩放（暂时不支持保留）3 无（即不显示）
* @param return 0为成功，其他为错误
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSet3DOperatorMode(int mode);

/*
* @brief 控制物体是否渲染接口
* @param id 物体id
* @param enable 是否可渲染 0 不可以 1 可以
* @param return 0为成功，其他为错误
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetRenderable(OBJ_ID id,int enable);

/*
* @brief 控制全部物体是否渲染接口
* @param enable 是否可渲染 0 不可以 1 可以
* @param return 0为成功，其他为错误
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetAllRenderable(int enable);

/*
* @brief 设置刷新帧率
* @param rate 每秒多少帧
* @param return 0为成功，其他为错误
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetDrawFrameRate(int rate);

/*
* @brief 设置物体是否可以进行选中
* @param ids 物体对应的id数组
* @param len 物体个数
* @param able 1 可以被选中 0 不可以
* @param return 0为成功，其他为错误
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetObjectsSelectable(int* ids,int len,int able);

/*
* @brief 控制3D操作器显示
* @param visible 1显示，0隐藏
* @param return 0为成功，其他为错误
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSet3DOperatorVisible(int visible);

/*
* @brief 获取最新创建的id
* @param return max_id;
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineGetLastestId();

/*
* @brief 截图接口
* @param dir_path 图片保存的文件夹
* @param name  图片名称
* @param type  保存的图片类型 0:png,1:jpg,2:bmp
* @param return 0 成功 其他失败;
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineScreenShot(const char* dir_path,const char* name,int type);

/*
* @brief 更新数据接口 
* @param id 物体id
* @param data  点数据x,y,z,x,y,z
* @param len  数据长度 
* @param return 0 成功 其他失败; 为了效率采用float*类型啥
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineUpdateData(OBJ_ID id, const float* data,int len);

/*
* @brief 设置高亮颜色
* @param color  高亮颜色
* @param return 0 成功 其他失败; 为了效率采用float*类型
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetHighLightColor(const Rp3dVec3f* color);

/*
* @brief 设置Mesh捕捉特征点
* @param id  mesh编号
* @param points  点信息
* @param points  点个数
* @param return 0 成功 其他失败; 
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetMeshFeaturePoints(OBJ_ID id, Rp3dVec3f* points, int point_count);


/*
* @brief 开启和关闭点捕捉功能
* @param enable  1 打开 0 关闭
* @param return 0 成功 其他失败;
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetCapturePointEnable(int enable);

/*
* @brief 设置深度图参数
* @param d_far  远平面  -1: 表示不修改
* @param d_near  近平面 -1: 表示不修改
* @param return 0 成功 其他失败;
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetRenderDepthParameter(float d_far,float d_near);

/*
* @brief 设置xray图参数
* @param edgefalloff  边缘衰减 -1: 表示不修改
* @param intensity    强度 -1: 表示不修改
* @param ambient     漫反射强度 -1: 表示不修改
* @param return 0 成功 其他失败;
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetRenderXrayParameter(float edgefalloff, float intensity,float ambient);

/*
* @brief 设置显示类型
* @param type   0: 表示三角面 1：线框模式
* @param return 0 成功 其他失败;
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetDisplayType(int type);

/*
* @brief 添加包围盒
* @param return 0 成功 其他失败;
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineAddBoundingBox(OBJ_ID id);

/*
* @brief 设置3D视图是透视还是平行投影
* @param is_ortho 1 平行投影 0 透视投影
* @param return 0 成功 其他失败;
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSet3DViewOrthoDislay(int is_ortho);

/*
* @brief 添加命名
* @param id 物体 id
* @param text_str 名称
* @param str_len  名称长度
* @param size     文字大小
* @param color    颜色   
* @param return 0 成功 其他失败;
*/
RP_3D_PLUGIN_INTERFACE_API_C
int rpEngineSetObjName(OBJ_ID id, const wchar_t* text_str, RP3D_LEN str_len,float size, Rp3dVec4f* color);

#endif
