#include "geometryMath/GeometryMath.h"
#include <cmath>
#include <iostream>
#include <algorithm>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/intersect.hpp>

static float near_zero = 1e-9f;

GeometryMath::GeometryMath()
{

}

GeometryMath::~GeometryMath()
{

}

void GeometryMath::subtract(glm::vec3 point_end, glm::vec3 point_start, glm::vec3& vec_result)
{
  vec_result.x = point_end.x - point_start.x;
  vec_result.y = point_end.y - point_start.y;
  vec_result.z = point_end.z - point_start.z;
}

float GeometryMath::distanceBetweenTwoPoints(glm::vec3 point_1, glm::vec3 point_2)
{
  glm::vec3 distance_vec;
  subtract(point_1, point_2, distance_vec);
  return length(distance_vec);
}

void GeometryMath::crossProduct(glm::vec3 vector_A, glm::vec3 vector_B, glm::vec3& vector_result)
{
  vector_result.x = vector_A.y * vector_B.z - vector_A.z * vector_B.y;
  vector_result.y = vector_A.z * vector_B.x - vector_A.x * vector_B.z;
  vector_result.z = vector_A.x * vector_B.y - vector_A.y * vector_B.x;
}

float GeometryMath::length(glm::vec3 vec)
{
  return (float)std::sqrt(vec.x * vec.x + vec.y * vec.y + vec.z * vec.z);
}

float dotProduct(glm::vec3 vec1, glm::vec3 vec2)
{
  return vec1.x * vec2.x + vec1.y * vec2.y + vec1.z * vec2.z;
}

glm::vec3 normalize(glm::vec3& vector)
{
  float len = length(vector);

  if (len > near_zero)
  {
    for (int i = 0; i < 3; i++)
    {
      vector[i] /= len;
    }
  }

  return vector;
}

bool GeometryMath::sameHalfSpace(glm::vec3 point_1, glm::vec3 point_2, glm::vec3 plane_point,
                                 glm::vec3 plane_normal)
{
  // Do 2 points lie in the same half-space defined by the given plane?
  glm::vec3 vector_1, vector_2;
  subtract(point_1, plane_point, vector_1);  // point0与point1形成的向量
  subtract(point_2, plane_point, vector_2);  // hit与point1形成的向量

  if (dotProduct(vector_1, plane_normal) * dotProduct(vector_2,
      plane_normal) < 0)  // vector10与normal21点乘*hit1与normal21点乘 cos值是否同号
  {
    return false;
  }

  return true;
}


bool GeometryMath::rayHitsPlane(glm::vec3 plane_point, glm::vec3 plane_normal, glm::vec3 ray_origin,
                                glm::vec3 ray_vector,
                                glm::vec3& hit, float& param)
{
  // Find the intersection of a ray with a plane.
  // 1. 根据ray原点与任意平面点point0的连线求出垂直距离drop的大小。
  // 2. 根据drop的长度以及drop与ray的角度，求出ray原点到hit点的距离，由此再求出交点坐标
  // 3. 这里面param的含义是射线被平面截断后射线的长度，也就是ray原点到hit点的距离
  float plane_normal_length = length(plane_normal);

  if (plane_normal_length < near_zero)
  {
    return false;
  }

  glm::vec3 plane_normal_normalized;

  for (int i = 0; i < 3; i++)
  {
    plane_normal_normalized[i] = plane_normal[i] /
                                 plane_normal_length;  // 归一化是为了点乘投影结果忽略掉法向量长度
  }

  glm::vec3 ray_plane_vector;

  subtract(plane_point, ray_origin, ray_plane_vector);  // point0与射线起始点的向量，

  // drop是射线到平面点point0的向量在平面法线方向的投影大小，也就是射线原点到平面垂直距离
  float drop = dotProduct(plane_normal_normalized, ray_plane_vector);

  glm::vec3 drop_vector;

  for (int i = 0; i < 3; i++)
  {
    drop_vector[i] = drop * plane_normal_normalized[i];
  }

  // dropVector的方向与平面法向量平行，长度就是射线起始点到平面的垂直距离
  float drop_vector_length = length(drop_vector);

  if (drop_vector_length < near_zero) // 点到平面的垂直距离接近于0
  {
    for (int i = 0; i < 3; i++)
    {
      hit[i] = ray_origin[i];
    }

    param = 0.0f;
    return true;   // 这里return true了，距离为0，与平面的hit点也就是射线原点
  }

  // 过了if后面是正常长度的drop了
  glm::vec3 drop_unit_vector;

  for (int i = 0; i < 3; i++)
  {
    drop_unit_vector[i] = drop_vector[i] / drop_vector_length;
  }


  glm::vec3 ray_unit_vector;

  for (int i = 0; i < 3; i++)
  {
    ray_unit_vector[i] = ray_vector[i];
  }

  normalize(ray_unit_vector);

  float dot = dotProduct(drop_unit_vector,
                         ray_unit_vector);  // 两个单位向量相乘求出cos的值

  if (std::abs(dot) < near_zero)
  {
    return false;
  }

  param = drop_vector_length / dot;  // 根据cos值，求出来从ray的原点，到hit点的长度

  if (param < 0)
  {
    return false;
  }

  for (int i = 0; i < 3; i++)
  {
    hit[i] = ray_origin[i] + param *
             ray_unit_vector[i];  // 从ray的起点为原点，加上ray的单位向量乘以ray的长度
  }

  return true;
}

