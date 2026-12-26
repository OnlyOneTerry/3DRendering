#include "rp_3d_plugin_interface.h"
#include "painterEngine/PainterScene.h"
#include "common/load_resource.h"
#include "common/ColorBatch.h"
#include "engine/RenderRuntime.h"
#include <thread>

#ifdef _MSC_VER
#include <direct.h>
#include "glfw/glfw3native.h"
#else
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#endif

void framebuffer_size_callback1(GLFWwindow* window, int width, int height);
void mouse_callback1(GLFWwindow* window, double x_pos, double y_pos);
void mouse_button_callback1(GLFWwindow* window, int button, int action, int modes);
void scroll_callback1(GLFWwindow* window, double x_offset, double y_offset);
void key_callback1(GLFWwindow* window, int key, int scan_code, int action, int mods);
void window_focus_callback1(GLFWwindow* window, int focused);
PainterScene* g_scene = nullptr;
int is_glfw_inited = 0;

#include "engine/PluginRuntimeLifecycle.inc"

static int impl_rpEngineUpdateWindowSize(RpWindHwnd parent_wnd)
{
  LOG_RPENGINE_INFO("CALL::rpEngineUpdateWindowSize()");

  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  GLFWwindow* window = g_scene->getWindow();

  if (!window)
  {
    LOG_RPENGINE_ERROR("rpEngineUpdateWindowSize(): window is null");
    return RP3D_FAILED;
  }
#ifdef _MSC_VER
  // 把OpenGL窗体变成hParentWnd的子窗体
  HWND hwnd_GLFW = glfwGetWin32Window(window);
  // 修改OpenGL窗体大小和父窗体一样，并移动到(0,0)
  RECT rc = { 0 };
  GetWindowRect((HWND)parent_wnd, &rc);
  MoveWindow(hwnd_GLFW, 0, 0, rc.right - rc.left, rc.bottom - rc.top, TRUE);

#else


#endif
  return 0;
}

static int impl_rpEngineSetWindowSize(int w, int h)
{
  LOG_RPENGINE_INFO("CALL::rpEngineUpdateWindowSize()");

  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

 return g_scene->setWindowSizeThread(w, h);

}

static int impl_rpEngineSetWindowPos(int x, int y)
{
  LOG_RPENGINE_INFO("CALL::rpEngineUpdateWindowSize()");

  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }
  return g_scene->setWindowPosThread(x, y);

}

int rpEngineGetVersion(char* version, int* len)
{
  LOG_RPENGINE_INFO("CALL::rpEngineGetVersion()");

  if (!version || !len)
  {
    LOG_RPENGINE_ERROR("parameter is null,attention to  allocate memory to param");
    return RP3D_FAILED;
  }

  char temp[9] = "v1.0.0.1"; //字符数+1（结束符）
  strncpy(version, temp, 9);
  *len = 9;
  return RP3D_NO_ERROR;
}

static int impl_rpEngineSetWindowVisible(int visibility)
{
  LOG_RPENGINE_INFO("CALL::rpEngineSetWindowVisible()");

  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  GLFWwindow* window = g_scene->getWindow();
  if (window)
  {
    visibility ? glfwShowWindow(window) : glfwHideWindow(window);
  }

  return RP3D_NO_ERROR;
}

static OBJ_ID impl_rpEngineAddSinglePoint(const Rp3dVec3f* position, const Rp3dVec4f* color)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineAddSinglePoint()");
  float position_0[3] = { 0.0f, 0.0f, 0.f };
  float color_0[4] = { 1.0f, 1.0f, 1.0f, 1.0f};
  float apha = 1.0f;

  if (position)
  {
    position_0[0] = position->x;
    position_0[1] = position->y;
    position_0[2] = position->z;
  }

  if (color)
  {
    color_0[0] = color->x;
    color_0[1] = color->y;
    color_0[2] = color->z;
    color_0[3] = color->a;
    apha = color->a;
  }

  int id = g_scene->addPointThread(position_0, color_0);
  return id;
}

static OBJ_ID impl_rpEngineAddSinglePointByType(const Rp3dVec3f* position,
                                    const Rp3dVec4f* color, int type)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineAddSinglePointByType()");
  int id = -1;

  switch (type)
  {
    case 0:
      id = rpEngineAddSinglePoint(position, color);
      break;

    case 1:
      id = rpEngineAddSphere(position, 0.05, color);
      rpEngineSetObjType(id, display_utils::ITEM_SPHERE_POINT);
      return id;
      break;

    default:
      break;
  }

  return id;
}


static OBJ_ID impl_rpEngineAddPointByXYZRGB(float x, float y, float z, float r, float g, float b, float a)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineAddPointByXYZRGB()");
  float position[3] = { x, y, z };
  float color[4] = { r, g, b, a };
  int id = g_scene->addPointThread(position, color);
  return id;
}

static OBJ_ID impl_rpEngineAddPoint(const Rp3dVec3f* position,
                        RP3D_LEN data_len,
                        const Rp3dVec4f* color)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineAddPoint()");

  if (!position)
  {
    std::cout << "position is invalid ,check out" << std::endl;
    return -1;
  }

  float apha = 1.0f;
  float color_0[4] = { 1.0f, 1.0f, 1.0f, 1.0f };

  if (color)
  {
    color_0[0] = color->x;
    color_0[1] = color->y;
    color_0[2] = color->z;
    color_0[3] = color->a;
    apha = color->a;
  }

  float* pos = new float[3 * data_len];
  int count = 0;

  for (int i = 0; i < data_len; i++)
  {
    pos[count] = position[i].x;
    pos[count + 1] = position[i].y;
    pos[count + 2] = position[i].z;
    count += 3;
  }

  int id = g_scene->addPointsThread(pos, data_len * 3, color_0);
  delete[] pos;
  return id;
}

void stringSplit(const std::string& str, const std::string& splits, std::vector<std::string>& res)
{
  if (str == "")
  {
    return;
  }

  //在字符串末尾也加入分隔符，方便截取最后一段
  std::string strs = str + splits;
  size_t pos = strs.find(splits);
  int step = splits.size();

  // 若找不到内容则字符串搜索函数返回 npos
  while (pos != strs.npos)
  {
    std::string temp = strs.substr(0, pos);
    res.push_back(temp);
    //去掉已分割的字符串,在剩下的字符串中进行分割
    strs = strs.substr(pos + step, strs.size());
    pos = strs.find(splits);
  }
}

static OBJ_ID impl_rpEngineLoadPointCloud(
  const char* file_path,
  const Rp3dVec4f* color)
{
  std::ifstream readFile;
  readFile.open(file_path, std::ios::in);

  //获取行数
  int line = 0;

  if (readFile.is_open())
  {
    char c;

    while (readFile.get(c))
    {
      if (c == '\n')
      {
        line++;
      }
    }

    std::cout << "文件打开成功！总共有 ：" << line << " 行" << std::endl;
  }

  readFile.close();

  if (line < 1)
  {
    LOG_RPENGINE_INFO("file is empty");
    return RP3D_INTERFACE_DATA_INVALID;
  }

  std::string str;
  Rp3dVec3f* points = new Rp3dVec3f[line];
  //读取
  readFile.open(file_path, std::ios::in);

  if (readFile.is_open())
  {
    Rp3dVec3f* points = new Rp3dVec3f[line];
    int index = 0;

    while (getline(readFile, str))
    {
      std::vector<std::string> res;
      stringSplit(str, " ", res);
      if (res.size() != 3)continue;
      Rp3dVec3f tempPoint;
      tempPoint.x = stof(res.at(0));
      tempPoint.y = stof(res.at(1));
      tempPoint.z = stof(res.at(2));
      points[index] = tempPoint;
      index++;
    }

    int id = rpEngineAddPoint(points, index, color);
    delete[] points;
    return id;
  }
  else
  {
    std::cout << "文件打开失败！" << std::endl;
  }

  readFile.close();
  return RP3D_FAILED;
}

static OBJ_ID impl_rpEngineAddMultiPoint(const Rp3dVec3f* position,
                             RP3D_LEN data_len,
                             const Rp3dVec4f* color)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineAddMultiPoint()");
  return rpEngineAddMultiPointByType(position, data_len, color, 0);
}

