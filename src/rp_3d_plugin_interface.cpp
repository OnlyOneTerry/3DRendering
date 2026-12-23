#include "rp_3d_plugin_interface.h"
#include "painterEngine/PainterScene.h"
#include "common/load_resource.h"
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

void rpEngineInit3dPlugin()
{
  LOG_RPENGINE_INFO("CALL::rpEngineInit3dPlugin()");

  if (!glfwInit())
  {
    LOG_RPENGINE_ERROR("failed to glfwInit()");
  }
  else
  {
    is_glfw_inited = 1;
    LOG_RPENGINE_INFO("sucess to glfwInit()");
  }

#ifdef _WIN32
  char* path_c = NULL;
  path_c = std::getenv("USERPROFILE");
  std::string resource_base_dir = path_c + std::string("/resources/");
  std::string log_base_dir = path_c + std::string("/log/");
  //创建日志文件夹
  _mkdir(log_base_dir.c_str());
#else __linux__
  char* path_c = NULL;
  path_c = std::getenv("HOME");
  std::string resource_base_dir = path_c + std::string("/resources/");
  std::string log_base_dir = path_c + std::string("/log/");
  //创建日志文件夹
  mkdir(log_base_dir.c_str(), S_IRWXU);
#endif // _WIN32

  //初始化日志配置
  log4cplus::initialize();
  PropertyConfigurator::doConfigure(LOG4CPLUS_TEXT(resource_base_dir + "conf/3dplugin.conf"));
  LOG_RPENGINE_INFO("initialize Log");

  loadResource();
}

Rp3dHandle rpEngineCreateWindow()
{
  LOG_RPENGINE_INFO("CALL::rpEngineCreateWindow()");
  if (is_glfw_inited == 0)
  {
    LOG_RPENGINE_ERROR("failed to glfwInit()");
    return nullptr;
  }
  //若已存在说明已经创建过，释放防止内存泄漏，不能在关闭窗口退出时释放，因为消息队列调用会造成崩溃
  if (g_scene)
  {
    g_scene->exitWindow();

    while (1)
    {
      if (g_scene->getThreadIsEnd())
      {
        delete g_scene;
        g_scene = nullptr;

        break;
      }

      std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }
  }

  g_scene = new PainterScene();

  std::thread t([ = ]
  {
    rpEngineCreateWindowEnvThread();
    rpEngineCreateWindowLoop();
  });

  t.detach();
  
  Rp3dHandle window = nullptr;
  clock_t start = clock();
  clock_t  end = clock();
  while (1)
  {
    end = clock();
    double total_time = (double)(end - start) / CLOCKS_PER_SEC;
    if (total_time > 10)break;
    if ((window = g_scene->getWindow())&&g_scene->getIsSceneInited())break;
  }

  return window;

}

int rpEngineCreateWindowLoop()
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineCreateWindowLoop()");
  g_scene->run();
  return 0;
}

void rpEngineCreateWindowEnvThread()
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineCreateWindowEnvThread()");
  GLFWwindow* window = g_scene->initWindow();

  if (!window)
  {
    LOG_RPENGINE_ERROR("GLFWwindow create failure");
    return;
  }
  glfwShowWindow(window);
  //绑定回调函数
  glfwSetFramebufferSizeCallback(window, framebuffer_size_callback1);
  glfwSetCursorPosCallback(window, mouse_callback1);
  glfwSetMouseButtonCallback(window, mouse_button_callback1);
  glfwSetScrollCallback(window, scroll_callback1);
  glfwSetKeyCallback(window, key_callback1);
  glfwSetWindowFocusCallback(window, window_focus_callback1);
  bool load_succ = g_scene->loadOpenglFun();

  if (!load_succ)
  {
    std::cout << "failed to load glad" << std::endl;
  }
  glfwShowWindow(window);
  //初始化场景
  g_scene->initScene();
}

Rp3dHandle  rpEngineGetWindow()
{
  if (g_scene)
  {
    return g_scene->getWindow();
  }

  return nullptr;
}

