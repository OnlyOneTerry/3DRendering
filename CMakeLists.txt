cmake_minimum_required(VERSION 3.8.2)

set(CMAKE_CXX_STANDARD 17)

if (CMAKE_HOST_SYSTEM_NAME MATCHES "Windows")
set(CMAKE_TOOLCHAIN_FILE "$ENV{VCPKG_BASE_DIR}/scripts/buildsystems/vcpkg.cmake")
SET(OS_WIN ON)
else()
SET(OS_WIN OFF)
SET(OS_LINUX ON)

FUNCTION(ADD_RESOURCES out_var)
  SET(result)
  FOREACH(in_f ${ARGN})
    FILE(RELATIVE_PATH src_f ${CMAKE_SOURCE_DIR} ${CMAKE_CURRENT_SOURCE_DIR}/${in_f})
    SET(out_f "${CMAKE_SOURCE_DIR}/${in_f}.o")
    ADD_CUSTOM_COMMAND(OUTPUT ${out_f}
      COMMAND ld -r -b binary -o ${out_f} ${src_f}
      DEPENDS ${in_f}
      WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
      COMMENT "Building GLSL object ${out_f}"
      VERBATIM
      )
    LIST(APPEND result ${out_f})
  ENDFOREACH()
  SET(${out_var} "${result}" PARENT_SCOPE)
ENDFUNCTION()
# A simple program that uses resources
FIlE(GLOB GLOB_VS RELATIVE ${CMAKE_SOURCE_DIR} shaders/*.vs)
FIlE(GLOB GLOB_FS RELATIVE ${CMAKE_SOURCE_DIR} shaders/*.fs)
FIlE(GLOB GLOB_GS RELATIVE ${CMAKE_SOURCE_DIR} shaders/*.gs)
FIlE(GLOB GLOB_STL RELATIVE ${CMAKE_SOURCE_DIR} resources/stls/*.STL)
FIlE(GLOB GLOB_CONF RELATIVE ${CMAKE_SOURCE_DIR} resources/conf/*.conf)
FIlE(GLOB GLOB_TEXTURE RELATIVE ${CMAKE_SOURCE_DIR} resources/textures/*.png)
FIlE(GLOB GLOB_FONTS RELATIVE ${CMAKE_SOURCE_DIR} resources/fonts/*.ttf resources/fonts/*.ttc)

ADD_RESOURCES(RESOURCES 
              ${GLOB_VS} 
              ${GLOB_FS} 
			  ${GLOB_GS}
              ${GLOB_STL} 
              ${GLOB_CONF} 
              ${GLOB_TEXTURE}
              ${GLOB_FONTS}
)

endif()

project(rp_3d_plugin)

#add_definitions(/wd4996 /wd4244)

find_package(glm REQUIRED)
find_package(glfw3 REQUIRED)
find_package(Eigen3 CONFIG REQUIRED)
find_package(fcl CONFIG REQUIRED)
find_package(orocos_kdl CONFIG REQUIRED)
find_package(ompl CONFIG REQUIRED)
#find_package(assimp REQUIRED)
if(OS_WIN)
find_package(tinyxml REQUIRED)
find_package(log4cplus CONFIG REQUIRED)
find_package(freetype CONFIG REQUIRED)
set(FREETYPE_LIB freetype)
set(TINGY_XML_LIB unofficial-tinyxml::unofficial-tinyxml)
set(LOG4CPP_LIB log4cplus::log4cplus)
else()
set(TINGY_XML_LIB tinyxml)
set(LOG4CPP_LIB log4cplus)
set(LOG4CPP_INC )
#set(FREETYPE_LIB freetype)
endif()


find_path(EGL_REGISTRY_INCLUDE_DIRS "EGL/egl.h")
find_path(FREETYPE_INCLUDE_DIR "freetype2/ft2build.h")

include_directories(
  include
)

FILE(GLOB GLOB_HEADERS
  include/geometryMath/*.h
  include/painterEngine/*.h
  include/urdfParse/*.h
  include/common/*.h
  include/utilTools/*.h
  include/*.h
)

FILE(GLOB GLOB_SRCS
  src/geometryMath/*.cpp
  src/painterEngine/*.cpp
  src/urdfParse/*.cpp
  src/utilTools/*.cpp
  resources/rp_3d_plugin.rc
)

set(SRC_FILES
  src/glad.c
  src/engine/RenderRuntime.cpp
#  src/main.cpp
  src/stb_image.cpp
  src/resource.cpp
  src/load_resource.cpp
  src/rp_3d_plugin_interface.cpp
)

add_library(${PROJECT_NAME} SHARED
  ${SRC_FILES}
  ${GLOB_SRCS}
  ${GLOB_HEADERS}
  ${RESOURCES}
)
target_compile_definitions(${PROJECT_NAME} PRIVATE
  "-DRP_3D_PLUGIN_INTERFACE_EXPORTS"
  "-DGLFW_EXPOSE_NATIVE_WIN32"
  "-DNOMINMAX"
)

target_include_directories(${PROJECT_NAME} PRIVATE
  ${EGL_REGISTRY_INCLUDE_DIRS}
  #location of freetype on linux
  ${FREETYPE_INCLUDE_DIR}/freetype2
)
target_link_directories(${PROJECT_NAME} PUBLIC
  lib
  ${rp_EXTRA_LIB_DIRS}
)
target_link_libraries(${PROJECT_NAME} PUBLIC
  ${rp_EXTRA_LIB_NAME}
  ${TINGY_XML_LIB}
  ${LOG4CPP_LIB}
  ${FREETYPE_LIB}
  glfw
)

# Robotics dependencies are internal to the plugin.
set(ROBOTICS_LIBRARIES
  Eigen3::Eigen
  fcl
  orocos-kdl
  ompl::ompl
)
target_link_libraries(${PROJECT_NAME} PRIVATE ${ROBOTICS_LIBRARIES})

add_executable(${PROJECT_NAME}_demo
  src/3d_plugin_demo.cpp
)

target_link_libraries(${PROJECT_NAME}_demo ${PROJECT_NAME})

# CPU-only regression tests do not create a window or an OpenGL context.
include(CTest)
if(BUILD_TESTING)
  add_executable(geometry_baseline_tests
    tests/geometry_baseline_tests.cpp
    src/geometryMath/GeometryMath.cpp
  )
  target_link_libraries(geometry_baseline_tests PRIVATE glm::glm)
  add_test(NAME geometry_baseline COMMAND geometry_baseline_tests)

  add_executable(urdf_baseline_tests
    tests/urdf_baseline_tests.cpp
    src/urdfParse/UrdfParser.cpp
  )
  target_link_libraries(urdf_baseline_tests PRIVATE glm::glm ${TINGY_XML_LIB})
  add_test(NAME urdf_baseline COMMAND urdf_baseline_tests)

  add_executable(robotics_dependencies_tests tests/robotics_dependencies_tests.cpp)
  target_link_libraries(robotics_dependencies_tests PRIVATE ${ROBOTICS_LIBRARIES})
  add_test(NAME robotics_dependencies COMMAND robotics_dependencies_tests)

  add_executable(color_batch_tests tests/color_batch_tests.cpp)
  add_test(NAME color_batch COMMAND color_batch_tests)

  find_package(Threads REQUIRED)
  add_executable(render_command_queue_tests tests/render_command_queue_tests.cpp)
  target_link_libraries(render_command_queue_tests PRIVATE Threads::Threads)
  add_test(NAME render_command_queue COMMAND render_command_queue_tests)
endif()
