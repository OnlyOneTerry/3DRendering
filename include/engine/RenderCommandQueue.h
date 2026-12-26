#pragma once

#include <deque>
#include <functional>
#include <future>
#include <memory>
#include <mutex>
#include <thread>
#include <utility>

// Executes synchronous requests on the thread that opens and drains the queue.
class RenderCommandQueue
{
public:
  void open()
  {
    std::lock_guard<std::mutex> lock(mutex_);
    owner_ = std::this_thread::get_id();
    accepting_ = true;
  }

  // Stop accepting requests. Cancellation also wakes callers waiting on tasks.
  void close(bool cancel_pending)
  {
    std::lock_guard<std::mutex> lock(mutex_);
    accepting_ = false;
    if (cancel_pending) commands_.clear();
  }

  template<class F, class R>
  R invoke(F&& function, R failure)
  {
    std::unique_lock<std::mutex> lock(mutex_);
    if (!accepting_) return failure;
    if (owner_ == std::this_thread::get_id())
    {
      lock.unlock();
      try { return function(); } catch (...) { return failure; }
    }
    // Keep the packaged task type independent of each API's lambda type.
    auto task = std::make_shared<std::packaged_task<R()>>(
      std::function<R()>(std::forward<F>(function)));
    auto result = task->get_future();
    commands_.emplace_back([task] { (*task)(); });
    task.reset();
    lock.unlock();
    try { return result.get(); } catch (...) { return failure; }
  }

  void drain()
  {
    std::deque<std::function<void()>> pending;
    {
      std::lock_guard<std::mutex> lock(mutex_);
      if (owner_ != std::this_thread::get_id()) return;
      pending.swap(commands_);
    }
    for (auto& command : pending) command();
  }

  std::size_t pendingCount()
  {
    std::lock_guard<std::mutex> lock(mutex_);
    return commands_.size();
  }

private:
  std::mutex mutex_;
  std::deque<std::function<void()>> commands_;
  std::thread::id owner_;
  bool accepting_ = false;
};