// Determine whether a ray intersect with a triangle
// Parameters
// orig: origin of the ray
// dir: direction of the ray
// v0, v1, v2: vertices of triangle
// t(out): weight of the intersection for the ray
// u(out), v(out): barycentric coordinate of intersection

bool GeometryMath::intersectTriangle(const glm::vec3& orig, const glm::vec3& dir,
                                     glm::vec3& v0, glm::vec3& v1, glm::vec3& v2,
                                     float* t, float* u, float* v)
{
  // E1
  glm::vec3 E1 = v1 - v0;

  // E2
  glm::vec3 E2 = v2 - v0;

  // P
  glm::vec3 P;
  crossProduct(dir, E2, P);

  // determinant
  float det = dotProduct(E1, P);

  // keep det > 0, modify T accordingly
  glm::vec3 T;

  if (det > 0)
  {
    T = orig - v0;
  }
  else
  {
    T = v0 - orig;
    det = -det;
  }

  // If determinant is near zero, ray lies in plane of triangle
  if (det < 0.0001f)
  {
    return false;
  }

  // Calculate u and make sure u <= 1
  *u = dotProduct(T, P);

  if (*u < 0.0f || *u > det)
  {
    return false;
  }

  // Q
  glm::vec3 Q;
  crossProduct(T, E1, Q);

  // Calculate v and make sure u + v <= 1
  *v = dotProduct(dir, Q);

  if (*v < 0.0f || *u + *v > det)
  {
    return false;
  }

  // Calculate t, scale parameters, ray intersects triangle
  *t = dotProduct(E2, Q);

  float fInvDet = 1.0f / det;
  *t *= fInvDet;
  *u *= fInvDet;
  *v *= fInvDet;

  return true;
}

