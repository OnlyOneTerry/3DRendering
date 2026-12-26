#include "engine/RenderCommandQueue.h"

#include <chrono>
#include <iostream>
#include <stdexcept>

using namespace std::chrono_literals;

int main()
{
  RenderCommandQueue queue;
  if (queue.invoke([] { return 1; }, -1) != -1) return 1;
  queue.open();
  if (queue.invoke([&] { return queue.invoke([] { return 42; }, -1); }, -1) != 42) return 2;
  if (queue.invoke([]() -> int { throw std::runtime_error("test"); }, -1) != -1) return 3;

  const auto owner = std::this_thread::get_id();
  auto worker = std::async(std::launch::async, [&] {
    return queue.invoke([&] {
      if (std::this_thread::get_id() != owner) return -1;
      return queue.invoke([] { return 7; }, -1);
    }, -1);
  });
  const auto deadline = std::chrono::steady_clock::now() + 5s;
  while (worker.wait_for(0ms) != std::future_status::ready &&
         std::chrono::steady_clock::now() < deadline)
  {
    queue.drain();
    std::this_thread::yield();
  }
  if (worker.wait_for(0ms) != std::future_status::ready)
  {
    queue.close(true);
    return 4;
  }
  if (worker.get() != 7) return 5;

  auto accepted = std::async(std::launch::async, [&] {
    return queue.invoke([] { return 11; }, -1);
  });
  const auto drain_deadline = std::chrono::steady_clock::now() + 5s;
  while (queue.pendingCount() == 0 && std::chrono::steady_clock::now() < drain_deadline)
    std::this_thread::yield();
  const bool was_accepted = queue.pendingCount() == 1;
  queue.close(false);
  queue.drain();
  if (!was_accepted || accepted.get() != 11 || queue.invoke([] { return 1; }, -1) != -1) return 6;

  queue.open();

  auto canceled = std::async(std::launch::async, [&] {
    return queue.invoke([] { return 9; }, -1);
  });
  const auto cancel_deadline = std::chrono::steady_clock::now() + 5s;
  while (queue.pendingCount() == 0 && std::chrono::steady_clock::now() < cancel_deadline)
    std::this_thread::yield();
  const bool was_pending = queue.pendingCount() == 1;
  queue.close(true);
  if (!was_pending || canceled.get() != -1 || queue.invoke([] { return 1; }, -1) != -1) return 7;
  std::cout << "Render command queue tests passed\n";
}
