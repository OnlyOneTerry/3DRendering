#pragma once

#include <condition_variable>
#include "engine/RenderCommandQueue.h"
#include <functional>
#include <future>
#include <memory>
#include <mutex>
#include <thread>
#include <utility>

class PainterScene;
struct GLFWwindow;

// Owns the render thread and serializes calls into the scene.
class RenderRuntime
{
public:
  using Initializer = std::function<bool(PainterScene*)>;
  RenderRuntime() = default;
  ~RenderRuntime();
  RenderRuntime(const RenderRuntime&) = delete;
  RenderRuntime& operator=(const RenderRuntime&) = delete;

  bool start(Initializer initialize);
  void requestStop();
  void join();
  bool waitStopped();
  bool isRenderThread() const;
  bool isStopped() const;
  GLFWwindow* window() const;

  template<class F, class R>
  R invoke(F&& function, R failure)
  {
    return commands_.invoke(std::forward<F>(function), failure);
  }

  template<class F>
  void invokeVoid(F&& function)
  {
    invoke([fn = std::forward<F>(function)]() mutable { fn(); return true; }, false);
  }

private:
  enum class State { Created, Starting, Running, Stopping, Stopped };
  void run(Initializer initialize);
  void pump(PainterScene* scene);
  mutable std::mutex mutex_;
  std::condition_variable changed_;
  RenderCommandQueue commands_;
  std::thread thread_;
  std::thread::id thread_id_;
  GLFWwindow* window_ = nullptr;
  State state_ = State::Created;
};
