#include "common/load_resource.h"

#include <iostream>
#include <string>
#include <vector>

#include <fstream>
#include <filesystem>

#ifdef _WIN32
#include <direct.h>
#include <io.h>
#else __linux__
#include <regex>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/io.h>
#endif // _WIN32

//just for caculate time
//#include "utilTools/TimerTool.h"


int makeDir(const std::string& dir_name)
{
#ifdef _WIN32

  if (_access(dir_name.c_str(), 0) == -1)
  {
    return  _mkdir(dir_name.c_str());
  }
  else
  {
    return 0;
  }

#else __linux__

  if (access(dir_name.c_str(), 0) == -1)
  {
    return  mkdir(dir_name.c_str(), S_IRWXU);
  }
  else
  {
    return 0;
  }

#endif // _WIN32

}

bool writeToFile(const std::string& str_name, const std::string& str)
{
  //TimerTool timer("write file " + str_name);
  if (str.empty())
  {
    std::cout << str_name << " file str is empty!" << std::endl;
    return false;
  }

  char* path_c = NULL;
#ifdef _WIN32
  path_c = std::getenv("USERPROFILE");
#else __linux__
  path_c = std::getenv("HOME");
#endif 

  std::string path = path_c;

  if (str_name.find("vs") != std::string::npos || str_name.find("fs") != std::string::npos||
      str_name.find("gs") != std::string::npos)
  {
    path += "/shaders/";
  }
  else if (str_name.find("conf") != std::string::npos)
  {
    path += "/resources";

    if (makeDir(path) != 0)
    {
      std::cout << "create dir " << path << " failed!" << std::endl;
      return false;
    }

    path += "/conf/";
  }
  else if (str_name.find("STL") != std::string::npos)
  {
    path += "/resources";

    if (makeDir(path) != 0)
    {
      std::cout << "create dir " << path << " failed!" << std::endl;
      return false;
    }

    path += "/stls/";
  }
  else if (str_name.find("jpg") != std::string::npos || str_name.find("png") != std::string::npos)
  {
    path += "/resources";

    if (makeDir(path) != 0)
    {
      std::cout << "create dir " << path << " failed!" << std::endl;
      return false;
    }

    path += "/textures/";
  }
  else if (str_name.find("ttf") != std::string::npos || str_name.find("TTF") != std::string::npos)
  {
    path += "/resources";

    if (makeDir(path) != 0)
    {
      std::cout << "create dir " << path << " failed!" << std::endl;
      return false;
    }

    path += "/fonts/";
  }
  else if (str_name.find("ttc") != std::string::npos || str_name.find("TTC") != std::string::npos)
  {
    path += "/resources";

    if (makeDir(path) != 0)
    {
      std::cout << "create dir " << path << " failed!" << std::endl;
      return false;
    }

    path += "/fonts/";
  }
  else
  {
    return false;
  }

  if (makeDir(path) != 0)
  {
    std::cout << "create dir " << path << " failed!" << std::endl;
    return false;
  }

  if (str_name == "3dplugin.conf")
  {
    if (std::filesystem::exists(path + str_name))
    {
      int size = std::filesystem::file_size(path + str_name);
      if (size > 0)
      {
        return true;
      }
    }
  }

  std::fstream ofs(path + str_name, std::ios::trunc | std::ios::out | std::ios::binary);

  if (ofs.is_open())
  {
    ofs << str;
    ofs.flush();
    ofs.close();
    return true;
  }

  std::cout << "write " << path << " failed!" << std::endl;
  return false;
}



