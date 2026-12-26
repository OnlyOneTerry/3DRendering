// Included by the plugin interface translation unit.
static std::mutex runtime_mutex;
static std::mutex lifecycle_mutex;
static std::shared_ptr<RenderRuntime> active_runtime;

// Preserve the spelling published by the original public header.
int rpEngineGetSelectedObjeId(OBJ_ID* selected_array, int* selected_len)
{
  return rpEngineGetSelectedObjId(selected_array, selected_len);
}

static std::shared_ptr<RenderRuntime> getRenderRuntime()
{
  std::lock_guard<std::mutex> lock(runtime_mutex);
  return active_runtime;
}

static void setRenderRuntime(std::shared_ptr<RenderRuntime> runtime)
{
  std::lock_guard<std::mutex> lock(runtime_mutex);
  active_runtime = std::move(runtime);
}

static bool initializeRenderWindow(PainterScene* scene, RpWindHwnd parent)
{
  GLFWwindow* window = scene->initWindow();
  if (!window) return false;
  if (!scene->loadOpenglFun())
  {
    return false;
  }
  glfwSetFramebufferSizeCallback(window, framebuffer_size_callback1);
  glfwSetCursorPosCallback(window, mouse_callback1);
  glfwSetMouseButtonCallback(window, mouse_button_callback1);
  glfwSetScrollCallback(window, scroll_callback1);
  glfwSetKeyCallback(window, key_callback1);
  glfwSetWindowFocusCallback(window, window_focus_callback1);
  glfwShowWindow(window);
  scene->initScene();
#ifdef _MSC_VER
  if (parent)
  {
    HWND child = glfwGetWin32Window(window);
    SetParent(child, (HWND)parent);
    RECT rect = {};
    GetClientRect((HWND)parent, &rect);
    SetWindowLong(child, GWL_STYLE, WS_VISIBLE | WS_CHILD);
    MoveWindow(child, 0, 0, rect.right - rect.left, rect.bottom - rect.top, TRUE);
  }
#endif
  return true;
}

static Rp3dHandle startRenderRuntime(RpWindHwnd parent)
{
  auto current = getRenderRuntime();
  // Lifecycle operations from callbacks cannot join the current thread.
  if (current && current->isRenderThread()) return nullptr;
  std::lock_guard<std::mutex> lifecycle_lock(lifecycle_mutex);
  if (!is_glfw_inited) return nullptr;
  current = getRenderRuntime();
  if (current)
  {
    current->requestStop();
    current->join();
  }
  auto runtime = std::make_shared<RenderRuntime>();
  setRenderRuntime(runtime);
  if (!runtime->start([parent](PainterScene* scene) { return initializeRenderWindow(scene, parent); }))
  {
    runtime->requestStop();
    runtime->join();
    return nullptr;
  }
  return runtime->window();
}

void rpEngineInit3dPlugin()
{
  auto runtime = getRenderRuntime();
  if (runtime && runtime->isRenderThread()) return;
  std::lock_guard<std::mutex> lock(lifecycle_mutex);
  if (is_glfw_inited) return;
  if (!glfwInit())
  {
    LOG_RPENGINE_ERROR("failed to glfwInit()");
    return;
  }
  is_glfw_inited = 1;
#ifdef _WIN32
  const char* path = std::getenv("USERPROFILE");
  std::string base = path ? path : ".";
  _mkdir((base + "/log/").c_str());
#else
  const char* path = std::getenv("HOME");
  std::string base = path ? path : ".";
  mkdir((base + "/log/").c_str(), S_IRWXU);
#endif
  log4cplus::initialize();
  PropertyConfigurator::doConfigure(LOG4CPLUS_TEXT(base + "/resources/conf/3dplugin.conf"));
  loadResource();
}

Rp3dHandle rpEngineCreateWindow() { return startRenderRuntime(nullptr); }
Rp3dHandle rpEngineAttachWindow(RpWindHwnd parent) { return startRenderRuntime(parent); }

// Legacy entry points delegate to the managed runtime.
void rpEngineCreateWindowEnvThread()
{
  auto runtime = getRenderRuntime();
  if (!runtime || runtime->isStopped()) rpEngineCreateWindow();
}

void rpEngineAttachWindowEnvThread(RpWindHwnd parent)
{
  auto runtime = getRenderRuntime();
  if (!runtime || runtime->isStopped()) rpEngineAttachWindow(parent);
}

int rpEngineCreateWindowLoop()
{
  auto runtime = getRenderRuntime();
  return runtime && runtime->waitStopped() ? RP3D_NO_ERROR : RP3D_FAILED;
}

Rp3dHandle rpEngineGetWindow()
{
  auto runtime = getRenderRuntime();
  return runtime ? runtime->window() : nullptr;
}

int rpEngineGetThreadIsEnd()
{
  auto runtime = getRenderRuntime();
  return !runtime || runtime->isStopped();
}

int rpEngineExit()
{
  auto runtime = getRenderRuntime();
  if (runtime) runtime->requestStop();
  return RP3D_NO_ERROR;
}

void rpEngineReleaseResource()
{
  auto runtime = getRenderRuntime();
  if (runtime && runtime->isRenderThread())
  {
    // A callback may request shutdown, but cannot join its own thread.
    runtime->requestStop();
    return;
  }
  std::lock_guard<std::mutex> lock(lifecycle_mutex);
  runtime = getRenderRuntime();
  if (runtime)
  {
    runtime->requestStop();
    runtime->join();
    setRenderRuntime(nullptr);
  }
  if (is_glfw_inited)
  {
    glfwTerminate();
    is_glfw_inited = 0;
#ifdef _MSC_VER
    log4cplus::deinitialize();
#endif
  }
}
