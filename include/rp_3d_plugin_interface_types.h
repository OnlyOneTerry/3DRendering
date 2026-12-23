#ifndef RP_3D_PLUGIN_INTERFACE_TYPES_H_
#define RP_3D_PLUGIN_INTERFACE_TYPES_H_

enum RP3D_ERROR_CODE
{
  RP3D_NO_ERROR = 0,
  RP3D_FAILED = -1,
  RP3D_ERROR_START = -1900,
  RP3D_INTERFACE_NOT_IMPL = -1901,
  RP3D_INTERFACE_DATA_INVALID = -1902,
  RP3D_OBJECT_NOT_FOUND = -1903,
  RP3D_OBJECT_NO_NAME = -1904,
};

enum RP3D_VIEW_TYPE
{
  RP3D_VIEW_LEFT = 0,
  RP3D_VIEW_RIGHT,
  RP3D_VIEW_TOP,
  RP3D_VIEW_FRONT,
  RP3D_VIEW_BOTTOM,
  RP3D_VIEW_BACK,
  RP3D_VIEW_PERSPECTIVE
};

typedef int OBJ_ID;
typedef unsigned int RP3D_LEN;
typedef void* Rp3dHandle;
typedef void* RpWindHwnd;

struct Rp3dVec3f
{
  float x;
  float y;
  float z;
};

struct Rp3dVec3i
{
  int x;
  int y;
  int z;
};

struct Rp3dVec4f
{
  float x;
  float y;
  float z;
  float a;
};

struct Rp3dPosef
{
  Rp3dVec3f origin;
  Rp3dVec3f axis_x;
  Rp3dVec3f axis_y;
};

enum TRANSFORM_TYPE
{
  WORLD_TRANSFORM = 0,
  LOCAL_TRANSFORM,
  REFERENCE_TRANSFORM,
};

struct CallbackInfo
{
  int point_selected_id;
  int base_id;
  Rp3dVec3f cursor_pos;
  Rp3dVec3f positon;
  Rp3dVec3f base_position;
};

struct RotateCallbackInfo
{
  int base_id;
  float rotate_angle;
  Rp3dVec3f rotate_axis;
};

struct SurfaceCaptureCallbackInfo
{
  int operated_base_id;
  int surface_belong_id;
};

typedef void(*POINT_SELECT_CALLBACK)(CallbackInfo* info, void* p);
typedef void(*FRAME_SELECT_CALLBACK)(int* obj_id, int* len, void* p);
typedef void(*MOUSE_BUTTON_CALLBACK)(CallbackInfo* info, int mouse_event_type, void* p);
typedef void(*ROTATE_CALLBACK)(RotateCallbackInfo* info, void* p);
typedef void(*SURFACE_CAPTURE_CALLBACK)(SurfaceCaptureCallbackInfo* info, void* p);
#endif // RP_3D_PLUGIN_INTERFACE_TYPES_H_