// 射线与三角面检测
bool GeometryMath::rayHitsTriangle(glm::vec3 point_0, glm::vec3 point_1, glm::vec3 point_2,
                                   glm::vec3 ray_origin, glm::vec3 ray_vector,
                                   glm::vec3& hit, float& param, bool& coincident)
{
  float t, u, v;

  if (intersectTriangle(ray_origin, ray_vector, point_0, point_1, point_2, &t, &u, &v))
  {
    hit = ray_origin + ray_vector * t;
    param = t;
    return true;
  }
  else
  {
    return false;
  }

  //glm::vec3 position;
  //if (glm::intersectLineTriangle(ray_origin, ray_vector, point0, point1, point2, position))
  //{
  //  hit = position;
  //  return true;
  //}
  //else
  //  return false;

  //bool answer = true;
  //bool hit_plane = false;
  //coincident = false;

  //glm::vec3 planeNormal;
  //glm::vec3 vector01;
  //glm::vec3 vector02;
  //// 三个点构成两个向量
  //subtract(point1, point0, vector01);
  //subtract(point2, point0, vector02);

  //crossProduct(vector01, vector02, planeNormal);  // 求取三角面的法向量

  //// 求取射线与三角所在平面的交点，这里面返回的hit就是与平面的交点。
  //hit_plane = answer = RayHitsPlane(point0, planeNormal, ray_origin, ray_vector, hit, param);
  //if (answer)
  //{
  //  glm::vec3 vector21, normal21;
  //  subtract(point1, point2, vector21);
  //  crossProduct(vector21, planeNormal, normal21);   // normal21是经过vector21与三角面法向量形成的面的法向量
  //  answer = sameHalfSpace(point0, hit, point1, normal21);    // point0与hit点在plane21的同一侧
  //  if (answer)
  //  {
  //    glm::vec3 normal20;
  //    crossProduct(vector02, planeNormal, normal20);
  //    answer = sameHalfSpace(point1, hit, point2, normal20);  // point1与hit点在plane20的同一侧
  //  }
  //  if (answer)
  //  {
  //    glm::vec3 vector10, normal10;
  //    subtract(point0, point1, vector10);
  //    crossProduct(vector10, planeNormal, normal10);
  //    answer = sameHalfSpace(point2, hit, point0, normal10);  // point2与hit点在plane10的同一侧
  //  }
  //}
  //// 到这里为止，前面如果想要hit点在三角形里面，需要三角的三个顶点跟hit点都在-对面边-形成的垂直面的同一侧
  //// 如果这里的answer是true，就说明跟三角形相交了，返回的hit就是交点。
  //bool coin = false;
  //// hit到平面上了，但是没有完全在三角形内部的情况，coincident应该没起作用
  //if (hit_plane && (!answer || coincident) && hit == ray_origin)  // hit==ray_origin表示距离很近，或者说param==0
  //{
  //  glm::vec3 planeUnitNormal;
  //  for (int i = 0; i < 3; i++)
  //    planeUnitNormal[i] = planeNormal[i];
  //  normalize(planeUnitNormal);
  //  glm::vec3 rayUnitVector;
  //  for (int i = 0; i < 3; i++)
  //    rayUnitVector[i] = ray_vector[i];
  //  normalize(rayUnitVector);
  //  // ray单位向量与平面单位法向量接近于垂直，也就是ray与三角面所在面是平行关系，更进一步说是ray完全在平面里面
  //  if (std::abs(dotProduct(rayUnitVector, planeUnitNormal)) < nearZero)
  //  {
  //    coin = true;
  //    coincident = true;
  //  }
  //}
  //// 上一个if全部走完了才能进到这个if当中，coin应该是表示凑巧的意思，凑巧是平行包含关系
  //if (!answer && coin) {

  //  // 先判断01向量跟ray是否hit关系
  //  answer = RayHitsLineSegment(point0, point1, nearZero, ray_origin, ray_vector, hit, param);
  //  glm::vec3 betterHit;
  //  float betterParam = 0;
  //  bool betterAnswer;
  //  if (!answer)  // 如果01没有hit到，再判断12向量
  //    answer = RayHitsLineSegment(point1, point2, nearZero, ray_origin, ray_vector, hit, param);
  //  else // 如果01有hit到，那么判断12是否有更好的结果
  //  {
  //    betterAnswer = RayHitsLineSegment(point1, point2, nearZero, ray_origin, ray_vector, betterHit, betterParam);
  //    if (betterAnswer && betterParam < param) // 如果12有hit到，并且param更优
  //    {
  //      for (int i = 0; i < 3; i++)
  //        hit[i] = betterHit[i];
  //      param = betterParam;
  //    }
  //  }
  //  if (!answer)  // 如果01和12都没有hit到，在去判断02是否hit到
  //    answer = RayHitsLineSegment(point0, point2, nearZero, ray_origin, ray_vector, hit, param);
  //  else   // 如果12有hit到，判断02是否有更好的结果
  //  {
  //    betterAnswer = RayHitsLineSegment(point0, point2, nearZero, ray_origin, ray_vector, betterHit, betterParam);
  //    if (betterAnswer && betterParam < param)
  //    {
  //      for (int i = 0; i < 3; i++)
  //        hit[i] = betterHit[i];
  //      param = betterParam;
  //    }
  //  }
  //}
  //return answer;
}

float GeometryMath::lineHitsLine(glm::vec3 line_0_point, glm::vec3 line_0_vector,
                                 float& line_0_param,
                                 glm::vec3 line_1_point, glm::vec3 line_1_vector, float& line_1_param, glm::vec3& hit)
{
  glm::vec3 vector_1_to_0;
  subtract(line_0_point, line_1_point, vector_1_to_0);  // 两个向量0和1起始点连接的向量
  float dot_01 = dotProduct(line_0_vector, line_1_vector);
  float dot_00 = dotProduct(line_0_vector, line_0_vector);
  float dot_11 = dotProduct(line_1_vector, line_1_vector);
  glm::vec3 hit_1;

  if (std::abs(dot_01) < near_zero)  // 两个向量0和1垂直，
  {
    glm::vec3 negate_line_0_Vector;

    for (int i = 0; i < 3; i++)
    {
      negate_line_0_Vector[i] = -line_0_vector[i];
    }

    line_0_param = dotProduct(negate_line_0_Vector,
                              vector_1_to_0) / std::sqrt(dot_00);  // 01在0上面的投影长度再比上0的长度
    line_1_param = dotProduct(line_1_vector,
                              vector_1_to_0) / std::sqrt(
                     dot_11);   // 01在1上面的投影长度再比上1的长度 好像有问题这里
  }
  else  // 不垂直的情况
  {
    float d = dot_01 / dot_00 - dot_11 / dot_01;

    if (std::abs(d) < near_zero)   // d=0是两个向量是平行的情况
    {
      line_0_param = 0.0f;
      line_1_param = dotProduct(line_1_vector,
                                vector_1_to_0) / dot_11;   // 01在1上面的投影长度再比上1的长度
    }
    else  // 不垂直也不平行的情况
    {
      // 下面这个地方是重点：需要公式推导
      // 分母上面可以舍掉l1的模
      line_1_param = (dotProduct(line_0_vector, vector_1_to_0) / dot_00 - dotProduct(line_1_vector,
                      vector_1_to_0) / dot_01) / d;
      // 分母上面可以舍掉l0的模
      line_0_param = line_1_param * dot_01 / dot_00 - dotProduct(line_0_vector, vector_1_to_0) / dot_00;
    }
  }

  for (int i = 0; i < 3; i++)
  {
    hit[i] = line_0_point[i] + line_0_param *
             line_0_vector[i];  // 从Line0point开始，沿着line0方向，长度为line0Param*|L0|位置的点
    hit_1[i] = line_1_point[i] + line_1_param *
               line_1_vector[i];  // 从Line1point开始，沿着line1方向，长度为line1Param*|L1|位置的点
  }

  glm::vec3 distance_vector;
  subtract(hit, hit_1, distance_vector);  // 上述两个点之间的距离
  return length(distance_vector);
}


