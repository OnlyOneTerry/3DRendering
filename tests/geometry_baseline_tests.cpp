#include "geometryMath/GeometryMath.h"

#include <cmath>
#include <iostream>
#include <vector>

namespace {
int failures = 0;

void check(bool condition, const char* description)
{
  if (!condition) {
    std::cerr << "FAIL: " << description << '\n';
    ++failures;
  }
}

bool near(float a, float b)
{
  return std::abs(a - b) < 0.0001f;
}

bool nearVector(const glm::vec3& a, const glm::vec3& b)
{
  return near(a.x, b.x) && near(a.y, b.y) && near(a.z, b.z);
}
}

int main()
{
  GeometryMath geometry;
  check(near(geometry.distanceBetweenTwoPoints({0, 0, 0}, {3, 4, 0}), 5), "point distance");

  glm::vec3 cross;
  geometry.crossProduct({1, 0, 0}, {0, 1, 0}, cross);
  check(nearVector(cross, {0, 0, 1}), "cross product");

  glm::vec3 hit;
  float parameter = 0;
  bool intersects = geometry.rayHitsPlane({0, 0, 0}, {0, 0, 1}, {1, 2, 3}, {0, 0, -1}, hit, parameter);
  check(intersects && nearVector(hit, {1, 2, 0}) && near(parameter, 3), "ray-plane hit");
  check(!geometry.rayHitsPlane({0, 0, 0}, {0, 0, 1}, {0, 0, 1}, {1, 0, 0}, hit, parameter),
        "parallel ray-plane miss");

  bool coincident = false;
  intersects = geometry.rayHitsTriangle({0, 0, 0}, {1, 0, 0}, {0, 1, 0},
                                        {0.25f, 0.25f, 1}, {0, 0, -1}, hit, parameter, coincident);
  check(intersects && nearVector(hit, {0.25f, 0.25f, 0}) && near(parameter, 1), "ray-triangle hit");
  check(!geometry.rayHitsTriangle({0, 0, 0}, {1, 0, 0}, {0, 1, 0},
                                  {2, 2, 1}, {0, 0, -1}, hit, parameter, coincident), "ray-triangle miss");

  const std::vector<float> vertices = {-2, 1, 4, 6, -3, 2, 0, 5, -2};
  glm::vec3 maximum, minimum, center;
  check(geometry.caculateMaxAndMinCoordinateValue(vertices, maximum, minimum, 3)
        && nearVector(maximum, {6, 5, 4}) && nearVector(minimum, {-2, -3, -2}), "bounds");
  check(geometry.getBoundingBoxCenter(vertices, center) && nearVector(center, {2, 1, 1}), "bounds center");

  double x = 750, y = 100;
  int view = -1;
  geometry.coordinateMapping(x, y, 1000, 600, view);
  check(view == 3 && near(static_cast<float>(x), 500) && near(static_cast<float>(y), 200),
        "four-view coordinate mapping");
  return failures == 0 ? 0 : 1;
}
