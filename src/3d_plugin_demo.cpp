#include <stdio.h>
#include<iostream>
#include <vector>
#include "rp_3d_plugin_interface.h"
#include <thread>
#include <fstream>
#include <string>
#include <ctime>
#include <chrono>
#ifdef _MSC_VER
#else
#include <cmath>
#endif 

void stringSplit(const std::string& str, const std::string& splits, std::vector<std::string>& res)
{
  if (str == "")
  {
    return;
  }

  //在字符串末尾也加入分隔符，方便截取最后一段
  std::string strs = str + splits;
  size_t pos = strs.find(splits);
  int step = splits.size();

  // 若找不到内容则字符串搜索函数返回 npos
  while (pos != strs.npos)
  {
    std::string temp = strs.substr(0, pos);
    res.push_back(temp);
    //去掉已分割的字符串,在剩下的字符串中进行分割
    strs = strs.substr(pos + step, strs.size());
    pos = strs.find(splits);
  }
}


void crossProduct(Rp3dVec3f vector_A, Rp3dVec3f vector_B, Rp3dVec3f& vector_result)
{
  vector_result.x = vector_A.y * vector_B.z - vector_A.z * vector_B.y;
  vector_result.y = vector_A.z * vector_B.x - vector_A.x * vector_B.z;
  vector_result.z = vector_A.x * vector_B.y - vector_A.y * vector_B.x;
}

std::vector<Rp3dVec3f> generateDynamicWavePoints3D(float width, float height, float depth, float waveFrequency, float waveAmplitude, float timeStep) {
  std::vector<Rp3dVec3f> points;

  int numColumns = static_cast<int>(width) + 1;
  int numRows = static_cast<int>(height) + 1;

  for (int row = 0; row < numRows; ++row) {
    for (int col = 0; col < numColumns; ++col) {
      float x = col;
      float y = row;
      float z = waveAmplitude * std::sin(waveFrequency * (x + y + timeStep));

      points.push_back({ x, y, z });
    }
  }

  return points;
}

void loadMesh(std::string file_path)
{

  std::ifstream readFile;
  readFile.open(file_path, std::ios::in);

  //Rp3dVec3f* points = new Rp3dVec3f[10000];
  std::vector<Rp3dVec3f> points;
  int index = 0;

  if (readFile.is_open())
  {
    std::cout << "loadMesh 文件打开成功！" << std::endl;
    std::string str;

    while (getline(readFile, str))
    {
      std::vector<std::string> res;
      stringSplit(str, " ", res);
      Rp3dVec3f tempPoint;
      tempPoint.x = stof(res.at(0));
      tempPoint.y = stof(res.at(1));
      tempPoint.z = stof(res.at(2));
      //points[index] = tempPoint;
      points.push_back(tempPoint);
      index++;
    }
    std::cout << "loadMesh index is :" << index << std::endl;
  }
  //Rp3dVec4f color = { 1.0,1.0,1.0,1.0 };
  //int id = rpEngineLoadMesh(points, index);
  rpEngineLoadMesh(points.data(), points.size());
  Rp3dVec4f color = { 1.0,1.0,0.0,1.0 };
  rpEngineLoadMeshNormal(points.data(), points.size(), &color, 10);
}

void loadLine(std::string file_path)
{
  std::vector<std::vector<Rp3dVec3f>> line_vec;

  std::ifstream readFile;
  readFile.open(file_path, std::ios::in);

  if (readFile.is_open())
  {
    std::cout << "loadMesh 文件打开成功！" << std::endl;
    std::string str;

    std::vector<Rp3dVec3f> point_vec;

    while (getline(readFile, str))
    {

      if (str == "next")
      {
        if (point_vec.size() > 0)
        {
          line_vec.push_back(point_vec);
          point_vec.clear();
        }
        continue;
      }

      std::vector<std::string> res;
      stringSplit(str, " ", res);
      Rp3dVec3f tempPoint;
      tempPoint.x = stof(res.at(0));
      tempPoint.y = stof(res.at(1));
      tempPoint.z = stof(res.at(2));
      point_vec.push_back(tempPoint);
    }
  }

  Rp3dVec4f color = { 1.0,1.0,0.0,1.0f };

  for (int i = 0; i < line_vec.size(); i++)
  {
    rpEngineAddLine(line_vec[i].data(), line_vec[i].size(), &color);
  }
}

void loadCloudPoints(std::string file_path)
{
  std::ifstream readFile;
  readFile.open(file_path, std::ios::in);

  if (readFile.is_open())
  {
    //std::cout << "文件打开成功！" << std::endl;
    std::string str;
    std::vector<Rp3dVec3f> points;
    int index = 0;

    while (getline(readFile, str))
    {
      //if (index > 308)break;
      std::vector<std::string> res;
      stringSplit(str, " ", res);
      Rp3dVec3f tempPoint;
      tempPoint.x = stof(res.at(0));
      tempPoint.y = stof(res.at(1));
      tempPoint.z = stof(res.at(2));
      points.push_back(tempPoint);
      index++;
    }
    std::cout << "point cloud size is " << points.size() << std::endl;
    Rp3dVec4f point_color = { 1.0f, 0.0f, 1.0f, 1.0f };
    int id = rpEngineAddPoint(points.data(), index, &point_color);
    rpEngineSetPointSize(id, 5);
  }
  else
  {
    std::cout << "文件打开失败！" << std::endl;
  }

  readFile.close();
}

