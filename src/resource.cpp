
#ifdef  _WIN32
#include "common/resource.h"

HMODULE GCM()
{
  HMODULE h_module = nullptr;
  GetModuleHandleEx(
    GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
    (LPCTSTR)GCM,
    &h_module
  );
  return h_module;
}
#endif