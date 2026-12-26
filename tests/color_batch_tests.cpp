#include "common/ColorBatch.h"

#include <iostream>

int main()
{
  int ids[] = {12, 34};
  Rp3dVec4f colors[] = {{1, 0, 0, 0.5f}, {0, 1, 0, 1}};
  auto batch = copyColorBatch(ids, colors, 2);
  ids[0] = 99;
  colors[0] = {0, 0, 1, 1};
  if (!batch || batch->ids != std::vector<int>{12, 34} ||
      batch->colors != std::vector<float>{1, 0, 0, 0.5f, 0, 1, 0, 1} ||
      copyColorBatch(nullptr, colors, 2) || copyColorBatch(ids, nullptr, 2) ||
      copyColorBatch(ids, colors, 0))
  {
    std::cerr << "Color batch ownership or validation failed\n";
    return 1;
  }
  return 0;
}