void testSetMatrix()
{
  rpEngineCreateWindow();

  Rp3dVec3f p11 = { -10.0f, 0.0f,   0.0f };
  Rp3dVec3f p21 = { 10.0f, 0.0f,   0.0f };
  Rp3dVec3f p31 = { 10.0f, 20.0f, 0.0f };
  Rp3dVec3f p41 = { -10.0f, 20.0f, 0.0f };
  Rp3dVec3f p51 = { 20.0f, 10.0f, 0.0f };
  Rp3dVec3f p61 = { 0.0f, 0.0f,   20.0f };
  Rp3dVec3f points1[6];
  points1[0] = p11;
  points1[1] = p21;
  points1[2] = p31;
  points1[3] = p41;
  points1[4] = p51;
  points1[5] = p61;

  Rp3dVec3i p00[4];
  p00[0] = { 0, 2, 3 };
  p00[1] = { 0, 1, 3 };
  p00[2] = { 1, 3, 4 };
  p00[3] = { 2, 3, 5 };
  auto id = rpEngineLoadMeshWithIndex(points1, 6, p00, 2);

  //Rp3dPosef ref;
  //ref.origin = { 1.0f, 0.0f, 0.0f };
  //ref.axis_x = { 1.0f, 0.0f, 0.0f };
  //ref.axis_y = { 0.0f, 1.0f, 0.0f };
  //Rp3dVec3f gridNormal = { 0.0f, 0.0f, 1.0f };
  //Rp3dVec4f gridColor = { 1, 0, 1, 0.5 };
  //rpEngineAddGrid(2, 2, 20, 20, &ref.origin, &gridNormal, &ref.axis_x, &gridColor, 3);


  float matrix[16] =
  {
    1.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.7f, -0.7f, 1.0f,
    0.0f, 0.7f, 0.7f, 0.0f,
    0.0f, 0.0f, 0.0f, 1.0f,
  };


  rpEngineSetObjectMatrixByType(id, matrix, 0);

  while (1);
}

void testAddNurbs()
{
  rpEngineCreateWindow();
  std::vector<Rp3dVec3f> cv_vec;
  Rp3dVec3f point1{ -13.721898673094621, -22.279692098958073, 0.0f };
  Rp3dVec3f point2{ -4.8376697846201537, -27.692348756443664, 0.0f };
  Rp3dVec3f point3{ -2.51479422056682, -23.672471181833558, 0.0f };
  Rp3dVec3f point4{ 3.4752960326418929, -34.775327731405973, 0.0f };
  Rp3dVec3f point5{ 11.577534654539011, -22.52498169943857, 0.0f };

  cv_vec.push_back(point1);
  cv_vec.push_back(point2);
  cv_vec.push_back(point3);
  cv_vec.push_back(point4);
  cv_vec.push_back(point5);

  std::vector<float> weights{ 1, 1, 1, 1, 1 };
  std::vector<float> knots{ 0, 0, 0, 0, 0.5f, 1, 1, 1, 1 };

  Rp3dVec4f color{ 1.0f, 0.0f, 0.0f, 1.0f };

  rpEngineAddNurbsCurve(cv_vec.data(), cv_vec.size(),
    weights.data(), weights.size(), knots.data(), knots.size(), 3, &color);

  while (1);
}

void testAddBezier()
{
  rpEngineCreateWindow();


  std::vector<Rp3dVec3f> bezier_control_points;
  Rp3dVec3f point1{ 10, 5, 0 };
  Rp3dVec3f point2{ 10, 20, 0 };
  Rp3dVec3f point3{ 40, 10, 0 };
  Rp3dVec3f point4{ 60, 30, 0 };
  Rp3dVec3f point5{ 32, 55, 0 };
  bezier_control_points.push_back(point1);
  bezier_control_points.push_back(point2);
  bezier_control_points.push_back(point3);
  bezier_control_points.push_back(point4);
  bezier_control_points.push_back(point5);

  Rp3dVec4f color{ 1.0f, 0.0f, 0.0f, 1.0f };

  rpEngineAddBezierCurve(bezier_control_points.data(),
    bezier_control_points.size(), bezier_control_points.size() - 1, &color);


  while (1);

}

void createLine()
{

  Rp3dVec3f points[1000];
  Rp3dVec4f color = { 1.0f, 0.0f, 1.0f, 1.0f };

  for (int i = 0; i < 1000; i++)
  {
    points[i].x = rand() % 10;
    points[i].y = rand() % 10;
    points[i].z = rand() % 10;
  }

  //int id = rpEngineAddPoint(points, 1000, &color);

  int id = -1;

  //id = rpEngineAddPolyline(points, 10, &color);

  Rp3dVec3f point2[10];

  for (int i = 0; i < 10; i++)
  {
    point2[i].x = i;
    point2[i].y = i;
    point2[i].z = i;
  }

  id = rpEngineAddLine(points, 10, &color);

  rpEngineUpdateLine(id, points, 10);

}

void createPoint()
{
  Rp3dVec3f single_point = { 2,2,2 };
  Rp3dVec4f cl = { 1.0,1.0,0.0,1.0 };
  rpEngineAddSinglePoint(&single_point, &cl);
}

void loadMeshByFiles()
{
  //loadMesh("E:/light1.txt");
  //loadMesh("E:/light2.txt");
  //loadMesh("E:/light3.txt");
  //loadMesh("E:/light4.txt");
  //loadMesh("E:/light5.txt");
  //loadMesh("E:/light6.txt");
  //loadMesh("E:/light7.txt");
  //loadMesh("E:/light8.txt");
  //loadMesh("E:/light9.txt");
  //loadMesh("E:/light10.txt");
}