float vecLengthSquare(glm::vec3 vec)
{
  return vec[0] * vec[0] + vec[1] * vec[1] + vec[2] * vec[2];
}

// 射线与线检测
bool GeometryMath::rayHitsLineSegment(glm::vec3 line_start, glm::vec3 line_end, float line_width,
                                      glm::vec3 ray_origin, glm::vec3 ray_vector,
                                      glm::vec3& hit, float& param)
{
  float line_param = 0;
  glm::vec3 line_vector;
  subtract(line_end, line_start, line_vector);   // 构建被hit的直线向量
  // ray与被hit的line求最小距离

  //float distance = lineSegmentDistance(lineStart, lineEnd, ray_origin, ray_origin + ray_vector, lineParam, param);
  //return distance < lineWidth;

  //线与线最短距离小于线的宽度，两个param在正常范围内就满足条件。
  float distance = lineHitsLine(line_start, line_vector, line_param, ray_origin, ray_vector, param,
                                hit);
  return (distance < line_width && (line_param <= 1.0 + near_zero && line_param >= -near_zero) &&
          (param >= -near_zero));


  //l1: P1 = R1 + t1v1; line
  //l2: P2 = R2 + t2v2;  ray

  //R1 就是lineStart
  //R2 就是ray_origin

  //也就是 p1 = line_start + t1 * line_vector;

  //       p2 = ray_origin + t2 * ray_vector;

  //  平行：v1×v2 = 0；
  //  异面：(R2 - R1, v1, v2) ≠ 0；
  //  相交：(R2 - R1, v1, v2) ＝ 0且v1×v2 ≠ 0。


  //std::cout << "ray_origin" << std::endl;

  //for (int i = 0; i < 3; i++)
  //{
  //  std::cout << ray_origin[i] << std::endl;
  //}

  //auto line_vector = lineEnd - lineStart;


  ////单位化两个向量
  //normalize(line_vector);
  //normalize(ray_vector);


  //glm::vec3 cross_product_vector;
  //crossProduct(line_vector, ray_vector, cross_product_vector);

  //if (cross_product_vector == glm::vec3(0, 0, 0))
  //{
  //  //两向量平行
  //  std::cout << "平行" << std::endl;
  //  return false;
  //}
  //else
  //{
  //  crossProduct(line_vector, ray_vector, cross_product_vector);
  //  //这个地方不应该直接写成0
  //  auto dotp = dotProduct(cross_product_vector, ray_origin - lineStart);

  //  if (std::abs(dotProduct(cross_product_vector, ray_origin - lineStart)) > 0.03)
  //  {
  //    //异面
  //    //std::cout << dotProduct(cross_product_vector, ray_vector) << std::endl;
  //    //std::cout << "异面" << std::endl;
  //    //std::cout << dotp << std::endl;

  //    return false;
  //  }
  //  else
  //  {
  //    //std::cout << "dotp:" << dotp << std::endl;
  //    //相交
  //    //和直线相交了，那么必须求出其中相交的点
  //    //t1 = (R1 - R2)×v2 / (v2×v1)，t2 = (R2 - R1)×v1 / (v1×v2)
  //    glm::vec3 cross_product_vector1;
  //    crossProduct(ray_vector, line_vector, cross_product_vector1);
  //    crossProduct(lineStart - ray_origin, ray_vector, cross_product_vector);

  //    auto t1 = std::sqrt(vecLengthSquare(cross_product_vector) / vecLengthSquare(cross_product_vector1));

  //    auto p11 = lineStart + t1 * (line_vector);
  //    auto p12 = lineStart - t1 * (line_vector);


  //    //std::cout << "p1:" << std::endl;
  //    //for (int i = 0; i < 3; i++)
  //    //{
  //    //  std::cout << p1[i] << std::endl;
  //    //}

  //    crossProduct(line_vector, ray_vector, cross_product_vector1);
  //    crossProduct(ray_origin - lineStart, line_vector, cross_product_vector);

  //    auto t2 = std::sqrt(vecLengthSquare(cross_product_vector) / vecLengthSquare(cross_product_vector1));

  //    auto p2 = ray_origin + t2 * (ray_vector);

  //    glm::vec3 p1;
  //    if (std::abs(p11[0] - p2[0]) < 0.005f)
  //    {
  //      p1 = p11;
  //    }
  //    else
  //      p1 = p12;


  //    if (lineStart[0] > lineEnd[0])
  //    {
  //      auto t = lineStart[0];
  //      lineStart[0] = lineEnd[0];
  //      lineEnd[0] = t;
  //    }

  //    std::cout << "p1:" << std::endl;
  //    for (int i = 0; i < 3; i++)
  //    {
  //      std::cout << p1[i] << std::endl;
  //    }

  //    std::cout << "p2:" << std::endl;
  //    for (int i = 0; i < 3; i++)
  //    {
  //      std::cout << p2[i] << std::endl;
  //    }

  //    std::cout << "linestart:" << std::endl;
  //    for (int i = 0; i < 3; i++)
  //    {
  //      std::cout << lineStart[i] << std::endl;
  //    }

  //    std::cout << "lineEnd:" << std::endl;
  //    for (int i = 0; i < 3; i++)
  //    {
  //      std::cout << lineEnd[i] << std::endl;
  //    }

  //    auto line_start2p1 = p1 - lineStart;
  //    auto line_start2p1_length = length(line_start2p1);

  //    auto le = length(lineEnd - lineStart);
  //    if (line_start2p1_length > length(lineEnd - lineStart))
  //    {
  //      return false;
  //    }
  //    else
  //    {
  //      //判断方向
  //      if (dotProduct(line_start2p1, line_vector) < 0)
  //        return false;
  //    }
  //    return true;



  //    //if (p1[0] > lineStart[0] && p1[0] < lineEnd[0])
  //    //{
  //    //  return true;
  //    //}
  //    //else if (p1[0] == lineStart[0] || p1[0] == lineEnd[0])
  //    //{
  //    //  //x是一样的
  //    //  return true;
  //    //}
  //    //else
  //    //  return false;

  //}
  //}
}

