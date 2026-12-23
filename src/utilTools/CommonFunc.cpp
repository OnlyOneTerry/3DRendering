#include "./utilTools/CommonFunc.h"
#include <fstream>
#include <string>

//BMP文件头：
struct BITMAPFILEHEADER
{
  WORD  bfType;   //文件类型标识，必须为ASCII码“BM”
  DWORD bfSize;   //文件的尺寸，以byte为单位
  WORD  bfReserved1;  //保留字，必须为0
  WORD  bfReserved2;  //保留字，必须为0
  DWORD bfOffBits;  //一个以byte为单位的偏移，从BITMAPFILEHEADER结构体开始到位图数据
};


//BMP信息头：
struct BITMAPINFOHEADER
{
  DWORD biSize;     //这个结构体的尺寸
  LONG  biWidth;      //位图的宽度
  LONG  biHeight;     //位图的长度
  WORD  biPlanes;     //The number of planes for the target device. This value must be set to 1.
  WORD  biBitCount;   //一个像素有几位
  DWORD biCompression;    //0：不压缩，1：RLE8，2：RLE4
  DWORD biSizeImage;      //4字节对齐的图像数据大小
  LONG  biXPelsPerMeter;  //用象素/米表示的水平分辨率
  LONG  biYPelsPerMeter;  //用象素/米表示的垂直分辨率
  DWORD biClrUsed;        //实际使用的调色板索引数，0：使用所有的调色板索引
  DWORD biClrImportant; //重要的调色板索引数，0：所有的调色板索引都重要
};


CommonFunc::~CommonFunc()
{
}

CommonFunc::CommonFunc()
{

}

CommonFunc& CommonFunc::getInstance()
{
  static CommonFunc func;
  return func;
}

void CommonFunc::stringSplit(const std::string& str, const std::string& splits,
                             std::vector<std::string>& res)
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

void CommonFunc::WriteBMP(const char* FileName, RGBColor* ColorBuffer, int ImageWidth,
                          int ImageHeight)
{
  //颜色数据总尺寸：
  const int ColorBufferSize = ImageHeight * ImageWidth * sizeof(RGBColor);

  //文件头
  BITMAPFILEHEADER fileHeader;
  fileHeader.bfType = 0x4D42; //0x42是'B'；0x4D是'M'
  fileHeader.bfReserved1 = 0;
  fileHeader.bfReserved2 = 0;
  fileHeader.bfSize = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) + ColorBufferSize;
  fileHeader.bfOffBits = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER);

  //信息头
  BITMAPINFOHEADER bitmapHeader = { 0 };
  bitmapHeader.biSize = sizeof(BITMAPINFOHEADER);
  bitmapHeader.biHeight = ImageHeight;
  bitmapHeader.biWidth = ImageWidth;
  bitmapHeader.biPlanes = 1;
  bitmapHeader.biBitCount = 24;
  bitmapHeader.biSizeImage = ColorBufferSize;
  bitmapHeader.biCompression = 0; //BI_RGB

#ifdef  _MSC_VER

  FILE* fp;//文件指针

  //打开文件（没有则创建）
  fopen_s(&fp, FileName, "wb");

  //写入文件头和信息头
  fwrite(&fileHeader, sizeof(BITMAPFILEHEADER), 1, fp);
  fwrite(&bitmapHeader, sizeof(BITMAPINFOHEADER), 1, fp);
  //写入颜色数据
  fwrite(ColorBuffer, ColorBufferSize, 1, fp);

  fclose(fp);

#else //  

  std::ofstream file_out;
  file_out.open(FileName, std::ios::binary | std::ios::out);
  if (!file_out.is_open())
  {
    return ;
  }
  //TODO LINUX WRITE

#endif //  windos
}

void CommonFunc::writeToFile(const std::string path_name, const std::vector<float>& float_vertex)
{
  std::ofstream file(path_name);
  if (file.is_open())
  {
    for (int i = 0; i < float_vertex.size();)
    {
      file << float_vertex[i] << " " << float_vertex[i + 1] << " " << float_vertex[i + 2] << std::endl;
      i += 3;
    }
    file.close();
  }
}