void loadMesh()
{
  Rp3dVec3f p11 = { -10.0f, 0.0f,   0.0f };
  Rp3dVec3f p21 = { 10.0f, 0.0f,   0.0f };
  Rp3dVec3f p31 = { 10.0f, 20.0f, 0.0f };
  Rp3dVec3f p41 = { -10.0f, 20.0f, 0.0f };
  Rp3dVec3f p51 = { 20.0f, 10.0f, 0.0f };
  Rp3dVec3f p61 = { 0.0f, 0.0f,   20.0f };
  Rp3dVec3f points1[6];
  points1[0] = p11;
  points1[1] = p21;
  points1[2] = p31;
  points1[3] = p41;
  points1[4] = p51;
  points1[5] = p61;

  Rp3dVec3i p00[4];
  p00[0] = { 0, 2, 3 };
  p00[1] = { 0, 1, 3 };
  p00[2] = { 1, 3, 4 };
  p00[3] = { 2, 3, 5 };
  int id = rpEngineLoadMeshWithIndex(points1, 6, p00, 3);
  Rp3dVec4f color = { 0.0f, 1.0f, 0.0f, 0.3f };
  rpEngineSetObjectColor(id, &color);
}

void loadCloudPoints()
{
  loadCloudPoints("D:/BaiduNetdiskDownload/pointCloud/rabbit.txt");
}

int loadModel()
{
  //int id = rpEngineAddModel("D:/modelFile/KR8_R1640-2_arc",
   // "D:/modelFile/KR8_R1640-2_arc/urdf/KR8_R1640-2_arc.urdf", 0);
  //int id = rpEngineAddModel("D:/modelFile/KR6_R900","D:/modelFile/KR6_R900/urdf/KR6_R900.urdf",0);
  int id = rpEngineAddModel("D:/modelFile/KR8_R2010-2","D:/modelFile/KR8_R2010-2/urdf/KR8_R2010-2.urdf", 0);
  return id;
}

void createGrid()
{
  for (int i = 0; i < 2; )
  {
    int row = i % 100;
    int col = i / 100;
    Rp3dVec3f origin = { col + 30, row - 100, 0.0f };
    Rp3dVec4f colorGrid = { 1.0f, 0.0f, 1.0f, 1.0f };
    Rp3dVec3f normal = { 0.0f, 0.0f, 1.0f };
    Rp3dVec3f axisX = { 1.0f, 0.0f, 0.0f };
    i += 10;

    int id = rpEngineAddGrid(4, 4, 4, 4, &origin, &normal, &axisX, &colorGrid, 3);
  }
}

void createWorldToLocalMat(float* matrix, int* len)
{
  Rp3dVec3f origin = { -5.0f, 2.0f, 1.0f };
  Rp3dVec4f colorGrid = { 1.0f, 0.0f, 1.0f, 1.0f };
  Rp3dVec3f normal = { 0.0f, 0.0f, 1.0f };
  Rp3dVec3f axisX = { -1.0f, 0.0f, 1.0f };
  Rp3dVec3f axisY = { 0.0f, 1.0f, 0.0f };

  //int id = rpEngineAddGrid(4, 4, 4, 4, &origin, &normal, &axisX, &colorGrid, 1);
  // crossProduct(normal, axisX,  axisY);
  //std::cout << "axisY is" << axisY.x << " " << axisY.y << " " << axisY.z << std::endl;

  int id = rpEngineAddCoordinate(&origin, &axisX, &axisY, 3, -1);
  //std::cout << " 0 -4 1 :id " << id << std::endl;


  //std::cout << " 0 4 1 :id " << id << std::endl;
  origin = { 0.0f, 0.0f, 0.0f };
  axisX = { 1.0f, 0.0f, 0.0f };
  axisY = { 0.0f, 1.0f, 0.0f };
  id = rpEngineAddCoordinate(&origin, &axisX, &axisY, 3, -1);

  origin = { 0.0f, 14.0f, 0.0f };
  axisX = { -1.0f, 0.0f, 0.0f };
  axisY = { 0.0f, 1.0f, 1.0f };
  id = rpEngineAddCoordinate(&origin, &axisX, &axisY, 30, -1);

  //std::cout << " -2 2 2 :id " << id << std::endl;
  crossProduct(axisX, axisY, normal);

  float matrix0[16] =
  {
    axisX.x, axisX.y, axisX.z, origin.x,
    axisY.x, axisY.y, axisY.z, origin.y,
    normal.x, normal.y, normal.z, origin.z,
    0, 0, 0, 1
  };

  *len = 16;

  for (int i = 0; i < 16; i++)
  {
    matrix[i] = matrix0[i];
  }
}

void setObjectTransform()
{
  //float matrix[16] = {
  //1.0f,0.0f,0.0f,2.0f,
  //0.0f,1.0f,0.0f,4.0f,
  //0.0f,0.0f,1.0f,6.0f,
  //0.0f,0.0f,0.0f,1.0f
  //};

  //Z轴
  float matrix[16] =
  {
    0.5f, -0.86f, 0.0f, 0.0f,
    0.86f, 0.5f, 0.0f, 1.0f,
    0.0f, 0.0f, 1.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 1.0f
  };

  //创建
  Rp3dVec3f centercube = { 0, 0, 0 };
  Rp3dVec4f colorcube = { 1, 0, 1, 0.5 };
  int id = rpEngineAddCube(&centercube, 1, 1, 1, &colorcube);

  rpEngineSetObjectMatrix(id, matrix);

  float* matrix444 = new float[16];

  int index = 0;

  for (int i = 0; i < 4; i++)
  {
    std::cout << matrix444[index + 0] << " " << matrix444[index + 1] << " " << matrix444[index + 2] <<
      " " << matrix444[index + 3] << std::endl;
    index += 4;
  }
}