//s1 is line vector;
float dotToLineDistance(glm::vec3 s1, glm::vec3 p0, glm::vec3 p1, glm::vec3 p2, float& param)
{
  auto s = p2 - p1;
  float lambda = dotProduct(p0 - p1, s) / vecLengthSquare(s);

  if (lambda >= 0 && lambda <= 1)
  {
    param = lambda;

    return vecLengthSquare(p0 - p1 - lambda * s);
  }
  else
  {
    auto distance_vec_1 = p1 - p0;
    auto distance_vec_2 = p2 - p0;

    auto d_11 = vecLengthSquare(distance_vec_1);
    auto d_12 = vecLengthSquare(distance_vec_2);

    if (d_11 > d_12)
    {
      param = 0;
      return d_11;
    }
    else
    {
      param = 1;
      return d_12;
    }
  }
}

float GeometryMath::lineSegmentDistance(glm::vec3 p1, glm::vec3 p2, glm::vec3 q1, glm::vec3 q2,
                                        float& line_0_param, float& line_1_param)
{
  auto s1 = p2 - p1;
  auto s2 = q2 - q1;

  auto p1_minus_q1 = p1 - q1;

  float lambda1 = (dotProduct(s1, s2) * dotProduct(p1_minus_q1,
                   s2) - vecLengthSquare(s2) * dotProduct(p1_minus_q1, s1)) /
                  (vecLengthSquare(s1) * vecLengthSquare(s2) - dotProduct(s1, s2) * dotProduct(s1, s2));

  float lambda2 = (dotProduct(s1, s2) * dotProduct(p1_minus_q1,
                   s1) - vecLengthSquare(s1) * dotProduct(p1_minus_q1, s2)) /
                  (vecLengthSquare(s1) * vecLengthSquare(s2) - dotProduct(s1, s2) * dotProduct(s1, s2));

  if (lambda1 >= 0 && lambda1 <= 1 && lambda2 >= 0 && lambda2 <= 1)
  {
    line_0_param = lambda1;
    line_1_param = lambda2;

    return vecLengthSquare(p1 + lambda1 * s1 - q1 - lambda2 * s2);
  }
  else
  {
    float param_1 = -1.0;

    float param_2 = -1.0;

    float param_3 = -1.0;

    float param_4 = -1.0;

    float d_1 = dotToLineDistance(s1, q1, p1, p2, param_1);

    float d_2 = dotToLineDistance(s1, q2, p1, p2, param_2);

    float d_3 = dotToLineDistance(s2, p1, q1, q2, param_3);

    float d_4 = dotToLineDistance(s2, p2, q1, q2, param_4);

    std::vector<float> vec;

    vec.push_back(d_1);
    vec.push_back(d_2);
    vec.push_back(d_3);
    vec.push_back(d_4);

    auto ele = std::max_element(vec.begin(), vec.end());

    int j = 1;

    for (std::vector<float>::iterator i = vec.begin(); i != vec.end(); i++, j++)
    {
      if (ele == i)
      {
        if (j == 1)
        {
          line_0_param = 0;
          line_1_param = param_1;
        }

        if (j == 2)
        {
          line_0_param = 1;
          line_1_param = param_2;
        }

        if (j == 3)
        {
          line_0_param = param_3;
          line_1_param = 0;
        }

        if (j == 4)
        {
          line_0_param = param_4;
          line_1_param = 1;
        }

      }
    }

    return *ele;
  }
}

