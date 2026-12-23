#pragma once
#include <iostream>
#include <vector>

typedef unsigned char  BYTE;
typedef unsigned short WORD;
typedef unsigned long  DWORD;
typedef long    LONG;


//一个像素的颜色信息
struct RGBColor
{
  char B;   //蓝
  char G;   //绿
  char R;   //红
};

class CommonFunc
{
public :
  ~CommonFunc();
  static CommonFunc& getInstance();

  void stringSplit(const std::string& str, const std::string& splits, std::vector<std::string>& res);

  void WriteBMP(const char* FileName, RGBColor* ColorBuffer, int ImageWidth, int ImageHeight);

  void writeToFile(const std::string path_name,const std::vector<float>& float_vertex);
private:
  CommonFunc();
};