static int impl_rpEngineAddMultiPointByType(const Rp3dVec3f* position,
                                RP3D_LEN data_len,
                                const Rp3dVec4f* color, int type)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineAddMultiPointByType()");

  if (!position)
  {
    std::cout << "position is invalid ,check out" << std::endl;
    return -1;
  }

  float apha = 1.0f;
  float color_0[4] = { 1.0f, 1.0f, 1.0f, 1.0f };

  if (color)
  {
    color_0[0] = color->x;
    color_0[1] = color->y;
    color_0[2] = color->z;
    color_0[3] = color->a;
    apha = color->a;
  }

  float* pos = new float[3 * data_len];
  int count = 0;

  for (int i = 0; i < data_len; i++)
  {
    pos[count] = position[i].x;
    pos[count + 1] = position[i].y;
    pos[count + 2] = position[i].z;
    count += 3;
  }

  int id = -1;

  switch (type)
  {
    case 0:
      for (int i = 0; i < data_len; i++)
      {
        float center[3] = { position[i].x, position[i].y, position[i].z };
        id = g_scene->addPointThread(center, color_0);
      }

      break;

    case 1:
      for (int i = 0; i < data_len; i++)
      {
        float center[3] = { position[i].x, position[i].y, position[i].z};
        id = g_scene->addSphereThread(center, 0.05, color_0);
        g_scene->setObjectType(id, display_utils::ITEM_SPHERE_POINT);
      }

      break;

    default:
      break;
  }

  delete[] pos;
  return RP3D_NO_ERROR;
}


static int impl_rpEngineSetPointSize(OBJ_ID id, int size)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineSetPointSize()");
  return g_scene->setPointSize(id, size);
}

static OBJ_ID impl_rpEngineAddSingleLine(const Rp3dVec3f* start_pos, const Rp3dVec3f* end_pos,
                             const Rp3dVec4f* color)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineAddSingleLine()");
  float start_pos0[3] = { 0.0f, 0.0f, 0.0f };
  float end_pos0[3] = { 0.0f, 0.0f, 0.0f };

  if (start_pos)
  {
    start_pos0[0] = start_pos->x;
    start_pos0[1] = start_pos->y;
    start_pos0[2] = start_pos->z;
  }
  else
  {
    std::cout << "start pos is null" << std::endl;
    return -1;
  }

  if (end_pos)
  {
    end_pos0[0] = end_pos->x;
    end_pos0[1] = end_pos->y;
    end_pos0[2] = end_pos->z;
  }
  else
  {
    std::cout << "end pos is null" << std::endl;
    return -1;
  }

  float color0[4] = { 0.0f, 0.0f, 0.0f, 1.0f };

  if (color)
  {
    color0[0] = color->x;
    color0[1] = color->y;
    color0[2] = color->z;
    color0[3] = color->a;
  }

  int id = g_scene->addLineThread(start_pos0, end_pos0, color0, 1.0f);
  return id;
}

static OBJ_ID impl_rpEngineAddLine(
  const Rp3dVec3f* points,
  RP3D_LEN data_len,
  const Rp3dVec4f* color)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineAddLine()");

  if (!points)
  {
    std::cout << "position is invalid ,check out" << std::endl;
    return RP3D_INTERFACE_DATA_INVALID;
  }

  float color_0[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
  float apha = 1.0f;

  if (color)
  {
    color_0[0] = color->x;
    color_0[1] = color->y;
    color_0[2] = color->z;
    color_0[3] = color->a;
    apha = color->a;
  }

  float* pos = new float[3 * data_len];
  int count = 0;

  for (int i = 0; i < data_len; i++)
  {
    pos[count] = points[i].x;
    pos[count + 1] = points[i].y;
    pos[count + 2] = points[i].z;
    count += 3;
  }

  int id = g_scene->addPolylineThread(pos, data_len * 3, color_0, false, 1.0f);
  delete[] pos;
  return id;
}


static OBJ_ID impl_rpEngineAddPolyline(
  const Rp3dVec3f* points,
  RP3D_LEN data_len,
  const Rp3dVec4f* color)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineAddPolyline()");

  if (!points)
  {
    std::cout << "position is invalid ,check out" << std::endl;
    return RP3D_INTERFACE_DATA_INVALID;
  }

  float color_0[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
  float apha = 1.0f;

  if (color)
  {
    color_0[0] = color->x;
    color_0[1] = color->y;
    color_0[2] = color->z;
    color_0[3] = color->a;
    apha = color->a;
  }

  float* pos = new float[3 * data_len];
  int count = 0;

  for (int i = 0; i < data_len; i++)
  {
    pos[count] = points[i].x;
    pos[count + 1] = points[i].y;
    pos[count + 2] = points[i].z;
    count += 3;
  }

  int id = g_scene->addPolylineThread(pos, data_len * 3, color_0, true, 1.0f);
  delete[] pos;
  return id;
}

static int impl_rpEngineUpdateLine(OBJ_ID id, Rp3dVec3f* points, RP3D_LEN data_len)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineUpdateLine()");

  float* pos = new float[3 * data_len];
  int count = 0;

  for (int i = 0; i < data_len; i++)
  {
    pos[count] = points[i].x;
    pos[count + 1] = points[i].y;
    pos[count + 2] = points[i].z;
    count += 3;
  }
  int res = g_scene->updateLineThread(id,pos,data_len*3);
  delete[] pos;
  return res;
}

static OBJ_ID impl_rpEngineAddSingleTriangle(const Rp3dVec3f* p1, const Rp3dVec3f* p2, const Rp3dVec3f* p3,
                                 const Rp3dVec4f* color)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineAddSingleTriangle()");

  if (!p1 || !p2 || !p3)
  {
    std::cout << "the inputed value is invalid ,check out" << std::endl;
  }

  float p_10[3] = { p1->x, p1->y, p1->z };
  float p_20[3] = { p2->x, p2->y, p2->z };
  float p_30[3] = { p3->x, p3->y, p3->z };

  float color_0[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
  float apha = 1.0f;

  if (color)
  {
    color_0[0] = color->x;
    color_0[1] = color->y;
    color_0[2] = color->z;
    color_0[3] = color->a;
    apha = color->a;
  }

  int id = g_scene->addTriangleThread(p_10, p_20, p_30, color_0);

  return id;
}

static OBJ_ID impl_rpEngineAddTriangle(
  const Rp3dVec3f* points,
  RP3D_LEN data_len,
  const Rp3dVec4f* color)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  if (!points)
  {
    return RP3D_INTERFACE_DATA_INVALID;
  }

  float* p_11 = new float[3 * data_len];
  int count_11 = 0;

  for (int i = 0; i < data_len; i++)
  {
    p_11[count_11] = points[i].x;
    p_11[count_11 + 1] = points[i].y;
    p_11[count_11 + 2] = points[i].z;
    count_11 += 3;
  }

  float color_0[4] = { 1.0f, 1.0f, 1.0f, 1.0f };

  if (color)
  {
    color_0[0] = color->x;
    color_0[1] = color->y;
    color_0[2] = color->z;
    color_0[3] = color->a;
  }

  int id = g_scene->addTriangleThread(p_11, data_len, color_0);

  delete[] p_11;
  return id;
}

static OBJ_ID impl_rpEngineAddSurfaceWithNormalAndAxis(
  const Rp3dVec3f* center,
  float length,
  float width,
  const char* texture_path,
  const Rp3dVec3f* normal,
  const Rp3dVec3f* axis_X,
  const Rp3dVec4f* color)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineAddSurfaceWithNormalAndAxis()");
  float center_0[3] = { 0.0f, 0.0f, 0.0f };

  if (center)
  {
    center_0[0] = center->x;
    center_0[1] = center->y;
    center_0[2] = center->z;
  }

  float normal_0[3] = { 0.0f, 1.0f, 0.0f };

  if (normal)
  {
    normal_0[0] = normal->x;
    normal_0[1] = normal->y;
    normal_0[2] = normal->z;
  }

  float axis_0[3] = { 0.0f, 1.0f, 0.0f };

  if (axis_X)
  {
    axis_0[0] = axis_X->x;
    axis_0[1] = axis_X->y;
    axis_0[2] = axis_X->z;
  }


  float color_0[4] = { 0.0f, 0.0f, 0.0f,1.0f };

  if (color)
  {
    color_0[0] = color->x;
    color_0[1] = color->y;
    color_0[2] = color->z;
    color_0[3] = color->a;
  }

  int id = g_scene->addPlaneWithNormalAndAixsThread(center_0, length, width, texture_path, normal_0, axis_0,
           color_0);
  return id;
}


static OBJ_ID impl_rpEngineAddSurfaceWithNormal(
  const Rp3dVec3f* center,
  float length,
  float width,
  const char* texture_path,
  const Rp3dVec3f* normal,
  const Rp3dVec4f* color)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineAddSurfaceWithNormal()");
  float center_0[3] = { 0.0f, 0.0f, 0.0f };

  if (center)
  {
    center_0[0] = center->x;
    center_0[1] = center->y;
    center_0[2] = center->z;
  }

  float normal_0[3] = { 0.0f, 1.0f, 0.0f };

  if (normal)
  {
    normal_0[0] = normal->x;
    normal_0[1] = normal->y;
    normal_0[2] = normal->z;
  }

  float color_0[4] = { 0.0f, 0.0f, 0.0f ,1.0f};

  if (color)
  {
    color_0[0] = color->x;
    color_0[1] = color->y;
    color_0[2] = color->z;
    color_0[3] = color->a;
  }

  int id = g_scene->addPlaneWithNormalThread(center_0, length, width, texture_path, normal_0, color_0);
  return id;
}