void rpEngineReleaseResource()
{
  if (g_scene)
  {
    delete g_scene;
    g_scene = nullptr;
  }
}

int  rpEngineGetThreadIsEnd()
{
  if (g_scene)
  {
    return g_scene->getThreadIsEnd();
  }

  return 1;
}

Rp3dHandle rpEngineAttachWindow(RpWindHwnd parent_wnd)
{
  LOG_RPENGINE_INFO("CALL::rpEngineAttachWindow()");

  if (is_glfw_inited == 0)
  {
    LOG_RPENGINE_ERROR("failed to glfwInit()");
    return NULL;
  }

  if (g_scene)
  {
    g_scene->exitWindow();

    while (1)
    {
      if (g_scene->getThreadIsEnd())
      {
        delete g_scene;
        g_scene = nullptr;

        break;
      }

      std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }
  }

  g_scene = new PainterScene();//TODO RELEASE

  std::thread t([ = ]
  {
    rpEngineAttachWindowEnvThread(parent_wnd);
    rpEngineCreateWindowLoop();
  });

  t.detach();

  Rp3dHandle window = nullptr;
  clock_t start = clock();
  clock_t  end = clock();
  while (1)
  {
    end = clock();
    double total_time = (double)(end - start) / CLOCKS_PER_SEC;
    if (total_time > 10)break;
    if ((window = g_scene->getWindow()) && g_scene->getIsSceneInited())break;
  }
  return window;
}

void rpEngineAttachWindowEnvThread(RpWindHwnd parent_wnd)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineAttachWindowEnvThread()");
  GLFWwindow* window = g_scene->initWindow();

  if (!window)
  {
    std::cout << "GLFWwindow create failure" << std::endl;
    LOG_RPENGINE_ERROR("GLFWwindow create failure");
    return;
  }

  //绑定回调函数
  glfwSetFramebufferSizeCallback(window, framebuffer_size_callback1);
  glfwSetCursorPosCallback(window, mouse_callback1);
  glfwSetMouseButtonCallback(window, mouse_button_callback1);
  glfwSetScrollCallback(window, scroll_callback1);
  glfwSetKeyCallback(window, key_callback1);
  glfwSetWindowFocusCallback(window, window_focus_callback1);
  bool load_succ = g_scene->loadOpenglFun();

  if (!load_succ)
  {
    std::cout << "failed to load glad" << std::endl;
  }
  glfwShowWindow(window);
  //初始化场景
  g_scene->initScene();

  if (window == NULL)
  {
    glfwTerminate();
  }

  if (parent_wnd == NULL)
  {
    return ;
  }

#ifdef _MSC_VER
  // 把OpenGL窗体变成hParentWnd的子窗体
  HWND hwnd_GLFW = glfwGetWin32Window(window);
  SetParent(hwnd_GLFW, (HWND)parent_wnd);
  glfwShowWindow(window);
  // 修改OpenGL窗体大小和父窗体一样，并移动到(0,0)
  RECT rc = { 0 };
  GetWindowRect((HWND)parent_wnd, &rc);
  // 显示OpenGL窗体
  SetWindowLong(hwnd_GLFW, GWL_STYLE, WS_VISIBLE);
  MoveWindow(hwnd_GLFW, 0, 0, rc.right - rc.left, rc.bottom - rc.top, TRUE);
#endif
 
}

int rpEngineUpdateWindowSize(RpWindHwnd parent_wnd)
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

int rpEngineSetWindowSize(int w, int h)
{
  LOG_RPENGINE_INFO("CALL::rpEngineUpdateWindowSize()");

  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

 return g_scene->setWindowSizeThread(w, h);

}

int rpEngineSetWindowPos(int x, int y)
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

int rpEngineSetWindowVisible(int visibility)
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

OBJ_ID rpEngineAddSinglePoint(const Rp3dVec3f* position, const Rp3dVec4f* color)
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

