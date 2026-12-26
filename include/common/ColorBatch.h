#pragma once

#include "rp_3d_plugin_interface_types.h"
#include <optional>
#include <vector>

// 批量命令拥有参数副本，调用方可在接口返回后释放或修改原数组。
struct ColorBatch
{
  std::vector<int> ids;
  std::vector<float> colors;
};

inline std::optional<ColorBatch> copyColorBatch(
  const int* ids, const Rp3dVec4f* colors, int count)
{
  if (!ids || !colors || count <= 0) return std::nullopt;
  ColorBatch batch;
  batch.ids.assign(ids, ids + count);
  batch.colors.reserve(static_cast<size_t>(count) * 4);
  for (int i = 0; i < count; ++i)
    batch.colors.insert(batch.colors.end(), {colors[i].x, colors[i].y, colors[i].z, colors[i].a});
  return batch;
}