void setRef()
{
  //Rp3dPosef ref;
  //ref.origin = { 2.0f, 1.0f, 0.0f };
  //ref.axis_x = { 1.0f, 0.0f, 0.0f };
  //ref.axis_y = { 0.0f, 1.0f, 0.0f };
  //Rp3dVec3f refMove = { 1.0f, 0.0f, 0.0f };
  //Rp3dVec3f gridNormal = { 0.0f, 1.0f, 1.0f };
  //Rp3dVec4f gridColor = { 1, 0, 1, 0.5 };

  //Rp3dVec3f vector_result = { 0.0f, 0.0f, 0.0f };
  //crossProduct(&ref.axis_x, &gridNormal, &vector_result);
  //ref.axis_y.x = vector_result.x;
  //ref.axis_y.y = vector_result.y;
  //ref.axis_y.z = vector_result.z;

  //std::cout << "axis_y is: " << ref.axis_y.x << " " << ref.axis_y.y << " " << ref.axis_y.z <<
  //  std::endl;
  //rpEngineAddGrid(2, 2, 20, 20, &ref.origin, &gridNormal, &ref.axis_x, &gridColor, 3);
  ////设置参考系
  //rpEngineSetRefPose(id, &ref);
  //rpEngineRotateObjectRef(id, &refAxis, 3.14);
}

struct Triangle {
  unsigned int vertexIndex1;
  unsigned int vertexIndex2;
  unsigned int vertexIndex3;
};

struct MeshData {
  std::vector<Rp3dVec3f> vertices;
  std::vector<Triangle> triangles;
};

MeshData generateWaveMeshData(float width, float length, int rows, int columns, float amplitude, float frequency, float phase) {
  MeshData meshData;

  float deltaX = width / (columns - 1);
  float deltaZ = length / (rows - 1);

  for (int row = 0; row < rows; ++row) {
    for (int col = 0; col < columns; ++col) {
      float x = col * deltaX;
      float z = row * deltaZ;

      // Calculate the height of the wave at each point
      float y = amplitude * std::sin(frequency * x + frequency * z + phase);

      meshData.vertices.push_back({ x, y, z });
    }
  }

  for (int row = 0; row < rows - 1; ++row) {
    for (int col = 0; col < columns - 1; ++col) {
      unsigned int topLeftIndex = row * columns + col;
      unsigned int topRightIndex = topLeftIndex + 1;
      unsigned int bottomLeftIndex = (row + 1) * columns + col;
      unsigned int bottomRightIndex = bottomLeftIndex + 1;

      // Create two triangles for each grid cell
      meshData.triangles.push_back({ topLeftIndex, bottomLeftIndex, topRightIndex });
      meshData.triangles.push_back({ topRightIndex, bottomLeftIndex, bottomRightIndex });
    }
  }

  return meshData;
}

void creatLocalCoordinate()
{
  Rp3dVec3f origin = { -5.0f, 2.0f, 0.0f };
  Rp3dVec4f colorGrid = { 1.0f, 0.0f, 1.0f, 1.0f };
  Rp3dVec3f normal = { 0.0f, 0.0f, 1.0f };
  Rp3dVec3f axisX = { 1.0f, 0.0f, 0.0f };
  Rp3dVec3f axisY = { 0.0f, 1.0f, 0.0f };
  int id = rpEngineAddCoordinate(&origin, &axisX, &axisY, 2, -1);

  Rp3dVec3f origin1 = { -5.2f, 2.2f, 1.0f };

  rpEngineAddCoordinate(&origin1, &axisX, &axisY, 1, -1);

  Rp3dVec3f origin2 = { -5.4f, 2.4f, 2.0f };

  rpEngineAddCoordinate(&origin2, &axisX, &axisY, 0.5, -1);

  Rp3dVec3f origin3 = { -5.6f, 2.6f, 3.0f };

  rpEngineAddCoordinate(&origin3, &axisX, &axisY, 0.1, -1);
}

int createCircle()
{

  Rp3dVec3f normal = { 0.0f, 1.0f, 0.0f };
  Rp3dVec3f center = { 0.0f, 0.0f, 0.0f };
  Rp3dVec4f color = { 1, 0, 1, 0.5 };

  int parent_id = rpEngineAddCircleWithNormal(&center, 1, 50, &normal, &color);
  Rp3dVec4f clr = { 1.0f, 0.0f, 0.0f, 1.0f };
  rpEngineSetObjectColor(parent_id, &clr);
  std::cout << "child_id_1 id is :" << parent_id << std::endl;

  Rp3dVec3f normal_1 = { 0.0f, 1.0f, 0.0f };
  Rp3dVec3f center_1 = { 2.0f, 0.0f, 0.0f };
  Rp3dVec4f color_1 = { 1, 0, 1, 0.5 };

  int child_id = rpEngineAddCircleWithNormal(&center_1, 1, 50, &normal_1, &color_1);
  Rp3dVec4f clr_1 = { 1.0f, 1.0f, 0.0f, 0.1f };
  rpEngineSetObjectColor(child_id, &clr_1);
  std::cout << "child_id_1 id is :" << child_id << std::endl;
  Rp3dVec3f normal_1_1 = { 0.0f, 1.0f, 0.0f };
  Rp3dVec3f center_1_1 = { 3.0f, 0.0f, 0.0f };
  Rp3dVec4f color_1_1 = { 1, 0, 1, 0.5 };
  int child_id_1 = rpEngineAddCircleWithNormal(&center_1_1, 1, 50, &normal_1_1, &color_1_1);
  Rp3dVec4f clr_1_1 = { 1.0f, 1.0f, 0.0f, 0.3f };
  rpEngineSetObjectColor(child_id_1, &clr_1_1);
  std::cout << "child_id_1 id is :" << child_id_1 << std::endl;
  //rpEngineSetParentId(child_id_1, child_id);

  //rpEngineSetParentId(child_id, parent_id);

  return parent_id;
}

