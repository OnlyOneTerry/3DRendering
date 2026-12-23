#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <vector>


class GeometryMath
{
public:

  struct Ray {//一点和一个方向向量
    glm::vec3 p0;
    glm::vec3 u;
  };

  struct Plane
  {
    glm::vec3 p1;
    glm::vec3 n;
  };

public:
  GeometryMath();
  ~GeometryMath();

  // 模型坐标更新
  void modelPostionUpdate(std::vector<float>& vector_data, glm::mat4 transformation_matrix);

  float length(glm::vec3 vec);

  void crossProduct(glm::vec3 vector_A, glm::vec3 vector_B, glm::vec3& vector_result);

  void subtract(glm::vec3 point_end, glm::vec3 point_start, glm::vec3& vec_result);

  float distanceBetweenTwoPoints(glm::vec3 point_1, glm::vec3 point_2);

  bool sameHalfSpace(glm::vec3 point_1, glm::vec3 point_2, glm::vec3 plane_point,
                     glm::vec3 plane_normal);

  float lineHitsLine(glm::vec3 line_0_point, glm::vec3 line_0_vector, float& line_0_param,
                     glm::vec3 line_1_point, glm::vec3 line_1_vector, float& line_1_param, glm::vec3& hit);

  bool rayHitsTriangle(glm::vec3 point_0, glm::vec3 point_1, glm::vec3 point_2, glm::vec3 ray_origin,
                       glm::vec3 ray_vector,
                       glm::vec3& hit, float& param, bool& coincident);

  bool rayHitsLineSegment(glm::vec3 line_start, glm::vec3 line_end, float line_width,
                          glm::vec3 ray_origin, glm::vec3 ray_vector,
                          glm::vec3& hit, float& param);


  bool rayHitsPlane(glm::vec3 plane_point, glm::vec3 plane_normal, glm::vec3 ray_origin,
                    glm::vec3 ray_vector,
                    glm::vec3& hit, float& param);

  float lineSegmentDistance(glm::vec3 p1, glm::vec3 p2, glm::vec3 q1, glm::vec3 q2,
                            float& line_0_param,
                            float& line_1_param);
  //包围盒面
  bool caculateBoundingBoxVertices(const std::vector<float>& vertices,
                                   std::vector<float>& bounding_box_vertices);
  //包围盒线框（顺次连接线）
  bool caculateBoundingBoxVertices2(const std::vector<float>& vertices,
    std::vector<float>& bounding_box_vertices);

  bool getBoundingBoxCenter(const std::vector<float>& vertices,glm::vec3& center);

  bool caculateMaxOrMinCoordinateValue(const std::vector<float>& vertices, float& x, float& y,
                                       float& z, int step, bool is_min);

  bool caculateMaxAndMinCoordinateValue(const std::vector<float>& vertices, glm::vec2& x,
                                        glm::vec2& y, glm::vec2& z, int step);

  bool caculateMaxAndMinCoordinateValue(const std::vector<float>& vertices, glm::vec3& max_pos,
                                        glm::vec3& min_pos, int step);

  bool caculate3DCoordinateSumValue(const std::vector<float>& vertices, glm::vec3& sum, int step);

  bool caculate3DCoordinateAverageValue(const std::vector<float>& vertices, glm::vec3& average_value,
                                        int step);

  bool intersectTriangle(const glm::vec3& orig, const glm::vec3& dir,
                         glm::vec3& v0, glm::vec3& v1, glm::vec3& v2,
                         float* t, float* u, float* v);

  glm::mat4 rotateArbitraryLine(glm::vec3 v1, glm::vec3 v2, float theta);

  // 坐标映射
  void coordinateMapping(double& xpos, double& ypos, float width, float height, int& type);

  glm::vec3 bezierPoint(int i, int j, float u);

  glm::vec3 bezierDeCasteljaus(float u);

  std::vector<glm::vec3> getBezierCurvePoints(const std::vector<glm::vec3>& control_points,
      int degree);

  glm::vec3 RayPlaneIntersection(Ray ray, Plane plane)
  {
    glm::vec3 p;
    float t;
    t = (glm::dot(plane.n, plane.p1) - glm::dot(plane.n, ray.p0)) / glm::dot(plane.n, ray.u);
    p = ray.p0 + t * ray.u;
    return p;
  }
private:
  std::vector<glm::vec3> bezier_control_points;

};