static OBJ_ID impl_rpEngineAddCube(const Rp3dVec3f* center, float length, float width, float height,
                       const Rp3dVec4f* color)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineAddCube()");
  float center_0[3] = { 0.0f, 0.0f, 0.0f };

  if (center)
  {
    center_0[0] = center->x;
    center_0[1] = center->y;
    center_0[2] = center->z;
  }

  float color_0[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
  float apha = 1.0f;

  if (color)
  {
    color_0[0] = color->x;
    color_0[1] = color->y;
    color_0[2] = color->z;
    color_0[3] = color->z;
    apha = color->a;
  }

  int id = g_scene->addCubeThread(center_0, length, width, height, color_0);
  return id;
}


static OBJ_ID impl_rpEngineAddCubeXYZ(float x, float y, float z,
                          float length,
                          float width,
                          float height,
                          const Rp3dVec4f* color)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineAddCubeXYZ()");
  float color_0[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
  float apha = 1.0f;

  if (color)
  {
    color_0[0] = color->x;
    color_0[1] = color->y;
    color_0[2] = color->z;
    color_0[3] = color->a;
    apha = color->a;
  }

  float center_0[3] = { x, y, z };
  int id = g_scene->addCubeThread(center_0, length, width, height, color_0);
  return id;
}

static OBJ_ID impl_rpEngineAddSphere(
  const Rp3dVec3f* center,
  const float r,
  const Rp3dVec4f* color)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineAddSphere()");
  float color_0[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
  float apha = 1.0f;

  if (color)
  {
    color_0[0] = color->x;
    color_0[1] = color->y;
    color_0[2] = color->z;
    color_0[3] = color->a;
    apha = color->a;
  }

  float center_0[3] = { 0.0f, 0.0f, 0.0f };

  if (center)
  {
    center_0[0] = center->x;
    center_0[1] = center->y;
    center_0[2] = center->z;
  }

  int id = g_scene->addSphereThread(center_0, r, color_0);
  return id;
}


static OBJ_ID impl_rpEngineAddCircleWithNormal(
  const Rp3dVec3f* center,
  const float r,
  const int sector_count,
  const Rp3dVec3f* normal_vector,
  const Rp3dVec4f* color)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineAddCircleWithNormal()");
  float center_0[3] = { 0.0f, 0.0f, 0.0f };

  if (center)
  {
    center_0[0] = center->x;
    center_0[1] = center->y;
    center_0[2] = center->z;
  }

  float normal_0[3] = { 0.0f, 1.0f, 0.0f };

  if (normal_vector)
  {
    normal_0[0] = normal_vector->x;
    normal_0[1] = normal_vector->y;
    normal_0[2] = normal_vector->z;
  }

  float color_0[4] = { 0.0f, 1.0f, 0.0f, 1.0f };

  if (color)
  {
    color_0[0] = color->x;
    color_0[1] = color->y;
    color_0[2] = color->z;
    color_0[3] = color->a;
  }

  int id = g_scene->addCircleWithNormalThread(center_0, r, sector_count, normal_0, color_0);
  return id;
}

static OBJ_ID impl_rpEngineAddRingWithNormal(
  const Rp3dVec3f* center,
  const float r,
  const int sector_count,
  const Rp3dVec3f* normal_vector,
  const Rp3dVec4f* color)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineAddCircleWithNormal()");
  float center_0[3] = { 0.0f, 0.0f, 0.0f };

  if (center)
  {
    center_0[0] = center->x;
    center_0[1] = center->y;
    center_0[2] = center->z;
  }

  float normal_0[3] = { 0.0f, 1.0f, 0.0f };

  if (normal_vector)
  {
    normal_0[0] = normal_vector->x;
    normal_0[1] = normal_vector->y;
    normal_0[2] = normal_vector->z;
  }

  float color_0[4] = { 0.0f, 1.0f, 0.0f, 1.0f };

  if (color)
  {
    color_0[0] = color->x;
    color_0[1] = color->y;
    color_0[2] = color->z;
    color_0[3] = color->a;
  }

  int id = g_scene->addRingWithNormalThread(center_0, r, sector_count, normal_0, color_0);
  return id;
}

static OBJ_ID impl_rpEngineAddSectorWithNormal(
  const Rp3dVec3f* center,
  const float r,
  const int sector_count,
  const float sector_angle,
  const Rp3dVec3f* normal_vector,
  const Rp3dVec4f* color
)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineAddCircleWithNormal()");
  float center_0[3] = { 0.0f, 0.0f, 0.0f };

  if (center)
  {
    center_0[0] = center->x;
    center_0[1] = center->y;
    center_0[2] = center->z;
  }

  float normal_0[3] = { 0.0f, 1.0f, 0.0f };

  if (normal_vector)
  {
    normal_0[0] = normal_vector->x;
    normal_0[1] = normal_vector->y;
    normal_0[2] = normal_vector->z;
  }

  float color_0[4] = { 0.0f, 1.0f, 0.0f, 1.0f };

  if (color)
  {
    color_0[0] = color->x;
    color_0[1] = color->y;
    color_0[2] = color->z;
    color_0[3] = color->a;
  }

  int id = g_scene->addSectorWithNormalThread(center_0, r, sector_count,sector_angle, normal_0, color_0);
  return id;
}

static int impl_rpEngineAddArcWithPose(
  const Rp3dPosef* pose,
  const float r,
  const float angle,
  const int sector_count,
  const Rp3dVec4f* color)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineAddArcWithPose()");

  if (!pose)
  {
    std::cout << "pos is nullptr" << std::endl;
    return RP3D_INTERFACE_DATA_INVALID;
  }

  if (!color)
  {
    return RP3D_INTERFACE_DATA_INVALID;
  }
  else
  {
    float color0[4] = { color->x, color->y, color->z, color->a };

    auto alpha = color->a;
    int id = g_scene->addArcWithPoseThread(pose, r, angle, sector_count, color0);

    return id;
  }
}

static OBJ_ID impl_rpEngineAddConeWithNormal(
  const Rp3dVec3f* center,
  const float r,
  const int sector_count,
  const float height,
  const Rp3dVec3f* normal_vector,
  const Rp3dVec4f* color)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineAddConeWithNormal()");
  float center_0[3] = { 0.0f, 0.0f, 0.0f };

  if (center)
  {
    center_0[0] = center->x;
    center_0[1] = center->y;
    center_0[2] = center->z;
  }

  float normal_0[3] = { 0.0f, 1.0f, 0.0f };

  if (normal_vector)
  {
    normal_0[0] = normal_vector->x;
    normal_0[1] = normal_vector->y;
    normal_0[2] = normal_vector->z;
  }

  float color_0[4] = { 0.0f, 1.0f, 0.0f, 1.0f };

  if (color)
  {
    color_0[0] = color->x;
    color_0[1] = color->y;
    color_0[2] = color->z;
    color_0[3] = color->a;
  }

  int id = g_scene->addConeWithNormalThread(center_0, r, sector_count, height, normal_0, color_0);
  return id;
}

static OBJ_ID impl_rpEngineAddCylinder(
  const Rp3dVec3f* center,
  const float r,
  const int sector_count,
  const float height,
  const Rp3dVec4f* color)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineAddCylinder()");
  float center_0[3] = { 0.0f, 0.0f, 0.0f };

  if (center)
  {
    center_0[0] = center->x;
    center_0[1] = center->y;
    center_0[2] = center->z;
  }

  float color_0[4] = { 0.0f, 1.0f, 0.0f, 1.0f };

  if (color)
  {
    color_0[0] = color->x;
    color_0[1] = color->y;
    color_0[2] = color->z;
    color_0[3] = color->a;
  }

  int id = g_scene->addCylinderThread(center_0, r, sector_count, height, color_0);
  return id;
}

static int impl_rpEngineAddArrow(
  const Rp3dVec3f* start,
  const Rp3dVec3f* end,
  const float r,
  const int sector_count,
  const Rp3dVec4f* color
)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineAddArrow()");
  float start_0[3] = { 0.0f, 0.0f, 0.0f };
  float end_0[3] = { 0.0f, 0.0f, 0.0f };
  if (!start || !end||(start == end))
  {
    LOG_RPENGINE_ERROR("input parameter is invalid , check it out");
    return RP3D_INTERFACE_DATA_INVALID;
  }

  start_0[0] = start->x;
  start_0[1] = start->y;
  start_0[2] = start->z;

  end_0[0] = end->x;
  end_0[1] = end->y;
  end_0[2] = end->z;

  float color_0[4] = { 0.0f, 1.0f, 0.0f, 1.0f };

  if (color)
  {
    color_0[0] = color->x;
    color_0[1] = color->y;
    color_0[2] = color->z;
    color_0[3] = color->a;
  }

  int id = g_scene->addArrowThread(start_0,end_0,r, sector_count, color_0);
  return id;
}