void point_select(CallbackInfo* info, void* p)
{
  std::cout << "info id" << info->point_selected_id << std::endl;
  std::cout << "info base_id" << info->base_id << std::endl;
  std::cout << "info pos" << info->cursor_pos.x << " " << info->cursor_pos.y << " " <<
    info->cursor_pos.z << std::endl;
}

void frame_select(int* obj_id, int* len, void* p)
{
  for (int i = 0; i < *len; i++)
  {
    std::cout << "info id is " << obj_id[i] << std::endl;
  }
}

void frame_select(CallbackInfo* info, void* p)
{
  std::cout << "info id" << info->point_selected_id << std::endl;
  std::cout << "info base_id" << info->base_id << std::endl;
  std::cout << "info pos" << info->cursor_pos.x << " " << info->cursor_pos.y << " " <<
    info->cursor_pos.z << std::endl;
}

void rotate_callback(RotateCallbackInfo* info, void* p)
{
  std::cout << "rotate_callback" << std::endl;
}

void printSurfaceCaptureId(SurfaceCaptureCallbackInfo* info, void* p)
{
  std::cout << "operator base id is " << info->operated_base_id << " surface belong to id " << info->surface_belong_id << std::endl;
}

void mouse_button_event(CallbackInfo* info, int type, void* p)
{
  std::cout << "info id" << info->point_selected_id << std::endl;
  std::cout << "info base_id" << info->base_id << std::endl;
  std::cout << "info pos" << info->positon.x << " " << info->positon.y << " " <<
    info->positon.z << std::endl;
  std::cout << "info cursor pos" << info->cursor_pos.x << " " << info->cursor_pos.y << " " <<
    info->cursor_pos.z << std::endl;
  std::cout << "info base pos" << info->base_position.x << " " << info->base_position.y << " " <<
    info->base_position.z << std::endl;

  std::cout << "button type :" << type << std::endl;
}

float randf()
{
  int r = (rand() >> 8) | 0x3f800000;
  return *(float*)&r - 1;
}