OBJ_ID rpEngineAddSinglePointByType(const Rp3dVec3f* position,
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


OBJ_ID rpEngineAddPointByXYZRGB(float x, float y, float z, float r, float g, float b, float a)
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

OBJ_ID rpEngineAddPoint(const Rp3dVec3f* position,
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

OBJ_ID rpEngineLoadPointCloud(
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

OBJ_ID rpEngineAddMultiPoint(const Rp3dVec3f* position,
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

int rpEngineAddMultiPointByType(const Rp3dVec3f* position,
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


int rpEngineSetPointSize(OBJ_ID id, int size)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineSetPointSize()");
  return g_scene->setPointSize(id, size);
}

OBJ_ID rpEngineAddSingleLine(const Rp3dVec3f* start_pos, const Rp3dVec3f* end_pos,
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

OBJ_ID rpEngineAddLine(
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


OBJ_ID rpEngineAddPolyline(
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

int rpEngineUpdateLine(OBJ_ID id, Rp3dVec3f* points, RP3D_LEN data_len)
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

OBJ_ID rpEngineAddSingleTriangle(const Rp3dVec3f* p1, const Rp3dVec3f* p2, const Rp3dVec3f* p3,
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

OBJ_ID rpEngineAddTriangle(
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

OBJ_ID rpEngineAddSurfaceWithNormalAndAxis(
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


OBJ_ID rpEngineAddSurfaceWithNormal(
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

OBJ_ID rpEngineAddCube(const Rp3dVec3f* center, float length, float width, float height,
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


OBJ_ID rpEngineAddCubeXYZ(float x, float y, float z,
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

OBJ_ID rpEngineAddSphere(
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


OBJ_ID rpEngineAddCircleWithNormal(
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

OBJ_ID rpEngineAddRingWithNormal(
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

OBJ_ID rpEngineAddSectorWithNormal(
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

int rpEngineAddArcWithPose(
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

OBJ_ID rpEngineAddConeWithNormal(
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

OBJ_ID rpEngineAddCylinder(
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

int rpEngineAddArrow(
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

OBJ_ID rpEngineAddModel(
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

OBJ_ID rpEngineAddStlFile(const char* stl_path, float scale)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineAddStlFile()");
  return g_scene->addStlThread(stl_path, scale);
}

OBJ_ID rpEngineAddStl(const char* stl_data, RP3D_LEN data_len)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  return RP3D_INTERFACE_NOT_IMPL;
}

OBJ_ID rpEngineAddNurbsCurve(const Rp3dVec3f* control_points, int control_points_len,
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

OBJ_ID rpEngineAddBezierCurve(const Rp3dVec3f* control_points,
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

int rpEngineGetObjectName(OBJ_ID obj_id, char* name)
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

int rpEngineObjectDelete(OBJ_ID obj_id)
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

int rpEngineObjectDeleteAll()
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineObjectDeleteAll()");
  return g_scene->deleteObjThread(-1);
}

int rpEngineAddGrid(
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

int rpEngineSetGridSize(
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


int rpEngineSetHorizonGridSize(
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
int rpEngineAddCoordinate(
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



int rpEngineSetLineThickness(OBJ_ID id, int width)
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
int rpEngineSetLineDotted(OBJ_ID id, int dotted)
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

int rpEngineSetObjectColor(OBJ_ID obj_id, const Rp3dVec4f* color)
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

int rpEngineSetObjectsColor(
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
  float* color_0 = new float[4 * len];
  int count = 0;

  for (int i = 0; i < len; i++ )
  {
    color_0[count]    = color[i].x;
    color_0[count + 1] = color[i].y;
    color_0[count + 2] = color[i].z;
    color_0[count + 3] = color[i].a;
    count += 4;
  }

  int res = g_scene->setObjectsColorThread(obj_id, color_0, len);
  delete[] color_0;
  return res;
}


int rpEngineGetObjectColor(OBJ_ID obj_id, Rp3dVec4f* color)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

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

  return RP3D_OBJECT_NOT_FOUND;
}

int rpEngineSetObjectColorRGBA(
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

int rpEngineSetRenderMode(int mode)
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

int rpEngineSetRobotJoint(OBJ_ID robot_id, const float* joints, int joint_len)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineSetRobotJoint()");
  return g_scene->setRobotJoint(robot_id, joints, joint_len);
}

int rpEngineResetRobotJoint(OBJ_ID robot_id, const float* joints, int joint_len)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  return RP3D_INTERFACE_NOT_IMPL;
}

int rpEngineSetObjectVisible(OBJ_ID obj_id, int visible)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineSetObjectVisible()");
  return g_scene->setObjectVisible(obj_id, visible);
}

int rpEngineGetObjectVisible(OBJ_ID obj_id, int* visible)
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

OBJ_ID rpEngineLoadMesh(const Rp3dVec3f* pos_info, RP3D_LEN data_len)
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

 OBJ_ID rpEngineLoadMeshNormal(const Rp3dVec3f* pos_info, RP3D_LEN data_len, const Rp3dVec4f* color, float scale)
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

OBJ_ID rpEngineLoadMeshWithIndex(const Rp3dVec3f* pos_info, RP3D_LEN data_len,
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
OBJ_ID rpEngineLoadMeshWithNormal(const Rp3dVec3f* points, RP3D_LEN data_len,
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

OBJ_ID rpEngineAddText(const char* text_str,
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

 OBJ_ID rpEngineAddChinaText(const wchar_t* text_str, RP3D_LEN str_len, int screen_x, int screen_y, float size, Rp3dVec4f* color)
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

int rpEngineSetTextPosition(OBJ_ID id, int screen_x, int screen_y)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineSetTextPosition()");
  return g_scene->setTextPosition(id, screen_x, screen_y);
}

int rpEngineSetTextString(OBJ_ID id, const char* text_str)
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

int rpEngineSetTextSize(OBJ_ID id, float size)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineSetTextSize()");
  return g_scene->setTextSize(id, size);
}

int rpEngineMoveObject(OBJ_ID obj_id, const Rp3dVec3f* position)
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

int rpEngineMoveObjectRef(OBJ_ID obj_id, const Rp3dVec3f* position)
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


int rpEngineMoveObjectXYZ(OBJ_ID obj_id, float x, float y, float z)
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

int rpEngineSetRefPose(OBJ_ID obj_id, const Rp3dPosef* ref_pose)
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

int rpEngineGetRefPose(OBJ_ID obj_id, Rp3dPosef* ref_pose)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineGetRefPose()");
  return g_scene->getRefPose(obj_id, ref_pose);
}


int rpEngineRotateObject(OBJ_ID obj_id, const Rp3dVec3f* axis, float angle)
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

int rpEngineRotateObjectRef(OBJ_ID obj_id, const Rp3dVec3f* axis, float angle)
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

int rpEngineRotateObjectX(OBJ_ID obj_id, float angle)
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
int rpEngineRotateObjectY(OBJ_ID obj_id, float angle)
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
int rpEngineRotateObjectZ(OBJ_ID obj_id, float angle)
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

int rpEngineObjectScale(OBJ_ID obj_id, const Rp3dVec3f* axis)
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

int rpEngineSetObjectRenderMode(OBJ_ID obj_id, int mode)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineSetObjectRenderMode()");
  return g_scene->setObjDisplayMode(obj_id, (display_utils::DisplayMode)mode);
}

int rpEngineSetTransparency(OBJ_ID obj_id, float transparency)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineSetTransparency()");
  return g_scene->setTransparencyThread(obj_id, transparency);
}

int rpEngineGetTransparency(OBJ_ID obj_id, float* transparency)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineGetTransparency()");
  return g_scene->getTransparency(obj_id, transparency);
}

int rpEngineGetSelectedObjId(OBJ_ID* selected_array, int* selected_len)
{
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
  int count = selectedIds.size() >= *selected_len ? *selected_len : selectedIds.size();
  std::set<int>::iterator iter = selectedIds.begin();
  int index = 0;

  for (; iter != selectedIds.end(); iter++)
  {
    if (index > *selected_len)
    {
      break;
    }

    selected_array[index] = *iter;
    index++;
  }

  return RP3D_NO_ERROR;
}

void rpEngineSetCameraLocation(const Rp3dVec3f* position)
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

int rpEngineGetCameraLocation(Rp3dVec3f* position)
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

void rpEngineSetCameraTarget(const Rp3dVec3f* position)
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

int rpEngineGetCameraTarget(Rp3dVec3f* position)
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

void rpEngineSetCameraZoom(float zoom)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
  }

  g_scene->setCameraZoom(zoom);
}

int rpEngineGetCameraZoom(float* zoom)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  g_scene->getCameraZoom(zoom);
  return RP3D_NO_ERROR;
}

void rpEngineSetCameraMatrix(const float* matrix_4x4, int len)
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

void rpEngineGetCameraMatrix(float* matrix_4x4, int* len)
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

void rpEngineSetCameraUp(const Rp3dVec3f* up)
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

int rpEngineSetViewMode(int type)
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

int rpEngineGetViewMode(int* type)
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

void rpEngineSetAnimationInfo(const float* info, int interplation, int rate)
{

}

int rpEngineSetObjectMatrix(OBJ_ID obj_id, const float* matrix_4x4)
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

int rpEngineSetObjectMatrixByType(OBJ_ID obj_id, const float* matrix_4x4, int type)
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

int rpEngineGetObjectMatrix(OBJ_ID obj_id,  float* matrix_4x4)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineGetObjectMatrix()");
  return g_scene->getTranformMatrix(obj_id, matrix_4x4);
}

int rpEngineSetObjectMatrixRef(OBJ_ID obj_id, const float* matrix_4x4)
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


int rpEngineZoomExtents()
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  g_scene->zoomExtentsThread();
  return RP3D_NO_ERROR;
}

int rpEngineZoomSelected()
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  g_scene->changeZoom(1);
  return RP3D_NO_ERROR;
}

int rpEngineSetSnapDistance(int style, float distance)
{
  return RP3D_INTERFACE_NOT_IMPL;
}

int rpEngineSetSceneBackgroundColor(Rp3dVec4f* color)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  g_scene->setBackgourndColor(color->x, color->y, color->z, color->a);
  return RP3D_NO_ERROR;
}


int rpEngineGetCurrentItemId()
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  return  g_scene->getCurrentItemId();
}

int rpEngineGetObjPosition(OBJ_ID id, Rp3dVec3f* pos)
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


int rpEngineSetHorizonGridVisibility(int visibility)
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

int rpEngineGetHorizonGridVisibility(int* visibility)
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

int rpEngineSetObjectSelected(OBJ_ID id, int selected)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineSetObjectSelected()");
  return g_scene->setSelected(id, selected);
}

int rpEngineGetObjectSelected(OBJ_ID id, int* selected)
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

int rpEngineClearObjectSelected()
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

int rpEngineBindObjs(const OBJ_ID* ids, int ids_len, OBJ_ID base_id)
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

int rpEngineAppendBindObj(const OBJ_ID id, OBJ_ID base_id)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineUnbindObjs()");

  return g_scene->appendBindObj(id, base_id);
}

int rpEngineRemoveBindObj(const OBJ_ID id, OBJ_ID base_id)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineUnbindObjs()");

  return g_scene->romoveBindObj(id, base_id);
}

int rpEngineUnbindObjs(const OBJ_ID* ids, int ids_len)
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

int rpEngineUnbindObjsByBaseId(OBJ_ID base_id)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineUnbindObjsByBaseId()");

  return g_scene->unBindObjByBaseId(base_id);
}

int rpEngineGetObjType(OBJ_ID id, int* obj_type)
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

int rpEngineSetObjType(OBJ_ID id, int obj_type)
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

int rpEngineExit()
{
  LOG_RPENGINE_INFO("CALL::rpEngineExit()");

  if (g_scene)
  {
    g_scene->exitWindow();
  }
  is_glfw_inited = 0;
  return RP3D_NO_ERROR;
}

int rpEngineEnableRenderLoop(int enable)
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


int rpEnginePointSelectCallBack(POINT_SELECT_CALLBACK callback, void* p)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  g_scene->pointSelectCallFun(&callback, p);
  return RP3D_NO_ERROR;
}

int rpEngineFrameSelectCallBack(FRAME_SELECT_CALLBACK callback, void* p)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  g_scene->frameSelectCallFun(&callback, p);
  return RP3D_NO_ERROR;
}

int rpEngineMouseButtonCallBack(MOUSE_BUTTON_CALLBACK callback, void* p)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  g_scene->mouseButtonCallFun(&callback, p);
  return RP3D_NO_ERROR;
}

int rpEngineRotateCallback(ROTATE_CALLBACK callback, void* p)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  g_scene->rotateCallFun(&callback, p);
  return RP3D_NO_ERROR;
}

int rpEngineSurfaceCaptureCallback(SURFACE_CAPTURE_CALLBACK callback, void* p)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  g_scene->surfaceCaptureCallFun(&callback, p);
  return RP3D_NO_ERROR;
}

int rpEngineSetMeasureToolEnableType(int measure_type)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  g_scene->setMeasureToolEnableType(measure_type);

  return RP3D_NO_ERROR;
}

int rpEngineSetParentId(OBJ_ID child_id, OBJ_ID parent_id)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  LOG_RPENGINE_INFO("CALL::rpEngineSetParentId()");
  return g_scene->setParentId(child_id, parent_id);
}