static OBJ_ID impl_rpEngineAddModel(
  const char* package_path,
  const char* urdf_path,
  int type)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineAddModel()");
  return g_scene->addModel(package_path, urdf_path, (display_utils::ModelType)type);
}

static OBJ_ID impl_rpEngineAddStlFile(const char* stl_path, float scale)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineAddStlFile()");
  return g_scene->addStlThread(stl_path, scale);
}

static OBJ_ID impl_rpEngineAddStl(const char* stl_data, RP3D_LEN data_len)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  return RP3D_INTERFACE_NOT_IMPL;
}

static OBJ_ID impl_rpEngineAddNurbsCurve(const Rp3dVec3f* control_points, int control_points_len,
                             const float* weights, int weights_len, const float* knots, int knots_len, int degree,
                             const Rp3dVec4f* color)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  if (!color)
  {
    std::cout << "color is nullptr!" << std::endl;
    return RP3D_INTERFACE_DATA_INVALID;
  }

  if (!control_points)
  {
    std::cout << "control_points is nullptr!" << std::endl;
    return RP3D_INTERFACE_DATA_INVALID;
  }

  if (!weights)
  {
    std::cout << "weights is nullptr!" << std::endl;
    return RP3D_INTERFACE_DATA_INVALID;
  }

  if (!knots)
  {
    std::cout << "knots is nullptr!" << std::endl;
    return RP3D_INTERFACE_DATA_INVALID;
  }

  int n = control_points_len - 1;
  int m = knots_len - 1;

  if (control_points_len < degree + 1)
  {
    std::cout << "control_points_len < degrees + 1!" << std::endl;
    return RP3D_FAILED;
  }

  if (m != n + degree + 1)
  {
    std::cout << "Formula m != n + degrees + 1  is not satisfied" << std::endl;
    return RP3D_FAILED;
  }

  return g_scene->addNurbsCurveThread(control_points, control_points_len, weights,
                                      weights_len, knots, knots_len, degree, color);
}

static OBJ_ID impl_rpEngineAddBezierCurve(const Rp3dVec3f* control_points,
                              int control_points_len, int degree, const Rp3dVec4f* color)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  if (!control_points)
  {
    std::cout << "control_points is nullptr!" << std::endl;
    return RP3D_INTERFACE_DATA_INVALID;
  }

  if (!color)
  {
    std::cout << "color is nullptr!" << std::endl;
    return RP3D_INTERFACE_DATA_INVALID;
  }

  if (control_points_len != degree + 1)
  {
    std::cout << "control_points_len  is not equal to degree+1" << std::endl;
    return RP3D_FAILED;
  }

  return g_scene->addBezierThread(control_points, control_points_len, degree, color);
}

static int impl_rpEngineGetObjectName(OBJ_ID obj_id, char* name)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineGetObjectName()");
  return g_scene->getObjectName(obj_id, name);
}

int rpEnginSetObjectNameVisible(OBJ_ID id, int visible)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEnginSetObjectNameVisible()");
  return g_scene->setObjectVisible(id, visible);
}

int rpEnginGetObjectNameVisible(OBJ_ID id, int* visible)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  return RP3D_INTERFACE_NOT_IMPL;
}

static int impl_rpEngineObjectDelete(OBJ_ID obj_id)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO_FMT("CALL::rpEngineObjectDelete(),id :%d", obj_id);
  std::vector<int> ids = {obj_id};
  g_scene->deleteObjBoundingBox(ids);
  g_scene->deleteObjTag(ids);
  return  g_scene->deleteObjThread(obj_id);
}

static int impl_rpEngineObjectDeleteAll()
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineObjectDeleteAll()");
  return g_scene->deleteObjThread(-1);
}

static int impl_rpEngineAddGrid(
  float width,
  float height,
  unsigned int row,
  unsigned int col,
  const Rp3dVec3f* origin,
  const Rp3dVec3f* normal,
  const Rp3dVec3f* aixsX,
  const Rp3dVec4f* color,
  int show_coordinate)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineAddGrid()");
  float origin_0[3] = { 0.0f, 0.0f, 0.0f };

  if (origin)
  {
    origin_0[0] = origin->x;
    origin_0[1] = origin->y;
    origin_0[2] = origin->z;
  }

  float color_0[4] = { 0.0f, 1.0f, 0.0f,1.0f };

  if (color)
  {
    color_0[0] = color->x;
    color_0[1] = color->y;
    color_0[2] = color->z;
    color_0[3] = color->a;
  }

  float normal_0[3] = { 0.0f, 1.0f, 0.0f };

  if (normal)
  {
    normal_0[0] = normal->x;
    normal_0[1] = normal->y;
    normal_0[2] = normal->z;
  }

  float aixs_X_0[3] = { 1.0f, 0.0f, 0.0f };

  if (aixsX)
  {
    aixs_X_0[0] = aixsX->x;
    aixs_X_0[1] = aixsX->y;
    aixs_X_0[2] = aixsX->z;
  }
  
  return g_scene->addGrid(width, height, row, col, origin_0, normal_0, aixs_X_0, color_0,
                                show_coordinate);
}

static int impl_rpEngineSetGridSize(
  OBJ_ID id,
  float width,
  float height,
  unsigned int row,
  unsigned int col)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineSetGridSize()");
  return g_scene->setGridSizeThread(id, width, height, row, col);
}


static int impl_rpEngineSetHorizonGridSize(
  float width, float density)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineSetHorizonGridSize()");

  if (density <= 0)density = 1;
  if (width < 5 * density) width = 5 * density;
  int num = width / density;
  return g_scene->setHorizonGridSizeThread(num, density);
}
static int impl_rpEngineAddCoordinate(
  const Rp3dVec3f* origin,
  const Rp3dVec3f* axis_x,
  const Rp3dVec3f* axis_y,
  const float scale,
  const int parent_id)
{
  LOG_RPENGINE_INFO("CALL::rpEngineAddCoordinate()");

  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  if (!origin || !axis_x || !axis_y)
  {
    LOG_RPENGINE_ERROR("parameter inputed is invalid");
    return RP3D_FAILED;
  }

  float orgin_0[3]  = { origin->x, origin->y, origin->z };
  float axis_x_0[3] = { axis_x->x, axis_x->y, axis_x->z };
  float axis_y_0[3] = { axis_y->x, axis_y->y, axis_y->z };
  return g_scene->addLocalCoordinate(orgin_0, axis_x_0, axis_y_0, scale, true, parent_id);
}



static int impl_rpEngineSetLineThickness(OBJ_ID id, int width)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineSetLineThickness()");
  int result = g_scene->setLineWidth(id, width);
  return result;
}
static int impl_rpEngineSetLineDotted(OBJ_ID id, int dotted)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineSetLineDotted()");
  int result = g_scene->setLineDotted(id, (bool)dotted);
  return result;
}

static int impl_rpEngineSetObjectColor(OBJ_ID obj_id, const Rp3dVec4f* color)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineSetObjectColor()");
  float color_0[4] = { 0.0f, 1.0f, 0.0f, 1.0f };

  if (color)
  {
    color_0[0] = color->x;
    color_0[1] = color->y;
    color_0[2] = color->z;
    color_0[3] = color->a;
  }

  int res = g_scene->setObjectColor(obj_id, color_0[0], color_0[1], color_0[2], color_0[3]);
  return res;
}

static int impl_rpEngineSetObjectsColor(
  int* obj_id,
  const Rp3dVec4f* color,
  int len)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineSetObjectsColor()");
  auto batch = copyColorBatch(obj_id, color, len);
  if (!batch) return RP3D_INTERFACE_DATA_INVALID;
  return g_scene->setObjectsColorThread(std::move(batch->ids), std::move(batch->colors));
}


static int impl_rpEngineGetObjectColor(OBJ_ID obj_id, Rp3dVec4f* color)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }
  if (!color) return RP3D_INTERFACE_DATA_INVALID;

  LOG_RPENGINE_INFO("CALL::rpEngineGetObjectColor()");
  float clr[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
  int res = g_scene->getObjectColor(obj_id, clr);

  if (res == RP3D_NO_ERROR)
  {
    color->x = clr[0];
    color->y = clr[1];
    color->z = clr[2];
    color->a = clr[3];
  }

  // 将场景查询结果返回给调用方，成功时返回 RP3D_NO_ERROR。
  return res;
}