bool GeometryMath::caculateMaxOrMinCoordinateValue(const std::vector<float>& vertices, float& x,
    float& y, float& z, int step, bool is_min)
{
  if (vertices.size() < 3 || step < 3 || vertices.size() % step != 0)
  {
    return false;
  }

  x = vertices[0];
  y = vertices[1];
  z = vertices[2];

  for (decltype(vertices.size()) i = 0; i < vertices.size(); i += step)
  {
      if (is_min)
      {
        if (x > vertices[i])
        {
          x = vertices[i];
        }

        if (y > vertices[i + 1])
        {
          y = vertices[i + 1];
        }

        if (z > vertices[i + 2])
        {
          z = vertices[i + 2];
        }
      }
      else
      {
        if (x < vertices[i])
        {
          x = vertices[i];
        }

        if (y < vertices[i + 1])
        {
          y = vertices[i + 1];
        }

        if (z < vertices[i + 2])
        {
          z = vertices[i + 2];
        }
      }
  }

  return true;
}

bool GeometryMath::caculateMaxAndMinCoordinateValue(const std::vector<float>& vertices,
    glm::vec2& x, glm::vec2& y, glm::vec2& z, int step)
{
  if (vertices.size() < 3 || step < 3 || vertices.size() % step != 0)
  {
    return false;
  }

  x[0] = vertices[0];
  x[1] = vertices[0];

  y[0] = vertices[1];
  y[1] = vertices[1];

  z[0] = vertices[2];
  z[1] = vertices[2];

  for (decltype(vertices.size()) i = 0; i < vertices.size(); i += step)
  {
    if (i + 2 < vertices.size())
    {
      if (x[0] > vertices[i])
      {
        x[0] = vertices[i];
      }

      if (x[1] < vertices[i])
      {
        x[1] = vertices[i];
      }

      if (y[0] > vertices[i + 1])
      {
        y[0] = vertices[i + 1];
      }

      if (y[1] < vertices[i + 1])
      {
        y[1] = vertices[i + 1];
      }

      if (z[0] > vertices[i + 2])
      {
        z[0] = vertices[i + 2];
      }

      if (z[1] < vertices[i + 2])
      {
        z[1] = vertices[i + 2];
      }
    }
  }

  return true;
}

bool GeometryMath::caculateMaxAndMinCoordinateValue(const std::vector<float>& vertices,
    glm::vec3& max_pos, glm::vec3& min_pos, int step)
{
  glm::vec2 x, y, z;
  bool res = caculateMaxAndMinCoordinateValue(vertices, x, y, z, step);
  max_pos = { x[1], y[1], z[1] };
  min_pos = { x[0], y[0], z[0] };
  return res;
}

bool GeometryMath::caculate3DCoordinateSumValue(const std::vector<float>& vertices, glm::vec3& sum,
    int step)
{
  if (vertices.size() < 3 || step < 3 || vertices.size() % step != 0)
  {
    return false;
  }

  sum[0] = 0.0f;

  sum[1] = 0.0f;

  sum[2] = 0.0f;

  for (decltype(vertices.size()) i = 0; i < vertices.size(); i += step)
  {
    if (i + 2 < vertices.size())
    {

      sum[0] += vertices[i];
      sum[1] += vertices[i + 1];
      sum[2] += vertices[i + 2];
    }
  }

  return true;
}

bool GeometryMath::caculate3DCoordinateAverageValue(const std::vector<float>& vertices,
    glm::vec3& average_value, int step)
{
  if (step < 3)
  {
    return false;
  }

  glm::vec3 sum = { 0.0f, 0.0f, 0.0f };
  caculate3DCoordinateSumValue(vertices, sum, step);
  average_value.x = (float)(sum.x / (float)(vertices.size() / step));
  average_value.y = (float)(sum.y / (float)(vertices.size() / step));
  average_value.z = (float)(sum.z / (float)(vertices.size() / step));
  return true;
}