int rpEngineGetParentId(OBJ_ID child_id)
{
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }

  return g_scene->getParentId(child_id);
}

int rpEngineEnableAdsord(int enable)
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

int rpEngineSetAdsordDistance(float distance)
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

int rpEngineEnableCreateCoordinateSys(int enable)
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

int rpEngineSetAdsordable(int id, int enable)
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

int rpEngineSetCoorCanbeAdsorded(int* ids, int len, int enable)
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

int rpEngineSetSurfaceCaptureAble(int* ids, int len, int enable)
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

int rpEngineEnableSurfaceCapture(int enable)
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

int rpEngineGetObjectData(int id, Rp3dVec3f* points, int point_count)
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

int rpEngineSet3DOperatorMode(int mode)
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

int rpEngineSetRenderable(OBJ_ID id, int enable)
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

int rpEngineSetAllRenderable(int enable)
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

int rpEngineSetDrawFrameRate(int rate)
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

int rpEngineSetObjectsSelectable(int* ids, int len, int able)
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

int rpEngineSet3DOperatorVisible(int visible)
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

int rpEngineGetLastestId()
{
  LOG_RPENGINE_INFO("CALL::rpEngineGetMaxId()");
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }
  return g_scene->getLastestId();
}

int rpEngineScreenShot(const char* dir_path, const char* name, int type)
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

int rpEngineUpdateData(OBJ_ID id, const float* data, int len)
{
  LOG_RPENGINE_INFO("CALL::rpEngineGetMaxId()");
  if (!g_scene)
  {
    LOG_RPENGINE_ERROR("g_scene is null");
    return RP3D_FAILED;
  }
  return g_scene->updateDataThread(id,data,len);
}

int rpEngineSetHighLightColor(const Rp3dVec3f* color)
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

int rpEngineSetMeshFeaturePoints(OBJ_ID id, Rp3dVec3f* points, int point_count)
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

int rpEngineSetCapturePointEnable(int enable)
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

int rpEngineSetRenderDepthParameter(float d_far, float d_near)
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

int rpEngineSetRenderXrayParameter(float edgefalloff, float intensity, float ambient)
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

int rpEngineSetDisplayType(int type)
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

int rpEngineAddBoundingBox(OBJ_ID id)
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

int rpEngineSet3DViewOrthoDislay(int is_ortho)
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

int rpEngineSetObjName(OBJ_ID id, const wchar_t* text_str, RP3D_LEN str_len, float size, Rp3dVec4f* color)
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