static int impl_rpEngineSetObjectColorRGBA(
  int obj_id,
  float r,
  float g,
  float b,
  float a)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineSetObjectColorRGBA()");
  int id = g_scene->setObjectColor(obj_id, r, g, b, a);
  return id;
}

static int impl_rpEngineSetRenderMode(int mode)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineSetRobotJoint()");
  g_scene->setRenderMode(mode);
  return RP3D_NO_ERROR;
}

static int impl_rpEngineSetRobotJoint(OBJ_ID robot_id, const float* joints, int joint_len)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineSetRobotJoint()");
  return g_scene->setRobotJoint(robot_id, joints, joint_len);
}

static int impl_rpEngineResetRobotJoint(OBJ_ID robot_id, const float* joints, int joint_len)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  return RP3D_INTERFACE_NOT_IMPL;
}

static int impl_rpEngineSetObjectVisible(OBJ_ID obj_id, int visible)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineSetObjectVisible()");
  return g_scene->setObjectVisible(obj_id, visible);
}

static int impl_rpEngineGetObjectVisible(OBJ_ID obj_id, int* visible)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineGetObjectVisible()");
  int res = g_scene->getItemVisibility(obj_id);

  if (res == RP3D_OBJECT_NOT_FOUND)
  {
    return RP3D_OBJECT_NOT_FOUND;
  }
  else
  {
    *visible = res;
    return RP3D_NO_ERROR;
  }
}

static OBJ_ID impl_rpEngineLoadMesh(const Rp3dVec3f* pos_info, RP3D_LEN data_len)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineLoadMesh()");

  if (!pos_info)
  {
    return RP3D_INTERFACE_DATA_INVALID;
  }


  float* p_11 = new float[3 * data_len];
  int count_11 = 0;

  for (int i = 0; i < data_len; i++)
  {
    p_11[count_11] = pos_info[i].x;
    p_11[count_11 + 1] = pos_info[i].y;
    p_11[count_11 + 2] = pos_info[i].z;
    count_11 += 3;
  }

  float color_0[4] = { 1.0f, 1.0f, 1.0f, 1.0f};

  Rp3dVec4f color = { 0.0f, 0.0f, 1.0f, 1.0f };

  color_0[0] = color.x;
  color_0[1] = color.y;
  color_0[2] = color.z;
  color_0[3] = color.a;

  int id = g_scene->addTriangleThread(p_11, data_len, color_0);
  delete[] p_11;
  return id;
}

static OBJ_ID impl_rpEngineLoadMeshNormal(const Rp3dVec3f* pos_info, RP3D_LEN data_len, const Rp3dVec4f* color, float scale)
{
   if (!g_scene)
   {
     LOG_RPENGINE_ERROR("g_scene is null");
     return RP3D_FAILED;
   }

   LOG_RPENGINE_INFO("CALL::rpEngineLoadMesh()");

   if (!pos_info)
   {
     return RP3D_INTERFACE_DATA_INVALID;
   }


   float* p_11 = new float[3 * data_len];
   int count_11 = 0;

   for (int i = 0; i < data_len; i++)
   {
     p_11[count_11] = pos_info[i].x;
     p_11[count_11 + 1] = pos_info[i].y;
     p_11[count_11 + 2] = pos_info[i].z;
     count_11 += 3;
   }

   float color_0[4] = { 1.0f, 1.0f, 1.0f, 1.0f };

   color_0[0] = color->x;
   color_0[1] = color->y;
   color_0[2] = color->z;
   color_0[3] = color->a;

   int id = g_scene->addTriangleFaceNormalThread(p_11, data_len, color_0,scale);
   delete[] p_11;
   return id;
}

static OBJ_ID impl_rpEngineLoadMeshWithIndex(const Rp3dVec3f* pos_info, RP3D_LEN data_len,
                                 Rp3dVec3i* index, int index_len)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineLoadMeshWithIndex()");

  if ((!pos_info) || (!index) || index_len < 1)
  {
    return RP3D_INTERFACE_DATA_INVALID;
  }

  Rp3dVec3f* points = new Rp3dVec3f[index_len * 3];
  int count = 0;

  for (int i = 0; i < index_len; i++)
  {
    points[count] = pos_info[index[i].x];
    points[count + 1] = pos_info[index[i].y];
    points[count + 2] = pos_info[index[i].z];
    count += 3;
  }

  Rp3dVec4f color = { 1.0f, 1.0f, 1.0f, 1.0f };
  int id = rpEngineAddTriangle(points, count, &color);
  delete[] points;
  return id;
}

/*
 * @brief 加载mesh
 * @param pos 点位置数组信息 包含{x1,y1,z1,x2,y2,z2....}顺序三个点组成一个三角形
 * @param normals 点法线信息 包含{a1,b1,c1,a2,b2,c2....}
 * @param data_len xyz为一组，表示有多少组
 * @param return 物件ID
 */
static OBJ_ID impl_rpEngineLoadMeshWithNormal(const Rp3dVec3f* points, RP3D_LEN data_len,
                                  const Rp3dVec3f* normals)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineLoadMeshWithNormal()");

  if ((!points) || (!normals))
  {
    std::cout << "the inputed value is invalid ,please check it out " << std::endl;
    return RP3D_INTERFACE_DATA_INVALID;
  }

  float* p_11 = new float[3 * data_len];
  int count_11 = 0;

  for (int i = 0; i < data_len; i++)
  {
    p_11[count_11] = points[i].x;
    p_11[count_11 + 1] = points[i].y;
    p_11[count_11 + 2] = points[i].z;
    count_11 += 3;
  }

  float* normal_1 = new float[3 * data_len];
  int count_12 = 0;

  for (int i = 0; i < data_len; i++)
  {
    normal_1[count_12] = normals[i].x;
    normal_1[count_12 + 1] = normals[i].y;
    normal_1[count_12 + 2] = normals[i].z;
    count_12 += 3;
  }

  Rp3dVec4f color = { 1.0f, 1.0f, 1.0f, 1.0f };
  float color_0[4] = { 1.0f, 1.0f, 1.0f, 1.0f };

  color_0[0] = color.x;
  color_0[1] = color.y;
  color_0[2] = color.z;
  color_0[3] = color.a;

  int id = g_scene->addTriangleWithNormalThread(p_11, data_len, color_0, normal_1);

  delete[] p_11;
  delete[] normal_1;
  return id;
}

static OBJ_ID impl_rpEngineAddText(const char* text_str,
                       RP3D_LEN str_len, int screen_x, int screen_y, float size, Rp3dVec4f* color)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineAddText()");

  if (!text_str)
  {
    std::cout << "text is nullptr" << std::endl;
    return RP3D_INTERFACE_DATA_INVALID;
  }

  if (!color)
  {
    std::cout << "color is nullptr" << std::endl;
    return RP3D_INTERFACE_DATA_INVALID;
  }

  float color_array[4] = {color->x, color->y, color->z, color->a};

  return g_scene->addTextThread(text_str, str_len, screen_x, screen_y, size, color_array);
}

static OBJ_ID impl_rpEngineAddChinaText(const wchar_t* text_str, RP3D_LEN str_len, int screen_x, int screen_y, float size, Rp3dVec4f* color)
{

   if (!g_scene)
   {
     LOG_RPENGINE_ERROR("g_scene is null");
     return RP3D_FAILED;
   }

   LOG_RPENGINE_INFO("CALL::rpEngineAddText()");

   if (!text_str)
   {
     std::cout << "text is nullptr" << std::endl;
     return RP3D_INTERFACE_DATA_INVALID;
   }

   if (!color)
   {
     std::cout << "color is nullptr" << std::endl;
     return RP3D_INTERFACE_DATA_INVALID;
   }

   float color_array[4] = { color->x, color->y, color->z, color->a };

   return g_scene->addChinaTextThread(text_str, str_len, screen_x, screen_y, size, color_array);
}

static int impl_rpEngineSetTextPosition(OBJ_ID id, int screen_x, int screen_y)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineSetTextPosition()");
  return g_scene->setTextPosition(id, screen_x, screen_y);
}

static int impl_rpEngineSetTextString(OBJ_ID id, const char* text_str)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineSetTextString()");

  if (!text_str)
  {
    std::cout << "text is nullptr" << std::endl;
    return RP3D_INTERFACE_DATA_INVALID;
  }

  return g_scene->setTextString(id, text_str);
}

static int impl_rpEngineSetTextSize(OBJ_ID id, float size)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineSetTextSize()");
  return g_scene->setTextSize(id, size);
}