bool GeometryMath::caculateBoundingBoxVertices(const std::vector<float>& vertices,
    std::vector<float>& bounding_box_vertices)
{
  float x_min, y_min, z_min;
  float x_max, y_max, z_max;

  if (!caculateMaxOrMinCoordinateValue(vertices, x_min, y_min, z_min, 3, true))
  {
    return false;
  }

  if (!caculateMaxOrMinCoordinateValue(vertices, x_max, y_max, z_max, 3, false))
  {
    return false;
  }

  //1, x_min, y_min, z_max,
  //2, x_max, y_min, z_max,
  //3, x_max, y_min, z_min,
  //4, x_min, y_min, z_min,

  //5, x_min, y_max, z_max,
  //6, x_max, y_max, z_max,
  //7, x_max, y_max, z_min,
  //8, x_min, y_max, z_min,

  bounding_box_vertices.clear();

  bounding_box_vertices =
  {
    x_min, y_min, z_max,
    x_max, y_min, z_max,
    x_max, y_min, z_min,

    x_min, y_min, z_max,
    x_max, y_min, z_min,
    x_min, y_min, z_min,

    x_max, y_min, z_max,
    x_max, y_min, z_min,
    x_max, y_max, z_max,

    x_max, y_min, z_min,
    x_max, y_max, z_max,
    x_max, y_max, z_min,

    x_min, y_max, z_max,
    x_max, y_max, z_max,
    x_min, y_max, z_min,

    x_max, y_max, z_max,
    x_max, y_max, z_min,
    x_min, y_max, z_min,

    x_min, y_min, z_max,
    x_min, y_min, z_min,
    x_min, y_max, z_max,

    x_min, y_min, z_min,
    x_min, y_max, z_max,
    x_min, y_max, z_min,

    x_min, y_min, z_max,
    x_max, y_min, z_max,
    x_min, y_max, z_max,

    x_max, y_min, z_max,
    x_min, y_max, z_max,
    x_max, y_max, z_max,

    x_max, y_min, z_min,
    x_min, y_min, z_min,
    x_min, y_max, z_min,

    x_max, y_min, z_min,
    x_max, y_max, z_min,
    x_min, y_max, z_min
  };

  //for (auto v : bounding_box_vertices)
  //{
  //  std::cout << v << ",";
  //}
  //std::cout << std::endl;

  return true;
}

bool GeometryMath::caculateBoundingBoxVertices2(const std::vector<float>& vertices, std::vector<float>& bounding_box_vertices)
{
  float x_min, y_min, z_min;
  float x_max, y_max, z_max;

  if (!caculateMaxOrMinCoordinateValue(vertices, x_min, y_min, z_min, 3, true))
  {
    return false;
  }

  if (!caculateMaxOrMinCoordinateValue(vertices, x_max, y_max, z_max, 3, false))
  {
    return false;
  }

  glm::vec3 A = {x_min,y_max,z_max};
  glm::vec3 B = {x_min,y_max,z_min};
  glm::vec3 C = {x_max,y_max,z_min};
  glm::vec3 D = {x_max,y_max,z_max};
  glm::vec3 E = {x_min,y_min,z_max};
  glm::vec3 F = {x_min,y_min,z_min};
  glm::vec3 G = {x_max,y_min,z_min};
  glm::vec3 H = {x_max,y_min,z_max};
  
  std::vector<glm::vec3> points;
  points.push_back(A);
  points.push_back(B);
  points.push_back(C);
  points.push_back(D);
  points.push_back(E);
  points.push_back(F);
  points.push_back(G);
  points.push_back(H);

  std::vector<glm::vec3> boundbox_point_vec = {
    A,B,C,D,A,B,F,E,A,D,H,E,A,D,C,G,H,D,C,G,H,E,F,G,F,B,C,G
  };

  for (int i = 0; i < boundbox_point_vec.size(); i++)
  {
    bounding_box_vertices.push_back(boundbox_point_vec[i].x);
    bounding_box_vertices.push_back(boundbox_point_vec[i].y);
    bounding_box_vertices.push_back(boundbox_point_vec[i].z);
  }

  return true;
}

bool GeometryMath::getBoundingBoxCenter(const std::vector<float>& vertices,glm::vec3& center)
{
  float x_min, y_min, z_min;
  float x_max, y_max, z_max;

  if (!caculateMaxOrMinCoordinateValue(vertices, x_min, y_min, z_min, 3, true))
  {
    return false;
  }

  if (!caculateMaxOrMinCoordinateValue(vertices, x_max, y_max, z_max, 3, false))
  {
    return false;
  }

  center.x = (x_min + x_max) / 2.0f;
  center.y = (y_min + y_max) / 2.0f;
  center.z = (z_min + z_max) / 2.0f;

  return true;
}

