#include "engine/RenderRuntime.h"
#include "painterEngine/PainterScene.h"

extern PainterScene* g_scene;

RenderRuntime::~RenderRuntime()
{
  requestStop();
  join();
}

bool RenderRuntime::start(Initializer initialize)
{
  std::unique_lock<std::mutex> lock(mutex_);
  if (state_ != State::Created) return false;
  state_ = State::Starting;
  try { thread_ = std::thread(&RenderRuntime::run, this, std::move(initialize)); }
  catch (const std::system_error&)
  {
    state_ = State::Stopped;
    changed_.notify_all();
    return false;
  }
  changed_.wait(lock, [this] { return state_ != State::Starting; });
  return state_ == State::Running;
}

void RenderRuntime::run(Initializer initialize)
{
  {
    std::lock_guard<std::mutex> lock(mutex_);
    thread_id_ = std::this_thread::get_id();
  }
  std::unique_ptr<PainterScene> scene;
  try
  {
    scene = std::make_unique<PainterScene>();
    scene->bindRenderThread();
    g_scene = scene.get();
    if (initialize(scene.get()))
    {
      {
        std::lock_guard<std::mutex> lock(mutex_);
        window_ = scene->getWindow();
        if (state_ == State::Starting)
        {
          commands_.open();
          state_ = State::Running;
        }
      }
      changed_.notify_all();
      scene->run([this, ptr = scene.get()] { pump(ptr); }, [this] {
        std::lock_guard<std::mutex> lock(mutex_);
        state_ = State::Stopping;
        window_ = nullptr;
        commands_.close(true);
      });
    }
  }
  catch (...) { /* Wake callers and close the runtime on initialization failure. */ }
  {
    std::lock_guard<std::mutex> lock(mutex_);
    state_ = State::Stopping;
    window_ = nullptr;
    commands_.close(true);
  }
  g_scene = nullptr;
  GLFWwindow* window = scene ? scene->getWindow() : nullptr;
  scene.reset();
  if (window) glfwDestroyWindow(window);
  {
    std::lock_guard<std::mutex> lock(mutex_);
    window_ = nullptr;
    state_ = State::Stopped;
  }
  changed_.notify_all();
}

void RenderRuntime::pump(PainterScene* scene)
{
  bool stop;
  {
    std::lock_guard<std::mutex> lock(mutex_);
    stop = state_ == State::Stopping;
  }
  commands_.drain();
  if (stop) scene->exitWindow();
}

void RenderRuntime::requestStop()
{
  std::lock_guard<std::mutex> lock(mutex_);
  if (state_ == State::Starting || state_ == State::Running)
  {
    state_ = State::Stopping;
    commands_.close(false);
  }
  changed_.notify_all();
}

void RenderRuntime::join()
{
  if (thread_.joinable() && !isRenderThread()) thread_.join();
}

bool RenderRuntime::waitStopped()
{
  std::unique_lock<std::mutex> lock(mutex_);
  if (thread_id_ == std::this_thread::get_id()) return false;
  changed_.wait(lock, [this] { return state_ == State::Stopped; });
  return true;
}

bool RenderRuntime::isRenderThread() const
{
  std::lock_guard<std::mutex> lock(mutex_);
  return thread_id_ == std::this_thread::get_id() && state_ != State::Stopped;
}

bool RenderRuntime::isStopped() const
{
  std::lock_guard<std::mutex> lock(mutex_);
  return state_ == State::Stopped;
}

GLFWwindow* RenderRuntime::window() const
{
  std::lock_guard<std::mutex> lock(mutex_);
  return state_ == State::Running ? window_ : nullptr;
}