static int impl_rpEngineMoveObject(OBJ_ID obj_id, const Rp3dVec3f* position)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineMoveObject()");

  if (!position)
  {
    std::cout << "position is nullptr" << std::endl;
    return RP3D_INTERFACE_DATA_INVALID;
  }

  float pos[3] { position->x, position->y, position->z };
  g_scene->set3DOperatorVisible(false);
  return g_scene->moveObject(obj_id, pos);
}

static int impl_rpEngineMoveObjectRef(OBJ_ID obj_id, const Rp3dVec3f* position)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineMoveObjectRef()");
  g_scene->set3DOperatorVisible(false);
  return g_scene->moveObjectRef(obj_id, position);
}


static int impl_rpEngineMoveObjectXYZ(OBJ_ID obj_id, float x, float y, float z)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineMoveObjectXYZ()");
  g_scene->set3DOperatorVisible(false);
  return g_scene->moveObjectXYZ(obj_id, x, y, z);
}

static int impl_rpEngineSetRefPose(OBJ_ID obj_id, const Rp3dPosef* ref_pose)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineSetRefPose()");

  if (!ref_pose)
  {
    std::cout << "the inputed value is invalid ,check it out" << std::endl;
    return RP3D_INTERFACE_DATA_INVALID;
  }

  return g_scene->setRefPose(obj_id, ref_pose);
}

static int impl_rpEngineGetRefPose(OBJ_ID obj_id, Rp3dPosef* ref_pose)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineGetRefPose()");
  return g_scene->getRefPose(obj_id, ref_pose);
}


static int impl_rpEngineRotateObject(OBJ_ID obj_id, const Rp3dVec3f* axis, float angle)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineRotateObject()");
  g_scene->set3DOperatorVisible(false);
  float axis_0[3] = { 1.0f, 0.0f, 0.0f };

  if (axis)
  {
    axis_0[0] = axis->x;
    axis_0[1] = axis->y;
    axis_0[2] = axis->z;
  }

  return g_scene->rotateObject(obj_id, axis_0, angle, true);
}

static int impl_rpEngineRotateObjectRef(OBJ_ID obj_id, const Rp3dVec3f* axis, float angle)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineRotateObjectRef()");
  float axis0[3] = { 0.0f, 0.0f, 0.0f };

  if (axis)
  {
    axis0[0] = axis->x;
    axis0[1] = axis->y;
    axis0[2] = axis->z;
  }

  g_scene->set3DOperatorVisible(false);
  return g_scene->rotateObjectRef(obj_id, axis0, angle);
}

static int impl_rpEngineRotateObjectX(OBJ_ID obj_id, float angle)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineRotateObjectX()");
  g_scene->set3DOperatorVisible(false);
  float axis[3] = {1.0f, 0.0f, 0.0f};
  return g_scene->rotateObject(obj_id, axis, angle, false);
}
static int impl_rpEngineRotateObjectY(OBJ_ID obj_id, float angle)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineRotateObjectY()");
  g_scene->set3DOperatorVisible(false);
  float axis[3] = { 0.0f, 1.0f, 0.0f };
  return g_scene->rotateObject(obj_id, axis, angle, false);
}
static int impl_rpEngineRotateObjectZ(OBJ_ID obj_id, float angle)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineRotateObjectZ()");
  g_scene->set3DOperatorVisible(false);
  float axis[3] = { 0.0f, 0.0f, 1.0f };
  return g_scene->rotateObject(obj_id, axis, angle, false);
}

static int impl_rpEngineObjectScale(OBJ_ID obj_id, const Rp3dVec3f* axis)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineObjectScale()");

  if (!axis)
  {
    std::cout << "axis is nullptr!" << std::endl;
    return RP3D_INTERFACE_DATA_INVALID;
  }

  g_scene->set3DOperatorVisible(false);
  float ax[3] { axis->x, axis->y, axis->z };
  return g_scene->scaleObject(obj_id, ax);
}


void rpEgineSetDisplayMode(int mode)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
  }
}

static int impl_rpEngineSetObjectRenderMode(OBJ_ID obj_id, int mode)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineSetObjectRenderMode()");
  return g_scene->setObjDisplayMode(obj_id, (display_utils::DisplayMode)mode);
}

static int impl_rpEngineSetTransparency(OBJ_ID obj_id, float transparency)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineSetTransparency()");
  return g_scene->setTransparencyThread(obj_id, transparency);
}

static int impl_rpEngineGetTransparency(OBJ_ID obj_id, float* transparency)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineGetTransparency()");
  return g_scene->getTransparency(obj_id, transparency);
}

static int impl_rpEngineGetSelectedObjId(OBJ_ID* selected_array, int* selected_len)
{
  if (!selected_len || *selected_len < 0) return RP3D_INTERFACE_DATA_INVALID;
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  if (0 == *selected_len)
  {
    return g_scene->getSelectedObjectsNum();
  }

  if (!selected_array)
  {
    std::cout << " the array is empty,check it out and to allocate space accroding to need" <<
              std::endl;
    return RP3D_FAILED;
  }

  std::set<int> selectedIds = g_scene->getSelectObjects();
  std::set<int>::iterator iter = selectedIds.begin();
  int index = 0;

  for (; iter != selectedIds.end(); iter++)
  {
    if (index >= *selected_len)
    {
      break;
    }

    selected_array[index] = *iter;
    index++;
  }

  return RP3D_NO_ERROR;
}

static void impl_rpEngineSetCameraLocation(const Rp3dVec3f* position)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
  }

  if (!position)
  {
    std::cout << "position pointer is nullptr" << std::endl;
    return;
  }

  float pos[3] = { 0.0f, 2.0f, 10.0f };

  if (position)
  {
    pos[0] = position->x;
    pos[1] = position->y;
    pos[2] = position->z;
  }

  g_scene->setCameraPosition(pos);
}

static int impl_rpEngineGetCameraLocation(Rp3dVec3f* position)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  if (!position)
  {
    std::cout << "position pointer is nullptr" << std::endl;
    return RP3D_INTERFACE_DATA_INVALID;
  }

  float pos[3] = { 0.0f, 2.0f, 10.0f };
  g_scene->getCameraPosition(pos);
  position->x = pos[0];
  position->y = pos[1];
  position->z = pos[2];
  return RP3D_NO_ERROR;
}

static void impl_rpEngineSetCameraTarget(const Rp3dVec3f* position)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
  }

  if (!position)
  {
    std::cout << "position pointer is nullptr" << std::endl;
    return;
  }

  g_scene->setCameraTarget((float*)position);
}

static int impl_rpEngineGetCameraTarget(Rp3dVec3f* position)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  if (!position)
  {
    std::cout << "position pointer is nullptr" << std::endl;
    return RP3D_INTERFACE_DATA_INVALID;
  }

  float pos[3] = { 0.0f, 0.0f, 0.0f };
  g_scene->getCameraTarget(pos);
  position->x = pos[0];
  position->y = pos[1];
  position->z = pos[2];
  return RP3D_NO_ERROR;
}

static void impl_rpEngineSetCameraZoom(float zoom)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
  }

  g_scene->setCameraZoom(zoom);
}

static int impl_rpEngineGetCameraZoom(float* zoom)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  g_scene->getCameraZoom(zoom);
  return RP3D_NO_ERROR;
}

static void impl_rpEngineSetCameraMatrix(const float* matrix_4x4, int len)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
  }

  if (!matrix_4x4)
  {
    std::cout << "matrix_4x4 pointer is nullptr" << std::endl;
    return;
  }

  g_scene->setCameraPositionMatrix(matrix_4x4, len);
}

static void impl_rpEngineGetCameraMatrix(float* matrix_4x4, int* len)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
  }

  if (!matrix_4x4)
  {
    std::cout << "matrix_4x4 pointer is nullptr" << std::endl;
    return;
  }

  g_scene->getCameraPositionMatrix(matrix_4x4, len);
}

static void impl_rpEngineSetCameraUp(const Rp3dVec3f* up)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
  }

  if (!up)
  {
    std::cout << "up is nullptr" << std::endl;
    return;
  }

  float u[3] { up->x, up->y, up->z };
  g_scene->setCameraUp(u);
}

static int impl_rpEngineSetViewMode(int type)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineSetViewMode()");
  g_scene->setViewType(type);
  return RP3D_NO_ERROR;
}

static int impl_rpEngineGetViewMode(int* type)
{
  return RP3D_INTERFACE_NOT_IMPL;
}

void rpEnginSetFar(float dis)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
  }

  LOG_RPENGINE_INFO("CALL::rpEnginSetFar()");
  g_scene->setFar(dis);
}

void rpEnginSetNear(float dis)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
  }

  LOG_RPENGINE_INFO("CALL::rpEnginSetNear()");
  g_scene->setNear(dis);
}

static void impl_rpEngineSetAnimationInfo(const float* info, int interplation, int rate)
{

}