void testSpeedUpLoading()
{
  Rp3dVec4f color = { 1, 0.6, 1, 1 };
  char s;
  std::cin >> s;
  if (s == 'a')
  {
    for (int i = 0; i < 2000; i++)
    {
      int row = i % 100;
      int col = i / 100;
      rpEngineAddCubeXYZ(col - 100, row, 0, 0.4, 0.4, 0.4, &color);
    }


    for (int i = 0; i < 10000; i++)
    {
      int row = i % 100;
      int col = i / 100;
      Rp3dVec3f circle_center = { col - 60,row - 100,0 };
      Rp3dVec3f circle_normal = { 0.0,1.0,0.0 };
      Rp3dVec4f circle_color = { 1.0,1.0,1.0,1.0f };

      rpEngineAddRingWithNormal(&circle_center, 0.3, 32, &circle_normal, &circle_color);
    }
    
    for (int i = 0; i < 1; i++)
    {
      int row = i % 100;
      int col = i / 100;
      Rp3dVec3f origin1 = { col, row, 2.5f };
      Rp3dVec3f axisX1 = { 1.0f, 0.0f, 0.0f };
      Rp3dVec3f axisY1 = { 0.0f, 1.0f, 0.0f };
      int  id4 = rpEngineAddCoordinate(&origin1, &axisX1, &axisY1, 1, -1);
    }
    return;
  }
  return;
  for (int i = 0; i < 1000; i++)
  {
    int row = i % 100;
    int col = i / 100;
    Rp3dVec3f start = { col - 50 , row + 10, 2.5f };
    Rp3dVec3f end = { col - 50 , row + 10.8, 2.5f };
    Rp3dVec4f line_color = { 0.0,1.0,0.0,1.0 };
    Rp3dVec3f points[2] = { start,end };
    rpEngineAddLine(points, 2, &line_color);
  }

  for (int i = 0; i < 1000; i++)
  {
    int row = i % 100;
    int col = i / 100;
    Rp3dVec3f p1 = { col + 50 , row + 10, 2.5f };
    Rp3dVec3f p2 = { col + 50 - 0.5 , row + 10 - 0.5, 2.5f };
    Rp3dVec3f p3 = { col + 50 + 0.5 , row + 10 - 0.5, 2.5f };
    Rp3dVec4f triangle_color = { 1.0,0.0,0.0,1.0 };
    Rp3dVec3f points[3] = { p1,p2,p3 };
    rpEngineAddTriangle(points, 3, &triangle_color);
  }
  loadCloudPoints("D:/pointCloud/rabbit.txt");

  int* ids = new int[2000];

  for (int i = 0; i < 2000; i++)
  {
    int row = i % 100;
    int col = i / 100;
    Rp3dVec3f circle_center = { col - 100,row - 100,0 };
    Rp3dVec3f circle_normal = { 0.0,0.0,1.0 };
    Rp3dVec4f circle_color = { 0.0,0.4,1.0,1.0f };

    int id = rpEngineAddCircleWithNormal(&circle_center, 0.3, 32, &circle_normal, &circle_color);
    ids[i] = id;
  }

  for (int i = 0; i < 2000; i++)
  {
    int row = i % 100;
    int col = i / 100;
    Rp3dVec3f circle_center = { col,row - 100,0 };
    Rp3dVec3f circle_normal = { 0.0,0.0,1.0 };
    Rp3dVec4f circle_color = { 0.0,0.4,1.0,1.0f };

    int id = rpEngineAddConeWithNormal(&circle_center, 0.3, 32, 1.0, &circle_normal, &circle_color);
    ids[i] = id;
  }

  for (int i = 0; i < 2000; )
  {
    int row = i % 100;
    int col = i / 100;
    Rp3dVec3f origin = { col - 30, row - 100, 0.0f };
    i += 10;

    int id = rpEngineAddSphere(&origin, 0.3, &color);
  }

  Rp3dVec4f new_color = { 1.0,1.0,0.0,1.0 };
  for (int i = 0; i < 1000; i++)
  {
    rpEngineSetObjectColor(ids[i], &new_color);
  }


  createGrid();
  for (int i = 0; i < 2000; )
  {
    int row = i % 100;
    int col = i / 100;
    Rp3dVec3f sector_center = { col + 50,row - 100,0 };
    Rp3dVec3f sector_normal = { 1.0,0.0,0.0 };
    Rp3dVec4f sector_color = { 0.0,0.4,1.0,1.0f };
    i += 10;

    int id = rpEngineAddSectorWithNormal(&sector_center, 2, 32, 1.0, &sector_normal, &sector_color);
  }
  loadMeshByFiles();

}
void renderText()
{
  wchar_t  china[] = L"《满江红》";
  wchar_t  identity[] = L"author: 岳飞 1103-3-24";
  wchar_t china0[] = L"怒发冲冠，凭栏处、潇潇雨歇。";
  wchar_t china1[] = L"抬望眼，仰天长啸，壮怀激烈。";
  wchar_t china2[] = L"三十功名尘与土，八千里路云和月。";
  wchar_t china3[] = L"莫等闲、白了少年头，空悲切。";
  wchar_t china4[] = L"靖康耻，犹未雪；臣子恨，何时灭？";
  wchar_t china5[] = L"驾长车，踏破贺兰山缺。";
  wchar_t china6[] = L"壮志饥餐胡虏肉，笑谈渴饮匈奴血。";
  wchar_t china7[] = L"待从头、收拾旧山河，朝天阙。";
  std::vector<wchar_t*> chinese_vec;
  std::vector<int> chinese_id_vec;
  chinese_vec.push_back(china0);
  chinese_vec.push_back(china1);
  chinese_vec.push_back(china2);
  chinese_vec.push_back(china3);
  chinese_vec.push_back(china4);
  chinese_vec.push_back(china5);
  chinese_vec.push_back(china6);
  chinese_vec.push_back(china7);
  int size = sizeof(china0) / sizeof(china0[0]);
  Rp3dVec4f txt_color = { 1.0,0.0,0.0,1.0f };
  int x = 600, y = 700;
  float scale = 0.6;

  rpEngineAddChinaText(china, size, x + 100, y + 80, scale + 0.3, &txt_color);
  size = sizeof(identity) / sizeof(identity[0]);
  rpEngineAddChinaText(identity, size, x + 250, y + 40, scale + 0.01, &txt_color);

  int id = rpEngineAddChinaText(china0, size, x, y, scale, &txt_color);
  chinese_id_vec.push_back(id);
  size = sizeof(china1) / sizeof(china1[0]);
  id = rpEngineAddChinaText(china1, size, x, y - 1 * 50, scale, &txt_color);
  chinese_id_vec.push_back(id);
  size = sizeof(china2) / sizeof(china2[0]);
  id = rpEngineAddChinaText(china2, size, x, y - 2 * 50, scale, &txt_color);
  chinese_id_vec.push_back(id);
  size = sizeof(china3) / sizeof(china3[0]);
  id = rpEngineAddChinaText(china3, size, x, y - 3 * 50, scale, &txt_color);
  chinese_id_vec.push_back(id);
  size = sizeof(china4) / sizeof(china4[0]);
  id = rpEngineAddChinaText(china4, size, x, y - 4 * 50, scale, &txt_color);
  chinese_id_vec.push_back(id);
  size = sizeof(china5) / sizeof(china5[0]);
  id = rpEngineAddChinaText(china5, size, x, y - 5 * 50, scale, &txt_color);
  chinese_id_vec.push_back(id);
  size = sizeof(china6) / sizeof(china6[0]);
  id = rpEngineAddChinaText(china6, size, x, y - 6 * 50, scale, &txt_color);
  chinese_id_vec.push_back(id);
  size = sizeof(china7) / sizeof(china7[0]);
  id = rpEngineAddChinaText(china7, size, x, y - 7 * 50, scale, &txt_color);
  chinese_id_vec.push_back(id);
  while (1)
  {
    //if (rpEngineGetThreadIsEnd())break;

    for (int i = 0; i < chinese_id_vec.size(); i++)
    {
      std::this_thread::sleep_for(std::chrono::milliseconds(300));
      Rp3dVec4f color = { std::sin(clock()),0,std::cos(clock()),1 };
      rpEngineSetObjectColor(chinese_id_vec[i], &color);
    }
  }
}

