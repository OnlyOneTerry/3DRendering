//{{NO_DEPENDENCIES}}
// Microsoft Visual C++ generated include file.
// Used by rp_3d_plugin.rc

// 新对象的下一组默认值
//

#ifndef RESOURCES_H
#define RESOURCES_H
#ifdef __linux__
#include <cstddef>
class Resource
{
public:
  Resource(const char* start, const char* end) : mData(start),
    mSize(end - start)
  {}
  const char* const& data() const
  {
    return mData;
  }
  const size_t& size() const
  {
    return mSize;
  }

private:
  const char* begin() const
  {
    return mData;
  }

  const char* end() const
  {
    return mData + mSize;
  }

  const char* mData;
  size_t mSize;
};
#define LOAD_RESOURCE_STRING(x) ([]() {                                    \
        extern const char _binary_##x##_start, _binary_##x##_end;   \
        Resource resource = Resource(&_binary_##x##_start, &_binary_##x##_end);  \
        return std::string(resource.data(), resource.size());\
    })()
#elif _WIN32

#include <Windows.h>
#ifdef APSTUDIO_INVOKED
#ifndef APSTUDIO_READONLY_SYMBOLS
#define _APS_NEXT_RESOURCE_VALUE        101
#define _APS_NEXT_COMMAND_VALUE         40001
#define _APS_NEXT_CONTROL_VALUE         1001
#define _APS_NEXT_SYMED_VALUE           101
#endif
#endif

#define GS_FILE                   256
#define VS_FILE                   255
#define FS_FILE                   254
#define CONF_FILE                 253
#define STL_FILE                  252
#define TEXTURES_FILE             251

#define BALL_VS                   250
#define BEZIER_VS                 249
#define CIRCLE_VS                 248
#define COORDINATE_VS             247
#define CUBE_VS                   246
#define CUBE_TEXTRUE_VS           245
#define FRAME_RECTANGLE_VS        244
#define LINE_VS                   243
#define PICKING_VS                242
#define PLANE_VS                  241
#define PLANE_TEXTRUE_VS          240
#define POINT_VS                  239
#define STL_VS                    238
#define TEXTRUE_VS                237
#define TRIANGLE_VS               236
#define TRIANGLE_NORMAL_VS        235


#define BALL_FS                   234
#define BEZIER_FS                 233
#define CIRCLE_FS                 232
#define COORDINATE_FS             231
#define CUBE_FS                   230
#define CUBE_TEXTRUE_FS           229
#define FRAME_RECTANGLE_FS        228
#define LINE_FS                   227
#define PICKING_FS                226
#define PLANE_FS                  225
#define PLANE_TEXTRUE_FS          224
#define POINT_FS                  223
#define STL_FS                    222
#define TEXTRUE_FS                221
#define TRIANGLE_FS               220
#define TRIANGLE_NORMAL_FS        219


#define R_3DPLUGIN_CONF           218


#define ARROW_STL                 217


#define MARBLE_PNG                216
#define PLANE_PNG                 215


#define ANTONIO_BOLD_TTF          214
#define FONT_FILE                 213
#define ANTONIO_LIGHT_TTF         212
#define ANTONIO_REGULAR_TTF       211
#define OCRAEXT_TTF               210
#define SIMSUN_TTC                209

#define TEXT_FS                   208
#define TEXT_VS                   207

#define NORMAL_FS                 206
#define NORMAL_VS                 205

#define RING_FS                   204
#define RING_VS                   203
#define SECTOR_FS                 202
#define SECTOR_VS                 201
#define CONE_FS                   200
#define CONE_VS                   199
#define CYLINDER_FS               198
#define CYLINDER_VS               197
#define TRIANGLE_NORMAL_GS        196
#define DEPTH_VS                  195
#define DEPTH_FS                  194
#define XRAY_VS                   193
#define XRAY_FS                   192
#define GLASS_VS                  191
#define GLASS_FS                  190
HMODULE GCM();



#define LOAD_RESOURCE_STRING(FILE_NAME, FILE_TYPE) ([]() {\
          std::string result;\
          HRSRC h_res = FindResource(GCM(), MAKEINTRESOURCE(FILE_NAME), MAKEINTRESOURCE(FILE_TYPE));\
          HGLOBAL h_data = LoadResource(GCM(), h_res);\
          DWORD h_size = SizeofResource(GCM(), h_res);\
          char* h_final = (char*)LockResource(h_data);\
          result.assign(h_final, h_size);\
          return result;\
    })()

#endif // Linux

#endif // RESOURCES_H