static int impl_rpEngineSetObjectMatrix(OBJ_ID obj_id, const float* matrix_4x4)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineSetObjectMatrix()");
  g_scene->set3DOperatorVisible(false);
  return g_scene->transformObject(obj_id, matrix_4x4);
}

static int impl_rpEngineSetObjectMatrixByType(OBJ_ID obj_id, const float* matrix_4x4, int type)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineSetObjectMatrixByType()");
  g_scene->set3DOperatorVisible(false);
  return g_scene->transformObjectByType(obj_id, matrix_4x4, (TRANSFORM_TYPE)type);
}

static int impl_rpEngineGetObjectMatrix(OBJ_ID obj_id,  float* matrix_4x4)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineGetObjectMatrix()");
  return g_scene->getTranformMatrix(obj_id, matrix_4x4);
}

static int impl_rpEngineSetObjectMatrixRef(OBJ_ID obj_id, const float* matrix_4x4)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineSetObjectMatrixRef()");
  g_scene->set3DOperatorVisible(false);
  return g_scene->transformObjectRef(obj_id, matrix_4x4);
}


void framebuffer_size_callback1(GLFWwindow* window, int width, int height)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
  }

  g_scene->framebuffer_size_callback(window, width, height);
}

void mouse_callback1(GLFWwindow* window, double x_pos, double y_pos)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
  }

  g_scene->mouse_callback(window, x_pos, y_pos);
}

void mouse_button_callback1(GLFWwindow* window, int button, int action, int modes)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
  }

  g_scene->mouse_button_callback(window, button, action, modes);
}

void scroll_callback1(GLFWwindow* window, double x_offset, double y_offset)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
  }

  g_scene->scroll_callback(window, x_offset, y_offset);
}

void key_callback1(GLFWwindow* window, int key, int scan_code, int action, int mods)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
  }

  g_scene->key_callback(window, key, scan_code, action, mods);
}

void window_focus_callback1(GLFWwindow* window, int focused)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
  }

  g_scene->window_focus_callback(window, focused);
}


static int impl_rpEngineZoomExtents()
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  g_scene->zoomExtentsThread();
  return RP3D_NO_ERROR;
}

static int impl_rpEngineZoomSelected()
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  g_scene->changeZoom(1);
  return RP3D_NO_ERROR;
}

static int impl_rpEngineSetSnapDistance(int style, float distance)
{
  return RP3D_INTERFACE_NOT_IMPL;
}

static int impl_rpEngineSetSceneBackgroundColor(Rp3dVec4f* color)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  g_scene->setBackgourndColor(color->x, color->y, color->z, color->a);
  return RP3D_NO_ERROR;
}


static int impl_rpEngineGetCurrentItemId()
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  return  g_scene->getCurrentItemId();
}

static int impl_rpEngineGetObjPosition(OBJ_ID id, Rp3dVec3f* pos)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  float position[3] = { 0.0, 0.0, 0.0 };
  int result = g_scene->getItemPosition(id, position);
  pos->x = position[0];
  pos->y = position[1];
  pos->z = position[2];
  return result;
}


static int impl_rpEngineSetHorizonGridVisibility(int visibility)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineSetHorizonGridVisibility()");

  if (1 == visibility)
  {
    g_scene->setHorizonGridVisible(true);
  }
  else
  {
    g_scene->setHorizonGridVisible(false);
  }

  return RP3D_NO_ERROR;
}

static int impl_rpEngineGetHorizonGridVisibility(int* visibility)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineGetHorizonGridVisibility()");
  bool result = g_scene->getHorizonGridVisibility();

  result ? *visibility = 1 : *visibility = 0;

  return RP3D_NO_ERROR;
}

static int impl_rpEngineSetObjectSelected(OBJ_ID id, int selected)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineSetObjectSelected()");
  return g_scene->setSelected(id, selected);
}

static int impl_rpEngineGetObjectSelected(OBJ_ID id, int* selected)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineGetObjectSelected()");
  int select = 0;
  int result = g_scene->getSelected(id, &select);

  if (result == RP3D_NO_ERROR)
  {
    *selected = select;
    return RP3D_NO_ERROR;
  }
  else
  {
    return RP3D_OBJECT_NOT_FOUND;
  }
}

static int impl_rpEngineClearObjectSelected()
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineClearObjectSelected()");
  g_scene->clearSelected();
  return RP3D_NO_ERROR;
}

static int impl_rpEngineBindObjs(const OBJ_ID* ids, int ids_len, OBJ_ID base_id)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  for (int i = 0; i < ids_len - 1; i++)
  {
    for (int j = i + 1; j < ids_len; j++)
    {
      // if (!g_scene->bindObjThread(ids[i], ids[j],base_id))
      if (!g_scene->bindObj(ids[i], ids[j], base_id))
      {
        return RP3D_FAILED;
      }
    }
  }

  return RP3D_NO_ERROR;
}

static int impl_rpEngineAppendBindObj(const OBJ_ID id, OBJ_ID base_id)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineUnbindObjs()");

  return g_scene->appendBindObj(id, base_id);
}

static int impl_rpEngineRemoveBindObj(const OBJ_ID id, OBJ_ID base_id)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineUnbindObjs()");

  return g_scene->romoveBindObj(id, base_id);
}

static int impl_rpEngineUnbindObjs(const OBJ_ID* ids, int ids_len)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineUnbindObjs()");

  for (int i = 0; i < ids_len - 1; i++)
  {
    for (int j = i + 1; j < ids_len; j++)
    {
      if (!g_scene->unbindObj(ids[i], ids[j]))
      {
        return RP3D_FAILED;
      }
    }
  }

  return RP3D_NO_ERROR;
}

static int impl_rpEngineUnbindObjsByBaseId(OBJ_ID base_id)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineUnbindObjsByBaseId()");

  return g_scene->unBindObjByBaseId(base_id);
}

static int impl_rpEngineGetObjType(OBJ_ID id, int* obj_type)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  if (!g_scene->getObjectType(id, (display_utils::ItemType*)obj_type))
  {
    return  RP3D_FAILED;
  }

  return RP3D_NO_ERROR;
}

static int impl_rpEngineSetObjType(OBJ_ID id, int obj_type)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  if (!g_scene->setObjectType(id, (display_utils::ItemType)obj_type))
  {
    return  RP3D_FAILED;
  }

  return RP3D_NO_ERROR;
}

static int impl_rpEngineEnableRenderLoop(int enable)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineEnableRenderLoop()");
  g_scene->enableRenderLoop((bool)enable);
  return RP3D_NO_ERROR;
}


static int impl_rpEnginePointSelectCallBack(POINT_SELECT_CALLBACK callback, void* p)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  g_scene->pointSelectCallFun(&callback, p);
  return RP3D_NO_ERROR;
}

static int impl_rpEngineFrameSelectCallBack(FRAME_SELECT_CALLBACK callback, void* p)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  g_scene->frameSelectCallFun(&callback, p);
  return RP3D_NO_ERROR;
}

static int impl_rpEngineMouseButtonCallBack(MOUSE_BUTTON_CALLBACK callback, void* p)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  g_scene->mouseButtonCallFun(&callback, p);
  return RP3D_NO_ERROR;
}

static int impl_rpEngineRotateCallback(ROTATE_CALLBACK callback, void* p)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  g_scene->rotateCallFun(&callback, p);
  return RP3D_NO_ERROR;
}

static int impl_rpEngineSurfaceCaptureCallback(SURFACE_CAPTURE_CALLBACK callback, void* p)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  g_scene->surfaceCaptureCallFun(&callback, p);
  return RP3D_NO_ERROR;
}

static int impl_rpEngineSetMeasureToolEnableType(int measure_type)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  g_scene->setMeasureToolEnableType(measure_type);

  return RP3D_NO_ERROR;
}

static int impl_rpEngineSetParentId(OBJ_ID child_id, OBJ_ID parent_id)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineSetParentId()");
  return g_scene->setParentId(child_id, parent_id);
}

static int impl_rpEngineGetParentId(OBJ_ID child_id)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  return g_scene->getParentId(child_id);
}

static int impl_rpEngineEnableAdsord(int enable)
{
  LOG_RPENGINE_INFO("CALL::rpEngineEnableAdsord()");

  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  g_scene->enableAdsord((bool)enable);
  return RP3D_NO_ERROR;
}

static int impl_rpEngineSetAdsordDistance(float distance)
{
  LOG_RPENGINE_INFO("CALL::rpEngineSetAdsordDistance()");

  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  g_scene->setAdsordDistance(distance);
  return RP3D_NO_ERROR;
}