void loadResource()
{
#ifdef _WIN32

  if (!writeToFile("ball.vs", LOAD_RESOURCE_STRING(BALL_VS, VS_FILE)))
  {
    std::cout << "ball.vs write file failed!" << std::endl;
  }

  if (!writeToFile("bezier.vs", LOAD_RESOURCE_STRING(BEZIER_VS, VS_FILE)))
  {
    std::cout << "bezier.vs write file failed!" << std::endl;
  }

  if (!writeToFile("circle.vs", LOAD_RESOURCE_STRING(CIRCLE_VS, VS_FILE)))
  {
    std::cout << "circle.vs write file failed!" << std::endl;
  }

  if (!writeToFile("coordinate.vs", LOAD_RESOURCE_STRING(COORDINATE_VS, VS_FILE)))
  {
    std::cout << "coordinate.vs write file failed!" << std::endl;
  }

  if (!writeToFile("cube.vs", LOAD_RESOURCE_STRING(CUBE_VS, VS_FILE)))
  {
    std::cout << "cube.vs write file failed!" << std::endl;
  }

  if (!writeToFile("cubeTexture.vs", LOAD_RESOURCE_STRING(CUBE_TEXTRUE_VS, VS_FILE)))
  {
    std::cout << "cubeTexture.vs write file failed!" << std::endl;
  }

  if (!writeToFile("frame_rectangle.vs", LOAD_RESOURCE_STRING(FRAME_RECTANGLE_VS, VS_FILE)))
  {
    std::cout << "frame_rectangle.vs write file failed!" << std::endl;
  }

  if (!writeToFile("line.vs", LOAD_RESOURCE_STRING(LINE_VS, VS_FILE)))
  {
    std::cout << "line.vs write file failed!" << std::endl;
  }

  if (!writeToFile("picking.vs", LOAD_RESOURCE_STRING(PICKING_VS, VS_FILE)))
  {
    std::cout << "picking.vs write file failed!" << std::endl;
  }

  if (!writeToFile("plane.vs", LOAD_RESOURCE_STRING(PLANE_VS, VS_FILE)))
  {
    std::cout << "plane.vs write file failed!" << std::endl;
  }

  if (!writeToFile("planeTexture.vs", LOAD_RESOURCE_STRING(PLANE_TEXTRUE_VS, VS_FILE)))
  {
    std::cout << "planeTexture.vs write file failed!" << std::endl;
  }

  if (!writeToFile("point.vs", LOAD_RESOURCE_STRING(POINT_VS, VS_FILE)))
  {
    std::cout << "point.vs write file failed!" << std::endl;
  }

  if (!writeToFile("stl.vs", LOAD_RESOURCE_STRING(STL_VS, VS_FILE)))
  {
    std::cout << "stl.vs write file failed!" << std::endl;
  }

  if (!writeToFile("texture.vs", LOAD_RESOURCE_STRING(TEXTRUE_VS, VS_FILE)))
  {
    std::cout << "texture.vs write file failed!" << std::endl;
  }

  if (!writeToFile("triangle.vs", LOAD_RESOURCE_STRING(TRIANGLE_VS, VS_FILE)))
  {
    std::cout << "triangle.vs write file failed!" << std::endl;
  }

  if (!writeToFile("triangle_normal.vs", LOAD_RESOURCE_STRING(TRIANGLE_NORMAL_VS, VS_FILE)))
  {
    std::cout << "triangle_normal.vs write file failed!" << std::endl;
  }

  if (!writeToFile("triangle_normal.gs", LOAD_RESOURCE_STRING(TRIANGLE_NORMAL_GS, GS_FILE)))
  {
    std::cout << "triangle_normal.gs write file failed!" << std::endl;
  }

  if (!writeToFile("text.vs", LOAD_RESOURCE_STRING(TEXT_VS, VS_FILE)))
  {
    std::cout << "text.vs write file failed!" << std::endl;
  }

  if (!writeToFile("cone.vs", LOAD_RESOURCE_STRING(CONE_VS, VS_FILE)))
  {
    std::cout << "cone.vs write file failed!" << std::endl;
  }

  if (!writeToFile("cylinder.vs", LOAD_RESOURCE_STRING(CYLINDER_VS, VS_FILE)))
  {
    std::cout << "cylinder.vs write file failed!" << std::endl;
  }

  if (!writeToFile("depth.vs", LOAD_RESOURCE_STRING(DEPTH_VS, VS_FILE)))
  {
    std::cout << "depth.vs write file failed!" << std::endl;
  }

  if (!writeToFile("xray.vs", LOAD_RESOURCE_STRING(XRAY_VS, VS_FILE)))
  {
    std::cout << "xray.vs write file failed!" << std::endl;
  }

  if (!writeToFile("glass.vs", LOAD_RESOURCE_STRING(GLASS_VS, VS_FILE)))
  {
    std::cout << "glass.vs write file failed!" << std::endl;
  }

  if (!writeToFile("normal.vs", LOAD_RESOURCE_STRING(NORMAL_VS, VS_FILE)))
  {
    std::cout << "text.vs write file failed!" << std::endl;
  }

  if (!writeToFile("ring.vs", LOAD_RESOURCE_STRING(RING_VS, VS_FILE)))
  {
    std::cout << "text.vs write file failed!" << std::endl;
  }

  if (!writeToFile("sector.vs", LOAD_RESOURCE_STRING(SECTOR_VS, VS_FILE)))
  {
    std::cout << "sector.vs write file failed!" << std::endl;
  }

  if (!writeToFile("ball.fs", LOAD_RESOURCE_STRING(BALL_FS, FS_FILE)))
  {
    std::cout << "ball.fs write file failed!" << std::endl;
  }

  if (!writeToFile("bezier.fs", LOAD_RESOURCE_STRING(BEZIER_FS, FS_FILE)))
  {
    std::cout << "bezier.fs write file failed!" << std::endl;
  }

  if (!writeToFile("circle.fs", LOAD_RESOURCE_STRING(CIRCLE_FS, FS_FILE)))
  {
    std::cout << "circle.fs write file failed!" << std::endl;
  }

  if (!writeToFile("ring.fs", LOAD_RESOURCE_STRING(RING_FS, FS_FILE)))
  {
    std::cout << "ring.fs write file failed!" << std::endl;
  }

  if (!writeToFile("sector.fs", LOAD_RESOURCE_STRING(SECTOR_FS, FS_FILE)))
  {
    std::cout << "sector.fs write file failed!" << std::endl;
  }

  if (!writeToFile("coordinate.fs", LOAD_RESOURCE_STRING(COORDINATE_FS, FS_FILE)))
  {
    std::cout << "coordinate.fs write file failed!" << std::endl;
  }

  if (!writeToFile("cube.fs", LOAD_RESOURCE_STRING(CUBE_FS, FS_FILE)))
  {
    std::cout << "cube.fs write file failed!" << std::endl;
  }

  if (!writeToFile("cubeTexture.fs", LOAD_RESOURCE_STRING(CUBE_TEXTRUE_FS, FS_FILE)))
  {
    std::cout << "cubeTexture.fs write file failed!" << std::endl;
  }

  if (!writeToFile("frame_rectangle.fs", LOAD_RESOURCE_STRING(FRAME_RECTANGLE_FS, FS_FILE)))
  {
    std::cout << "frame_rectangle.fs write file failed!" << std::endl;
  }

  if (!writeToFile("line.fs", LOAD_RESOURCE_STRING(LINE_FS, FS_FILE)))
  {
    std::cout << "line.fs write file failed!" << std::endl;
  }

  if (!writeToFile("picking.fs", LOAD_RESOURCE_STRING(PICKING_FS, FS_FILE)))
  {
    std::cout << "picking.fs write file failed!" << std::endl;
  }

  if (!writeToFile("plane.fs", LOAD_RESOURCE_STRING(PLANE_FS, FS_FILE)))
  {
    std::cout << "plane.fs write file failed!" << std::endl;
  }

  if (!writeToFile("planeTexture.fs", LOAD_RESOURCE_STRING(PLANE_TEXTRUE_FS, FS_FILE)))
  {
    std::cout << "planeTexture.fs write file failed!" << std::endl;
  }

  if (!writeToFile("point.fs", LOAD_RESOURCE_STRING(POINT_FS, FS_FILE)))
  {
    std::cout << "point.fs write file failed!" << std::endl;
  }

  if (!writeToFile("stl.fs", LOAD_RESOURCE_STRING(STL_FS, FS_FILE)))
  {
    std::cout << "stl.fs write file failed!" << std::endl;
  }

  if (!writeToFile("texture.fs", LOAD_RESOURCE_STRING(TEXTRUE_FS, FS_FILE)))
  {
    std::cout << "texture.fs write file failed!" << std::endl;
  }

  if (!writeToFile("triangle.fs", LOAD_RESOURCE_STRING(TRIANGLE_FS, FS_FILE)))
  {
    std::cout << "triangle.fs write file failed!" << std::endl;
  }

  if (!writeToFile("triangle_normal.fs", LOAD_RESOURCE_STRING(TRIANGLE_NORMAL_FS, FS_FILE)))
  {
    std::cout << "triangle_normal.fs write file failed!" << std::endl;
  }

  if (!writeToFile("text.fs", LOAD_RESOURCE_STRING(TEXT_FS, FS_FILE)))
  {
    std::cout << "text.fs write file failed!" << std::endl;
  }

  if (!writeToFile("cone.fs", LOAD_RESOURCE_STRING(CONE_FS, FS_FILE)))
  {
    std::cout << "cone.fs write file failed!" << std::endl;
  }

  if (!writeToFile("cylinder.fs", LOAD_RESOURCE_STRING(CYLINDER_FS, FS_FILE)))
  {
    std::cout << "cylinder.fs write file failed!" << std::endl;
  }

  if (!writeToFile("depth.fs", LOAD_RESOURCE_STRING(DEPTH_FS, FS_FILE)))
  {
    std::cout << "depth.fs write file failed!" << std::endl;
  }

  if (!writeToFile("xray.fs", LOAD_RESOURCE_STRING(XRAY_FS, FS_FILE)))
  {
    std::cout << "xray.fs write file failed!" << std::endl;
  }

  if (!writeToFile("glass.fs", LOAD_RESOURCE_STRING(GLASS_FS, FS_FILE)))
  {
    std::cout << "glass.fs write file failed!" << std::endl;
  }

  if (!writeToFile("normal.fs", LOAD_RESOURCE_STRING(NORMAL_FS, FS_FILE)))
  {
    std::cout << "text.fs write file failed!" << std::endl;
  }

  if (!writeToFile("3dplugin.conf", LOAD_RESOURCE_STRING(R_3DPLUGIN_CONF, CONF_FILE)))
  {
    std::cout << "3dplugin.conf write file failed!" << std::endl;
  }

  if (!writeToFile("arrow.STL", LOAD_RESOURCE_STRING(ARROW_STL, STL_FILE)))
  {
    std::cout << "arrow.STL write file failed!" << std::endl;
  }

  if (!writeToFile("marble.jpg", LOAD_RESOURCE_STRING(MARBLE_PNG, TEXTURES_FILE)))
  {
    std::cout << "marble.jpg write file failed!" << std::endl;
  }

  if (!writeToFile("Antonio-Bold.ttf", LOAD_RESOURCE_STRING(PLANE_PNG, TEXTURES_FILE)))
  {
    std::cout << "Antonio-Bold.ttf write file failed!" << std::endl;
  }

  if (!writeToFile("plane.png", LOAD_RESOURCE_STRING(PLANE_PNG, TEXTURES_FILE)))
  {
    std::cout << "plane.png write file failed!" << std::endl;
  }

  if (!writeToFile("Antonio-Bold.ttf", LOAD_RESOURCE_STRING(ANTONIO_BOLD_TTF, FONT_FILE)))
  {
    std::cout << "Antonio-Light.ttf write file failed!" << std::endl;
  }

  if (!writeToFile("Antonio-Light.ttf", LOAD_RESOURCE_STRING(ANTONIO_LIGHT_TTF, FONT_FILE)))
  {
    std::cout << "Antonio-Light.ttf write file failed!" << std::endl;
  }

  if (!writeToFile("Antonio-Regular.ttf", LOAD_RESOURCE_STRING(ANTONIO_REGULAR_TTF, FONT_FILE)))
  {
    std::cout << "Antonio-Regular.ttf write file failed!" << std::endl;
  }

  if (!writeToFile("OCRAEXT.ttf", LOAD_RESOURCE_STRING(OCRAEXT_TTF, FONT_FILE)))
  {
    std::cout << "OCRAEXT.ttf write file failed!" << std::endl;
  } 
  
  if (!writeToFile("simsun.ttc", LOAD_RESOURCE_STRING(SIMSUN_TTC, FONT_FILE)))
  {
    std::cout << "simsun.ttc write file failed!" << std::endl;
  }


#elif __linux__

  if (!writeToFile("ball.vs", LOAD_RESOURCE_STRING(shaders_ball_vs)))
  {
    std::cout << "ball.vs write file failed!" << std::endl;
  }

  if (!writeToFile("bezier.vs", LOAD_RESOURCE_STRING(shaders_bezier_vs)))
  {
    std::cout << "bezier.vs write file failed!" << std::endl;
  }

  if (!writeToFile("circle.vs", LOAD_RESOURCE_STRING(shaders_circle_vs)))
  {
    std::cout << "circle.vs write file failed!" << std::endl;
  }

  if (!writeToFile("coordinate.vs", LOAD_RESOURCE_STRING(shaders_coordinate_vs)))
  {
    std::cout << "coordinate.vs write file failed!" << std::endl;
  }

  if (!writeToFile("cube.vs", LOAD_RESOURCE_STRING(shaders_cube_vs)))
  {
    std::cout << "cube.vs write file failed!" << std::endl;
  }

  if (!writeToFile("cubeTexture.vs", LOAD_RESOURCE_STRING(shaders_cubeTexture_vs)))
  {
    std::cout << "cubeTexture.vs write file failed!" << std::endl;
  }

  if (!writeToFile("frame_rectangle.vs", LOAD_RESOURCE_STRING(shaders_frame_rectangle_vs)))
  {
    std::cout << "frame_rectangle.vs write file failed!" << std::endl;
  }

  if (!writeToFile("line.vs", LOAD_RESOURCE_STRING(shaders_line_vs)))
  {
    std::cout << "line.vs write file failed!" << std::endl;
  }

  if (!writeToFile("picking.vs", LOAD_RESOURCE_STRING(shaders_picking_vs)))
  {
    std::cout << "picking.vs write file failed!" << std::endl;
  }

  if (!writeToFile("plane.vs", LOAD_RESOURCE_STRING(shaders_plane_vs)))
  {
    std::cout << "plane.vs write file failed!" << std::endl;
  }

  if (!writeToFile("planeTexture.vs", LOAD_RESOURCE_STRING(shaders_planeTexture_vs)))
  {
    std::cout << "planeTexture.vs write file failed!" << std::endl;
  }

  if (!writeToFile("point.vs", LOAD_RESOURCE_STRING(shaders_point_vs)))
  {
    std::cout << "point.vs write file failed!" << std::endl;
  }

  if (!writeToFile("stl.vs", LOAD_RESOURCE_STRING(shaders_stl_vs)))
  {
    std::cout << "stl.vs write file failed!" << std::endl;
  }

  if (!writeToFile("texture.vs", LOAD_RESOURCE_STRING(shaders_texture_vs)))
  {
    std::cout << "texture.vs write file failed!" << std::endl;
  }

  if (!writeToFile("triangle.vs", LOAD_RESOURCE_STRING(shaders_triangle_vs)))
  {
    std::cout << "triangle.vs write file failed!" << std::endl;
  }

  if (!writeToFile("triangle_normal.vs", LOAD_RESOURCE_STRING(shaders_triangle_normal_vs)))
  {
    std::cout << "triangle_normal.vs write file failed!" << std::endl;
  }

  if (!writeToFile("triangle_normal.gs", LOAD_RESOURCE_STRING(shaders_triangle_normal_gs)))
  {
    std::cout << "triangle_normal.gs write file failed!" << std::endl;
  }

  if (!writeToFile("text.vs", LOAD_RESOURCE_STRING(shaders_text_vs)))
  {
    std::cout << "text.vs write file failed!" << std::endl;
  }

  if (!writeToFile("cone.vs", LOAD_RESOURCE_STRING(shaders_cone_vs)))
  {
    std::cout << "cone.vs write file failed!" << std::endl;
  }

  if (!writeToFile("cylinder.vs", LOAD_RESOURCE_STRING(shaders_cylinder_vs)))
  {
    std::cout << "cylinder.vs write file failed!" << std::endl;
  }

  if (!writeToFile("depth.vs", LOAD_RESOURCE_STRING(shaders_depth_vs)))
  {
    std::cout << "depth.vs write file failed!" << std::endl;
  }

  if (!writeToFile("xray.vs", LOAD_RESOURCE_STRING(shaders_xray_vs)))
  {
    std::cout << "xray.vs write file failed!" << std::endl;
  }

  if (!writeToFile("glass.vs", LOAD_RESOURCE_STRING(shaders_glass_vs)))
  {
    std::cout << "glass.vs write file failed!" << std::endl;
  }

  if (!writeToFile("normal.vs", LOAD_RESOURCE_STRING(shaders_normal_vs)))
  {
    std::cout << "normal.vs write file failed!" << std::endl;
  }

  if (!writeToFile("ring.vs", LOAD_RESOURCE_STRING(shaders_ring_vs)))
  {
    std::cout << "ring.vs write file failed!" << std::endl;
  }

  if (!writeToFile("sector.vs", LOAD_RESOURCE_STRING(shaders_sector_vs)))
  {
    std::cout << "sector.vs write file failed!" << std::endl;
  }

  if (!writeToFile("ball.fs", LOAD_RESOURCE_STRING(shaders_ball_fs)))
  {
    std::cout << "ball.fs write file failed!" << std::endl;
  }

  if (!writeToFile("bezier.fs", LOAD_RESOURCE_STRING(shaders_bezier_fs)))
  {
    std::cout << "bezier.fs write file failed!" << std::endl;
  }

  if (!writeToFile("circle.fs", LOAD_RESOURCE_STRING(shaders_circle_fs)))
  {
    std::cout << "circle.fs write file failed!" << std::endl;
  }

  if (!writeToFile("coordinate.fs", LOAD_RESOURCE_STRING(shaders_coordinate_fs)))
  {
    std::cout << "coordinate.fs write file failed!" << std::endl;
  }

  if (!writeToFile("cube.fs", LOAD_RESOURCE_STRING(shaders_cube_fs)))
  {
    std::cout << "cube.fs write file failed!" << std::endl;
  }

  if (!writeToFile("cubeTexture.fs", LOAD_RESOURCE_STRING(shaders_cubeTexture_fs)))
  {
    std::cout << "cubeTexture.fs write file failed!" << std::endl;
  }

  if (!writeToFile("frame_rectangle.fs", LOAD_RESOURCE_STRING(shaders_frame_rectangle_fs)))
  {
    std::cout << "frame_rectangle.fs write file failed!" << std::endl;
  }

  if (!writeToFile("line.fs", LOAD_RESOURCE_STRING(shaders_line_fs)))
  {
    std::cout << "line.fs write file failed!" << std::endl;
  }

  if (!writeToFile("picking.fs", LOAD_RESOURCE_STRING(shaders_picking_fs)))
  {
    std::cout << "picking.fs write file failed!" << std::endl;
  }

  if (!writeToFile("plane.fs", LOAD_RESOURCE_STRING(shaders_plane_fs)))
  {
    std::cout << "plane.fs write file failed!" << std::endl;
  }

  if (!writeToFile("planeTexture.fs", LOAD_RESOURCE_STRING(shaders_planeTexture_fs)))
  {
    std::cout << "planeTexture.fs write file failed!" << std::endl;
  }

  if (!writeToFile("point.fs", LOAD_RESOURCE_STRING(shaders_point_fs)))
  {
    std::cout << "point.fs write file failed!" << std::endl;
  }

  if (!writeToFile("stl.fs", LOAD_RESOURCE_STRING(shaders_stl_fs)))
  {
    std::cout << "stl.fs write file failed!" << std::endl;
  }

  if (!writeToFile("texture.fs", LOAD_RESOURCE_STRING(shaders_texture_fs)))
  {
    std::cout << "texture.fs write file failed!" << std::endl;
  }

  if (!writeToFile("triangle.fs", LOAD_RESOURCE_STRING(shaders_triangle_fs)))
  {
    std::cout << "triangle.fs write file failed!" << std::endl;
  }

  if (!writeToFile("triangle_normal.fs", LOAD_RESOURCE_STRING(shaders_triangle_normal_fs)))
  {
    std::cout << "triangle_normal.fs write file failed!" << std::endl;
  }

  if (!writeToFile("text.fs", LOAD_RESOURCE_STRING(shaders_text_fs)))
  {
    std::cout << "text.fs write file failed!" << std::endl;
  }

  if (!writeToFile("cone.fs", LOAD_RESOURCE_STRING(shaders_cone_fs)))
  {
    std::cout << "cone.fs write file failed!" << std::endl;
  }

  if (!writeToFile("cylinder.fs", LOAD_RESOURCE_STRING(shaders_cylinder_fs)))
  {
    std::cout << "cylinder.fs write file failed!" << std::endl;
  }

  if (!writeToFile("depth.fs", LOAD_RESOURCE_STRING(shaders_depth_fs)))
  {
    std::cout << "depth.fs write file failed!" << std::endl;
  }

  if (!writeToFile("xray.fs", LOAD_RESOURCE_STRING(shaders_xray_fs)))
  {
    std::cout << "xray.fs write file failed!" << std::endl;
  }

  if (!writeToFile("glass.fs", LOAD_RESOURCE_STRING(shaders_glass_fs)))
  {
    std::cout << "glass.fs write file failed!" << std::endl;
  }

  if (!writeToFile("normal.fs", LOAD_RESOURCE_STRING(shaders_normal_fs)))
  {
    std::cout << "normal.fs write file failed!" << std::endl;
  }

  if (!writeToFile("ring.fs", LOAD_RESOURCE_STRING(shaders_ring_fs)))
  {
    std::cout << "ring.fs write file failed!" << std::endl;
  }

  if (!writeToFile("sector.fs", LOAD_RESOURCE_STRING(shaders_sector_fs)))
  {
    std::cout << "sector.fs write file failed!" << std::endl;
  }

  if (!writeToFile("3dplugin.conf", LOAD_RESOURCE_STRING(resources_conf_3dplugin_conf)))
  {
    std::cout << "3dplugin.conf write file failed!" << std::endl;
  }

  if (!writeToFile("arrow.STL", LOAD_RESOURCE_STRING(resources_stls_arrow_STL)))
  {
    std::cout << "arrow.STL write file failed!" << std::endl;
  }

  if (!writeToFile("marble.jpg", LOAD_RESOURCE_STRING(resources_textures_marble_png)))
  {
    std::cout << "marble.jpg write file failed!" << std::endl;
  }

  if (!writeToFile("plane.png", LOAD_RESOURCE_STRING(resources_textures_plane_png)))
  {
    std::cout << "plane.png write file failed!" << std::endl;
  }

  if (!writeToFile("Antonio-Bold.ttf", LOAD_RESOURCE_STRING(resources_fonts_Antonio_Bold_ttf)))
  {
    std::cout << "Antonio-Bold.ttf write file failed!" << std::endl;
  }

  if (!writeToFile("Antonio-Light.ttf", LOAD_RESOURCE_STRING(resources_fonts_Antonio_Light_ttf)))
  {
    std::cout << "Antonio-Light.ttf write file failed!" << std::endl;
  }

  if (!writeToFile("Antonio-Regular.ttf", LOAD_RESOURCE_STRING(resources_fonts_Antonio_Regular_ttf)))
  {
    std::cout << "Antonio-Regular.ttf write file failed!" << std::endl;
  }

  if (!writeToFile("OCRAEXT.ttf", LOAD_RESOURCE_STRING(resources_fonts_OCRAEXT_ttf)))
  {
    std::cout << "OCRAEXT.ttf write file failed!" << std::endl;
  } 
  
  if (!writeToFile("simsun.ttc", LOAD_RESOURCE_STRING(resources_fonts_simsun_ttc)))
  {
    std::cout << "simsun.ttc write file failed!" << std::endl;
  }

#endif // _WIN32
}