void GeometryMath::modelPostionUpdate(std::vector<float>& vector_data,
                                      glm::mat4 transformation_matrix)
{

}

glm::mat4 GeometryMath::rotateArbitraryLine(glm::vec3 v_1, glm::vec3 v_2, float theta)
{
  glm::mat4 r_matrix;
  float a = v_1.x;
  float b = v_1.y;
  float c = v_1.z;

  glm::vec3 p_1 = v_2 - v_1;
  glm::vec3 p = glm::normalize(p_1);

  float u = p.x;
  float v = p.y;
  float w = p.z;

  float uu = u * u;
  float uv = u * v;
  float uw = u * w;
  float vv = v * v;
  float vw = v * w;
  float ww = w * w;
  float au = a * u;
  float av = a * v;
  float aw = a * w;
  float bu = b * u;
  float bv = b * v;
  float bw = b * w;
  float cu = c * u;
  float cv = c * v;
  float cw = c * w;

  float cos_theta = glm::cos(theta);
  float sin_theta = glm::sin(theta);

  r_matrix[0][0] = uu + (vv + ww) * cos_theta;
  r_matrix[0][1] = uv * (1 - cos_theta) + w * sin_theta;
  r_matrix[0][2] = uw * (1 - cos_theta) - v * sin_theta;
  r_matrix[0][3] = 0;

  r_matrix[1][0] = uv * (1 - cos_theta) - w * sin_theta;
  r_matrix[1][1] = vv + (uu + ww) * cos_theta;
  r_matrix[1][2] = vw * (1 - cos_theta) + u * sin_theta;
  r_matrix[1][3] = 0;

  r_matrix[2][0] = uw * (1 - cos_theta) + v * sin_theta;
  r_matrix[2][1] = vw * (1 - cos_theta) - u * sin_theta;
  r_matrix[2][2] = ww + (uu + vv) * cos_theta;
  r_matrix[2][3] = 0;

  r_matrix[3][0] = (a * (vv + ww) - u * (bv + cw)) * (1 - cos_theta) + (bw - cv) * sin_theta;
  r_matrix[3][1] = (b * (uu + ww) - v * (au + cw)) * (1 - cos_theta) + (cu - aw) * sin_theta;
  r_matrix[3][2] = (c * (uu + vv) - w * (au + bv)) * (1 - cos_theta) + (av - bu) * sin_theta;
  r_matrix[3][3] = 1;

  return r_matrix;
}


// 0:左上窗口 1：...
void GeometryMath::coordinateMapping(double& x_pos, double& y_pos, float width, float height,
                                     int& type)
{
  // width
  //------------------------
  //|          |           |
  //|   T0     |     P3    |
  //|          |           |
  //|----------------------|height
  //|          |           |
  //|   F1     |     R2    |
  //|          |           |
  //|----------------------|

  if (x_pos > (width / 2.0) && y_pos < (height / 2.0)) // P视口
  {
    x_pos = (float)(x_pos - width / 2.0) * 2;
    y_pos *= 2;
    type = 3; //
  }
  else if (x_pos < (width / 2.0) && y_pos < (height / 2.0))  // T视口
  {
    x_pos *= 2;
    y_pos *= 2;
    type = 0;
  }
  else if (x_pos < (width / 2.0) && y_pos > (height / 2.0)) // F视口
  {
    x_pos *= 2;
    y_pos = (float)(y_pos - height / 2.0) * 2;
    type = 1;
  }
  else//右视口
  {
    x_pos = (float)(x_pos - width / 2.0) * 2;
    y_pos = (float)(y_pos - height / 2.0) * 2;
    type = 2;
  }
}

glm::vec3 GeometryMath::bezierPoint(int i, int j, float u)
{
  if (i == 0)
  {
    return bezier_control_points[j];
  }
  else
  {
    return (1 - u) * bezierPoint(i - 1, j, u) + u * bezierPoint(i - 1, j + 1, u);
  }
}

glm::vec3 GeometryMath::bezierDeCasteljaus(float u)
{
  return bezierPoint(bezier_control_points.size() - 1, 0, u);
}

std::vector<glm::vec3> GeometryMath::getBezierCurvePoints(const std::vector<glm::vec3>&
    control_points, int degree)
{
  bezier_control_points = control_points;
  std::vector<glm::vec3> ret_point_vec;

  for (float i = 0; i < 1; i += 0.01)
  {
    ret_point_vec.push_back(bezierDeCasteljaus(i));
  }

  return ret_point_vec;
}