static int impl_rpEngineEnableCreateCoordinateSys(int enable)
{
  LOG_RPENGINE_INFO("CALL::rpEngineEnableCreateCoordinateSys()");

  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  g_scene->enableCreateCustomLocalCoor((bool)enable);
  return RP3D_NO_ERROR;
}

static int impl_rpEngineSetAdsordable(int id, int enable)
{
  LOG_RPENGINE_INFO("CALL::rpEngineSetAdsordable()");

  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  g_scene->setAdsordable(id, (bool)enable);
  return RP3D_NO_ERROR;
}

static int impl_rpEngineSetCoorCanbeAdsorded(int* ids, int len, int enable)
{
  LOG_RPENGINE_INFO("CALL::rpEngineSetCoorCanbeAdsorded()");

  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  if (!ids)
  {
    LOG_RPENGINE_ERROR("ids is null");
    return RP3D_FAILED;
  }
  else
  {
    for (int i = 0; i < len; i++)
    {
      g_scene->setCoorCanBeAdsorded(ids[i], (bool)enable);
    }
  }

  //如果长度为0 全部打开或关闭
  if (0 == len)
  {
    g_scene->setCoorAllCanBeAdsorded(enable);

  }

  return RP3D_NO_ERROR;
}

static int impl_rpEngineSetSurfaceCaptureAble(int* ids, int len, int enable)
{
  LOG_RPENGINE_INFO("CALL::rpEngineSetSurfaceCaptureAble()");

  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  if (!ids)
  {
    LOG_RPENGINE_ERROR("ids is null");
    return RP3D_FAILED;
  }
  else
  {
    for (int i = 0; i < len; i++)
    {
      g_scene->setSurfaceCaptureAble(ids[i], (bool)enable);
    }
  }


  return RP3D_NO_ERROR;
}

static int impl_rpEngineEnableSurfaceCapture(int enable)
{
  LOG_RPENGINE_INFO("CALL::rpEngineEnableSurfaceCapture()");

  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  g_scene->enableSurfaceCapture((bool)enable);

  return RP3D_NO_ERROR;
}

static int impl_rpEngineGetObjectData(int id, Rp3dVec3f* points, int point_count)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  std::vector<Rp3dVec3f> ps;
  auto ret = g_scene->getObjectPoints(id, ps);

  if (ret == RP3D_NO_ERROR)
  {
    if (point_count == 0)
    {
      return ps.size();
    }
    else
    {
      int i = 0;

      for (const auto& point : ps)
      {
        if (i < point_count)
        {
          points[i].x = point.x;
          points[i].y = point.y;
          points[i].z = point.z;
        }

        i++;
      }
    }
  }

  return ret;
}

static int impl_rpEngineSet3DOperatorMode(int mode)
{
  LOG_RPENGINE_INFO_FMT("CALL::rpEngineSet3DOperatorMode() mode: %d",mode);
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  g_scene->set3DOperatorMode(display_utils::Operator3dMode(mode));

  return RP3D_NO_ERROR;
}

static int impl_rpEngineSetRenderable(OBJ_ID id, int enable)
{
  LOG_RPENGINE_INFO_FMT("CALL::rpEngineSetRenderable()id:%d  enable: %d", enable);
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  g_scene->setRenderable(id, (bool)enable);
  return RP3D_NO_ERROR;
}

static int impl_rpEngineSetAllRenderable(int enable)
{
  LOG_RPENGINE_INFO_FMT("CALL::rpEngineSetAllRenderable() enable :%d",enable);
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  g_scene->setAllRenderable((bool)enable);

  return RP3D_NO_ERROR;
}

static int impl_rpEngineSetDrawFrameRate(int rate)
{
  LOG_RPENGINE_INFO_FMT("CALL::rpEngineSetDrawFrameRate() rate :%d", rate);
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  g_scene->setDrawFrameRate(rate);

  return RP3D_NO_ERROR;
}

static int impl_rpEngineSetObjectsSelectable(int* ids, int len, int able)
{
  LOG_RPENGINE_INFO("CALL::rpEngineSetObjectsSelectable()");
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }
  for (int i = 0; i < len; i++)
  {
    auto res = g_scene->setSelectable(ids[i], (bool)able);
    if (res == RP3D_OBJECT_NOT_FOUND)
    {
      LOG_RPENGINE_INFO_FMT("CALL::rpEngineSetObjectsSelectable() id :%d is not founded", ids[i]);
    }
  }

  return RP3D_NO_ERROR;
}

static int impl_rpEngineSet3DOperatorVisible(int visible)
{
  LOG_RPENGINE_INFO("CALL::rpEngineSetObjectsSelectable()");
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }
  g_scene->set3DOperatorVisible((bool)visible);

  return RP3D_NO_ERROR;
}

static int impl_rpEngineGetLastestId()
{
  LOG_RPENGINE_INFO("CALL::rpEngineGetMaxId()");
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }
  return g_scene->getLastestId();
}

static int impl_rpEngineScreenShot(const char* dir_path, const char* name, int type)
{
  LOG_RPENGINE_INFO("CALL::rpEngineGetMaxId()");
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }
  std::string path = std::string(dir_path);
  std::string nm = std::string(name);
  return g_scene->screenShotThread(path,nm,SnapImgType(type));
}

static int impl_rpEngineUpdateData(OBJ_ID id, const float* data, int len)
{
  LOG_RPENGINE_INFO("CALL::rpEngineGetMaxId()");
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }
  return g_scene->updateDataThread(id,data,len);
}

static int impl_rpEngineSetHighLightColor(const Rp3dVec3f* color)
{
  LOG_RPENGINE_INFO("CALL::rpEngineSetHightLightColor()");
  if (!g_scene||!color)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }
  float clr[4] = {color->x,color->y,color->z};
   g_scene->setHighLightColor(clr);
   return RP3D_NO_ERROR;
}

static int impl_rpEngineSetMeshFeaturePoints(OBJ_ID id, Rp3dVec3f* points, int point_count)
{
  LOG_RPENGINE_INFO("CALL::rpEngineSetMeshFeaturePoints()");
  if (!g_scene )
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  if (!points)
  {
    LOG_RPENGINE_ERROR("points is null");
    return RP3D_FAILED;
  }
 
  std::vector<float> feature_points;
  for (int i = 0; i < point_count; i++)
  {
    feature_points.push_back(points[i].x);
    feature_points.push_back(points[i].y);
    feature_points.push_back(points[i].z);
  }
  
  g_scene->setMeshFeaturePoints(id, feature_points);

  return RP3D_NO_ERROR;
}

static int impl_rpEngineSetCapturePointEnable(int enable)
{
  LOG_RPENGINE_INFO("CALL::rpEngineSetCapturePointEnable()");
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }
  
  g_scene->setCapturePointEnable(bool(enable));
  return RP3D_NO_ERROR;
}

static int impl_rpEngineSetRenderDepthParameter(float d_far, float d_near)
{
  LOG_RPENGINE_INFO("CALL::rpEngineSetCapturePointEnable()");
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  g_scene->setRenderDepthParameter(d_far,d_near);
  return RP3D_NO_ERROR;
}

static int impl_rpEngineSetRenderXrayParameter(float edgefalloff, float intensity, float ambient)
{
  LOG_RPENGINE_INFO("CALL::rpEngineSetCapturePointEnable()");
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  g_scene->setRenderXrayParameter(edgefalloff, intensity, ambient);
  return RP3D_NO_ERROR;
}

static int impl_rpEngineSetDisplayType(int type)
{
  LOG_RPENGINE_INFO("CALL::rpEngineSetCapturePointEnable()");
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  g_scene->setDisplayType(type);
  return RP3D_NO_ERROR;
}

static int impl_rpEngineAddBoundingBox(OBJ_ID id)
{
  LOG_RPENGINE_INFO("CALL::rpEngineAddBoundingBox()");
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  g_scene->addBoundingBoxThread(id);
  return RP3D_NO_ERROR;
}

static int impl_rpEngineSet3DViewOrthoDislay(int is_ortho)
{
  LOG_RPENGINE_INFO("CALL::rpEngineSet3DViewOrthoDislay()");
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  g_scene->set3DViewDisplayMode(is_ortho);
  return RP3D_NO_ERROR;
}

static int impl_rpEngineSetObjName(OBJ_ID id, const wchar_t* text_str, RP3D_LEN str_len, float size, Rp3dVec4f* color)
{
  LOG_RPENGINE_INFO("CALL::rpEngineSetObjName()");
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }
  float clr[4] = {1.0,1.0,1.0,1.0};
  if (color)
  {
    clr[0] = color->x;
    clr[1] = color->y;
    clr[2] = color->z;
    clr[3] = color->a;
  }
  g_scene->addTagThread(id, text_str, str_len, size, clr);
  return RP3D_NO_ERROR;
}

#include "engine/RenderDispatch.inc"