void testSnapShot()
{
  int count = 0;
  while (1)
  {
    count++;
    std::this_thread::sleep_for(std::chrono::milliseconds(3000));
    std::string dir_path = "D:/shot1/";
    std::string name = "output";
    std::string index = std::to_string(count);
    name = std::string("output") + index;
    rpEngineScreenShot(dir_path.data(), name.data(), 0);
    count++;
    index = std::to_string(count);
    name = std::string("output") + index;
    rpEngineScreenShot(dir_path.data(), name.data(), 1);
    count++;
    index = std::to_string(count);
    name = std::string("output") + index;
    rpEngineScreenShot(dir_path.data(), name.data(), 2);
  }
}

void updateMeshData()
{
  std::vector<Rp3dVec3f> data_vec1 = { {1.0,0.5,1.0},{5.0,0.5,1.0},{3.0,0.5,4.0} };
  int id = rpEngineLoadMesh(data_vec1.data(), data_vec1.size());

  bool is_positive = true;
  while (1)
  {
    // if (rpEngineGetThreadIsEnd())break;
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    float width = 400.0f;
    float length = 400.0f;
    int rows = 100;
    int columns = 100;
    float amplitude = 10.0f;
    float frequency = 0.05f;
    float phase = 0.5f;
    is_positive ? amplitude = 10.0f : amplitude = -10.0f;
    is_positive = !is_positive;
    MeshData meshData = generateWaveMeshData(width, length, rows, columns, amplitude, frequency, phase);

    std::vector<float> data_vec;
    // 遍历打印生成的三角形索引
    for (const auto& triangle : meshData.triangles) {
      //std::cout << "Index 1: " << triangle.vertexIndex1 << ", Index 2: " << triangle.vertexIndex2 << ", Index 3: " << triangle.vertexIndex3 << std::endl;
      data_vec.push_back(meshData.vertices[triangle.vertexIndex1].x);
      data_vec.push_back(meshData.vertices[triangle.vertexIndex1].y);
      data_vec.push_back(meshData.vertices[triangle.vertexIndex1].z);

      data_vec.push_back(meshData.vertices[triangle.vertexIndex2].x);
      data_vec.push_back(meshData.vertices[triangle.vertexIndex2].y);
      data_vec.push_back(meshData.vertices[triangle.vertexIndex2].z);

      data_vec.push_back(meshData.vertices[triangle.vertexIndex3].x);
      data_vec.push_back(meshData.vertices[triangle.vertexIndex3].y);
      data_vec.push_back(meshData.vertices[triangle.vertexIndex3].z);

    }

    rpEngineUpdateData(id, data_vec.data(), data_vec.size());
    rpEngineMoveObjectXYZ(id, 5, 0, 0);
    Rp3dVec4f mesh_color = { 1.0f,1.0,0.0,1.0f };
    rpEngineSetObjectColor(id, &mesh_color);

  }
}

void setRegisterCallback()
{
  rpEnginePointSelectCallBack(point_select, nullptr);
  rpEngineFrameSelectCallBack(frame_select, nullptr);
  rpEngineMouseButtonCallBack(mouse_button_event, nullptr);
  rpEngineRotateCallback(rotate_callback, nullptr);
  rpEngineSurfaceCaptureCallback(printSurfaceCaptureId, nullptr);
}

void buildLine()
{
  std::vector<Rp3dVec3f> points;
  Rp3dVec3f p1;
  p1.x = 2;
  p1.y = 3;
  p1.z = 4;

  Rp3dVec3f p2;
  p2.x = 4;
  p2.y = 3;
  p2.z = 2;

  Rp3dVec3f p3;
  p3.x = 1;
  p3.y = 2;
  p3.z = 2;

  Rp3dVec3f data[3] = { p1,p2,p3 };

  points.push_back(p1);
  points.push_back(p2);
  points.push_back(p3);
  Rp3dVec4f color = { 1.0,1.0,1.0,1.0 };
  rpEngineAddLine(data, 3, &color);
}

void buildMesh()
{
  Rp3dVec3f A = { 0,0.2,1 };
  Rp3dVec3f A1 = { 0,0.8,1 };
  Rp3dVec3f B = { -1,0,0 };
  Rp3dVec3f B1 = { -1,1,0 };
  Rp3dVec3f C = { 1,0,0 };
  Rp3dVec3f C1 = { 1,1,0 };

  std::vector<Rp3dVec3f> mesh_points = {
    A,B,C,
    B,C,C1,
    C1,B1,B,
    A,C,C1,
    A1,A,C1,
    A1,C1,B1,
    A,A1,B1,
    A,B1,B
  };

  int id = rpEngineLoadMesh(mesh_points.data(), mesh_points.size());
  std::cout << "mesh id is :" << id << std::endl;
  //rpEngineAddBoundingBox(id);
  std::vector<Rp3dVec3f> mesh_feature_points = { A,B,C,A1,B1,C1 };
  rpEngineSetMeshFeaturePoints(id, mesh_feature_points.data(), mesh_feature_points.size());
  wchar_t name[] = L"mesh";
  Rp3dVec4f color = {1.0,1.0,0.0,1.0};
  //rpEngineSetObjName(id, name, 7, 0.5, &color);
  //rpEngineSetObjectVisible(id,0);
}