bool getFiles(std::string path, std::vector<std::string>& files)
{
  if (std::filesystem::exists(path))
  {
    for (const auto& entry : std::filesystem::directory_iterator(path))
    {
      files.push_back(entry.path().string());
    }

    return true;
  }
  else
  {
    std::cout << "path " << path << "is not exist!" << std::endl;
    return false;
  }
}

//删除文件夹，输入string字符串类型的相对路径
bool removeDirectory(const std::string& dirPath)
{
  std::vector<std::string> dirFileList;
  getFiles(dirPath, dirFileList);  //读取所有文件

  bool delete_failed_flag = false;

  while (!dirFileList.empty())
  {
    std::string fileName = dirFileList.back(); //从后往前删除
#ifdef _WIN32

    if (DeleteFile(fileName.c_str()) != 1) //一个个删除子文件
    {
      std::cout << "delete file" << fileName << "failed!" << std::endl;
      delete_failed_flag = true;
    }

#else __linux__

    if (remove(fileName.c_str()) != 0)
    {
      std::cout << "delete file" << fileName << "failed!" << std::endl;
      delete_failed_flag = true;
    }

#endif
    dirFileList.pop_back();
  }

#ifdef _WIN32

  //删除文件夹，空文件夹才能用这个函数删除
  if (RemoveDirectory(dirPath.c_str()) != 1)
  {
    std::cout << "delete dir" << dirPath << "failed!" << std::endl;
    delete_failed_flag = true;
  }

#else __linux__

  if (rmdir(dirPath.c_str()) != 0)
  {
    std::cout << "delete dir" << dirPath << "failed!" << std::endl;
    delete_failed_flag = true;
  }

#endif

  return !delete_failed_flag;
}

void clearResource()
{
  std::cout << "clear resource!" << std::endl;
#ifdef _WIN32
  char* path_c = NULL;
  path_c = _getcwd(NULL, 1);
#else __linux__
  const int MAX_PATH_LEN = 512;
  char path_c[MAX_PATH_LEN] = { 0 };
  getcwd(path_c, MAX_PATH_LEN);
#endif // _WIN32

  std::string path = path_c;

  removeDirectory(path + "/resources/conf");
  removeDirectory(path + "/resources/stls");
  removeDirectory(path + "/resources/textures");
  removeDirectory(path + "/resources/fonts");
  removeDirectory(path + "/resources");
  removeDirectory(path + "/shaders");
}