void  testUpdateData()
{
  Rp3dVec3f p_start = { 1,1,1 };
  Rp3dVec4f p_color = { 1.0,0.1,0.5,1.0f };

  int id = rpEngineAddSinglePoint(&p_start, &p_color);
  rpEngineSetPointSize(id, 10);
  std::vector<float> vertex_data;
  vertex_data.push_back(1);
  vertex_data.push_back(0);
  vertex_data.push_back(1);

  rpEngineUpdateData(id, vertex_data.data(), 3);
  Rp3dVec3f color = { 1.0,0.2,0.1 };
  rpEngineSetHighLightColor(&color);
}

int main(int argc, const char* argv[])
{
  rpEngineInit3dPlugin();
  Rp3dHandle h = rpEngineCreateWindow();
  if (!h) return 0;
  static bool  first = true;
  while (1)
  {
    int id = -1;

    if (first)
    {
      for (int i = 0; i < 1; i++)
      {
        Rp3dVec3f cylinder_center = { i,10,0 };
        Rp3dVec4f cylinder_color = { 0.0,0.4,1.0,1.0f };

         //id = rpEngineAddCylinder(&cylinder_center, 1.3, 64, 1.0, &cylinder_color);
        //rpEngineSetTransparency(id, 0.2);
      }

      //Rp3dVec3f cone_center = { 0,0,0.0 };
      //Rp3dVec3f cone_normal = { 0.0,0.0,1.0 };
      //Rp3dVec4f cone_color = { 0.0,1.0,0.3,1.0f };
      //id = rpEngineAddConeWithNormal(&cone_center, 0.5, 64, 1.0, &cone_normal, &cone_color);
      //rpEngineAddBoundingBox(id);
      //std::cout << "cone id is :" << id << std::endl;
      //wchar_t name11[] = L"圆锥";
      //Rp3dVec4f color11 = { 1.0,0.0,1.0,1.0 };
      //rpEngineSetObjName(id, name11, 7, 0.5, &color11);
      //Rp3dVec3f arrow_start = { 4,2,0 };
      //Rp3dVec3f arrow_end = { 4,0,1 };
      //Rp3dVec4f arrow_color = { 1.0,1.1,0.5,1.0f };
      //id = rpEngineAddArrow(&arrow_start,&arrow_end, 0.05, 64,&arrow_color);
      //rpEngineAddBoundingBox(id);
      //wchar_t name0[] = L"箭头";
      //Rp3dVec4f color0 = { 0.0,0.0,1.0,1.0 };
      //rpEngineSetObjName(id, name0, 7, 0.5, &color0);
      //std::cout << "-----sphere----" << std::endl;
      //Rp3dVec3f sp_center = {0,2,0};
      //id = rpEngineAddSphere(&sp_center,1,&arrow_color);
      //rpEngineAddBoundingBox(id);
      //wchar_t name1[] = L"球";
      //Rp3dVec4f color1 = { 1.0,0.0,1.0,1.0 };
      //rpEngineSetObjName(id, name1, 7, 0.5, &color1);
      id = rpEngineAddStlFile("D:/modelFile/dragonFrame.stl", 1);
      //rpEngineAddBoundingBox(id);
      //int ids[1] = { id };
      //rpEngineSetSurfaceCaptureAble(ids, 1, 0);
      //id = rpEngineAddStlFile("D:/modelFile/KR6_R900/meshes/base.stl", 1);
      //rpEngineSetObjectColor(id, &color);
      //rpEngineSet3DOperatorMode(0);
      //rpEngineSetHorizonGridSize(20, 1);
      //id = rpEngineAddStlFile("D:/airplane_0021.stl",0.1);
      //rpEngineAddBoundingBox(id);
      //wchar_t name2[] = L"plane";
      //Rp3dVec4f color2 = { 1.0,0.0,0.0,1.0 };
      //rpEngineSetObjName(id, name2, 7, 0.5, &color2);
      //id = rpEngineAddStlFile("D:/ttt.stl",1);
      //id =  rpEngineAddStlFile("D:/pp.stl",0.05);
      //rpEngineAddBoundingBox(id);
      //rpEngineObjectDelete(id);
      //Rp3dVec4f cr = { 1.0,1.0,1.0,1.0f };
      //rpEngineSetObjectColor(id, &cr);
      //rpEngineSetTransparency(id, 0.2);
      //rpEngineSetRenderMode(2);
      //rpEngineSetRenderDepthParameter(-10, 500);
      //buildMesh();
      //testSpeedUpLoading();
      /*
      for (int i = 0; i < 2000; )
      {n    
        int row = i % 100;
        int col = i / 100; 
        Rp3dVec3f sector_center = { col + 50,row - 100,0 };
        Rp3dVec3f sector_normal = { 1.0,0.0,0.0 };
        Rp3dVec4f sector_color = { 0.0,0.4,1.0,1.0f };
        i += 10;

        int id = rpEngineAddSectorWithNormal(&sector_center, 2, 32, 1.0, &sector_normal, &sector_color);
      }
      */
      //loadCloudPoints("D:/BaiduNetdiskDownload/pointCloud/rabbit.txt");
      loadModel();
      first = false;
    }
  } 

  return 0;
}
