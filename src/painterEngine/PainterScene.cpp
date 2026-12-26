#include "painterEngine/PainterScene.h"
#include "painterEngine/PainterViewer.h"
#include "painterEngine/GraphicItemBase.h"
#include "painterEngine/GraphicItemLine.h"
#include "painterEngine/GraphicItemTriangle.h"
#include "painterEngine/GraphicItemCube.h"
#include "painterEngine/GraphicItemPoint.h"
#include "painterEngine/GraphicItemCircle.h"
#include "painterEngine/GraphicItemSphere.h"
#include "painterEngine/GraphicItemBezier.h"
#include "painterEngine/GraphicUrdfModel.h"
#include "painterEngine/GraphicItemPlane.h"
#include "painterEngine/GraphicItemToolPoint.h"
#include "painterEngine/FrameSelectAll.h"
#include "painterEngine/Operator3D.h"
#include "painterEngine/GraphicItemRing.h"
#include "painterEngine/GraphicItemSector.h"
#include "painterEngine/GraphicItemArc.h"
#include "painterEngine/GraphicItemCone.h"
#include "painterEngine/GraphicGrid.h"
#include "painterEngine/GraphicHorizonGrid.h"
#include "painterEngine/GraphicItemText.h"
#include "painterEngine/GraphicCreator.h"
#include "painterEngine/CapturePointManager.h"
#include "painterEngine/RenderModeManager.h"
#include <tinynurbs/tinynurbs.h>
#include <cstdlib>
#include <stb_image.h>
#include <set>
#include <math.h>
#include "rp_3d_plugin_interface_types.h"
#include "painterEngine/Coordinate.h"
#include "painterEngine/GraphicLocalCoor.h"
#include "painterEngine/AbsordLine.h"
#include "painterEngine/MeasureTool.h"
#include "utilTools/LogUtils.h"
#include "utilTools/TimerTool.h"
#include "utilTools/CommonFunc.h"
#include "stb_image_write.h"

#ifdef _MSC_VER
#include <direct.h>
#else
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#endif
#ifdef _DEBUG
#define TEST_ 
#endif

PainterScene::PainterScene()
{

#ifdef _WIN32
  char* path_c = NULL;
  path_c = std::getenv("USERPROFILE");
  shader_base_dir_ = path_c + std::string("/shaders/");
  resource_base_dir_ = path_c + std::string("/resources/");
#else __linux__
  char* path_c = NULL;
  path_c = std::getenv("HOME");
  shader_base_dir_ = path_c + std::string("/shaders/");
  resource_base_dir_ = path_c + std::string("/resources/");
#endif // _WIN32

  if (!graphic_creator_)
  {
    graphic_creator_ = new GraphicCreator(this);
  }

}

PainterScene::~PainterScene()
{
  // 多种图元共享同一 Shader，按指针去重后释放，避免重复删除。
  std::set<Shader*> shaders;
  for (const auto& entry : shader_map_)
  {
    if (entry.second) shaders.insert(entry.second);
  }
  for (auto* shader : shaders) delete shader;
  shader_map_.clear();

  clearMeasureTool();

  if (painter_viewer_)
  {
    delete painter_viewer_;
    painter_viewer_ = nullptr;
  }
  glfwTerminate();
}

void PainterScene::initScene()
{
  createRenderModeManager();
  configureShaders();
  configureViewer();
  createDefaultGrid();
  createCoordinate();
  create3DOperator();
  createAdsordLine();
  setViewType(display_utils::VIEW_PERSPECTIVE);
  coordinate_->roatateCoordinateSystem();
  coordinate_->recordCurrentYawPitch();
  picking_texture_.init(scr_width_, scr_height_);
  normal_texture_.init(scr_width_, scr_height_);
  position_texture_.init(scr_width_, scr_height_);
  picking_triangle_.init(scr_width_, scr_height_);
#if 0
  //灯光显示
  float center[3] = { light_pos_.x, light_pos_.y, light_pos_.z };
  float color[3] = { 1.0f, 1.0f, 1.0f };
  light_id_ = addSphere(center, 5, color);
  l
#endif
    createFrameRateText();
  initCursorFollowedCoor();
  initPointCapture();
  keep3DOperatorSize();
  createRenderModeManager();
  is_scene_init_ = true;
}

void PainterScene::initLogConfig()
{
  //初始化日志配置
  log4cplus::initialize();
  PropertyConfigurator::doConfigure(LOG4CPLUS_TEXT(resource_base_dir_ + "conf/3dplugin.conf"));
  LOG_RPENGINE_INFO("initialize Log");
}

void PainterScene::configureViewer()
{
  if (!painter_viewer_)
  {
    painter_viewer_ = new PainterViewer();
  }

  painter_viewer_->setBaseShaderPath(shader_base_dir_);
  painter_viewer_->setNear(near_);
  painter_viewer_->setFar(far_);
  painter_viewer_->setViewPortSize(scr_width_, scr_height_);
  painter_viewer_->configureFourView();
}

void PainterScene::configureShaders()
{
  std::string vs_path = shader_base_dir_ + "point.vs", fs_path = shader_base_dir_ + "point.fs";
  Shader* point_shader = new Shader(vs_path.c_str(), fs_path.c_str(), nullptr);
  shader_map_.insert(std::pair<display_utils::ItemType, Shader*>(display_utils::ITEM_SINGLE_POINT, point_shader));
  shader_map_.insert(std::pair<display_utils::ItemType, Shader*>(display_utils::ITEM_MULTI_POINT, point_shader));

  vs_path = shader_base_dir_ + "line.vs", fs_path = shader_base_dir_ + "line.fs";
  Shader* line_shader = new Shader(vs_path.c_str(), fs_path.c_str(), nullptr);
  shader_map_.insert(std::pair<display_utils::ItemType, Shader*>(display_utils::ITEM_LINE, line_shader));
  shader_map_.insert(std::pair<display_utils::ItemType, Shader*>(display_utils::ITEM_COOR_LINE_WORLD, line_shader));
  shader_map_.insert(std::pair<display_utils::ItemType, Shader*>(display_utils::ITEM_COOR_LINE_CUSTOM, line_shader));
  shader_map_.insert(std::pair<display_utils::ItemType, Shader*>(display_utils::ITEM_GRID_LINE, line_shader));
  shader_map_.insert(std::pair<display_utils::ItemType, Shader*>(display_utils::ITEM_HORIZON_GRID_LINE, line_shader));
  shader_map_.insert(std::pair<display_utils::ItemType, Shader*>(display_utils::ITEM_MEASURE_LENGTH_COMPONENT_LINE, line_shader));
  shader_map_.insert(std::pair<display_utils::ItemType, Shader*>(display_utils::ITEM_MEASURE_ANGLE_COMPONENT_LINE, line_shader));
  shader_map_.insert(std::pair<display_utils::ItemType, Shader*>(display_utils::ITEM_BEIZER, line_shader));
  shader_map_.insert(std::pair<display_utils::ItemType, Shader*>(display_utils::ITEM_BOUNDING_BOX, line_shader));

  vs_path = shader_base_dir_ + "coordinate.vs", fs_path = shader_base_dir_ + "coordinate.fs";
  Shader* coordinate_shader = new Shader(vs_path.c_str(), fs_path.c_str(), nullptr);
  shader_map_.insert(std::pair<display_utils::ItemType, Shader*>(display_utils::ITEM_COOR_LINE_CORNER, coordinate_shader));

  vs_path = shader_base_dir_ + "stl.vs", fs_path = shader_base_dir_ + "stl.fs";
  Shader* stl_shader = new Shader(vs_path.c_str(), fs_path.c_str(), nullptr);
  shader_map_.insert(std::pair<display_utils::ItemType, Shader*>(display_utils::ITEM_LINK_STL, stl_shader));
  shader_map_.insert(std::pair<display_utils::ItemType, Shader*>(display_utils::ITEM_SINGLE_STL, stl_shader));
  shader_map_.insert(std::pair<display_utils::ItemType, Shader*>(display_utils::ITEM_3DOPERATOR_STL, stl_shader));

  vs_path = shader_base_dir_ + "plane.vs", fs_path = shader_base_dir_ + "plane.fs";
  Shader* plane_shader = new Shader(vs_path.c_str(), fs_path.c_str(), nullptr);
  shader_map_.insert(std::pair<display_utils::ItemType, Shader*>(display_utils::ITEM_PLANE, plane_shader));
  shader_map_.insert(std::pair<display_utils::ItemType, Shader*>(display_utils::ITEM_3DOPERATOR_PLANE, plane_shader));

  vs_path = shader_base_dir_ + "ball.vs", fs_path = shader_base_dir_ + "ball.fs";
  Shader* ball_shader = new Shader(vs_path.c_str(), fs_path.c_str(), nullptr);
  shader_map_.insert(std::pair<display_utils::ItemType, Shader*>(display_utils::ITEM_3DOPERATOR_SPHERE, ball_shader));
  shader_map_.insert(std::pair<display_utils::ItemType, Shader*>(display_utils::ITEM_SPHERE, ball_shader));
  shader_map_.insert(std::pair<display_utils::ItemType, Shader*>(display_utils::ITEM_SPHERE_POINT, ball_shader));
  shader_map_.insert(std::pair<display_utils::ItemType, Shader*>(display_utils::ITEM_MEASURE_LENGTH_COMPONENT_SPHERE, ball_shader));
  shader_map_.insert(std::pair<display_utils::ItemType, Shader*>(display_utils::ITEM_MEASURE_ANGLE_COMPONENT_SPHERE, ball_shader));
  shader_map_.insert(std::pair<display_utils::ItemType, Shader*>(display_utils::ITEM_COOR_SPHERE_CUSTOM, ball_shader));

  vs_path = shader_base_dir_ + "ring.vs", fs_path = shader_base_dir_ + "ring.fs";
  Shader* ring_shader = new Shader(vs_path.c_str(), fs_path.c_str(), nullptr);
  shader_map_.insert(std::pair<display_utils::ItemType, Shader*>(display_utils::ITEM_RING, ring_shader));
  shader_map_.insert(std::pair<display_utils::ItemType, Shader*>(display_utils::ITEM_3DOPERATOR_RING, ring_shader));

  vs_path = shader_base_dir_ + "cube.vs", fs_path = shader_base_dir_ + "cube.fs";
  Shader* cube_shader = new Shader(vs_path.c_str(), fs_path.c_str(), nullptr);
  shader_map_.insert(std::pair<display_utils::ItemType, Shader*>(display_utils::ITEM_CUBE, cube_shader));

  vs_path = shader_base_dir_ + "triangle_normal.vs", fs_path = shader_base_dir_ + "triangle_normal.fs";
  std::string gs_path = shader_base_dir_ + "triangle_normal.gs";
  Shader* triangle_normal_shader = new Shader(vs_path.c_str(), fs_path.c_str(), gs_path.c_str());
  shader_map_.insert(std::pair<display_utils::ItemType, Shader*>(display_utils::ITEM_TRIANGLE_NORMAL, triangle_normal_shader));

  vs_path = shader_base_dir_ + "triangle.vs", fs_path = shader_base_dir_ + "triangle.fs";
  Shader* triangle_shader = new Shader(vs_path.c_str(), fs_path.c_str(), nullptr);

  shader_map_.insert(std::pair<display_utils::ItemType, Shader*>(display_utils::ITEM_TRIANGLE, triangle_shader));
  shader_map_.insert(std::pair<display_utils::ItemType, Shader*>(display_utils::ITEM_MESH, triangle_shader));

  vs_path = shader_base_dir_ + "text.vs", fs_path = shader_base_dir_ + "text.fs";
  Shader* text_shader = new Shader(vs_path.c_str(), fs_path.c_str(), nullptr);
  shader_map_.insert(std::pair<display_utils::ItemType, Shader*>(display_utils::ITEM_TEXT, text_shader));
  shader_map_.insert(std::pair<display_utils::ItemType, Shader*>(display_utils::ITEM_MEASURE_LENGTH_COMPONENT_TEXT, text_shader));
  shader_map_.insert(std::pair<display_utils::ItemType, Shader*>(display_utils::ITEM_MEASURE_ANGLE_COMPONENT_TEXT, text_shader));
  shader_map_.insert(std::pair<display_utils::ItemType, Shader*>(display_utils::ITEM_3DOPERATOR_TEXT, text_shader));
  shader_map_.insert(std::pair<display_utils::ItemType, Shader*>(display_utils::ITEM_COORDINATE_TEXT, text_shader));

  vs_path = shader_base_dir_ + "circle.vs", fs_path = shader_base_dir_ + "circle.fs";
  Shader* circle_shader = new Shader(vs_path.c_str(), fs_path.c_str(), nullptr);
  shader_map_.insert(std::pair<display_utils::ItemType, Shader*>(display_utils::ITEM_CIRCLE, circle_shader));
  shader_map_.insert(std::pair<display_utils::ItemType, Shader*>(display_utils::ITEM_ARC, circle_shader));

  vs_path = shader_base_dir_ + "sector.vs", fs_path = shader_base_dir_ + "sector.fs";
  Shader* sector_shader = new Shader(vs_path.c_str(), fs_path.c_str(), nullptr);
  shader_map_.insert(std::pair<display_utils::ItemType, Shader*>(display_utils::ITEM_SECTOR, sector_shader));
  shader_map_.insert(std::pair<display_utils::ItemType, Shader*>(display_utils::ITEM_3DOPERATOR_SECTOR, sector_shader));

  vs_path = shader_base_dir_ + "cone.vs", fs_path = shader_base_dir_ + "cone.fs";
  Shader* cone_shader = new Shader(vs_path.c_str(), fs_path.c_str(), nullptr);
  shader_map_.insert(std::pair<display_utils::ItemType, Shader*>(display_utils::ITEM_CONE, cone_shader));
  shader_map_.insert(std::pair<display_utils::ItemType, Shader*>(display_utils::ITEM_ARROW, cone_shader));

  vs_path = shader_base_dir_ + "cylinder.vs", fs_path = shader_base_dir_ + "cylinder.fs";
  Shader* cylinder_shader = new Shader(vs_path.c_str(), fs_path.c_str(), nullptr);
  shader_map_.insert(std::pair<display_utils::ItemType, Shader*>(display_utils::ITEM_CYLINDER, cylinder_shader));

  vs_path = shader_base_dir_ + "frame_rectangle.vs", fs_path = shader_base_dir_ + "frame_rectangle.fs";
  Shader* frame_rect_shader = new Shader(vs_path.c_str(), fs_path.c_str(), nullptr);
  shader_map_.insert(std::pair<display_utils::ItemType, Shader*>(display_utils::ITEM_FRAME_SELECT_RECT, frame_rect_shader));

  vs_path = shader_base_dir_ + "normal.vs", fs_path = shader_base_dir_ + "normal.fs";
  normal_shader_ = new Shader(vs_path.c_str(), fs_path.c_str());

  vs_path = shader_base_dir_ + "depth.vs", fs_path = shader_base_dir_ + "depth.fs";
  Shader* depth_shader = new Shader(vs_path.c_str(), fs_path.c_str());
  if (render_manager_)render_manager_->setRenderDepthShader(depth_shader);
  vs_path = shader_base_dir_ + "xray.vs", fs_path = shader_base_dir_ + "xray.fs";
  Shader* xray_shader = new Shader(vs_path.c_str(), fs_path.c_str());
  if (render_manager_)render_manager_->setRenderXrayShader(xray_shader);
  vs_path = shader_base_dir_ + "glass.vs", fs_path = shader_base_dir_ + "glass.fs";
  Shader* glass_shader = new Shader(vs_path.c_str(), fs_path.c_str());
  if (render_manager_)render_manager_->setRenderGlassShader(glass_shader);
}

void PainterScene::run()
{
  std::shared_ptr<MyMessage> fun_msg;

  if (!window_ptr_)
  {
    return;
  }

  thread_is_end_ = false;

  //渲染循环
  while (!glfwWindowShouldClose(window_ptr_))
  {
    if (exit_)
    {
      glfwSetWindowShouldClose(window_ptr_, true);
    }

    int speed = 1000 / draw_frame_rate_;

    std::this_thread::sleep_for(std::chrono::milliseconds(speed));

    if (g_fun_mq_.size() > 0)
    {

      std::unique_lock<std::mutex> lck(g_fun_mq_.mtx_);

      while (!g_fun_mq_.queue_.size())
      {
        g_fun_mq_.cv_.wait(lck);
      }

      while (g_fun_mq_.queue_.size())
      {
        fun_msg = g_fun_mq_.queue_.front();
        if (fun_msg->item_)
        {
          if (fun_msg->item_->getType() == display_utils::ITEM_TEXT)
          {
            GraphicItemText* item_text = dynamic_cast<GraphicItemText*>(fun_msg->item_);
            item_text->loadFacesByASCII();
            item_text->loadFacesByUnicode();
          }
          fun_msg->item_->initVAOVBO();
        }
        if (fun_msg->fun_)
        {
          fun_msg->fun_();
        }
        g_fun_mq_.queue_.pop();
      }

      g_fun_mq_.produce_.notify_one();
    }

    float current_frame = glfwGetTime();
    delta_time_ = current_frame - last_frame_;
    last_frame_ = current_frame;

    displayFrameRate();

    glEnable(GL_MULTISAMPLE);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);

    if (scr_height_ < 0.0001)
    {
      continue;//解决关闭窗口崩溃
    }
    if (index_view_ == V_FOUR_)
    {
      for (int i = 0; i < 4; i++)
      {
        glBindFramebuffer(GL_FRAMEBUFFER, painter_viewer_->fbo_[i]);
        glClearColor(background_.r, background_.g, background_.b, background_.a);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        renderByViewType(i);
      }
    }
    else if (index_view_ != V_P_ && index_view_ >= 0)
    {
      glBindFramebuffer(GL_FRAMEBUFFER, painter_viewer_->fbo_[index_view_]);
      glClearColor(background_.r, background_.g, background_.b, background_.a);
      glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
      renderByViewType(index_view_);
    }
    else if (index_view_ == V_P_)
    {
      glBindFramebuffer(GL_FRAMEBUFFER, 0);
      glClearColor(background_.r, background_.g, background_.b, background_.a);
      glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
      renderByViewType(index_view_);
    }

    if (index_view_ != V_P_)
    {
      // 将创建的贴图渲染到面上
      glClearColor(background_.r, background_.g, background_.b, background_.a);
      glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
      painter_viewer_->displayView(index_view_);
    }
    //交换渲染缓冲
    glfwSwapBuffers(window_ptr_);
    glfwPollEvents();

    if (last_scr_height_!=scr_height_||last_scr_width_!=scr_width_)
    {
      last_scr_height_ = scr_height_;
      last_scr_width_ = scr_width_;

      picking_texture_.init(scr_width_, scr_height_);
      normal_texture_.init(scr_width_, scr_height_);
      position_texture_.init(scr_width_, scr_height_);
      picking_triangle_.init(scr_width_, scr_height_);
      painter_viewer_->setViewPortSize(scr_width_, scr_height_);
      painter_viewer_->createFourViewTexture();
      capturePointManager_->updateScreenWidthandHeight(scr_width_, scr_height_);
      updateMeasureToolText();
      update3DOperatorText();
      updateTextWhenWindowSizeChange();
    }

  }

  exitToClear();//渲染循环在子线程中，所以在子线程中进行释放比较安全。
  thread_is_end_ = true;
}

void PainterScene::createCoordinate()
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");
  //x
  int id = graphic_creator_->addLine(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(15.0f, 0.0f, 0.0f), glm::vec4(1.0f, 0.0f,
    0.0f, 1.0f), display_utils::ITEM_COOR_LINE_WORLD);
  setLineWidth(id, 2);
  grid_coor_line_vec_.push_back(searchItemById(id));
  //y

  id = graphic_creator_->addLine(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 15.0f, 0.0f), glm::vec4(0.0f, 1.0f,
    0.0f, 1.0f), display_utils::ITEM_COOR_LINE_WORLD);
  setLineWidth(id, 2);
  grid_coor_line_vec_.push_back(searchItemById(id));

  //z
  id = graphic_creator_->addLine(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 15.0f), glm::vec4(0.0f, 0.0f, 1.0f,
    1.0f),
    display_utils::ITEM_COOR_LINE_WORLD);
  setLineWidth(id, 2);
  grid_coor_line_vec_.push_back(searchItemById(id));


  if (!coordinate_)
  {
    coordinate_ = new Coordinate;
  }

  coordinate_->setPainterScene(this);
  coordinate_->setGraphicCreator(graphic_creator_);
  coordinate_->setCamera(&painter_viewer_->camera_);
  coordinate_->setWidthAndHeight(scr_width_, scr_height_);
  coordinate_->initCoordinate();
  coordinate_->roatateCoordinateSystem();
}

void PainterScene::createDefaultGrid()
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");
  float color_step = 0.55;
  int width = 200;
  int height = 200;
  int row = 40;
  int col = 40;
  float center_0[3] = { 0.0f, 0.0f, 0.0f };
  float normal_0[3] = { 0.0f, 0.0f, 1.0f };
  float color_0[4] = { color_step, color_step, color_step, 1.0 };
  float axis_X_0[3] = { 1.0f, 0.0f, 0.0f };
  int id = graphic_creator_->addGrid(width, height, row, col, center_0, normal_0, axis_X_0, color_0, 2,
    display_utils::ITEM_HORIZON_GRID_LINE,
    display_utils::GRID_TOP_BOTTOM);
  grid_id_map_.insert(std::make_pair(display_utils::GRID_TOP_BOTTOM, id));

  float center_1[3] = { 0.0f, 0.0f, 0.0f };
  float normal_1[3] = { 0.0f, 1.0f, 0.0f };
  float color_1[4] = { color_step, color_step, color_step, 1.0 };
  float axis_X_1[3] = { 1.0f, 0.0f, 0.0f };
  id = graphic_creator_->addGrid(width, height, row, col, center_1, normal_1, axis_X_1, color_1, 2,
    display_utils::ITEM_HORIZON_GRID_LINE,
    display_utils::GRID_FRONT_BACK);
  grid_id_map_.insert(std::make_pair(display_utils::GRID_FRONT_BACK, id));

  float center2[3] = { 0.0f, 0.0f, 0.0f };
  float normal2[3] = { 1.0f, 0.0f, 0.0f };
  float color2[4] = { color_step, color_step, color_step, 1.0 };
  float axisX2[3] = { 1.0f, 0.0f, 0.0f };
  id = graphic_creator_->addGrid(width, height, row, col, center2, normal2, axisX2, color2, 2,
    display_utils::ITEM_HORIZON_GRID_LINE,
    display_utils::GRID_LEFT_RIGHT);
  grid_id_map_.insert(std::make_pair(display_utils::GRID_LEFT_RIGHT, id));
  //透视图平面
  float plane_color[4] = { 0.2f, 0.3f, 0.3f, 0.01f };
  GraphicItemBase* plane = nullptr;
  graphic_creator_->addPlaneDefault(far_, far_, nullptr, plane_color, plane);
  horizon_plane_ = plane;
}

void PainterScene::create3DOperator()
{
  if (!operator_)
  {
    operator_ = new Operator3D();
  }
  CHECK_NULL(graphic_creator_, "graphic_creator_##");
  operator_->setPainterScene(this);
  operator_->setGraphicCreator(graphic_creator_);
  std::string stl_path = resource_base_dir_ + "stls/arrow.STL";
  operator_->init(stl_path);
  operator_->setVisible(false);
}

void PainterScene::createFrameRateText()
{
  float color[4] = { 1.0,1.0,1.0,1.0 };
  GraphicItemBase* item = nullptr;
  graphic_creator_->addText("0", 1, scr_width_ - 50, scr_height_ - 50, 0.5, color, item, false);
  frame_rate_display_ = dynamic_cast<GraphicItemText*>(item);
}

void PainterScene::initPointCapture()
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");
  if (!capturePointManager_)
  {
    capturePointManager_ = new CapturePointManager(this, graphic_creator_);
    capturePointManager_->initCaptureMarks();
  }
}

void PainterScene::createRenderModeManager()
{
  if (!render_manager_)
  {
    render_manager_ = new RenderModeManager;
  }
}

void PainterScene::initCursorFollowedCoor()
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");
  glm::vec3 coor_orgin = { 0.0f, 0.0f, 0.0f };
  glm::vec3 axis_x = { 1.0f, 0.0f, 0.0f };
  glm::vec3 axis_y = { 0.0f, 1.0f, 0.0f };
  follow_cursor_Coor_ = new GraphicLocalCoor(coor_orgin, axis_x, axis_y, 1, true);

  //将坐标系组件送入item_vec容器
  for (int i = 0; i < follow_cursor_Coor_->getLineVec().size(); i++)
  {
    item_vec_.push_back(follow_cursor_Coor_->getLineVec()[i]);
    follow_cursor_Coor_->getLineVec()[i]->setId(graphic_creator_->createId());
    follow_cursor_Coor_->getLineVec()[i]->initVAOVBO();
  }
  GraphicItemSphere* sphere = dynamic_cast<GraphicItemSphere*>(follow_cursor_Coor_->getBasePoint());
  sphere->setId(graphic_creator_->createId());
  sphere->generateSphereVertices();
  sphere->generateSphereVerticesIndex();
  sphere->initVAOVBO();
  int id = graphic_creator_->createId();
  follow_cursor_Coor_->setId(id);
  follow_cursor_Coor_->setVisible(false);
  follow_cursor_Coor_->setChildBelongId();
}

void PainterScene::displayFrameRate()
{
  static int rate = 0;
  static int count = 0;
  count++;

  if (count >= 30)
  {
    rate = (int)(1 / delta_time_);
    count = 0;
  }

  if (frame_rate_display_)
  {
    frame_rate_display_->setAscIIText(std::to_string(rate));

    frame_rate_display_->setOriginPos(scr_width_ - 50, scr_height_ - 50);
  }
}

void PainterScene::displayGridByType(display_utils::GridType type)
{

  std::map<display_utils::GridType, int>::iterator iter = grid_id_map_.begin();

  for (; iter != grid_id_map_.end(); iter++)
  {
    if (iter->first == type)
    {
      int id = iter->second;

      for (int i = 0; i < horizon_grid_vec_.size(); i++)
      {

        if (id == horizon_grid_vec_[i]->getId())
        {
          horizon_grid_vec_[i]->setVisible(true);
        }
        else
        {
          horizon_grid_vec_[i]->setVisible(false);
        }
      }
    }
  }
}

void PainterScene::updateBy3DOperator(glm::vec3& off_set)
{
  if (!current_item_ || !operator_)
  {
    return;
  }

  //如果是操作器
  display_utils::DirectionType type = display_utils::DIRECTION_NONE;

  if (current_item_->getType() != display_utils::ITEM_LINK_STL &&
    current_item_->getType() != display_utils::ITEM_COOR_LINE_WORLD)
  {
    display_utils::DirectionType type = display_utils::DIRECTION_NONE;

    if (operator_->isPartofOperator(current_item_->getId(), type))
    {
      operator_->updateRotation(off_set, type);
      operator_->updatePosition(off_set, type);
      operator_->followedBy3DOperator(operator_->getFollowedItemId(), off_set, type);
    }
  }
}

void PainterScene::keep3DOperatorSize(int index_view)
{
  if (!painter_viewer_ || !operator_) return;
  glm::vec3 dis = painter_viewer_->camera_.Position - operator_->getPosition();
  float distance = glm::length(dis);
  static bool is_first = true;
  float scale = 1.0f;
  static float origin_dis = distance;

  if (is_first)
  {
    is_first = false;
  }
  else
  {
    scale = distance / origin_dis;

    origin_dis = distance;
  }
  operator_->setScale(scale);
}

void PainterScene::update3DOperatorText()
{
  if (!operator_) return;
  updateViewAndProjectionParameter();
  glm::mat4 matrix = glm::translate(glm::mat4(1.0f), operator_->getPosition());
  glm::vec2 text_point = worldPosToScreenPos(operator_->getPosition(), view_, projection_, matrix);
  operator_->setWindowSize(scr_width_, scr_height_);
  operator_->updateTextPosition(text_point);
}

void PainterScene::updateCoorToBaseOrToParentMatrix(GraphicLocalCoor* coor)
{
  if (!coor) return;
  //设置相对于主id的相对变换

  GraphicObject* base_obj = searchAllGraphicObject(coor->getBaseID());

  glm::mat4 to_base_trans = glm::mat4(1.0f);

  if (base_obj)
  {
    glm::mat4 base_matrix = base_obj->getModelMatrix();

    to_base_trans = glm::inverse(base_matrix) * coor->getModelMatrix();

    coor->setToBaseTransform(to_base_trans);
  }
  //设置相对于父id的相对变换
  std::cout << "---coor update to parent matrix ----" << std::endl;
  GraphicObject* parent_obj = searchAllGraphicObject(coor->getParentID());

  glm::mat4 to_parent_trans = glm::mat4(1.0f);

  if (parent_obj)
  {
    glm::mat4 parent_matrix = parent_obj->getModelMatrix();
    std::cout << "-----coor update to parent matrix ----" << std::endl;
    to_parent_trans = glm::inverse(parent_matrix) * coor->getModelMatrix();

    coor->setToParentTransform(to_parent_trans);
  }
}

void PainterScene::updateItemToBaseOrToParentMatrix(GraphicObject* item)
{
  if (!item) return;
  //设置相对于主id的相对变换

  GraphicObject* base_obj = searchAllGraphicObject(item->getBaseID());

  glm::mat4 to_base_trans = glm::mat4(1.0f);

  if (base_obj)
  {
    glm::mat4 base_matrix = base_obj->getModelMatrix();

    to_base_trans = glm::inverse(base_matrix) * item->getModelMatrix();

    item->setToBaseTransform(to_base_trans);
  }
  //设置相对于父id的相对变换
  GraphicObject* parent_obj = searchAllGraphicObject(item->getParentID());

  glm::mat4 to_parent_trans = glm::mat4(1.0f);

  if (parent_obj)
  {
    auto parent_base_obj = searchAllGraphicObject(parent_obj->getBaseID());

    to_parent_trans = glm::inverse(parent_base_obj->getModelMatrix()) * item->getModelMatrix();

    item->setToParentTransform(to_parent_trans);
  }
}

void PainterScene::selectNoneToResetStatue()
{
  if (current_item_)
  {
    current_item_->setIsSelected(false);
    setItemBroAndChidrenTransparency(current_item_, false, 1.0f);
  }

  if (operator_)
  {
    operator_->setFollowedItemId(-100);
    operator_->setVisible(false);
    operator_->reset();
  }

  current_item_ = nullptr;
  is_picked_model_ = false;
}

void PainterScene::move3DOperatorToClickedPoint()
{
  if (current_item_ && operator_ && !operator_->isPartofOperator(current_item_->getId())
    && current_item_->getType() != display_utils::ITEM_COOR_LINE_WORLD
    && current_item_->getType() != display_utils::ITEM_COOR_LINE_CUSTOM
    && current_item_->getType() != display_utils::ITEM_COOR_SPHERE_CUSTOM
    )
  {
    if (auto base_item = searchItemById(current_item_->getBaseID()))
    {
      update3DOperatorPosition(base_item->getItemPosition());
    }

    if (auto model = searchModelById(current_item_->getBaseID()))
    {
      update3DOperatorPosition(model->getItemPosition());
    }
  }

  if (operator_)
  {
    if (current_item_ && (current_item_->getType() == display_utils::ITEM_MEASURE_LENGTH_COMPONENT_SPHERE
      || current_item_->getType() == display_utils::ITEM_MEASURE_LENGTH_COMPONENT_LINE
      || current_item_->getType() == display_utils::ITEM_MEASURE_ANGLE_COMPONENT_SPHERE
      || current_item_->getType() == display_utils::ITEM_MEASURE_ANGLE_COMPONENT_LINE))
    {
      operator_->setVisible(false);
    }
    else
    {
      bool is_select = current_item_ ? true : false;
      operator_->setVisible(is_select);
    }

    operator_->updateMoveIndicator();
  }

}

glm::vec3 PainterScene::updateCursorPointInWorld()
{
  double x_pos, y_pos;
  glfwGetCursorPos(window_ptr_, &x_pos, &y_pos);

  if (index_view_ == V_FOUR_)
  {
    geometry_math_.coordinateMapping(x_pos, y_pos, scr_width_, scr_width_, painter_viewer_->current_active_view_);
  }

  float z_percent;
  glReadPixels(x_pos, scr_height_ - y_pos, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &z_percent);

  if (z_percent == 1 || z_percent == 0)
  {
    z_percent = 0.985;
  }

  float x_percent = (2.0f * x_pos) / scr_width_ - 1.0f;
  float y_percent = 1.0f - (2.0f * y_pos) / scr_height_;
  float z_percent_two = z_percent * 2.0 - 1.0; // convert to NDC

  glm::vec4 ray_clip = glm::vec4(x_percent, y_percent, z_percent_two, 1.0);

  updateViewAndProjectionParameter();

  glm::mat4 matrix_view = glm::rotate(glm::mat4(1.0f), glm::radians(-90.0f), glm::vec3(1.0f, 0.0f,
    0.0f));
  matrix_view = view_ * matrix_view;

  auto ray_world = glm::inverse(matrix_view) * glm::inverse(projection_) * ray_clip;

  if (ray_world.w != 0.0)
  {
    ray_world.x /= ray_world.w;
    ray_world.y /= ray_world.w;
    ray_world.z /= ray_world.w;
  }

  return ray_world;
}

glm::vec3 PainterScene::updateCursorPointInWorld(std::vector<display_utils::ItemType> filter_types)
{
  //1.创建帧缓冲
  position_texture_.enableWriting();
  glEnable(GL_DEPTH_TEST);
  glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  glm::vec3 camera_point = painter_viewer_->camera_.Position;
  float aspect = ((float)scr_width_ / (float)scr_height_);

  switch (painter_viewer_->current_active_view_)
  {
  case display_utils::VIEW_TOP:
    camera_point = painter_viewer_->camera_top_.Position;
    break;
  case display_utils::VIEW_FRONT:
    camera_point = painter_viewer_->camera_front_.Position;
    break;
  case display_utils::VIEW_RIGHT:
    camera_point = painter_viewer_->camera_right_.Position;
    break;
  case display_utils::VIEW_PERSPECTIVE:
    camera_point = painter_viewer_->camera_.Position;
    break;
  default:
    break;
  }

  updateViewAndProjectionParameter();

  for (decltype(item_vec_.size()) i = 0; i < item_vec_.size(); i++)
  {

    auto iter0 = find(filter_types.begin(), filter_types.end(), item_vec_[i]->getType());
    if (iter0 != filter_types.end())
    {
      continue;
    }
    Shader* shader = nullptr;
    std::map<display_utils::ItemType, Shader*>::iterator iter = shader_map_.find(item_vec_[i]->getType());
    if (iter != shader_map_.end())
    {
      shader = iter->second;
    }
    else
    {
      return updateCursorPointInWorld();
    }
    if (!shader)
    {
      std::cout << "shader is nullptr " << std::endl;
      return updateCursorPointInWorld();
    }
    item_vec_[i]->useShader(shader);
    glm::mat4 matrix_view = glm::rotate(glm::mat4(1.0f), glm::radians(-90.0f), glm::vec3(1.0f, 0.0f,
      0.0f));
    matrix_view = view_ * matrix_view;
    item_vec_[i]->setShaderVec3("viewPos", camera_point);
    item_vec_[i]->setShaderMat4("model", item_vec_[i]->getModelMatrix());
    item_vec_[i]->setShaderMat4("view", matrix_view);
    item_vec_[i]->setShaderMat4("projection", projection_);
    item_vec_[i]->setIsFrameBufferRender(true);
    item_vec_[i]->drawCall();
    item_vec_[i]->setIsFrameBufferRender(false);
  }

  glm::vec3 capture_cursor_point = updateCursorPointInWorld();

  position_texture_.disableWriting();
  return capture_cursor_point;
}

glm::vec2 PainterScene::worldPosToScreenPos(glm::vec3 world_pos, const glm::mat4& view, const glm::mat4& projection, glm::mat4 model)
{
  glm::mat4 matrix_view = glm::rotate(glm::mat4(1.0f), glm::radians(-90.0f), glm::vec3(1.0f, 0.0f,
    0.0f));
  matrix_view = view * matrix_view;

  glm::vec3 screenPos = glm::project(world_pos, matrix_view, projection, glm::vec4(0, 0, scr_width_, scr_height_));

  return glm::vec2(screenPos.x, screenPos.y);
}

void PainterScene::updateViewAndProjectionParameter()
{
  if (scr_height_ < 0.0001)
  {
    std::cout << "scr_height is :" << scr_height_ << std::endl;
    return;//解决关闭窗口崩溃
  }

  glm::vec3 view_point = { 0.0,0.0,5.0 };

  painter_viewer_->getViewParameterByViewType(view_, projection_, view_point, painter_viewer_->current_active_view_);

  return;
}

void PainterScene::renderByViewType(int index_view)
{
  // render

  glm::vec3 view_point = { 5.0f, 1.0f, 0.0f };

  painter_viewer_->getViewParameterByViewType(view_, projection_, view_point, index_view);

  showHorizonGridAndCornerCoorByViewType(index_view);

  renderItems(item_vec_, view_, projection_, view_point);

  if (is_left_mouse_pressed_ && !is_picked_model_ && !is_shift_button_pressed_
    && (!is_measure_tool_enable_))
  {
    drawFrameSelectRectangle();
  }

  glBindVertexArray(0);
  glBindFramebuffer(GL_FRAMEBUFFER, GL_NONE);
}

void PainterScene::appendItem(GraphicItemBase* item)
{
  item_vec_.push_back(item);
}

void PainterScene::appendModel(GraphicUrdfModel* model)
{
  model_vec_.push_back(model);
}

void PainterScene::appendCoor(GraphicLocalCoor* coor)
{
  coor_vec_.push_back(coor);
}

void PainterScene::appendGrid(GraphicGrid* grid, display_utils::GridType type)
{
  if (type == display_utils::GRID_ORDINARY)
  {
    grid_vec_.push_back(grid);
  }
  else
  {
    horizon_grid_vec_.push_back(grid);
  }
}

void PainterScene::getGrid(std::vector<GraphicGrid*>& grid_vec, display_utils::GridType type)
{
  switch (type)
  {
  case display_utils::GRID_ORDINARY:
    grid_vec.insert(grid_vec.end(), grid_vec_.begin(), grid_vec_.end());
    break;
  case display_utils::GRID_TOP_BOTTOM:
    grid_vec.insert(grid_vec.end(), horizon_grid_vec_.begin(), horizon_grid_vec_.end());
    break;
  default:
    break;
  }
}

void PainterScene::showHorizonGridAndCornerCoorByViewType(int index_view)
{
  switch (index_view)
  {
  case V_T_:
  {
    if (horizon_grid_visibility_)
    {
      displayGridByType(display_utils::GRID_TOP_BOTTOM);
    }

    if (coordinate_)
    {
      coordinate_->setAxisVisible(display_utils::VIEW_TOP);
    }
  }
  break;

  case V_F_:
  {
    if (horizon_grid_visibility_)
    {
      displayGridByType(display_utils::GRID_FRONT_BACK);
    }

    if (coordinate_)
    {
      coordinate_->setAxisVisible(display_utils::VIEW_FRONT);
    }
  }
  break;

  case V_R_:
  {
    if (horizon_grid_visibility_)
    {
      displayGridByType(display_utils::GRID_LEFT_RIGHT);
    }

    if (coordinate_)
    {
      coordinate_->setAxisVisible(display_utils::VIEW_RIGHT);
    }
  }
  break;

  case V_P_:
  {
    if (horizon_grid_visibility_)
    {
      displayGridByType(display_utils::GRID_TOP_BOTTOM);
    }

    if (coordinate_)
    {
      coordinate_->setAxisVisible(display_utils::VIEW_PERSPECTIVE);
    }
  }
  break;

  default:
    break;
  }
}


void PainterScene::exitToClear()
{
  // clearResource();
  std::cout << "exit to clear resource " << std::endl;

  for (int i = 0; i < item_vec_.size(); i++)
  {
    if (item_vec_[i])
    {
      if (item_vec_[i]->getParentID() > 0)
      {
        continue;
      }

      delete item_vec_[i];
      item_vec_[i] = nullptr;
    }
  }

  item_vec_.clear();

  for (int i = 0; i < grid_vec_.size(); i++)
  {
    if (grid_vec_[i])
    {
      delete grid_vec_[i];
      grid_vec_[i] = nullptr;
    }
  }

  grid_vec_.clear();

  for (int i = 0; i < horizon_grid_vec_.size(); i++)
  {
    if (horizon_grid_vec_[i])
    {
      delete horizon_grid_vec_[i];
      horizon_grid_vec_[i] = nullptr;
    }
  }

  horizon_grid_vec_.clear();

  for (int i = 0; i < model_vec_.size(); i++)
  {
    if (model_vec_[i])
    {
      delete model_vec_[i];
      model_vec_[i] = nullptr;
    }
  }

  model_vec_.clear();

  for (int i = 0; i < coor_vec_.size(); i++)
  {
    if (coor_vec_[i])
    {
      coor_vec_[i]->clear();
      delete coor_vec_[i];
      coor_vec_[i] = nullptr;
    }
  }

  coor_vec_.clear();

  if (operator_)
  {
    delete operator_;
    operator_ = nullptr;
  }

  if (coordinate_)
  {
    delete coordinate_;
    coordinate_ = nullptr;
  }

  if (adsord_line_)
  {
    adsord_line_->clear();
    delete adsord_line_;
    adsord_line_ = nullptr;
  }

  if (follow_cursor_Coor_)
  {
    follow_cursor_Coor_->clear();
    delete follow_cursor_Coor_;
    follow_cursor_Coor_ = nullptr;
  }

#ifdef _MSC_VER
  log4cplus::deinitialize();
#endif
  picking_texture_.release();
  normal_texture_.release();
  position_texture_.release();
  picking_triangle_.release();
  if (painter_viewer_) painter_viewer_->releaseFourViewTextures();
  glfwDestroyWindow(window_ptr_);
}
void PainterScene::framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
  glViewport(0, 0, width, height);
  scr_width_ = width;
  scr_height_ = height;
}
void PainterScene::mouse_callback(GLFWwindow* window, double x_pos, double y_pos)
{
  if (!enable_loop_)
  {
    return;
  }

  if (!is_shift_button_pressed_ && !is_right_mouse_pressed_
    && is_create_custom_coor_
    && follow_cursor_Coor_)
  {
    updateFollowCursorCoor(x_pos, y_pos);
  }

  //3D操作器功能实现
  if (is_left_mouse_pressed_ && is_picked_model_)
  {
    if (is_surface_capture_enabled_)
    {
      if (!isMeasureComponent(current_item_))
      {
        captureTranslation(x_pos, y_pos);
      }
    }
    else
    {
      if (auto t = isMeasureComponent(current_item_))
      {
        measureToolTranslation(x_pos, y_pos, t);
      }
      else
      {
        modelTranslation();
        update3DOperatorText();

        if (is_point_capture_enabled_)
        {
          capturePointsTranslation(x_pos, y_pos);
        }
      }
    }
  }

  //长度测量工具
  updateMeasureLengthTool(cursor_point_, x_pos, y_pos);
  updateTagsPos();
  if (first_mouse_right_)
  {
    last_x_ = x_pos;
    last_y_ = y_pos;
    first_mouse_right_ = false;
  }

  float x_offset = last_x_ - x_pos;
  float y_offset = last_y_ - y_pos; // reversed since y-coordinates go from bottom to top

  last_x_ = x_pos;
  last_y_ = y_pos;

  //左键+shift只针对透视图相机作平移操作 
  if (is_right_mouse_pressed_ && is_shift_button_pressed_)
  {
    if (index_view_ == V_FOUR_)
    {
      painter_viewer_->camera_.updatePos(x_offset * 2, y_offset * 2, delta_time_);
    }
    else if (index_view_ == V_P_)
    {
      painter_viewer_->camera_.updatePos(x_offset, y_offset, delta_time_);
    }
    updateMeasureToolText();
  }

  if (is_right_mouse_pressed_ && !is_shift_button_pressed_)
  {
    int step = 5.0;

    if (index_view_ == V_FOUR_)
    {
      if (x_pos > scr_width_ / 2.0 && y_pos < scr_height_ / 2.0) // 3视口
      {
        painter_viewer_->camera_.ProcessMouseRotate(x_offset, y_offset, delta_time_);
        coordinate_->roatateCoordinateSystem();
        coordinate_->recordCurrentYawPitch();
      }
      else if (x_pos < scr_width_ / 2.0 && y_pos < scr_height_ / 2.0)  // 0视口
      {
        float radio = painter_viewer_->ortho_top_zoom_ / step;
        painter_viewer_->camera_top_.setPosition(x_offset * radio, y_offset * radio, V_T_);
      }
      else if (x_pos < scr_width_ / 2.0 && y_pos > scr_height_ / 2.0)//1视口
      {
        float radio = painter_viewer_->ortho_front_zoom_ / step;
        painter_viewer_->camera_front_.setPosition(x_offset * radio, -y_offset * radio, V_F_);
      }
      else
      {
        float radio = painter_viewer_->ortho_right_zoom_ / step;
        painter_viewer_->camera_right_.setPosition(-x_offset * radio, -y_offset * radio, V_R_);  //2视口
      }
    }
    else
    {

      switch (index_view_)
      {
      case V_T_:
      {
        float radio = painter_viewer_->ortho_top_zoom_ / (step * 2);
        painter_viewer_->camera_top_.setPosition(x_offset * radio, y_offset * radio, index_view_);
      }
      break;

      case V_F_:
      {
        float radio = painter_viewer_->ortho_front_zoom_ / (step * 2);
        painter_viewer_->camera_front_.setPosition(x_offset * radio, -y_offset * radio, index_view_);
      }
      break;

      case V_P_:
      {
        painter_viewer_->camera_.ProcessMouseRotate(x_offset, y_offset, delta_time_);
       // painter_viewer_->camera_.updateCameraVectorsByQuat(x_offset, y_offset);

        if (coordinate_)
        {
          coordinate_->roatateCoordinateSystem();
          coordinate_->recordCurrentYawPitch();
        }
      }
      break;

      case V_R_:
      {
        float radio = painter_viewer_->ortho_right_zoom_ / (step * 2);
        painter_viewer_->camera_right_.setPosition(-x_offset * radio, -y_offset * radio, index_view_);
      }
      break;

      default:
        break;
      }
    }
    updateMeasureToolText();
  }
}

void PainterScene::mouse_button_callback(GLFWwindow* window, int button, int action, int modes)
{
  if (!enable_loop_)
  {
    return;
  }
  if (action == GLFW_PRESS)
  {
    //获取鼠标当前点击的位置
    measure_click_position_ = cursor_point_;
    clicked_z_buffer_ = z_percent_;

    switch (button)
    {
    case GLFW_MOUSE_BUTTON_LEFT:
    {

      is_left_mouse_up_ = false;

      is_left_mouse_pressed_ = true;

      first_mouse_left_ = true;

      is_frist_capture_move_ = true;

      double xpos, ypos;
      glfwGetCursorPos(window, &xpos, &ypos);

      x_hit_ = xpos;
      y_hit_ = ypos;

      // 坐标映射
      if (index_view_ == V_FOUR_)
      {
        geometry_math_.coordinateMapping(x_hit_, y_hit_, scr_width_, scr_height_, painter_viewer_->current_active_view_);
      }

      if ((!is_measure_tool_enable_))
      {
        //处理线与坐标轴和网格线重合时选中的问题
        if (!is_shift_button_pressed_)
        {
          setCoorLineAndGridLineVisible(false);

          if (is_multi_select_mode_)
          {
            if (multiSelect() != -1)
            {
              for (int i = 0; i < item_vec_.size(); i++)
              {
                for (auto iter = multi_select_set_.begin(); iter != multi_select_set_.end(); iter++)
                {
                  if (item_vec_[i]->getId() == *iter)
                  {
                    item_vec_[i]->setIsSelected(true);
                    item_vec_[i]->setHighLightState(true);
                  }
                }
              }
            }
            else
            {
              multi_select_set_.clear();
              clearSelected();
            }
          }
          else
          {
            multi_select_set_.clear();
            pointSelect();
            //pointSelectTriangle();
            if (is_point_capture_enabled_)
            {
              updateCapturePoints();
            }
            //打开角度测量模式
            switchAngleMeasure(true);
          }
          setCoorLineAndGridLineVisible(true);
        }
      }

      //创建自定义坐标系
      createCustomCoorByMouseClick();

      display_utils::DirectionType type = display_utils::DIRECTION_NONE;
      if (operator_ && current_item_ && operator_->isPartofOperator(current_item_->getId(), type))
      {
        if (type != display_utils::DIRECTION_RING_X &&
          type != display_utils::DIRECTION_RING_Y &&
          type != display_utils::DIRECTION_RING_Z)
        {
          mouse_button_callback_exc(display_utils::MouseEventType::MOUSE_BUTTON_LEFT_PRESS,
            operator_->getFollowedItemId());
          operator_->setVisible(true);
        }
      }
    }
    break;
    case GLFW_MOUSE_BUTTON_RIGHT:
    {
      first_mouse_right_ = true;

      is_right_mouse_pressed_ = true;
    }
    break;
    case GLFW_MOUSE_BUTTON_MIDDLE:
    {

    }
    break;

    default:
      break;
    }
  }
  else if (action == GLFW_RELEASE)
  {
    switch (button)
    {
    case GLFW_MOUSE_BUTTON_LEFT:
    {
      is_left_mouse_pressed_ = false;
      is_left_mouse_up_ = true;
      double xpos, ypos;
      glfwGetCursorPos(window, &xpos, &ypos);

      x_release_ = xpos;
      y_release_ = ypos;

      if (x_release_ != x_hit_ || y_release_ != y_hit_)
      {
        surface_capture_callback_exc();

        rotate_callback_exc();
      }
      if (is_measure_tool_enable_)
      {
        createMeasureTool(measure_click_position_);
      }

      if (!is_shift_button_pressed_)
      {
        mouseLeftButtonReleased();
      }

      setBindObjectSelected(current_item_);

      move3DOperatorToClickedPoint();

      if (operator_ && operator_->getMode() == display_utils::OPERATOR_MOVE)
      {//平移状态下进行吸附
        if (is_adsord_enabled_)
        {
          adsordExc();
        }
      }

      display_utils::DirectionType type = display_utils::DIRECTION_NONE;
      if (operator_ && current_item_ && operator_->isPartofOperator(current_item_->getId(), type))
      {
        if (type != display_utils::DIRECTION_RING_X &&
          type != display_utils::DIRECTION_RING_Y &&
          type != display_utils::DIRECTION_RING_Z)
        {
          mouse_button_callback_exc(display_utils::MouseEventType::MOUSE_BUTTON_LEFT_RELEASE,
            operator_->getFollowedItemId());
          if (!is_adsord_enabled_)
          {
            operator_->setVisible(true);
          }
        }
      }

      if (is_surface_capture_enabled_ || is_create_custom_coor_)
      {
        selectNoneToResetStatue();
      }
      //释放鼠标后隐藏捕捉mark点
      if (is_point_capture_enabled_ && current_item_)
      {
        capturePointManager_->udpateMarks(current_item_, operator_->getFollowedItemId());
      }
      //更新包围盒
      if (graphic_creator_->getBoundingBoxVisible())
      {
        graphic_creator_->setBoundingBoxVisible(true);
      }
      //更新标签位置
      updateTagsPos();
    }
    break;

    case GLFW_MOUSE_BUTTON_RIGHT:
      is_right_mouse_pressed_ = false;
      if (is_point_capture_enabled_)
      {
        updateCapturePoints();
      }
      break;

    case GLFW_MOUSE_BUTTON_MIDDLE:
    default:
      break;
    }

  }
}

void PainterScene::scroll_callback(GLFWwindow* window, double x_offset, double y_offset)
{
  switch (index_view_)
  {
  case 0:
  {
    painter_viewer_->ortho_top_zoom_ -= (float)y_offset * painter_viewer_->ortho_top_zoom_ * 0.1f;

    if (painter_viewer_->ortho_top_zoom_ <= 0.0f)
    {
      painter_viewer_->ortho_top_zoom_ = 0.01f;
    }
  }
  break;

  case 1:
  {
    painter_viewer_->ortho_front_zoom_ -= (float)y_offset * painter_viewer_->ortho_front_zoom_ * 0.1f;
    if (painter_viewer_->ortho_front_zoom_ <= 0.0f)
    {
      painter_viewer_->ortho_front_zoom_ = 0.01f;
    }
  }
  break;

  case 2:
  {
    painter_viewer_->ortho_right_zoom_ -= (float)y_offset * painter_viewer_->ortho_right_zoom_ * 0.1f;

    if (painter_viewer_->ortho_right_zoom_ <= 0.0f)
    {
      painter_viewer_->ortho_right_zoom_ = 0.01f;
    }
  }
  break;

  case 3:
  {
    if (painter_viewer_->get3DViewIsDisplayOrtho())
    {
      painter_viewer_->ortho_p_zoom_ -= (float)y_offset * painter_viewer_->ortho_p_zoom_ * 0.1f;
    }
    else
    {
      //painter_viewer_->camera_.ProcessMouseScroll(y_offset);中心点缩放
      scaleByCursorPoint(x_offset, y_offset);//任意点缩放
      keep3DOperatorSize();
      update3DOperatorText();
    }

  }
  break;
  case 4:
    double x_pos, y_pos;
    glfwGetCursorPos(window_ptr_, &x_pos, &y_pos);

    if (x_pos > scr_width_ / 2 && y_pos < scr_height_ / 2) // 3视口
    {
      if (painter_viewer_->get3DViewIsDisplayOrtho())
      {
        painter_viewer_->ortho_p_zoom_ -= (float)y_offset * painter_viewer_->ortho_p_zoom_ * 0.1f;
      }
      else
      {
        //painter_viewer_->camera_.ProcessMouseScroll(y_offset);中心点缩放
        scaleByCursorPoint(x_offset, y_offset);//任意点缩放
        keep3DOperatorSize();
        update3DOperatorText();
      }
    }
    else if (x_pos < scr_width_ / 2 && y_pos < scr_height_ / 2)  // 0视口
    {
      painter_viewer_->ortho_top_zoom_ -= (float)y_offset * painter_viewer_->ortho_top_zoom_ * 0.1f;

      if (painter_viewer_->ortho_top_zoom_ <= 0.0f)
      {
        painter_viewer_->ortho_top_zoom_ = 0.01f;
      }


    }
    else if (x_pos < scr_width_ / 2 && y_pos > scr_height_ / 2)
    {
      painter_viewer_->ortho_front_zoom_ -= (float)y_offset * painter_viewer_->ortho_front_zoom_ * 0.1f;

      if (painter_viewer_->ortho_front_zoom_ <= 0.0f)
      {
        painter_viewer_->ortho_front_zoom_ = 0.01f;
      }
    }
    else
    {
      painter_viewer_->ortho_right_zoom_ -= (float)y_offset * painter_viewer_->ortho_right_zoom_ * 0.1;

      if (painter_viewer_->ortho_right_zoom_ <= 0.0f)
      {
        painter_viewer_->ortho_right_zoom_ = 0.01f;
      }
    }

    break;

  default:
    break;
  }
  updateMeasureToolText();
  if (is_point_capture_enabled_)
  {
    updateCapturePoints();
  }
  updateTagsPos();
}

void PainterScene::processInput(GLFWwindow* window)
{

  if (!window)
  {
    return;
  }

#ifdef TEST_
  //if (glfwGetKey(window, GLFW_KEY_5) == GLFW_PRESS)
  //{
  //  //TODO 测试使用

  //  enableSurfaceCapture(false);
  //}

  //if (glfwGetKey(window, GLFW_KEY_6) == GLFW_PRESS)
  //{
  //  //TODO 测试使用
  //  enableSurfaceCapture(true);
  //}

  if (glfwGetKey(window, GLFW_KEY_7) == GLFW_PRESS)
  {
    //TODO 测试使用
    //enableAdsord(false);
    set3DViewDisplayMode(true);
  }

  if (glfwGetKey(window, GLFW_KEY_8) == GLFW_PRESS)
  {
    //TODO 测试使用
    //enableAdsord(true);
    set3DViewDisplayMode(false);
  }

  if (glfwGetKey(window, GLFW_KEY_9) == GLFW_PRESS)
  {
    //TODO 测试使用
    //enableCreateCustomLocalCoor(false);
    //setCapturePointEnable(false);
    setBoundingBoxVisible(true);
  }

  if (glfwGetKey(window, GLFW_KEY_0) == GLFW_PRESS)
  {
    //TODO 测试使用
    //enableCreateCustomLocalCoor(true);
    //setCapturePointEnable(true);
    //setBoundingBoxVisible(false);
    if (model_vec_.size() > 0)
    {
      static int count = 0;
      count++;
      model_vec_[0]->excuteModelAnimation(count);
    }
  }

  if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS)
  {
    static int count = 0;
    count++;
    if (count % 2 == 1)
    {
      //TODO 测试使用
      setMeasureToolEnableType(0);
    }
    else
    {
      //TODO 测试使用
      setMeasureToolEnableType(1);
    }

  }

  else if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS)
  {
    set3DOperatorMode(display_utils::OPERATOR_MOVE);
  }
  else if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS)
  {
    set3DOperatorMode(display_utils::OPERATOR_ROTATION);
  }
#endif
  //删除选中的物体对象
  if (glfwGetKey(window, GLFW_KEY_DELETE) == GLFW_PRESS)
  {
    std::set<int> selected_ids = getSelectObjects();

    if (selected_ids.size() == 1)
    {
      if (current_item_ && operator_)
      {
        //切换到长度测量
        if (switchAngleMeasure(false)) return;

        int res = deleteObjThread(operator_->getFollowedItemId());
        if (res == RP3D_NO_ERROR)
        {
          std::vector<int> ids = { operator_->getFollowedItemId() };
          deleteObjBoundingBox(ids);
          deleteObjTag(ids);
          operator_->setVisible(false);
          operator_->setFollowedItemId(-100);
        }
      }
    }
    else if(selected_ids.size()>1)
    {
      std::vector<int> ids;
      ids.insert(ids.begin(), selected_id_vec_.begin(), selected_id_vec_.end());
      deleteObjsThread(ids);
      deleteObjBoundingBox(ids);
      deleteObjTag(ids);
    }
  }

  // 视图控制
  if (glfwGetKey(window, GLFW_KEY_L) == GLFW_PRESS)
  {
    //setView(display_utils::VIEW_LEFT);
    //coordinate_->setAxisVisible(display_utils::VIEW_LEFT);
  }
  else if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS)
  {
    setViewType(display_utils::VIEW_RIGHT);
  }
  else if (glfwGetKey(window, GLFW_KEY_T) == GLFW_PRESS)
  {
    setViewType(display_utils::VIEW_TOP);
  }
  else if (glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS)
  {
    setViewType(display_utils::VIEW_FRONT);
  }
  else if (glfwGetKey(window, GLFW_KEY_P) == GLFW_PRESS)
  {
    setViewType(display_utils::VIEW_PERSPECTIVE);
    if (coordinate_)
    {
      coordinate_->roatateCoordinateSystem();
      coordinate_->recordCurrentYawPitch();
    }
  }
  else if (glfwGetKey(window, GLFW_KEY_LEFT_ALT) == GLFW_PRESS)
  {
    if (glfwGetKey(window, GLFW_KEY_4) == GLFW_PRESS)
    {
      setViewType(display_utils::VIEW_FOUR);
    }
  }

  if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
  {
    setMeasureToolEnableType(0);
  }

  if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
  {

    if (index_view_ == V_P_ || index_view_ == V_FOUR_)
    {
      painter_viewer_->perspectiveView();
      if (coordinate_)
      {
        coordinate_->roatateCoordinateSystem();
        coordinate_->recordCurrentYawPitch();
      }
      updateMeasureToolText();
      keep3DOperatorSize();
    }
    painter_viewer_->resetCamera();

  }

  if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
  {
    if (!current_item_)
    {
      return;
    }

    float delta = 0.05f * delta_time_;
    glm::vec3 difference_position = { delta, delta, delta };
    updateBy3DOperator(difference_position);
    if (operator_->getMode() == display_utils::OPERATOR_MOVE)
    {
      operator_->setDistanceText(difference_position);
    }
    update3DOperatorText();
    is_pressed_up_button_ = true;
  }

  if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_RELEASE)
  {
    //发送消息
    if (is_pressed_up_button_ && operator_->getVisibility())
    {
      rotate_callback_exc();
      operator_->setVisible(true);
      operator_->reset();
      is_pressed_up_button_ = false;
    }
  }

  if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
  {
    if (!current_item_)
    {
      return;
    }

    float delta = -0.05f * delta_time_;
    glm::vec3 difference_position = { delta, delta, delta };
    updateBy3DOperator(difference_position);
    if (operator_->getMode() == display_utils::OPERATOR_MOVE)
    {
      operator_->setDistanceText(difference_position);
    }
    update3DOperatorText();
    is_pressed_down_button_ = true;
  }

  if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_RELEASE)
  {
    //发送消息
    if (is_pressed_down_button_ && operator_->getVisibility())
    {
      rotate_callback_exc();
      operator_->setVisible(true);
      operator_->reset();
      is_pressed_down_button_ = false;
    }
  }
}

void PainterScene::key_callback(GLFWwindow* window, int key, int scan_code, int action, int mods)
{
  processInput(window);
  if (key == GLFW_KEY_LEFT_CONTROL && action == GLFW_PRESS)
  {
    is_multi_select_mode_ = true;
  }
  else if (key == GLFW_KEY_LEFT_CONTROL && action == GLFW_RELEASE)
  {
    is_multi_select_mode_ = false;
    if (multi_select_set_.size() < 1)return;
    multi_select_callback_exc(multi_select_set_);
  }

  if ((key == GLFW_KEY_LEFT_SHIFT || key == GLFW_KEY_RIGHT_SHIFT) && action == GLFW_PRESS)
  {
    is_shift_button_pressed_ = true;
  }
  else if ((key == GLFW_KEY_LEFT_SHIFT || key == GLFW_KEY_RIGHT_SHIFT) && action == GLFW_RELEASE)
  {
    is_shift_button_pressed_ = false;
  }
}

void PainterScene::window_focus_callback(GLFWwindow* window, int focused)
{

}

void PainterScene::point_select_callback_exc()
{

  if (point_select_callback_)
  {
    CallbackInfo info;
    info.cursor_pos.x = cursor_point_.x;
    info.cursor_pos.y = cursor_point_.y;
    info.cursor_pos.z = cursor_point_.z;

    if (current_item_)
    {
      info.point_selected_id = current_item_->getId();
      info.base_id = current_item_->getBaseID();
    }
    else
    {
      info.point_selected_id = -1;
      info.base_id = -1;
    }

    point_select_callback_(&info, point_select_pointer_);
  }
}

void PainterScene::multi_select_callback_exc(std::set<int>& ids)
{
  if (!frame_select_callback_) return;
  //利用set去重特点先用set装填id
  int* id_vec = new int[ids.size()];
  int count = 0;

  for (auto id : ids)
  {
    id_vec[count] = id;
    count++;
  }

  frame_select_callback_(id_vec, &count, frame_select_pointer_);
  delete[] id_vec;
}

void PainterScene::mouse_button_callback_exc(display_utils::MouseEventType type, int obj_id)
{
  if (!mouse_button_callback_)
  {
    return;
  }

  if (auto item = searchAllGraphicObject(obj_id))
  {
    CallbackInfo info;

    info.base_id = item->getBaseID();
    info.positon.x = item->getItemPosition().x;
    info.positon.y = item->getItemPosition().y;
    info.positon.z = item->getItemPosition().z;
    info.point_selected_id = item->getId();

    if (auto base_item = searchItemById(item->getBaseID()))
    {
      info.base_position.x = base_item->getItemPosition().x;
      info.base_position.y = base_item->getItemPosition().y;
      info.base_position.z = base_item->getItemPosition().z;
    }

    mouse_button_callback_(&info, (int)type, mouse_button_pointer_);

    auto base_item = searchAllGraphicObject(item->getBaseID());
    //平移只考虑其base相对于base父亲的相对位置
    if (base_item->getType() == display_utils::ITEM_CUSTOM_COOR)
    {
      updateCoorToBaseOrToParentMatrix(dynamic_cast<GraphicLocalCoor*>(base_item));
    }
    else
    {
      updateItemToBaseOrToParentMatrix(dynamic_cast<GraphicItemBase*>(base_item));
    }
  }
}

void PainterScene::rotate_callback_exc()
{
  display_utils::DirectionType axis_type;
  auto rotate_angle = 0.0;

  if (operator_)
  {
    rotate_angle = operator_->getOnePressRoateAngle();
    operator_->setOnePressRoateAngle(0.0f);

  }

  if (rotate_angle == 0)return;

  if (operator_ && current_item_ && operator_->isPartofOperator(current_item_->getId(), axis_type))
  {
    auto item = searchAllGraphicObject(operator_->getFollowedItemId());

    if (!item)
    {
      return;
    }

    auto base_id = item->getBaseID();

    Rp3dVec3f axis{ 0.0f, 0.0f, 0.0f };

    if (axis_type == DIRECTION_RING_X)
    {
      axis.x = 1.0f;
      axis.y = 0.0f;
      axis.z = 0.0f;
    }
    else if (axis_type == DIRECTION_RING_Y)
    {
      axis.x = 0.0f;
      axis.y = 1.0f;
      axis.z = 0.0f;
    }
    else if (axis_type == DIRECTION_RING_Z)
    {
      axis.x = 0.0f;
      axis.y = 0.0f;
      axis.z = 1.0f;
    }
    else
    {
      return;
    }

    RotateCallbackInfo rotate_callback_info{ base_id, rotate_angle, axis };
    if (rotate_callback_)
    {
      rotate_callback_(&rotate_callback_info, rotate_pointer_);
    }

    auto base_item = searchAllGraphicObject(item->getBaseID());
    //旋转只考虑其base相对于base父亲的相对位置
    if (base_item->getType() == display_utils::ITEM_CUSTOM_COOR)
    {
      updateCoorToBaseOrToParentMatrix(dynamic_cast<GraphicLocalCoor*>(base_item));
    }
    else
    {
      updateItemToBaseOrToParentMatrix(dynamic_cast<GraphicItemBase*>(base_item));
    }

  }
}

void PainterScene::surface_capture_callback_exc()
{
  if (!is_surface_capture_enabled_)return;
  int capture_face_belong_to_id = pickByPos(x_release_, y_release_);
  std::cout << "capture face belong to id  is : " << capture_face_belong_to_id << std::endl;
  SurfaceCaptureCallbackInfo info;
  info.surface_belong_id = capture_face_belong_to_id;

  std::vector<int>::iterator iter = find(combined_ids_.begin(), combined_ids_.end(), capture_face_belong_to_id);
  if (iter != combined_ids_.end())
  {
    return;
  }

  if (current_item_)
  {
    info.operated_base_id = current_item_->getBaseID();
  }
  if (surface_capture_callback_)
  {
    surface_capture_callback_(&info, surface_capture_pointer_);
  }

}

void PainterScene::createCustomCoorByMouseClick()
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");
  if (is_create_custom_coor_)
  {
    float origin[3] = { cursor_point_.x, cursor_point_.y, cursor_point_.z };
    float axis_x[3] = { 1.0f, 0.0f, 0.0f };
    float axis_y[3] = { 0.0f, 1.0f, 0.0f };
    int parent_id = operator_->getFollowedItemId();
    int id = graphic_creator_->addLocalCoordinate(origin, axis_x, axis_y, 1, true, false, parent_id);
    auto coor = searchCoorById(id);
    adjustCoorAccordingToCursorNormal(coor, x_hit_, y_hit_);
  }
}

void PainterScene::adjustCoorAccordingToCursorNormal(GraphicLocalCoor* coor, double x_pos,
  double y_pos)
{
  if (coor)
  {
    glm::vec3 cursor_normal = getCursorPositionNormal(x_pos, y_pos);

    if (cursor_normal.x == -1 && cursor_normal.y == -1 && cursor_normal.z == -1)
    {
      return;
    }

    //根据法线进行变换
    float nor[3] = { cursor_normal.x, cursor_normal.y, cursor_normal.z };

    glm::mat4 transform = getNormalTransformMatrix(nor);

    std::vector<GraphicItemBase*> coor_items_vec = coor->getLineVec();
    coor_items_vec.push_back(coor->getBasePoint());

    for (int i = 0; i < coor_items_vec.size(); i++)
    {
      auto coor_item = coor_items_vec[i];
      //先变回原点
      glm::vec3 position = capture_cursor_point_;
      glm::mat4 transToOrigin = glm::translate(glm::mat4(1.0f), -position);
      glm::mat4 transToBack = glm::translate(glm::mat4(1.0f), position);
      glm::mat4 model = transToBack * transform * transToOrigin * coor_item->getModelMatrix();
      //沿法线方向平移一点点
      glm::mat4 trans = glm::translate(glm::mat4(1.0f), glm::vec3(cursor_normal.x * 0.005,
        cursor_normal.y * 0.005, cursor_normal.z * 0.005));
      coor_item->setModelmatrix(trans * model);
      coor->setModelmatrix(trans * model);
    }
  }
}

void PainterScene::renderItems(const std::vector<GraphicItemBase*>& item_vec, const glm::mat4& view,
  const glm::mat4& projection, const glm::vec3& view_point)
{
  if (exit_)
  {
    return;
  }
  std::vector<GraphicItemBase*> transparency_vec;
  std::vector<GraphicItemBase*> operator_vec;
  std::vector<GraphicItemBase*> measure_vec;

  glm::mat4 matrix_view = glm::rotate(glm::mat4(1.0f), glm::radians(-90.0f), glm::vec3(1.0f, 0.0f,
    0.0f));
  matrix_view = view_ * matrix_view;

  //特殊模式支持双面透明
  if (render_manager_->getRenderMode() == display_utils::RenderMode::RENDER_XRAY
    || render_manager_->getRenderMode() == display_utils::RenderMode::RENDER_GLASS)
  {
    glDepthFunc(GL_ALWAYS);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_ALPHA_TEST);
    glAlphaFunc(GL_GREATER, 0.2f);
  }

  for (int i = 0; i < item_vec.size(); i++)
  {
    if (!item_vec[i])
    {
      continue;
    }

    if (operator_ && operator_->isPartofOperator(item_vec_[i]))
    {
      operator_vec.push_back(item_vec_[i]);
      continue;
    }

    if (item_vec_[i]->getTransparency() < 1)
    {
      transparency_vec.push_back(item_vec_[i]);
      continue;
    }

    if (item_vec_[i]->getType() == display_utils::ITEM_MEASURE_LENGTH_COMPONENT_LINE ||
      item_vec_[i]->getType() == display_utils::ITEM_MEASURE_ANGLE_COMPONENT_LINE ||
      item_vec_[i]->getType() == display_utils::ITEM_MEASURE_LENGTH_COMPONENT_SPHERE ||
      item_vec_[i]->getType() == display_utils::ITEM_MEASURE_ANGLE_COMPONENT_SPHERE ||
      item_vec_[i]->getType() == display_utils::ITEM_MEASURE_LENGTH_COMPONENT_TEXT ||
      item_vec_[i]->getType() == display_utils::ITEM_MEASURE_ANGLE_COMPONENT_TEXT
      )
    {
      measure_vec.push_back(item_vec_[i]);
      continue;
    }

    if (capturePointManager_->isCapturePointMark(item_vec_[i]))
    {
      continue;
    }

    if (!item_vec[i]->getVisible())
    {
      continue;
    }

    renderItem(item_vec[i], matrix_view, projection_, view_point);
  }
  //双面透明绘制设置
  if (transparency_vec.size())
  {
    glDepthFunc(GL_ALWAYS);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  }

  for (int i = 0; i < transparency_vec.size(); i++)
  {

    if (!transparency_vec[i]->getVisible())
    {
      continue;
    }

    renderItem(transparency_vec[i], matrix_view, projection_, view_point);
  }
  //按下shift平移时不进行更新优化效率
  if (!is_shift_button_pressed_ && !is_left_mouse_pressed_)
  {
    cursor_point_ = updateCursorPointInWorld();
  }

  if (measure_vec.size() > 0)
  {

    glDepthFunc(GL_ALWAYS);

    for (int i = 0; i < measure_vec.size(); i++)
    {
      if (!measure_vec[i]->getVisible())
      {
        continue;
      }

      renderItem(measure_vec[i], matrix_view, projection_, view_point);
    }
  }

  if (operator_->getVisibility())
  {
    glDepthFunc(GL_ALWAYS);

    for (int i = 0; i < operator_vec.size(); i++)
    {
      if (!operator_vec[i]->getVisible())
      {
        continue;
      }
      renderItem(operator_vec[i], matrix_view, projection_, view_point);
    }

  }

  double x_pos, y_pos;
  glfwGetCursorPos(window_ptr_, &x_pos, &y_pos);

  if (index_view_ == V_FOUR_)
  {
    geometry_math_.coordinateMapping(x_pos, y_pos, scr_width_, scr_width_, painter_viewer_->current_active_view_);
  }

  glReadPixels(x_pos, scr_height_ - y_pos, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &z_percent_);

  if (z_percent_ == 1 || z_percent_ == 0)
  {
    z_percent_ = 0.985;
  }

  if (is_point_capture_enabled_)
  {
    std::vector<GraphicItemBase*> capturePointMarks;
    capturePointManager_->getCapturePointMarks(capturePointMarks);
    for (int i = 0; i < capturePointMarks.size(); i++)
    {
      renderItem(capturePointMarks[i], matrix_view, projection_, view_point);
    }
  }
}

void PainterScene::renderItem(GraphicItemBase* item, const glm::mat4& view, const glm::mat4& projection, const glm::vec3& view_point)
{
  if (!item)return;
  Shader* shader = nullptr;
  std::map<display_utils::ItemType, Shader*>::iterator iter = shader_map_.find(item->getType());
  if (iter != shader_map_.end())
  {
    shader = iter->second;
  }
  else
  {
    return;
  }
  if (!shader)
  {
    std::cout << "shader is nullptr " << std::endl;
    return;
  }

  switch (render_manager_->getRenderMode())
  {
  case display_utils::RenderMode::RENDER_DEPTH:
  {
    if (item == horizon_plane_)
    {
      item->useShader(shader);
    }
    else
    {
      item->useShader(render_manager_->getRenderDepthShader());
      item->setShaderFloat("depth_near", render_manager_->getRenderDepthNear());
      item->setShaderFloat("depth_far", render_manager_->getRenderDepthFar());
    }
  }
  break;
  case display_utils::RenderMode::RENDER_XRAY:
  {
    if (item == horizon_plane_)
    {
      item->useShader(shader);
    }
    else
    {
      item->useShader(render_manager_->getRenderXrayShader());
      item->setShaderFloat("edgefalloff", render_manager_->getRenderXrayEdgeFallOff());
      item->setShaderFloat("intensity", render_manager_->getRenderXrayIntensity());
      item->setShaderFloat("ambient", render_manager_->getRenderXrayAmbient());
    }
  }
  break;
  case display_utils::RenderMode::RENDER_GLASS:
  {
    if (item == horizon_plane_)
    {
      item->useShader(shader);
    }
    else
    {
      item->useShader(render_manager_->getRenderGlassShader());
      item->setShaderVec3("SpecularColor1", render_manager_->getRenderGlassSpecularColor1());
      item->setShaderVec3("SpecularColor2", render_manager_->getRenderGlassSpecularColor2());
      item->setShaderFloat("SpecularFactor1", render_manager_->getRenderGlassSpecularFactor1());
      item->setShaderFloat("SpecularFactor2", render_manager_->getRenderGlassSpecularFactor2());
    }
  }
  break;
  case display_utils::RenderMode::RENDER_ORDINARY:
  default:
    item->useShader(shader);
    break;
  }

  item->setShaderVec3("viewPos", view_point);
  item->setShaderMat4("model", item->getModelMatrix());
  item->setShaderVec3("color", item->getItemColor());
  item->setShaderMat4("view", view);
  item->setShaderMat4("projection", projection);
  //设置光源光照
  item->setShaderVec3("light.ambient", glm::vec3(0.5f, 0.5f, 0.5f));
  item->setShaderVec3("light.diffuse", glm::vec3(0.5f, 0.5f, 0.5f));
  item->setShaderVec3("light.specular", glm::vec3(0.5f, 0.5f, 0.5f));
  item->setShaderVec3("light.position", light_pos_);
  //材质属性
  glm::vec3 material_ambient = glm::vec3(1.0f, 1.0f, 1.0f);
  glm::vec3 material_diffuse = glm::vec3(0.5f, 0.5f, 0.5f);
  glm::vec3 material_specular = glm::vec3(0.5f, 0.5f, 0.5f);
  item->setShaderVec3("material.ambient", material_ambient);
  item->setShaderVec3("material.diffuse", material_diffuse);
  item->setShaderVec3("material.specular", material_specular);
  item->setShaderFloat("material.shiness", 32.0);
  //设置透明度
  item->setShaderFloat("transparency", item->getTransparency());
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  //控制实线虚线
  if (item->getType() == display_utils::ITEM_LINE ||
    item->getType() == display_utils::ITEM_HORIZON_GRID_LINE ||
    item->getType() == display_utils::ITEM_GRID_LINE ||
    item->getType() == display_utils::ITEM_COOR_LINE_CORNER ||
    item->getType() == display_utils::ITEM_COOR_LINE_CUSTOM ||
    item->getType() == display_utils::ITEM_MEASURE_LENGTH_COMPONENT_LINE ||
    item->getType() == display_utils::ITEM_MEASURE_ANGLE_COMPONENT_LINE)
  {
    auto  item0 = dynamic_cast<GraphicItemLine*>(item);
    item0->setShaderVec2("u_resolution", glm::vec2(scr_width_, scr_height_));
    item0->setShaderFloat("u_dashSize", 15.0f);
    item0->setShaderFloat("u_gapSize", 10.0f);
    item0->setShaderFloat("dotted", (int)item0->getIsDotted());
  }
  //3d操作器始终是面绘制
  if (operator_ && operator_->isPartofOperator(item))
  {
    item->drawCall();
  }
  else
  {
    if (render_manager_->getIsDisplayFill())
    {
      glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    }
    else
    {
      glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    }
    item->drawCall();
  }
}

void PainterScene::setDrawFrameRate(int rate)
{
  if (rate > 100 || rate < 1)
  {
    draw_frame_rate_ = 24;
  }
  else
  {
    draw_frame_rate_ = rate;
  }
}

void PainterScene::setNear(float near_dis)
{
  near_ = near_dis;
}
void PainterScene::setFar(float far_dis)
{
  far_ = far_dis;
}
void PainterScene::caculateFrustumCorners(glm::mat4& view, glm::mat4& projection, std::vector<glm::vec3>& corners)
{
  corners.clear();
  //计算视景体
  glm::mat4 view_projection_matrix = projection * view;
  glm::vec4 frustumCorners[8];
  frustumCorners[0] = glm::vec4(-1.0f, -1.0f, -1.0f, 1.0f);
  frustumCorners[1] = glm::vec4(1.0f, -1.0f, -1.0f, 1.0f);
  frustumCorners[2] = glm::vec4(1.0f, 1.0f, -1.0f, 1.0f);
  frustumCorners[3] = glm::vec4(-1.0f, 1.0f, -1.0f, 1.0f);
  frustumCorners[4] = glm::vec4(-1.0f, -1.0f, 1.0f, 1.0f);
  frustumCorners[5] = glm::vec4(1.0f, -1.0f, 1.0f, 1.0f);
  frustumCorners[6] = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f);
  frustumCorners[7] = glm::vec4(-1.0f, 1.0f, 1.0f, 1.0f);
  std::vector<float> frustum_data;
  for (int i = 0; i < 8; i++) {
    frustumCorners[i] = glm::inverse(view_projection_matrix) * frustumCorners[i];
    frustumCorners[i] /= frustumCorners[i].w;
  }

  static bool is_first = true;
  if (is_first)
  {
    for (int i = 0; i < 8; i++) {

      float point[3] = { frustumCorners[i].x / 50.0,frustumCorners[i].y / 50.0, frustumCorners[i].z / 50.0 };
      float color[4] = { 1.0,0,1.0,1.0 };
      addPointThread(point, color);
      glm::vec3 corner = { frustumCorners[i].x ,frustumCorners[i].y , frustumCorners[i].z };
      corners.push_back(corner);
    }

    is_first = false;
  }
}
//初始化窗口
GLFWwindow* PainterScene::initWindow()
{
  //初始化glfw
  //glfwInit();
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_SAMPLES, 4);
  glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);
  glfwWindowHint(GLFW_DEPTH_BITS, 32);
#ifdef __APdisplay_utilsE__
  glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif
  //创建 window

  window_ptr_ = glfwCreateWindow(scr_width_, scr_height_, "3DPluginWindow", NULL, NULL);

  if (window_ptr_ == nullptr)
  {
    const char* description;
    glfwGetError(&description);
    std::cout << "failed to  create GLFW window:" << description << std::endl;
    glfwTerminate();
    return window_ptr_;
  }

  //设置窗口上下文
  glfwMakeContextCurrent(window_ptr_);

  return window_ptr_;
}
GLFWwindow* PainterScene::getWindow()
{
  return window_ptr_;
}
//加载opengl函数指针
bool  PainterScene::loadOpenglFun()
{
  //调用glad加载Opengl函数指针

  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
  {
    std::cout << "failed to initalize GLAD" << std::endl;
    return false;
  }

  return true;
}

int PainterScene::getLastestId()
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");
  return graphic_creator_->getLastestId();
}

int PainterScene::setParentId(int child_id, int parent_id)
{
  auto item = searchAllGraphicObject(child_id);

  if (item)
  {
    item->setParentID(parent_id);

    auto parent_obj = searchAllGraphicObject(parent_id);

    if (parent_obj)
    {

      auto parent_base_obj = searchAllGraphicObject(parent_obj->getBaseID());

      if (parent_base_obj)
      {
        glm::mat4 trans = glm::inverse(parent_base_obj->getModelMatrix()) * item->getModelMatrix();

        item->setToParentTransform(trans);
      }

    }
    else
    {
      LOG_RPENGINE_INFO("failed to find the parent");
      return RP3D_OBJECT_NOT_FOUND;
    }

    return RP3D_NO_ERROR;
  }

  return RP3D_OBJECT_NOT_FOUND;
}

int PainterScene::getParentId(int child_id)
{
  auto item = searchAllGraphicObject(child_id);

  if (item)
  {
    return item->getParentID();
  }

  return -1;
}

int PainterScene::getRootId(int base_id)
{
  int parent_base_id = -1;
  auto base_item = searchAllGraphicObject(base_id);
  if (base_item && base_item->getParentID() > 0)
  {
    auto parent_item = searchAllGraphicObject(base_item->getParentID());

    if (parent_item)
    {
      if (parent_item->getParentID() > 0)
      {
        getRootId(parent_item->getBaseID());
      }
      else
      {
        parent_base_id = parent_item->getBaseID();
        return parent_base_id;

      }
    }
  }
  else
  {
    return base_item->getId();
  }
  return 0;
}

void PainterScene::update3DOperatorPosition(const glm::vec3& pos)
{
  if (!operator_)
  {
    return;
  }
  glm::vec3 operator_position = operator_->getPosition();
  glm::vec3 delt_pos = pos - operator_position;
  operator_->updatePosition(delt_pos, display_utils::DIRECTION_ORIGIN);
  keep3DOperatorSize();
  update3DOperatorText();
  operator_->updateMoveIndicator();
}

void PainterScene::set3DOperatorMode(display_utils::Operator3dMode mode)
{
  if (operator_)
  {
    operator_->switchMode(mode);

    if (current_item_ && (current_item_->getType() == display_utils::ITEM_MEASURE_LENGTH_COMPONENT_LINE ||
      current_item_->getType() == display_utils::ITEM_MEASURE_LENGTH_COMPONENT_SPHERE))
    {
      operator_->setVisible(false);
    }
    else
    {
      operator_->setVisible(operator_->getFollowedItemId() > 0);
    }
  }
}

void PainterScene::set3DOperatorVisible(bool visible)
{
  if (operator_)
  {
    operator_->setVisible(visible);
  }
}

void PainterScene::setBindObjectSelected(GraphicItemBase* obj)
{
  if (obj)
  {
    int base_id = obj->getBaseID();

    for (int i = 0; i < item_vec_.size(); i++)
    {
      if (item_vec_[i]->getBaseID() == base_id)
      {
        //item_vec_[i]->setIsSelected(true);
        item_vec_[i]->setHighLightState(true);
      }
    }
  }
}

void PainterScene::getScreenWidthAndHeight(int& width, int& height)
{
  width = scr_width_;
  height = scr_height_;
}

int PainterScene::screenShot(const std::string dir_path, const std::string name, SnapImgType type)
{

  int channels = 4;
  unsigned char* pixels = new unsigned char[scr_width_ * scr_height_ * channels];
  glReadPixels(0, 0, scr_width_, scr_height_, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
  stbi_flip_vertically_on_write(true);
  std::string path = std::string(dir_path) + "/" + std::string(name) + ".png";

  int result = 0;
  switch (type)
  {
  case display_utils::SnapImgType::IMG_PNG:
    result = stbi_write_png(path.c_str(), scr_width_, scr_height_, channels, pixels, scr_width_ * channels);
    break;
  case display_utils::SnapImgType::IMG_BMP:
    path = std::string(dir_path) + "/" + std::string(name) + ".bmp";
    result = stbi_write_bmp(path.c_str(), scr_width_, scr_height_, channels, pixels);
    break;
  case display_utils::SnapImgType::IMG_JPG:
    path = std::string(dir_path) + "/" + std::string(name) + ".jpg";
    result = stbi_write_jpg(path.c_str(), scr_width_, scr_height_, channels, pixels, 100);
    break;
  default:
    result = stbi_write_png(path.c_str(), scr_width_, scr_height_, channels, pixels, scr_width_ * channels);
    break;
  }

  delete[] pixels;

  return result == 1 ? RP3D_NO_ERROR : RP3D_FAILED;
}

void PainterScene::updateTextWhenWindowSizeChange()
{
  for (int i = 0; i < item_vec_.size(); i++)
  {
    if (item_vec_[i]->getType() == display_utils::ITEM_TEXT ||
      item_vec_[i]->getType() == display_utils::ITEM_MEASURE_LENGTH_COMPONENT_TEXT ||
      item_vec_[i]->getType() == display_utils::ITEM_MEASURE_ANGLE_COMPONENT_TEXT ||
      item_vec_[i]->getType() == display_utils::ITEM_3DOPERATOR_TEXT)
    {
      dynamic_cast<GraphicItemText*>(item_vec_[i])->setWindowSize(scr_width_, scr_height_);
    }
  }
}

bool PainterScene::getIsSceneInited()
{
  return is_scene_init_;
}

int PainterScene::addPointThread(const float* position, const float* color)
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");
  GraphicItemBase* item = nullptr;
  int id = graphic_creator_->addPoint(position, color, item, true);

  auto fun = [=]()
  {
    return 0;
  };
  configureMessage(fun, item);
  return id;
}


int PainterScene::addPointsThread(const float* vertex_data, int len, const float* color)
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");
  GraphicItemBase* item = nullptr;
  int id = graphic_creator_->addPoints(vertex_data, len, color, item, true);

  auto fun = [=]()
  {
    return 0;
  };
  configureMessage(fun, item);
  return id;
}

int PainterScene::setRefPose(int id, const Rp3dPosef* ref_pos)
{
  if (!ref_pos)
  {
    std::cout << "ref_pos is null" << std::endl;
    return RP3D_INTERFACE_DATA_INVALID;
  }

  for (int i = 0; i < item_vec_.size(); i++)
  {
    if (item_vec_[i]->getId() == id &&
      item_vec_[i]->getType() != display_utils::ITEM_GRID_LINE &&
      item_vec_[i]->getType() != display_utils::ITEM_COOR_LINE_WORLD &&
      item_vec_[i]->getType() != display_utils::ITEM_LINK_STL
      )
    {
      display_utils::Posef pose;

      pose.origin.x = ref_pos->origin.x;
      pose.origin.y = ref_pos->origin.y;
      pose.origin.z = ref_pos->origin.z;

      pose.axis_x.x = ref_pos->axis_x.x;
      pose.axis_x.y = ref_pos->axis_x.y;
      pose.axis_x.z = ref_pos->axis_x.z;

      pose.axis_y.x = ref_pos->axis_y.x;
      pose.axis_y.y = ref_pos->axis_y.y;
      pose.axis_y.z = ref_pos->axis_y.z;

      item_vec_[i]->setPose(pose);
      return RP3D_NO_ERROR;
    }
  }

  //网格平面
  for (int i = 0; i < grid_vec_.size(); i++)
  {
    if (grid_vec_[i]->getId() == id)
    {
      display_utils::Posef pose;

      pose.origin.x = ref_pos->origin.x;
      pose.origin.y = ref_pos->origin.y;
      pose.origin.z = ref_pos->origin.z;

      pose.axis_x.x = ref_pos->axis_x.x;
      pose.axis_x.y = ref_pos->axis_x.y;
      pose.axis_x.z = ref_pos->axis_x.z;

      pose.axis_y.x = ref_pos->axis_y.x;
      pose.axis_y.y = ref_pos->axis_y.y;
      pose.axis_y.z = ref_pos->axis_y.z;

      grid_vec_[i]->setPose(pose);
      return RP3D_NO_ERROR;
    }
  }

  return RP3D_INTERFACE_DATA_INVALID;
}

int PainterScene::getRefPose(int id, Rp3dPosef* ref_pose)
{
  for (int i = 0; i < item_vec_.size(); i++)
  {
    if (item_vec_[i]->getId() == id)
    {
      display_utils::Posef pose = item_vec_[i]->getPose();

      ref_pose->origin.x = pose.origin.x;
      ref_pose->origin.y = pose.origin.y;
      ref_pose->origin.z = pose.origin.z;

      ref_pose->axis_x.x = pose.axis_x.x;
      ref_pose->axis_x.y = pose.axis_x.y;
      ref_pose->axis_x.z = pose.axis_x.z;

      ref_pose->axis_y.x = pose.axis_y.x;
      ref_pose->axis_y.y = pose.axis_y.y;
      ref_pose->axis_y.z = pose.axis_y.z;
      return RP3D_NO_ERROR;
    }
  }

  return RP3D_FAILED;
}

int PainterScene::setPointSize(int id, int size)
{
  for (int i = 0; i < item_vec_.size(); i++)
  {
    if (item_vec_[i] && item_vec_[i]->getId() == id &&
      item_vec_[i]->getType() == display_utils::ITEM_SINGLE_POINT)
    {
      dynamic_cast<GraphicItemPoint*>(item_vec_[i])->setPointSize(size);
      return RP3D_NO_ERROR;
    }

    if (item_vec_[i] && item_vec_[i]->getId() == id &&
      item_vec_[i]->getType() == display_utils::ITEM_SPHERE_POINT)
    {
      dynamic_cast<GraphicItemSphere*>(item_vec_[i])->setRadius(float(size / 100.0));
      dynamic_cast<GraphicItemSphere*>(item_vec_[i])->initVAOVBO();
      return RP3D_NO_ERROR;
    }

  }

  return RP3D_FAILED;
}

int PainterScene::addCubeThread(const float* center, float length, float width, float height,
  const float* color)
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");
  GraphicItemBase* item = nullptr;
  int id = graphic_creator_->addCube(center, length, width, height, color, item, true);
  auto fun = [=]()
  {
    return 0;
  };

  configureMessage(fun, item);

  return id;
}

int PainterScene::addArcWithPoseThread(const Rp3dPosef* pose, const float r, const float angle,
  const int sector_count, const float* color)
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");
  GraphicItemBase* item = nullptr;
  int id = graphic_creator_->addArcWithPose(pose, r, angle, sector_count, color, item, true);

  auto fun = [=]()
  {
    return 0;
  };
  configureMessage(fun, item);

  return id;
}

int PainterScene::setTextPosition(int id, int screen_x, int screen_y)
{
  if (auto item = searchItemById(id))
  {
    if (auto text_item = dynamic_cast<GraphicItemText*>(item))
    {
      text_item->setOriginPos(screen_x, screen_y);
      return 0;
    }
    else
    {
      std::cout << "this id is not belong to a text item!" << std::endl;
      return -1;
    }
  }
  else
  {
    std::cout << "this id is not belong to a item!" << std::endl;
    return -1;
  }
}

int PainterScene::setTextString(int id, const char* text_str)
{
  if (auto item = searchItemById(id))
  {
    if (auto text_item = dynamic_cast<GraphicItemText*>(item))
    {
      text_item->setAscIIText(text_str);
      return 0;
    }
    else
    {
      std::cout << "this id is not belong to a text item!" << std::endl;
      return -1;
    }
  }
  else
  {
    std::cout << "this id is not belong to a item!" << std::endl;
    return -1;
  }
}

int PainterScene::setTextSize(int id, float size)
{
  if (auto item = searchItemById(id))
  {
    if (auto text_item = dynamic_cast<GraphicItemText*>(item))
    {
      text_item->setScale(size);
      return 0;
    }
    else
    {
      std::cout << "this id is not belong to a text item!" << std::endl;
      return -1;
    }
  }
  else
  {
    std::cout << "this id is not belong to a item!" << std::endl;
    return -1;
  }
}

int PainterScene::moveModel(int obj_id, const glm::vec3& pos)
{
  if (auto model_item = searchModelById(obj_id))
  {
    display_utils::ModelType type = model_item->getModelType();

    switch (type)
    {
    case display_utils::MODEL_STL:
    {
      GraphicUrdfModel* urdf_model = dynamic_cast<GraphicUrdfModel*>(model_item);

      if (urdf_model)
      {

        urdf_model->translate(pos);//TODO 待完善
      }
    }
    break;

    case display_utils::MODEL_OBJ:
      break;

    case display_utils::MODEL_NONE:
      break;

    default:
      break;
    }

    return RP3D_NO_ERROR;
  }

  return RP3D_OBJECT_NOT_FOUND;
}

int PainterScene::setObjectColor(
  int obj_id,
  const glm::vec4& color)
{
  //普通item
  auto item = searchItemById(obj_id);

  if (item)
  {
    item->setItemColor(glm::vec3(color));
    item->setTransparency(color.a);
    return RP3D_NO_ERROR;
  }

  //model
  auto model = searchModelById(obj_id);

  if (model)
  {
    // 通过虚函数将颜色和透明度传播到模型子图元。
    model->setItemColor(glm::vec3(color));
    model->setTransparency(color.a);
    return RP3D_NO_ERROR;
  }

  //网格
  auto grid = searchGridById(obj_id);

  if (grid)
  {
    grid->setItemColor(color);
    grid->setTransparency(color.a);
    return RP3D_NO_ERROR;
  }

  return RP3D_FAILED;
}

int PainterScene::setObjectColor(int obj_id, const float* color)
{
  if (!color)
  {
    std::cout << "color is null !" << std::endl;
    LOG_RPENGINE_ERROR("PainterScene::setObjectColor(): color is null");
    return RP3D_FAILED;
  }

  glm::vec4 clr = { color[0], color[1], color[2], color[3] };

  return  setObjectColor(obj_id, clr);

}

int PainterScene::setObjectColor(int obj_id, float r, float g, float b, float a)
{
  glm::vec4 color = { r, g, b, a };
  return setObjectColor(obj_id, color);
}

int PainterScene::setObjectsColor(const int* ids, const float* color, int len)
{
  if (!ids || !color || len <= 0)
  {
    LOG_RPENGINE_ERROR("setObjectsColor():ids or color is null,maybe len is less than 0,please check it out");
    return RP3D_INTERFACE_DATA_INVALID;
  }

  int result = RP3D_NO_ERROR;
  for (int i = 0; i < len; ++i)
  {
    const size_t offset = static_cast<size_t>(i) * 4;
    glm::vec4 clr = { color[offset], color[offset + 1], color[offset + 2], color[offset + 3] };
    int status = setObjectColor(ids[i], clr);
    if (status != RP3D_NO_ERROR)
    {
      if (result == RP3D_NO_ERROR) result = status;
      LOG_RPENGINE_ERROR("setObjectsColor(): object color update failed");
    }
  }

  return result;
}

int PainterScene::getObjectColor(int obj_id, float* color)
{
  auto model = searchModelById(obj_id);

  if (model)
  {
    color[0] = model->getItemColor().r;
    color[1] = model->getItemColor().g;
    color[2] = model->getItemColor().b;
    color[3] = model->getTransparency();
    return RP3D_NO_ERROR;
  }

  auto grid = searchGridById(obj_id);

  if (grid)
  {
    color[0] = grid->getItemColor().r;
    color[1] = grid->getItemColor().g;
    color[2] = grid->getItemColor().b;
    color[3] = grid->getTransparency();
    return RP3D_NO_ERROR;
  }

  auto item = searchItemById(obj_id);

  if (item)
  {
    color[0] = item->getItemColor().r;
    color[1] = item->getItemColor().g;
    color[2] = item->getItemColor().b;
    color[3] = item->getTransparency();
    return RP3D_NO_ERROR;
  }

  return RP3D_OBJECT_NOT_FOUND;
}

int PainterScene::setObjDisplayMode(int obj_id, display_utils::DisplayMode mode)
{
  auto item = searchItemById(obj_id);
  int obj_type = -1;

  if (!item)
  {
    return RP3D_OBJECT_NOT_FOUND;
  }

  item->setDisplayMode(mode);

  if (getObjectType(obj_id, &(display_utils::ItemType&)obj_type) &&
    (display_utils::ItemType)obj_type == display_utils::ITEM_MESH)
  {
    //线框模式
    if (mode == display_utils::DISPLAY_LINE)
    {
      std::cout << "change to line mode!" << std::endl;
      setMeshPolylineVisible(item, false, true);
    }
    else if (mode == display_utils::DISPLAY_FILL)
    {
      std::cout << "change to fill mode!" << std::endl;
      setMeshPolylineVisible(item, true, false);
    }
    else if (mode == display_utils::DISPLAY_TRANSPARENT)
    {
      std::cout << "change to TRANSPARENT mode!" << std::endl;
      setMeshPolylineVisible(item, true, true);
    }
  }

  return RP3D_NO_ERROR;
}

void PainterScene::setMeshPolylineVisible(GraphicObject* obj, bool mesh_visible,
  bool polyline_visible)
{
  if (obj->getType() != display_utils::ITEM_MESH)
  {
    return;
  }

  obj->setVisible(mesh_visible);

}

int PainterScene::setRobotJoint(int robot_id, const float* joints, int joint_len)
{
  for (int i = 0; i < model_vec_.size(); i++)
  {
    if (model_vec_[i]->getId() == robot_id)
    {
      display_utils::ModelType type = model_vec_[i]->getModelType();

      switch (type)
      {
      case display_utils::MODEL_STL:
      {
        GraphicUrdfModel* urdfModel = dynamic_cast<GraphicUrdfModel*>(model_vec_[i]);
        urdfModel->driveLinkNodesMove(joints, joint_len);
      }
      break;

      case display_utils::MODEL_OBJ:
        break;

      case display_utils::MODEL_NONE:
        break;

      default:
        break;
      }

      return RP3D_NO_ERROR;
    }
  }

  return RP3D_FAILED;
}

int PainterScene::setObjectVisible(int obj_id, bool visible)
{
  auto item = searchItemById(obj_id);

  if (item)
  {
    item->setVisible(visible);

    //包围盒
    graphic_creator_->setBoundingBoxVisible(item, visible);
    //命名
    graphic_creator_->setTagVisible(item,visible);

    return RP3D_NO_ERROR;
  }

  for (int i = 0; i < model_vec_.size(); i++)
  {
    if (model_vec_[i]->getId() == obj_id)
    {
      display_utils::ModelType type = model_vec_[i]->getModelType();

      switch (type)
      {
      case display_utils::MODEL_STL:
      {
        GraphicUrdfModel* urdf_model = dynamic_cast<GraphicUrdfModel*>(model_vec_[i]);

        if (urdf_model)
        {
          for (int j = 0; j < urdf_model->getStlVec().size(); j++)
          {
            urdf_model->getStlVec()[j]->setVisible(visible);
          }
        }
      }
      break;

      case display_utils::MODEL_OBJ:
        break;

      case display_utils::MODEL_NONE:
        break;

      default:
        break;
      }

      return RP3D_NO_ERROR;
    }
  }

  auto coor = searchCoorById(obj_id);
  if (coor)
  {
    coor->setVisible(visible);
    return RP3D_NO_ERROR;
  }

  auto grid = searchGridById(obj_id);

  if (grid)
  {
    grid->setVisible(visible);

    return RP3D_NO_ERROR;
  }

  return RP3D_FAILED;
}

int PainterScene::moveObject(int obj_id, const glm::vec3 pos)
{
  float position[3] = { pos.x, pos.y, pos.z };
  return moveObject(obj_id, position);
}

int PainterScene::moveObject(int obj_id, const float* position)
{
  if (!position)
  {
    std::cout << "PainterScene::moveObject position is null !" << std::endl;
    return -1;
  }

  glm::vec3  pos = { position[0], position[1], position[2] };

  if (moveModel(obj_id, pos) == RP3D_NO_ERROR)
  {
    return RP3D_NO_ERROR;
  }

  if (auto grid_item = searchGridById(obj_id))
  {
    grid_item->translate(pos);
    return RP3D_NO_ERROR;
  }

  //如果是coor
  if (auto coor_item = searchCoorById(obj_id))
  {
    coor_item->moveCoor(pos);
    //平移其兄弟
    for (auto id : coor_item->getBindItemIds())
    {
      //普通图元
      for (int i = 0; i < item_vec_.size(); i++)
      {
        if (item_vec_[i]->getId() == id
          && item_vec_[i]->getType() != display_utils::ITEM_COOR_LINE_WORLD
          && item_vec_[i]->getType() != display_utils::ITEM_COOR_LINE_CUSTOM
          && item_vec_[i]->getType() != display_utils::ITEM_COOR_SPHERE_CUSTOM)
        {
          glm::mat4  transform = item_vec_[i]->getModelMatrix();
          glm::mat4 matrix = glm::mat4(1.0f);
          matrix = glm::translate(matrix, pos);
          transform = matrix * transform;
          item_vec_[i]->setModelmatrix(transform);
          moveChildren(id, pos);
        }
      }

      //自定义坐标系
      for (int i = 0; i < coor_vec_.size(); i++)
      {
        if (coor_vec_[i]->getId() == id)
        {
          coor_vec_[i]->moveCoor(pos);

          moveChildren(coor_vec_[i]->getId(), pos);
        }
      }
    }

    moveChildren(obj_id, pos);

    return RP3D_NO_ERROR;
  }


  if (auto item = searchItemById(obj_id))
  {
    glm::mat4  transform = item->getModelMatrix();
    glm::mat4 matrix = glm::mat4(1.0f);
    matrix = glm::translate(matrix, pos);
    transform = matrix * transform;
    item->setModelmatrix(transform);

    //平移其兄弟
    for (auto id : item->getBindItemIds())
    {
      //普通图元
      for (int i = 0; i < item_vec_.size(); i++)
      {
        if (item_vec_[i]->getId() == id
          && item_vec_[i]->getType() != display_utils::ITEM_COOR_LINE_CUSTOM
          && item_vec_[i]->getType() != display_utils::ITEM_COOR_SPHERE_CUSTOM)
        {
          glm::mat4  transform = item_vec_[i]->getModelMatrix();
          glm::mat4 matrix = glm::mat4(1.0f);
          matrix = glm::translate(matrix, pos);
          transform = matrix * transform;
          item_vec_[i]->setModelmatrix(transform);
          moveChildren(id, pos);
        }
      }

      //自定义坐标系
      for (int i = 0; i < coor_vec_.size(); i++)
      {
        if (coor_vec_[i]->getId() == id)
        {
          coor_vec_[i]->moveCoor(pos);
          moveChildren(id, pos);
        }
      }

    }

    moveChildren(obj_id, pos);

    return RP3D_NO_ERROR;
  }

  return RP3D_NO_ERROR;
}

int PainterScene::moveObjectXYZ(int obj_id, float x, float y, float z)
{
  float position[3] = { x, y, z };
  return moveObject(obj_id, position);
}

void PainterScene::moveChildren(int parent_id, const glm::vec3& position)
{
  //平移其兄弟的子图元，普通图元
  for (int j = 0; j < item_vec_.size(); j++)
  {
    if (item_vec_[j]->getParentID() == parent_id
      && item_vec_[j]->getType() != display_utils::ITEM_COOR_LINE_CUSTOM
      && item_vec_[j]->getType() != display_utils::ITEM_COOR_SPHERE_CUSTOM)
    {
      moveObject(item_vec_[j]->getId(), position);
    }
  }

  //平移其兄弟的子图元，自定义坐标系
  for (int j = 0; j < coor_vec_.size(); j++)
  {
    if (coor_vec_[j]->getParentID() == parent_id)
    {
      moveObject(coor_vec_[j]->getId(), position);
    }
  }

  //平移机械别
  for (int m = 0; m < model_vec_.size(); m++)
  {
    if (model_vec_[m]->getParentID() == parent_id)
    {
      moveModel(model_vec_[m]->getId(), position);
    }
  }
}

int PainterScene::moveObjectRef(OBJ_ID obj_id, const Rp3dVec3f* position)
{

  if (!position)
  {
    std::cout << "PainterScene::moveObject position is null !" << std::endl;
    return -1;
  }

  //1.普通item
  for (int i = 0; i < item_vec_.size(); i++)
  {
    if (item_vec_[i]->getId() == obj_id)
    {
      if (item_vec_[i]->getType() == display_utils::ITEM_LINK_STL ||
        item_vec_[i]->getType() == display_utils::ITEM_GRID_LINE)
      {
        std::cout << "it's belong to model ,can't be moved independently" << std::endl;
        continue;
      }
      else
      {
        glm::mat4  ref_model = item_vec_[i]->getRefMatrix();
        glm::mat4  model_matrix = item_vec_[i]->getModelMatrix();
        glm::mat4 result_model = glm::inverse(ref_model) * model_matrix;
        glm::vec3  pos = { position->x, position->y, position->z };

        glm::mat4 matrix = glm::mat4(1.0f);
        matrix = glm::translate(matrix, pos);
        result_model = matrix * result_model;
        result_model = ref_model * result_model;
        item_vec_[i]->setModelmatrix(result_model);
        return 0;
      }

    }
  }

  //网格平面
  for (int i = 0; i < grid_vec_.size(); i++)
  {
    if (grid_vec_[i]->getId() == obj_id)
    {
      glm::vec3  pos = { position->x, position->y, position->z };

      grid_vec_[i]->moveRef(pos);
    }
  }

  //机械臂

  for (int i = 0; i < model_vec_.size(); i++)
  {
    if (model_vec_[i]->getId() == obj_id)
    {
      display_utils::ModelType type = model_vec_[i]->getModelType();

      switch (type)
      {
      case display_utils::MODEL_STL:
      {
        GraphicUrdfModel* urdf_model = dynamic_cast<GraphicUrdfModel*>(model_vec_[i]);

        if (urdf_model)
        {
          glm::vec3  pos = { position->x, position->y, position->z };
          urdf_model->moveRef(pos);//TODO 待完善
        }
      }
      break;

      case display_utils::MODEL_OBJ:
        break;

      case display_utils::MODEL_NONE:
        break;

      default:
        break;
      }

      return RP3D_NO_ERROR;
    }
  }

  return RP3D_FAILED;
}

int PainterScene::rotateObject(int obj_id, const glm::vec3& axis, float angle, bool is_rotation)
{
  if (auto model_item = searchModelById(obj_id))
  {
    dynamic_cast<GraphicUrdfModel*>(model_item)->roateObjectByAxis(angle, axis, is_rotation);
    return RP3D_NO_ERROR;
  }

  if (auto grid_item = searchGridById(obj_id))
  {
    grid_item->roateObjectByAxis(angle, axis, is_rotation);
    return RP3D_NO_ERROR;
  }

  if (auto item = searchItemById(obj_id))
  {
    glm::vec3 position = item->getItemPosition();
    glm::mat4 model = item->getModelMatrix();
    model = model * glm::inverse(item->getScaleMatrix());
    if (is_rotation)
    {
      model[3][0] = 0;
      model[3][1] = 0;
      model[3][2] = 0;
    }

    glm::vec3 axs = { axis[0], axis[1], axis[2] };
    //绕指定轴旋转指定角度
    glm::mat4 rotate = glm::mat4(1.0f);
    rotate = glm::rotate(glm::mat4(1.0f), angle, glm::vec3(axs.x, axs.y, axs.z));
    model = rotate * model;

    if (is_rotation)
    {
      model[3][0] = position.x;
      model[3][1] = position.y;
      model[3][2] = position.z;
    }

    combinedObjectstranform(item->getBaseID(), model);

    //处理缩放的问题
    if (combined_objs_.size() > 1)return RP3D_NO_ERROR;
    for (auto& obj : combined_objs_)
    {
      glm::vec3 position = obj->getItemPosition();
      glm::mat4 transToOrigin = glm::translate(glm::mat4(1.0f), -position);
      glm::mat4 scale = obj->getScaleMatrix();
      glm::mat4 transToBack = glm::translate(glm::mat4(1.0f), position);
      obj->setModelmatrix(transToBack * scale * transToOrigin * obj->getModelMatrix());
    }

    return RP3D_NO_ERROR;
  }

  return RP3D_FAILED;
}

int PainterScene::rotateObject(int obj_id, const float* axis, float angle, bool is_rotation)
{
  if (!axis)
  {
    std::cout << "PainterScene::rotateObject axis is null !" << std::endl;
    return RP3D_FAILED;
  }

  glm::vec3  rotate_axis = { axis[0], axis[1], axis[2] };

  return rotateObject(obj_id, rotate_axis, angle, is_rotation);
}

int PainterScene::rotateObjectRef(int obj_id, const float* axis, float angle)
{
  if (!axis)
  {
    std::cout << "PainterScene::rotateObject axis is null !" << std::endl;
    return RP3D_FAILED;
  }

  for (int i = 0; i < item_vec_.size(); i++)
  {
    if (item_vec_[i]->getId() == obj_id)
    {
      if (item_vec_[i]->getParentID() > 0)
      {
        continue;
      }

      //从世界到局部
      glm::mat4 model_ref = item_vec_[i]->getRefMatrix();
      glm::mat4 model_matrix = item_vec_[i]->getModelMatrix();
      glm::mat4 result_model = glm::inverse(model_ref) * model_matrix;
      //旋转
      glm::vec3 axs = { axis[0], axis[1], axis[2] };
      //TODO：改为原来的不需要考虑旋转坐标系的情况，没有测试
      glm::mat4 rotate_2 = glm::rotate(rotate_2, angle, glm::vec3(axs.x, axs.y, axs.z));

      result_model = rotate_2 * result_model;

      //从局部到世界
      result_model = model_ref * result_model;
      item_vec_[i]->setModelmatrix(result_model);
      return RP3D_NO_ERROR;
    }
  }

  //网格
  for (int i = 0; i < grid_vec_.size(); i++)
  {
    if (grid_vec_[i]->getId() == obj_id)
    {
      glm::vec3 axis_0 = { axis[0], axis[1], axis[2] };
      grid_vec_[i]->rotateRef(axis_0, angle);
    }
  }

  //机械臂

  return RP3D_FAILED;
}


int PainterScene::rotateObjectX(int obj_id, float angle, bool is_rotation)
{
  glm::vec3 axis = { 1.0,0.0,0.0 };
  return rotateObject(obj_id, axis, angle, is_rotation);
}

int PainterScene::rotateObjectY(int obj_id, float angle, bool is_rotation)
{
  glm::vec3 axis = { 0.0,1.0,0.0 };
  return rotateObject(obj_id, axis, angle, is_rotation);
}

int PainterScene::rotateObjectZ(int obj_id, float angle, bool is_rotation)
{
  glm::vec3 axis = { 0.0,0.0,1.0 };
  return rotateObject(obj_id, axis, angle, is_rotation);
}

int PainterScene::scaleObject(int obj_id, const glm::vec3& axis_scale)
{
  float scale[3] = { axis_scale.x, axis_scale.y, axis_scale.z };
  return scaleObject(obj_id, scale);
}

int PainterScene::scaleObject(int obj_id, float* axis)
{
  if (!axis)
  {
    std::cout << "PainterScene::scaleObject axis is null !" << std::endl;
    return -1;
  }

  for (int i = 0; i < item_vec_.size(); i++)
  {
    if (item_vec_[i]->getId() == obj_id)
    {
      if (item_vec_[i]->getType() == display_utils::ITEM_LINK_STL)
      {
        continue;
      }

      glm::mat4 model = item_vec_[i]->getModelMatrix();

      glm::vec3 pos = { model[3][0] ,model[3][1] ,model[3][2] };
      model[3][0] = 0;
      model[3][1] = 0;
      model[3][2] = 0;

      glm::vec3 axs = { axis[0], axis[1], axis[2] };
      glm::mat4 scale = glm::scale(glm::mat4(1.0), axs);
      model = scale * model;

      model[3][0] = pos.x;
      model[3][1] = pos.y;
      model[3][2] = pos.z;

      item_vec_[i]->setModelmatrix(model);
      return RP3D_NO_ERROR;
    }
  }

  return RP3D_FAILED;
}

int PainterScene::setObjectName(int obj_id, const char* name)
{

  auto item = searchItemById(obj_id);

  if (nullptr == item)
  {
    return  RP3D_OBJECT_NOT_FOUND;
  }

  if (item->getType() == display_utils::ITEM_LINK_STL)
  {
    return RP3D_OBJECT_NO_NAME;
  }

  item->setName(name);
  return RP3D_NO_ERROR;
}

int PainterScene::getObjectName(int obj_id, char* name)
{
  auto item = searchItemById(obj_id);

  if (NULL == item)
  {
    return RP3D_OBJECT_NOT_FOUND;
  }

  if (display_utils::ITEM_LINK_STL == item->getType())
  {
    return RP3D_OBJECT_NO_NAME;
  }

  auto item_name = item->getName();
  item_name.copy(name, item_name.length());
  return RP3D_NO_ERROR;
}

int PainterScene::transformObject(int obj_id, const float* matrix4x4, TRANSFORM_TYPE type)
{
  if (!matrix4x4)
  {
    LOG_RPENGINE_ERROR("PainterScene::transformObject--- inputed parameter matrix4x4 is null");
    return RP3D_FAILED;
  }

  glm::mat4 matrix
  {
    matrix4x4[0], matrix4x4[1], matrix4x4[2], matrix4x4[3],
    matrix4x4[4], matrix4x4[5], matrix4x4[6], matrix4x4[7],
    matrix4x4[8], matrix4x4[9], matrix4x4[10], matrix4x4[11],
    matrix4x4[12], matrix4x4[13], matrix4x4[14], matrix4x4[15]
  };

  auto trans = glm::transpose(matrix);

  if (auto model_item = searchModelById(obj_id))
  {
    if (type == LOCAL_TRANSFORM)
    {
      dynamic_cast<GraphicUrdfModel*>(model_item)->transformByMatrix(trans);
    }

    if (type == WORLD_TRANSFORM)
    {
      dynamic_cast<GraphicUrdfModel*>(model_item)->transformByMatrixInWorld(trans);
    }

    return RP3D_NO_ERROR;
  }

  if (auto grid_item = searchGridById(obj_id))
  {
    if (type == LOCAL_TRANSFORM)
    {
      dynamic_cast<GraphicGrid*>(grid_item)->transformByMatrix(trans);
    }

    if (type == WORLD_TRANSFORM)
    {
      dynamic_cast<GraphicGrid*>(grid_item)->transformByMatrixInWorld(trans);
    }

    return RP3D_NO_ERROR;
  }

  //如果是吸附坐标系
  if (auto coor = searchCoorById(obj_id))
  {
    if (type == LOCAL_TRANSFORM)
    {
      dynamic_cast<GraphicLocalCoor*>(coor)->transformByMatrix(trans);

    }

    if (type == WORLD_TRANSFORM)
    {
      dynamic_cast<GraphicLocalCoor*>(coor)->transformByMatrixInWorld(trans);

    }
    updateItemToBaseOrToParentMatrix(coor);
    return RP3D_NO_ERROR;
  }

  if (auto item = searchItemById(obj_id))
  {
    glm::mat4  transform(1.0f);

    if (type == LOCAL_TRANSFORM)
    {
      transform = item->getModelMatrix();
    }

    if (type == WORLD_TRANSFORM)
    {
      transform = item->getInitModelMatrix();
    }

    transform = glm::inverse(item->getInitModelMatrix()) * transform;

    transform = item->getInitModelMatrix() * trans * transform;

    item->setModelmatrix(transform);

    updateItemToBaseOrToParentMatrix(item);

    return RP3D_NO_ERROR;
  }

  return RP3D_OBJECT_NOT_FOUND;
}

int PainterScene::transformObject(int obj_id, const glm::mat4& trans)
{

  //普通独立的item
  for (int i = 0; i < item_vec_.size(); i++)
  {
    if (item_vec_[i]->getId() == obj_id)
    {
      if (item_vec_[i]->getType() == display_utils::ITEM_LINK_STL)
      {
        continue;
      }

      glm::mat4 model = item_vec_[i]->getModelMatrix();
      model = model * trans;
      item_vec_[i]->setModelmatrix(model);
      return RP3D_NO_ERROR;
    }
  }

  //对model
  for (int i = 0; i < model_vec_.size(); i++)
  {
    if (model_vec_[i]->getId() == obj_id)
    {
      display_utils::ModelType type = model_vec_[i]->getModelType();

      switch (type)
      {
      case display_utils::MODEL_STL:
      {
        GraphicUrdfModel* urdf_model = dynamic_cast<GraphicUrdfModel*>(model_vec_[i]);

        if (urdf_model)
        {
          urdf_model->transformByMatrix(trans);//TODO 待完善
        }
      }
      break;

      case display_utils::MODEL_OBJ:
        break;

      case display_utils::MODEL_NONE:
        break;

      default:
        break;
      }

      return RP3D_NO_ERROR;
    }
  }

  std::cout << "there is no object of which id is obj_id" << std::endl;
  return RP3D_FAILED;
}


int PainterScene::getTranformMatrix(int obj_id, float* matrix4x4)
{
  glm::mat4 model_matrix = glm::mat4(1.0f);

  if (auto model_item = searchModelById(obj_id))
  {
    model_matrix = model_item->getModelMatrix();
    mat4ToMatrix4x4(model_matrix, matrix4x4);
    return RP3D_NO_ERROR;
  }

  if (auto grid_item = searchGridById(obj_id))
  {
    model_matrix = grid_item->getModelMatrix();
    mat4ToMatrix4x4(model_matrix, matrix4x4);
    return RP3D_NO_ERROR;
  }

  if (auto item = searchItemById(obj_id))
  {
    model_matrix = item->getModelMatrix();
    mat4ToMatrix4x4(model_matrix, matrix4x4);
    return RP3D_NO_ERROR;
  }

  return RP3D_FAILED;
}

int PainterScene::mat4ToMatrix4x4(const glm::mat4& model_matrix, float* matrix4x4)
{
  //矩阵进行转置
  glm::mat4 trans_after;

  for (int i = 0; i < 4; i++)
  {
    for (int j = 0; j < 4; j++)
    {
      trans_after[j][i] = model_matrix[i][j];
    }
  }

  if (matrix4x4)
  {
    int index = 0;

    for (int i = 0; i < 4; i++)
    {
      matrix4x4[index + 0] = trans_after[i][0];
      matrix4x4[index + 1] = trans_after[i][1];
      matrix4x4[index + 2] = trans_after[i][2];
      matrix4x4[index + 3] = trans_after[i][3];
      index += 4;
    }

    return RP3D_NO_ERROR;
  }

  LOG_RPENGINE_ERROR("PainterScene::mat4Tomatrix4x4() parameter matrix4x4 is null");
  return RP3D_FAILED;
}

int PainterScene::matrix4x4ToMat4(glm::mat4& model_matrix, const float* matrix4x4)
{
  if (!matrix4x4)
  {
    LOG_RPENGINE_ERROR("PainterScene::transformObject--- inputed parameter matrix4x4 is null");
    return RP3D_FAILED;
  }

  int index = 0;
  glm::mat4 trans_before;

  for (int i = 0; i < 4; i++)
  {
    for (int j = 0; j < 4; j++)
    {
      trans_before[i][j] = matrix4x4[index];
      index++;
    }
  }

  //矩阵进行转置
  glm::mat4 trans;

  for (int i = 0; i < 4; i++)
  {
    for (int j = 0; j < 4; j++)
    {
      trans[j][i] = trans_before[i][j];
      index++;
    }
  }

  return 0;
}

int PainterScene::transformObjectRef(int obj_id, const float* matrix4x4)
{
  if (!matrix4x4)
  {
    LOG_RPENGINE_ERROR("PainterScene::transformObjectRef() parameter matrix4x4 is null");
    return RP3D_FAILED;
  }

  int index = 0;
  glm::mat4 trans;

  for (int i = 0; i < 4; i++)
  {
    for (int j = 0; j < 4; j++)
    {
      std::cout << "index " << index << " value :" << matrix4x4[index] << std::endl;
      trans[j][i] = matrix4x4[index];
      index++;
    }

  }

  //普通独立的item
  for (int i = 0; i < item_vec_.size(); i++)
  {
    if (item_vec_[i]->getId() == obj_id)
    {
      if (item_vec_[i]->getType() == display_utils::ITEM_LINK_STL)
      {
        continue;
      }

      glm::mat4 ref_model = item_vec_[i]->getRefMatrix();
      glm::mat4 model = item_vec_[i]->getModelMatrix();
      glm::mat4 result_matrix = model * glm::inverse(ref_model);
      glm::vec3 normal = item_vec_[i]->getNormal();
      float normal0[3] = { normal.x, normal.y, normal.z };
      glm::mat4 normal_trans = getNormalTransformMatrix(normal0);
      result_matrix = result_matrix * glm::inverse(normal_trans);
      result_matrix = result_matrix * trans;
      result_matrix = result_matrix * ref_model * normal_trans;
      item_vec_[i]->setModelmatrix(result_matrix);
      return RP3D_NO_ERROR;
    }
  }

  return 0;
}

int PainterScene::setTransparency(int obj_id, float transparency)
{
  //普通独立的item
  auto item = searchItemById(obj_id);

  if (item)
  {
    item->setTransparency(transparency);
    return RP3D_NO_ERROR;
  }

  //对model
  auto model = searchModelById(obj_id);

  if (model)
  {
    model->setTransparency(transparency);
    return RP3D_NO_ERROR;
  }

  //平面网格
  auto grid = searchGridById(obj_id);

  if (grid)
  {
    grid->setTransparency(transparency);
    return RP3D_NO_ERROR;
  }

  std::cout << "there is no object of which id is obj_id" << std::endl;
  return RP3D_FAILED;
}

int PainterScene::getTransparency(int obj_id, float* transparency)
{

  //普通独立的item
  auto item = searchItemById(obj_id);

  if (item)
  {
    *transparency = item->getTransparency();
    return RP3D_NO_ERROR;
  }

  //对model
  auto model = searchModelById(obj_id);

  if (model)
  {
    *transparency = model->getTransparency();
    return RP3D_NO_ERROR;
  }

  //平面网格
  auto grid = searchGridById(obj_id);

  if (grid)
  {
    *transparency = grid->getTransparency();
    return RP3D_NO_ERROR;
  }

  std::cout << "there is no object of which id is obj_id" << std::endl;
  return RP3D_FAILED;
}

void PainterScene::setCameraZoom(float zoom)
{
  painter_viewer_->camera_.Zoom = zoom;
}

void PainterScene::getCameraZoom(float* zoom)
{
  *zoom = painter_viewer_->camera_.Zoom;
}


void PainterScene::setCameraUp(const float* up)
{
  if (!up)
  {
    std::cout << "the inputed value is invalid ,please check out" << std::endl;
    return;
  }

  glm::vec3 up_0 = { up[0], up[1], up[2] };
  painter_viewer_->camera_.Up = up_0;
}

void PainterScene::setCameraPosition(const float* position)
{
  if (!position)
  {
    std::cout << "the inputed value is invalid,please check out" << std::endl;
    return;
  }

  glm::vec3 pos = { position[0],position[1],position[2] };

  pos = glm::vec3(glm::rotate(glm::mat4(1.0f), glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f)) * glm::vec4(pos, 1.0f));

  glm::vec3 front = pos - painter_viewer_->camera_.Target;
  std::cout << "front z is :" << front.z << std::endl;
  if (abs(front.z) <= 0.001 && abs(front.z) >= 0)
  {
    painter_viewer_->camera_.Pitch = atan(abs(front[1] / sqrt(front[0] * front[0] + front[2] * front[2])));
    painter_viewer_->camera_.Yaw = PI / 2;
  }
  else
  {
    painter_viewer_->camera_.Pitch = atan(front[1] / sqrt(front[0] * front[0] + front[2] * front[2]));
    float result = atan(front[0] / front[2]);

    if (result < 0)
    {
      if (front.z > 0)
      {
        painter_viewer_->camera_.Yaw = atan(result);
      }
      else
      {
        painter_viewer_->camera_.Yaw = atan(result) + PI;
      }
    }
    else
    {
      if (front.x > 0)
      {
        painter_viewer_->camera_.Yaw = atan(result);
      }
      else
      {
        painter_viewer_->camera_.Yaw = atan(result) + PI;
      }
    }
  }

  if (front.x == 0)//特殊情况考虑 由于视角被旋转90度导致yaw 和pitch 的计算与原坐标系有所不同，此设置是根据测试调整
  {
    if (front.z > 0)
    {
      painter_viewer_->camera_.Yaw = 0;
    }
    else
    {
      painter_viewer_->camera_.Yaw = PI;
    }

  }

  painter_viewer_->camera_.Front = painter_viewer_->camera_.Target - pos;
  painter_viewer_->camera_.Position.x = pos.x;
  painter_viewer_->camera_.Position.y = pos.y;
  painter_viewer_->camera_.Position.z = pos.z;
  painter_viewer_->camera_.R = glm::length(front);

  if (coordinate_)
  {
    coordinate_->roatateCoordinateSystem();
    coordinate_->recordCurrentYawPitch();
  }
}

void PainterScene::getCameraPosition(float* position)
{
  position[0] = painter_viewer_->camera_.Position.x;
  position[1] = painter_viewer_->camera_.Position.y;
  position[2] = painter_viewer_->camera_.Position.z;
}

void PainterScene::setCameraTarget(const float* target)
{
  if (!target)
  {
    std::cout << "the inputed value is invalid,please check out" << std::endl;
    return;
  }

  glm::vec3 target_0 = { target[0], target[1], target[2] };
  painter_viewer_->camera_.Target = target_0;
}

void PainterScene::getCameraTarget(float* target)
{
  if (!target)
  {
    LOG_RPENGINE_ERROR("PainterScene::getCameraTarget(),the inputed param is null,check it out");
    return;
  }

  target[0] = painter_viewer_->camera_.Target.x;
  target[1] = painter_viewer_->camera_.Target.y;
  target[2] = painter_viewer_->camera_.Target.z;
}

void PainterScene::setCameraPositionMatrix(const float* matrix_4x4, int len)
{
  glm::mat4x4 matrix(1.0f);

  for (int i = 0; i < len; i++)
  {
    matrix[i / 4][i % 4] = matrix_4x4[i];
  }

  painter_viewer_->camera_.setPositionMatrix(matrix);
}

void PainterScene::getCameraPositionMatrix(float* matrix_4x4, int* len)
{
  *len = 16;
  auto matrix = painter_viewer_->camera_.getPositionMatrix();

  for (int i = 0; i < 4; i++)
  {
    for (int j = 0; j < 4; j++)
    {
      matrix_4x4[i * 4 + j] = matrix[i][j];
    }
  }
}

int PainterScene::setAnimationSeries(int obj_id,
  std::multimap<int, std::vector<urdf::AnimationNodeInfo>> animation_series, int interplation,
  int rate)
{
  if (0 == animation_series.size())
  {
    std::cout << "there is no effective data " << std::endl;
    return -1;
  }

  for (int i = 0; i < model_vec_.size(); i++)
  {
    if (model_vec_[i]->getId() == obj_id)
    {
      display_utils::ModelType type = model_vec_[i]->getModelType();

      switch (type)
      {
      case display_utils::MODEL_STL:
      {
        GraphicUrdfModel* urdf_model = dynamic_cast<GraphicUrdfModel*>(model_vec_[i]);

        if (urdf_model)
        {
          urdf_model->setAnimationActionSeries(animation_series, interplation, rate);
        }
      }
      break;

      case display_utils::MODEL_OBJ:
        break;

      case display_utils::MODEL_NONE:
        break;

      default:
        break;
      }

      return RP3D_NO_ERROR;
    }
  }

  std::cout << "PainterScene::setAnimationSeries there is no model of which id is obj_id" <<
    std::endl;
  return RP3D_FAILED;
}

glm::mat4 PainterScene::getNormalTransformMatrix(const float* normal)
{
  //根据法线做变换 TODO
  float normal_x = 0.0;
  float normal_y = 0.0;
  float normal_z = 1.0;


  if (!normal)
  {
    std::cout << "normal is invalid" << std::endl;
  }
  else
  {
    normal_x = normal[0];
    normal_y = normal[1];
    normal_z = normal[2];
  }

  glm::vec3 normal_1 = { normal_x, normal_y, normal_z };

  glm::mat4 model = glm::mat4(1.0);
  glm::vec3 center_normal = { 0.0f, 0.0f, 1.0f };

  center_normal = glm::normalize(center_normal);
  normal_1 = glm::normalize(normal_1);

  if (center_normal == -normal_1)
  {
    glm::vec3 rotate_axis = glm::vec3(1.0, 0.0, 0.0);
    model = glm::rotate(model, glm::radians(-180.0f), rotate_axis);
    return model;
  }
  else if (center_normal != normal_1)
  {
    glm::vec3 rotate_axis = glm::cross(center_normal, normal_1);
    float angle = glm::acos(glm::dot(center_normal, normal_1));
    model = glm::rotate(model, angle, rotate_axis);
    return model;
  }

  return glm::mat4(1.0f);
}

glm::mat4 PainterScene::getAxisXTransformMatrix(const float* axisX)
{
  //根据X轴做变换
  float axisX_X = 1.0;
  float axisX_Y = 0.0;
  float axisX_Z = 0.0;


  if (!axisX)
  {
    std::cout << "normal is invalid" << std::endl;
  }
  else
  {
    axisX_X = axisX[0];
    axisX_Y = axisX[1];
    axisX_Z = axisX[2];
  }

  glm::vec3 axis_1 = { axisX_X, axisX_Y, axisX_Z };

  glm::mat4 model = glm::mat4(1.0);
  glm::vec3 origin_axis = { 1.0f, 0.0f, .0f };

  origin_axis = glm::normalize(origin_axis);
  axis_1 = glm::normalize(axis_1);

  if (origin_axis != axis_1)
  {
    glm::vec3 rotateAxis = glm::cross(origin_axis, axis_1);
    float angle = glm::acos(glm::dot(origin_axis, axis_1));
    model = glm::rotate(model, angle, rotateAxis);
    return model;
  }

  return glm::mat4(1.0f);
}

glm::mat4 PainterScene::getAxisTransformMatrixByAxisType(const float* target_axis, AxisType type)
{

  if (!target_axis)
  {
    std::cout << "target_axis is invalid" << std::endl;
  }

  glm::vec3 origin_axis = { 0.0, 0.0, 1.0 };

  switch (type)
  {
  case display_utils::AxisType::AXIS_X:
  {
    origin_axis = { 1.0, 0.0, 0.0 };
  }
  break;

  case display_utils::AxisType::AXIS_Y:
  {
    origin_axis = { 0.0, 1.0, 0.0 };
  }
  break;

  case display_utils::AxisType::AXIS_Z:
  {
    origin_axis = { 0.0, 0.0, 1.0 };
  }
  break;

  default:
    break;
  }

  glm::mat4 model = glm::mat4(1.0);

  origin_axis = glm::normalize(origin_axis);

  glm::vec3 axis_1 = { target_axis[0], target_axis[1], target_axis[2] };

  axis_1 = glm::normalize(axis_1);

  if (origin_axis == -axis_1)
  {
    glm::vec3 rotate_axis = glm::vec3(1.0, 0.0, 0.0);

    model = glm::rotate(model, glm::radians(-180.0f), rotate_axis);
    return model;
  }

  if (origin_axis != axis_1)
  {
    glm::vec3 rotateAxis = glm::cross(origin_axis, axis_1);
    float angle = glm::acos(glm::dot(origin_axis, axis_1));
    model = glm::rotate(model, angle, rotateAxis);
    return model;
  }

  return glm::mat4(1.0f);
}

void PainterScene::transformByNormal(int id, const float* normal)
{
  glm::mat4 transform = getNormalTransformMatrix(normal);

  transformObject(id, transform);
}

void PainterScene::transformByAxisX(int id, const float* normal)
{
  glm::mat4 transform = getAxisXTransformMatrix(normal);

  transformObject(id, transform);
}

int PainterScene::setLineWidth(int id, float width)
{
  for (int i = 0; i < item_vec_.size(); i++)
  {
    if (item_vec_[i] && item_vec_[i]->getId() == id)
    {
      if ((item_vec_[i]->getType() == display_utils::ITEM_LINE)
        || (item_vec_[i]->getType() == display_utils::ITEM_COOR_LINE_WORLD)
        || (item_vec_[i]->getType() == display_utils::ITEM_COOR_LINE_CUSTOM))
      {
        dynamic_cast<GraphicItemLine*>(item_vec_[i])->setLinewidth(width);

        return RP3D_NO_ERROR;
      }
    }
  }

  std::cout << "the item is not surpported to modify line width" << std::endl;
  return RP3D_INTERFACE_DATA_INVALID;
}

void PainterScene::setBackgourndColor(const glm::vec4& color)
{
  background_ = color;
}

void PainterScene::setBackgourndColor(float r, float g, float b, float a)
{
  glm::vec4 color = { r, g, b, a };
  background_ = color;
}

int PainterScene::deleteObj(int id)
{
  if (-1 == id)
  {
    deleteAll();
    return RP3D_NO_ERROR;
  }

  //如果是地平面网格则返回
  std::map<display_utils::GridType, int>::iterator iter = grid_id_map_.begin();

  for (; iter != grid_id_map_.end(); iter++)
  {
    if (id == iter->second)
    {
      return RP3D_OBJECT_NOT_FOUND;
    }
  }

  //如果是机械臂模型
  int res = deleteModel(id);

  if (res == RP3D_NO_ERROR)
  {
    return RP3D_NO_ERROR;
  }

  //如果网格平面
  res = deleteGrid(id);

  if (res == RP3D_NO_ERROR)
  {
    return RP3D_NO_ERROR;
  }

  res = deleteCustomCoordinate(id);

  if (res == RP3D_NO_ERROR)
  {
    return RP3D_NO_ERROR;
  }

  res = deleteMeasureTool(id);

  if (res == RP3D_NO_ERROR)
  {
    return RP3D_NO_ERROR;
  }

  auto item = searchItemById(id);

  if (!item)
  {
    return RP3D_OBJECT_NOT_FOUND;
  }

  if (item->getType() == display_utils::ITEM_LINK_STL)
  {
    //删除模型
    int parent_id = item->getParentID();

    if (parent_id > 0)
    {
      return deleteModel(parent_id);
    }
  }
  else if (item->getType() == display_utils::ITEM_GRID_LINE)
  {
    //删除网格

    int parent_id = item->getParentID();

    if (parent_id > 0)
    {
      return deleteGrid(parent_id);
    }
  }
  if (operator_ && operator_->isPartofOperator(item))
  {
    //3D操作器
    return RP3D_OBJECT_NOT_FOUND;
  }
  else if (item->getType() == display_utils::ITEM_HORIZON_GRID_LINE ||
    item->getType() == display_utils::ITEM_COOR_LINE_WORLD ||
    item->getType() == display_utils::ITEM_COOR_LINE_CORNER)
  {
    return RP3D_OBJECT_NOT_FOUND;
  }
  else
  {
    std::vector<GraphicItemBase*>::iterator iter = item_vec_.begin();
    std::vector<int> bind_id_vec;

    for (; iter != item_vec_.end(); iter++)
    {
      //解除父子关系
      if ((*iter)->getParentID() == id && (*iter)->getType() != display_utils::ITEM_COOR_LINE_CUSTOM
        && (*iter)->getType() != display_utils::ITEM_COOR_SPHERE_CUSTOM)
      {
        (*iter)->setParentID(-1);
      }

      if ((*iter)->getId() == id && (*iter)->getType() != display_utils::ITEM_COOR_LINE_CUSTOM
        && (*iter)->getType() != display_utils::ITEM_COOR_SPHERE_CUSTOM)
      {
        for (auto temp : (*iter)->getBindItemIds())
        {
          bind_id_vec.push_back(temp);
        }

        bind_id_vec.push_back(id);
      }
    }

    //将绑定关系的物体也删除，绑定后作为一个整体存在
    for (int i = 0; i < bind_id_vec.size(); i++)
    {

      for (iter = item_vec_.begin(); iter != item_vec_.end();)
      {

        if ((*iter)->getId() == bind_id_vec[i])
        {
          auto item = *iter;
          iter = item_vec_.erase(iter);

          if (item)
          {
            delete (item);
          }
        }
        else
        {
          iter++;
        }
      }
      //删除自定义坐标系/吸附点
      deleteCustomCoordinate(bind_id_vec[i]);
    }

    return RP3D_NO_ERROR;
  }

  return RP3D_OBJECT_NOT_FOUND;
}

int PainterScene::deleteObjs(std::vector<int> ids)
{

  for (int i = 0; i < ids.size(); i++)
  {
    if (deleteCustomCoordinate(ids[i]) == RP3D_NO_ERROR)
    {
      continue;
    }

    if (deleteMeasureTool(ids[i]) == RP3D_NO_ERROR)
    {
      continue;
    }

    if (deleteGrid(ids[i]) == RP3D_NO_ERROR)
    {
      continue;
    }

    for (auto item_iter = item_vec_.begin(); item_iter != item_vec_.end();)
    {
      auto item = *item_iter;
      if (item->getId() == ids[i])
      {
        item_iter = item_vec_.erase(item_iter);
        delete item;
        item = nullptr;
      }
      else
      {
        item_iter++;
      }
    }
  }
  return 0;
}

int PainterScene::deleteModel(int model_id)
{
  std::vector<GraphicModel*>::iterator model_iter = model_vec_.begin();

  for (; model_iter != model_vec_.end(); model_iter++)
  {
    if ((*model_iter)->getId() == model_id)
    {
      //删除model子item
      std::vector<GraphicItemBase*>::iterator item_iter = item_vec_.begin();

      for (; item_iter != item_vec_.end();)
      {
        if ((*item_iter)->getParentID() == model_id)
        {
          GraphicItemBase* line = *item_iter;
          item_iter = item_vec_.erase(item_iter);
          //在urdfModel类的析构函数中进行释放
        }
        else
        {
          item_iter++;
        }

      }

      GraphicModel* md = *model_iter;
      model_vec_.erase(model_iter);

      if (md)
      {
        delete md;
      }

      return RP3D_NO_ERROR;
    }
  }

  return RP3D_OBJECT_NOT_FOUND;
}

int PainterScene::deleteGrid(int grid_id)
{
  std::vector<GraphicGrid*>::iterator grid_iter = grid_vec_.begin();

  for (; grid_iter != grid_vec_.end(); grid_iter++)
  {
    if ((*grid_iter)->getId() == grid_id)
    {
      //删除model子item
      std::vector<GraphicItemBase*>::iterator item_iter = item_vec_.begin();

      for (; item_iter != item_vec_.end();)
      {
        if ((*item_iter)->getParentID() == grid_id)
        {
          GraphicItemBase* line = *item_iter;
          item_iter = item_vec_.erase(item_iter);
          //在urdfModel类的析构函数中进行释放
        }
        else
        {
          item_iter++;
        }

      }

      GraphicGrid* md = *grid_iter;
      grid_vec_.erase(grid_iter);

      if (md)
      {
        delete md;
      }

      return RP3D_NO_ERROR;
    }
  }

  return RP3D_OBJECT_NOT_FOUND;
}

int PainterScene::deleteAll()
{
  for (int i = 0; i < model_vec_.size(); i++)
  {
    deleteModel(model_vec_[i]->getId());
  }

  model_vec_.clear();

  for (int i = 0; i < grid_vec_.size(); i++)
  {
    if (grid_vec_[i]->getGridType() == display_utils::GRID_ORDINARY)
    {
      deleteGrid(grid_vec_[i]->getId());
    }
  }
  grid_vec_.clear();

  for (int i = 0; i < coor_vec_.size(); i++)
  {
    if (coor_vec_[i])
    {
      deleteCustomCoordinate(coor_vec_[i]->getId());
    }
  }
  coor_vec_.clear();

  for (auto item_iter = item_vec_.begin(); item_iter != item_vec_.end();)
  {
    auto item = *item_iter;

    if (operator_ && operator_->isPartofOperator(item))
    {
      item_iter++;
      //3D操作器
    }
    else if (item->getType() == display_utils::ITEM_HORIZON_GRID_LINE ||
      item->getType() == display_utils::ITEM_COOR_LINE_WORLD ||
      item->getType() == display_utils::ITEM_COOR_LINE_CORNER ||
      item->getType() == display_utils::ITEM_COORDINATE_TEXT
      )
    {
      //地平面上的网格线及坐标系轴
      item_iter++;
    }
    else if (adsord_line_ && item->getParentID() == adsord_line_->getId())
    {
      item_iter++;
    }
    else if (follow_cursor_Coor_ && item->getParentID() == follow_cursor_Coor_->getId())
    {
      item_iter++;
    }
    else
    {
#if 0

      //测试灯光时候使用
      if (item->getId() == light_id_)
      {
        item_iter++;
      }
      else
      {
        item_iter = item_vec_.erase(item_iter);
        delete item;
        item = nullptr;
    }

#endif
      item_iter = item_vec_.erase(item_iter);
      delete item;
      item = nullptr;

  }

}

  return 0;
}

int PainterScene::deleteCustomCoordinate(int coor_id)
{
  std::vector<GraphicLocalCoor*>::iterator iter = coor_vec_.begin();

  for (; iter != coor_vec_.end();)
  {
    if ((*iter)->getId() == coor_id)
    {
      //删除子item
      std::vector<GraphicItemBase*>::iterator item_iter = item_vec_.begin();

      for (; item_iter != item_vec_.end();)
      {
        if ((*item_iter)->getParentID() == coor_id)
        {
          if ((*item_iter)->getType() == display_utils::ITEM_COOR_LINE_CUSTOM ||
            (*item_iter)->getType() == display_utils::ITEM_COOR_SPHERE_CUSTOM)
          {
            item_iter = item_vec_.erase(item_iter);
          }
          else
          {
            (*item_iter)->setParentID(-1);
            item_iter++;
          }
        }
        else
        {
          item_iter++;
        }
      }

      (*iter)->clear();

      coor_vec_.erase(iter);

      return 0;
    }
    else
    {
      iter++;
    }
  }

  return -1;
}

int PainterScene::deleteMeasureTool(int measure_id)
{
  std::vector<MeasureTool*>::iterator iter = measure_tools_.begin();
  for (; iter != measure_tools_.end();)
  {
    if ((*iter)->getId() == measure_id)
    {
      //删除子item
      std::vector<GraphicItemBase*>::iterator item_iter = item_vec_.begin();

      for (; item_iter != item_vec_.end();)
      {
        if ((*item_iter)->getParentID() == measure_id)
        {
          if ((*item_iter)->getType() == display_utils::ITEM_MEASURE_LENGTH_COMPONENT_LINE ||
            (*item_iter)->getType() == display_utils::ITEM_MEASURE_LENGTH_COMPONENT_SPHERE ||
            (*item_iter)->getType() == display_utils::ITEM_MEASURE_LENGTH_COMPONENT_TEXT ||
            (*item_iter)->getType() == display_utils::ITEM_MEASURE_ANGLE_COMPONENT_TEXT ||
            (*item_iter)->getType() == display_utils::ITEM_MEASURE_ANGLE_COMPONENT_LINE ||
            (*item_iter)->getType() == display_utils::ITEM_MEASURE_ANGLE_COMPONENT_SPHERE
            )
          {
            item_iter = item_vec_.erase(item_iter);
          }
          else
          {
            (*item_iter)->setParentID(-1);
            item_iter++;
          }
        }
        else
        {
          item_iter++;
        }
      }

      measure_tools_.erase(iter);

      return 0;
    }
    else
    {
      iter++;
    }
  }

  return -1;
}

int PainterScene::getCurrentItemId()
{
  if (current_item_)
  {
    //如果是网格中的线
    if (current_item_->getType() == display_utils::ITEM_GRID_LINE)
    {
      return current_item_->getParentID();
    }
    else if (operator_ && operator_->isPartofOperator(current_item_->getId()))
    {
      return RP3D_OBJECT_NOT_FOUND;
    }
    else
    {
      return current_item_->getId();
    }

  }

  return RP3D_OBJECT_NOT_FOUND;
}

int PainterScene::getItemPosition(OBJ_ID id, float pos[3])
{
  if (auto obj = searchAllGraphicObject(id))
  {
    glm::vec3 position = { 0.0f, 0.0f, 0.0f };
    position = obj->getItemPosition();
    pos[0] = position.x;
    pos[1] = position.y;
    pos[2] = position.z;
    return RP3D_NO_ERROR;
  }

  return RP3D_OBJECT_NOT_FOUND;
}

int PainterScene::getItemVisibility(OBJ_ID id)
{
  auto item = searchItemById(id);

  if (item)
  {
    return int(item->getVisible());
  }

  //TODO:网格平面

  auto grid = searchGridById(id);

  if (grid)
  {
    return grid->getVisible();
  }

  //TODO:机械臂模型
  auto robot_model = searchModelById(id);

  if (robot_model)
  {
    return robot_model->getVisible();
  }

  return RP3D_OBJECT_NOT_FOUND;
}

int PainterScene::setSelected(OBJ_ID id, bool selected)
{
  //模型
  auto robot_model = searchModelById(id);

  if (robot_model)
  {
    robot_model->setIsSelected(selected);
    robot_model->setHighLightState(selected);
    return RP3D_NO_ERROR;
  }

  //平面网格
  auto grid = searchGridById(id);

  if (grid)
  {
    grid->setIsSelected(selected);
    grid->setHighLightState(selected);
    return RP3D_NO_ERROR;
  }

  //普通item
  auto item = searchItemById(id);

  if (item)
  {
    item->setIsSelected(selected);
    item->setHighLightState(selected);
    current_item_ = item;
    auto base_item = searchItemById(item->getBaseID());
    operator_->setFollowedItemId(base_item->getId());
    update3DOperatorPosition(base_item->getItemPosition());
    return RP3D_NO_ERROR;
  }

  return RP3D_OBJECT_NOT_FOUND;
}

int PainterScene::getSelected(OBJ_ID id, int* selected)
{
  //模型
  auto robot_model = searchModelById(id);

  if (robot_model)
  {
    *selected = robot_model->getIsSelected();
    return RP3D_NO_ERROR;
  }

  //平面网格
  auto grid = searchGridById(id);

  if (grid)
  {
    *selected = grid->getIsSelected();
    return RP3D_NO_ERROR;
  }

  //普通item
  auto item = searchItemById(id);

  if (item)
  {
    *selected = item->getIsSelected();
    return RP3D_NO_ERROR;
  }

  return RP3D_OBJECT_NOT_FOUND;
}

void PainterScene::clearSelected()
{
  for (int i = 0; i < item_vec_.size(); i++)
  {
    if (!item_vec_[i])
    {
      continue;
    }

    item_vec_[i]->setIsSelected(false);
    item_vec_[i]->setHighLightState(false);
  }
}

void PainterScene::setView(display_utils::ViewType type)
{
  view_type_ = type;

  if (coordinate_)
  {
    coordinate_->setAxisVisible(type);
  }

  switch (type)
  {
  case display_utils::VIEW_LEFT:
    //leftView();
    //displayGridByType(display_utils::GRID_LEFT_RIGHT);
    break;

  case display_utils::VIEW_RIGHT:
    painter_viewer_->rightView();
    displayGridByType(display_utils::GRID_LEFT_RIGHT);
    break;

  case display_utils::VIEW_TOP:
    painter_viewer_->topView();
    displayGridByType(display_utils::GRID_TOP_BOTTOM);
    break;

  case display_utils::VIEW_FRONT:
    painter_viewer_->frontView();
    displayGridByType(display_utils::GRID_FRONT_BACK);
    break;

  case display_utils::VIEW_BOTTOM:
    //bottomView();
    //displayGridByType(display_utils::GRID_TOP_BOTTOM);
    break;

  case display_utils::VIEW_BACK:
    //backView();
    //displayGridByType(display_utils::GRID_FRONT_BACK);
    break;

  case display_utils::VIEW_PERSPECTIVE:
    painter_viewer_->perspectiveView();
    displayGridByType(display_utils::GRID_TOP_BOTTOM);
    break;

  default:
    break;
  }
}

std::set<int>& PainterScene::getSelectObjects()
{
  selected_id_vec_.clear();

  for (int i = 0; i < item_vec_.size(); i++)
  {
    //排除3D操作器
    if (operator_ && operator_->isPartofOperator(item_vec_[i]))
    {
      continue;
    }
    else if (item_vec_[i]->getParentID() > 0 && item_vec_[i]->getIsSelected())
    {
      selected_id_vec_.insert(item_vec_[i]->getParentID());
    }
    else
    {
      if (item_vec_[i]->getIsSelected())
      {
        selected_id_vec_.insert(item_vec_[i]->getId());
      }
    }
  }

  return selected_id_vec_;
}

int PainterScene::getSelectedObjectsNum()
{
  getSelectObjects();
  return selected_id_vec_.size();
}

glm::vec3 PainterScene::calcuateFrameSelectCenter()
{
  getSelectObjects();
  if (selected_id_vec_.size() == 0)return glm::vec3(0, 0, 0);
  std::vector<glm::vec3> position_vec;
  for (auto iter = selected_id_vec_.begin(); iter != selected_id_vec_.end(); iter++)
  {
    glm::vec3 position = searchAllGraphicObject(*iter)->getItemPosition();
    position_vec.push_back(position);
  }
  glm::vec3 result = { 0,0,0 };
  for (int i = 0; i < position_vec.size(); i++)
  {
    result.x += position_vec[i].x;
    result.y += position_vec[i].y;
    result.z += position_vec[i].z;
  }

  result.x /= position_vec.size();
  result.y /= position_vec.size();
  result.z /= position_vec.size();

  std::cout << "center is :" << result.x << " " << result.y << " " << result.z << std::endl;
  return result;
}

int PainterScene::getObjectPoints(int id, std::vector<Rp3dVec3f>& points)
{
  if (auto item = searchItemById(id))
  {
    std::vector<float> point_values;
    item->getCurrentFloatVetices(point_values);

    for (int i = 0; i < point_values.size(); i += 3)
    {
      Rp3dVec3f point{ point_values[0 + i], point_values[1 + i], point_values[2 + i] };
      points.push_back(point);
    }

    return RP3D_NO_ERROR;
  }
  else
  {
    std::cout << "Can not find item according to id!" << std::endl;
    return RP3D_FAILED;
  }
}

void PainterScene::setViewType(unsigned int type)
{
  if (type > 4 || type < 0)
  {
    type = display_utils::VIEW_PERSPECTIVE;
  }
  switch (type)
  {
  case display_utils::VIEW_TOP:
    index_view_ = V_T_;
    break;
  case display_utils::VIEW_FRONT:
    index_view_ = V_F_;
    break;
  case display_utils::VIEW_RIGHT:
    index_view_ = V_R_;
    break;
  case display_utils::VIEW_PERSPECTIVE:
    index_view_ = V_P_;
    break;
  case display_utils::VIEW_FOUR:
    index_view_ = V_FOUR_;
    break;
  }
  setView((display_utils::ViewType)type);

  for (int i = 0; i < measure_tools_.size(); i++)
  {
    measure_tools_[i]->setCurrentViewType(index_view_);
  }
  updateMeasureToolText();
}

void PainterScene::setPerspectiveMode(int mode)
{
}

void PainterScene::mouseLeftButtonReleased()
{
  double current_x, current_y;
  glfwGetCursorPos(window_ptr_, &current_x, &current_y);

  // 坐标映射
  if (index_view_ == V_FOUR_)
  {
    geometry_math_.coordinateMapping(current_x, current_y, scr_width_, scr_height_,
      painter_viewer_->current_active_view_);
  }

  if ((current_x != x_hit_ || current_y != y_hit_) && !is_picked_model_
    && (!is_measure_tool_enable_))
  {
    frameSelect();
  }
  else
  {
    //pointSelect();
  }

  if (operator_)
  {
    operator_->reset();
  }
}

//框选功能
void PainterScene::drawFrameSelectRectangle()
{

  double current_screen_x, current_screen_y;
  glfwGetCursorPos(window_ptr_, &current_screen_x, &current_screen_y);

  // 映射
  if (index_view_ == V_FOUR_)
  {
    geometry_math_.coordinateMapping(current_screen_x, current_screen_y, scr_width_, scr_height_,
      painter_viewer_->current_active_view_);
  }

  glm::vec4 start_pos, end_pos;

  generateMinusOneToOnePos(x_hit_, y_hit_, start_pos);
  generateMinusOneToOnePos(current_screen_x, current_screen_y, end_pos);

  Shader* shader = nullptr;
  std::map<display_utils::ItemType, Shader*>::iterator iter = shader_map_.find(display_utils::ITEM_FRAME_SELECT_RECT);
  if (iter != shader_map_.end())
  {
    shader = iter->second;
  }
  else
  {
    return;
  }
  if (!shader)
  {
    std::cout << "shader is nullptr " << std::endl;
    return;
  }

  FrameSelectRectangle frame_select(
    glm::vec4(1.0f, 0.0f, 0.0f, 1.0f));
  frame_select.useShader(shader);
  frame_select.setRectangle(start_pos, end_pos);
  frame_select.initVAOVBO();
  frame_select.drawCall();
}

void PainterScene::generateMinusOneToOnePos(double screen_x, double screen_y, glm::vec4& point_cout)
{
  float x_percent = (screen_x + 0.5f) / scr_width_ * 2.0f - 1;  // range is -1 to +1
  float y_percent = (screen_y + 0.5f) / scr_height_ * 2.0f - 1;  // range is -1 to +1
  y_percent = -y_percent;
  float z_percent = 1.0f;

  point_cout.x = x_percent;
  point_cout.y = y_percent;
  point_cout.z = z_percent;
}

void PainterScene::frameSelect()
{
  double current_x_pos, current_y_pos;

  glfwGetCursorPos(window_ptr_, &current_x_pos, &current_y_pos);

  // 坐标映射
  if (index_view_ == V_FOUR_)
  {
    geometry_math_.coordinateMapping(current_x_pos, current_y_pos, scr_width_, scr_height_,
      painter_viewer_->current_active_view_);
  }

  bool pick_flag = false;

  float x_min;
  float x_max;
  float y_min;
  float y_max;

  if (x_hit_ < current_x_pos)
  {
    x_min = x_hit_;
    x_max = current_x_pos;
  }
  else
  {
    x_min = current_x_pos;
    x_max = x_hit_;
  }

  if (y_hit_ < current_y_pos)
  {
    y_min = y_hit_;
    y_max = current_y_pos;
  }
  else
  {
    y_min = current_y_pos;
    y_max = y_hit_;
  }

  if (!offScreenRender())
  {
    return;
  }

  std::set<int> not_selected_id_set;

  if (x_hit_ < current_x_pos)
  {
    //左选
    //下边
    readObjectId(x_min, scr_height_ - y_max - 1, x_max - x_min, 1, not_selected_id_set);
    //左边
    readObjectId(x_min, scr_height_ - y_max - 1, 1, y_max - y_min, not_selected_id_set);
    //右边
    readObjectId(x_max, scr_height_ - y_max - 1, 1, y_max - y_min, not_selected_id_set);
    //下边
    readObjectId(x_min, scr_height_ - y_min - 1, x_max - x_min, 1, not_selected_id_set);
  }

  for (auto id : not_selected_id_set)
  {
    if (auto item = searchItemById(id))
    {
      if (item->getParentID() > 0)
      {
        not_selected_id_set.insert(item->getParentID());
      }
    }
  }

  //全部
  std::set<int> id_set;
  readObjectId(x_min, scr_height_ - y_max - 1, x_max - x_min, y_max - y_min, id_set);

  //框选回调函数
  std::set<int> id_set_call_back;

  bool has_zero_other = false;
  for (auto id : id_set)
  {
    if (id > 0)
    {

      //普通item
      if (auto item = searchItemById(id))
      {
        int parent_id = item->getParentID();
        GraphicObject* parent_item = nullptr;

        //不能选的item判断
        if (item->getType() == display_utils::ItemType::ITEM_COOR_LINE_WORLD
          || item->getType() == display_utils::ItemType::ITEM_COOR_LINE_CUSTOM
          || item->getType() == display_utils::ItemType::ITEM_COOR_LINE_CORNER
          || item->getType() == display_utils::ItemType::ITEM_HORIZON_GRID_LINE
          || not_selected_id_set.find(id) != not_selected_id_set.end())
        {
          continue;
        }

        if (parent_id > 0 && item->getType() == display_utils::ItemType::ITEM_LINK_STL
          && item->getType() == display_utils::ItemType::ITEM_GRID)
        {
          parent_item = searchAllGraphicObject(parent_id);

          if (parent_item && not_selected_id_set.find(item->getParentID()) == not_selected_id_set.end())
          {
            is_picked_model_ = true;
            has_zero_other = true;
            parent_item->setHighLightState(true);
            parent_item->setIsSelected(true);
            id_set_call_back.insert(parent_id);
          }
        }
        else
        {
          is_picked_model_ = true;
          has_zero_other = true;
          item->setHighLightState(true);
          item->setIsSelected(true);
          id_set_call_back.insert(id);
        }

      }
    }
  }
  if (frame_select_callback_)
  {
    multi_select_callback_exc(id_set_call_back);
  }

  if (!has_zero_other)
  {
    is_picked_model_ = false;

    for (int i = 0; i < item_vec_.size(); i++)
    {
      item_vec_[i]->setHighLightState(false);
      item_vec_[i]->setIsSelected(false);
    }
  }
}

void PainterScene::pointSelect()
{
 
  //second approach: frame buffer

  is_picked_model_ = false;
  current_item_ = nullptr;
  clearSelected();

  if (!offScreenRender())
  {
    return;
  }

  int side_length = 1;
  auto vec = picking_texture_.readRectanglePixels(x_hit_, scr_height_ - y_hit_,
    side_length,
    side_length);

  if (vec.size() < 1)return;

  int id = 0;

  auto color = vec[0];

  if (color.red > 0 || color.green > 0 || color.blue > 0)
  {
    id = color.blue * 255 * 256 * 256 + color.green * 255 * 256 + color.red * 255;
  }

  if (id == 0)
  {
    //让点击的点是当前的正方形的中心点, 用矩形区域是为了能轻易点选线之类的
    int side_length = 10;
    auto vec = picking_texture_.readRectanglePixels(x_hit_ - 5, scr_height_ - y_hit_ - 5,
      side_length,
      side_length);

    for (int m = 0; m < vec.size(); m++)
    {
      auto color = vec[m];

      if (color.red > 0 || color.green > 0 || color.blue > 0)
      {
        id = color.blue * 255 * 256 * 256 + color.green * 255 * 256 + color.red * 255;
        break;
      }
    }
  }
  if (id > 0)
  {

    GraphicItemBase* item = searchItemById(id);
    if (item->getType() == display_utils::ItemType::ITEM_COOR_LINE_CUSTOM ||
      item->getType() == display_utils::ItemType::ITEM_COOR_SPHERE_CUSTOM ||
      item->getType() == display_utils::ItemType::ITEM_BOUNDING_BOX)
    {
      return;
    }
    current_item_ = item;
    if (item->getIsEnableSelected())
    {
      item->setIsSelected(true);
      item->setHighLightState(true);
      if (is_surface_capture_enabled_)
      {
        setItemBroAndChidrenTransparency(item, false, 0.5);
      }
      is_picked_model_ = true;

      int parent_id = item->getParentID();

      if (parent_id > 0)
      {
        if (auto grid_item = searchGridById(parent_id))
        {
          grid_item->setHighLightState(true);
          grid_item->setIsSelected(true);
        }
      }

      if (operator_ && !operator_->isPartofOperator(current_item_->getId()))
      {
        if (current_item_->getType() == display_utils::ITEM_LINK_STL ||
          current_item_->getType() == display_utils::ITEM_GRID_LINE  
          )
        {
          operator_->setFollowedItemId(current_item_->getParentID());
        }
        else
        {
          operator_->setFollowedItemId(current_item_->getId());
        }

        //用于操作绑定关系的组合体
        if (current_item_->getBaseID() > 0)
        {
          operator_->setFollowedItemId(current_item_->getBaseID());
        }

        //如果是网格
        if (current_item_->getType() == display_utils::ITEM_GRID_LINE)
        {
          operator_->setFollowedItemId(current_item_->getParentID());
        }

        //如果是测量尺
        if (current_item_->getType() == display_utils::ITEM_MEASURE_LENGTH_COMPONENT_LINE ||
          current_item_->getType() == display_utils::ITEM_MEASURE_LENGTH_COMPONENT_SPHERE ||
          current_item_->getType() == display_utils::ITEM_MEASURE_ANGLE_COMPONENT_LINE ||
          current_item_->getType() == display_utils::ITEM_MEASURE_ANGLE_COMPONENT_SPHERE 
          )
        {
          operator_->setFollowedItemId(current_item_->getParentID());
        }
      }
    }

    //执行点选回调
    if (operator_ && current_item_ && !operator_->isPartofOperator(current_item_->getId()))
    {
      point_select_callback_exc();
    }
  }
  else
  {
    selectNoneToResetStatue();
  }

  if (!operator_ || operator_->isPartofOperator(current_item_)) return;
  combined_ids_.clear();
  combined_objs_.clear();
  GraphicObject* folloed_obj = searchAllGraphicObject(operator_->getFollowedItemId());
  getCombinedIds(folloed_obj, combined_ids_);

  for (int i = 0; i < combined_ids_.size(); i++)
  {
    auto obj = searchAllGraphicObject(combined_ids_[i]);
    combined_objs_.push_back(obj);
  }

  for (auto obj : combined_objs_)
  {
    obj->computeScaleMatrix(obj->getModelMatrix());
  }

}

int PainterScene::multiSelect()
{
  clearSelected();
  if (!offScreenRender())
  {
    return -1;
  }

  int side_length = 1;
  auto vec = picking_texture_.readRectanglePixels(x_hit_, scr_height_ - y_hit_,
    side_length,
    side_length);

  if (vec.size() < 1)return -1;

  int id = -1;

  auto color = vec[0];

  if (color.red > 0 || color.green > 0 || color.blue > 0)
  {
    id = color.blue * 255 * 256 * 256 + color.green * 255 * 256 + color.red * 255;
  }

  if (id == -1)
  {
    //让点击的点是当前的正方形的中心点, 用矩形区域是为了能轻易点选线之类的
    int side_length = 10;
    auto vec = picking_texture_.readRectanglePixels(x_hit_ - 5, scr_height_ - y_hit_ - 5,
      side_length,
      side_length);

    for (int m = 0; m < vec.size(); m++)
    {
      auto color = vec[m];

      if (color.red > 0 || color.green > 0 || color.blue > 0)
      {
        id = color.blue * 255 * 256 * 256 + color.green * 255 * 256 + color.red * 255;
        is_picked_model_ = true;
        break;
      }
    }
  }
  if (id == -1) return id;
  multi_select_set_.insert(id);
  return id;
}

bool PainterScene::selectTriangleoffScreenRender()
{
  picking_triangle_.EnableWriting();
  glEnable(GL_DEPTH_TEST);
  glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  std::string vs_path = "D:/BaiduNetdiskDownload/plugin3d/shaders/pickingTriangles.vs";
  std::string fs_path = "D:/BaiduNetdiskDownload/plugin3d/shaders/pickingTriangles.fs";

  Shader picking_tiangle_shader(vs_path.c_str(), fs_path.c_str());

  picking_tiangle_shader.use();

  glm::vec3 camera_point = painter_viewer_->camera_.Position;
  float aspect = ((float)scr_width_ / (float)scr_height_);

  switch (painter_viewer_->current_active_view_)
  {
  case display_utils::VIEW_TOP:
    camera_point = painter_viewer_->camera_top_.Position;
    break;

  case display_utils::VIEW_FRONT:
    camera_point = painter_viewer_->camera_front_.Position;
    break;

  case display_utils::VIEW_RIGHT:
    camera_point = painter_viewer_->camera_right_.Position;
    break;

  case 3:
    break;

  default:
    break;
  }

  updateViewAndProjectionParameter();
  std::vector<GraphicItemBase*> operator_vec;
  std::vector<GraphicItemBase*> measure_vec;

  for (decltype(item_vec_.size()) i = 0; i < item_vec_.size(); i++)
  {
    if (item_vec_[i]->getType() == display_utils::ITEM_TEXT ||
      item_vec_[i]->getType() == display_utils::ITEM_COORDINATE_TEXT ||
      item_vec_[i]->getType() == display_utils::ITEM_3DOPERATOR_TEXT ||
      item_vec_[i]->getType() == display_utils::ITEM_MEASURE_LENGTH_COMPONENT_TEXT ||
      item_vec_[i]->getType() == display_utils::ITEM_MEASURE_ANGLE_COMPONENT_TEXT ||
      item_vec_[i]->getType() == display_utils::ITEM_COOR_LINE_WORLD ||
      item_vec_[i]->getType() == display_utils::ITEM_HORIZON_GRID_LINE)
    {
      continue;
    }
    if (item_vec_[i] == horizon_plane_) continue;
    if (item_vec_[i]->getType() == display_utils::ITEM_MEASURE_LENGTH_COMPONENT_LINE ||
      item_vec_[i]->getType() == display_utils::ITEM_MEASURE_LENGTH_COMPONENT_SPHERE ||
      item_vec_[i]->getType() == display_utils::ITEM_MEASURE_ANGLE_COMPONENT_SPHERE
      )
    {
      if (item_vec_[i]->getVisible())
      {
        measure_vec.push_back(item_vec_[i]);
      }
      continue;
    }

    if (operator_ && operator_->isPartofOperator(item_vec_[i]))
    {
      if (item_vec_[i]->getVisible())
      {
        operator_vec.push_back(item_vec_[i]);
      }
      continue;
    }

    if (!item_vec_[i]->getIsSelectable()) continue;

    renderForPickingTriangle(item_vec_[i], picking_tiangle_shader, camera_point);
  }


  picking_triangle_.DisableWriting();
  return true;
}

void PainterScene::renderForPickingTriangle(GraphicItemBase* item, const Shader& picking_shader, const glm::vec3& camera_point)
{
  glm::mat4 matrix_view = glm::rotate(glm::mat4(1.0f), glm::radians(-90.0f), glm::vec3(1.0f, 0.0f,
    0.0f));
  matrix_view = view_ * matrix_view;
  picking_shader.setInt("gObjectIndex", item->getId());
  picking_shader.setInt("gDrawIndex", 0);
  picking_shader.setVec3("viewPos", camera_point);
  picking_shader.setMat4("model", item->getModelMatrix());
  picking_shader.setMat4("view", matrix_view);
  picking_shader.setMat4("projection", projection_);
  item->setIsFrameBufferRender(true);
  item->drawCall();
  item->setIsFrameBufferRender(false);
}

void PainterScene::pointSelectTriangle()
{
  if (!selectTriangleoffScreenRender())
  {
    return;
  }

  PickingTriangle::PixelInfo pixInfo = picking_triangle_.ReadPixel(x_hit_, scr_height_ - y_hit_);

  std::cout << "obj id is :" << pixInfo.ObjectId << " " << pixInfo.PrimId << std::endl;

  auto item = searchItemById(pixInfo.ObjectId);

  if (item)
  {
    std::vector<float> float_points = item->getFloatPoints();
    std::vector<glm::vec3> points;
    for (int i = 0; i < float_points.size();)
    {
      glm::vec3 p = {float_points[0+i],float_points[1+i],float_points[2+i]};
      i += 3;
      points.push_back(p);
    }

    for (int i = 0; i < points.size(); i++)
    {
      std::cout <<i<< " p1 " << points[i].x << " " << points[i].y << " " << points[i].z << std::endl;
    }
    glm::vec3 p11 = points[pixInfo.PrimId*3];
    glm::vec3 p22 = points[pixInfo.PrimId*3+1];
    glm::vec3 p33 = points[pixInfo.PrimId*3+2];

    //std::cout << "p1 " << p11.x << " " << p11.y << " " << p11.z << std::endl;
    //std::cout << "p2 " << p22.x << " " << p22.y << " " << p22.z << std::endl;
    //std::cout << "p3 " << p33.x << " " << p33.y << " " << p33.z << std::endl;

    float p1[3] = {p11.x,p11.y,p11.z};
    float p2[3] = {p22.x,p22.y,p22.z};
    float p3[3] = {p33.x,p33.y,p33.z};
    float color[4] = {1.0,0.0,0.0,1.0};
    addTriangleThread(p1, p2, p3, color);

  }
}

int PainterScene::pickByPos(int screen_x, int screen_y)
{
  if (screen_x < 0 || screen_y < 0 || screen_x > scr_width_ || screen_y > scr_height_)
  {
    std::cout << "the inputed value is out of valid range" << std::endl;
    return -1;
  }

  if (!offScreenRender(combined_ids_))
  {
    std::cout << "offScreenRender pickByPos id " << -1 << std::endl;
    return -1;
  }

  //让点击的点是当前的正方形的中心点, 用矩形区域是为了能轻易点选线之类的
  auto vec = picking_texture_.readRectanglePixels(screen_x, scr_height_ - screen_y, 1,
    1);

  int id = -1;
  int x = 0;
  int y = 0;

  auto color = vec[0];

  if (color.red > 0 || color.green > 0 || color.blue > 0)
  {
    id = color.blue * 255 * 256 * 256 + color.green * 255 * 256 + color.red * 255;
  }

  if (x != 10 || y != 10)
  {
    if (id > 0)
    {
      return id;
    }
  }

  return id;
}

void PainterScene::setCoorLineAndGridLineVisible(bool visible)
{
  if (!horizon_grid_visibility_)
  {
    return;
  }

  for (int i = 0; i < grid_coor_line_vec_.size(); i++)
  {
    if (grid_coor_line_vec_[i])
    {
      grid_coor_line_vec_[i]->setVisible(visible);
    }
  }

  if (visible)
  {
    switch (view_type_)
    {
    case display_utils::VIEW_LEFT:
    case display_utils::VIEW_RIGHT:
      displayGridByType(display_utils::GRID_LEFT_RIGHT);
      break;

    case display_utils::VIEW_TOP:
    case display_utils::VIEW_BOTTOM:
      displayGridByType(display_utils::GRID_TOP_BOTTOM);
      break;

    case display_utils::VIEW_FRONT:
    case display_utils::VIEW_BACK:
      displayGridByType(display_utils::GRID_FRONT_BACK);
      break;

    case display_utils::VIEW_PERSPECTIVE:
      displayGridByType(display_utils::GRID_TOP_BOTTOM);
      break;

    default:
      break;
    }
  }
  else
  {
    for (int i = 0; i < grid_vec_.size(); i++)
    {
      if (grid_vec_[i]->getGridType() == display_utils::GRID_ORDINARY)
      {
        continue;
      }

      grid_vec_[i]->setVisible(false);
    }
  }

}

bool PainterScene::offScreenRender(const std::vector<int>& filter_ids)
{
  picking_texture_.enableWriting();
  glEnable(GL_DEPTH_TEST);
  glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  std::string vs_path = shader_base_dir_ + "picking.vs";
  std::string fs_path = shader_base_dir_ + "picking.fs";

  Shader picking_shader(vs_path.c_str(), fs_path.c_str());

  picking_shader.use();

  glm::vec3 camera_point = painter_viewer_->camera_.Position;
  float aspect = ((float)scr_width_ / (float)scr_height_);

  switch (painter_viewer_->current_active_view_)
  {
  case display_utils::VIEW_TOP:
    camera_point = painter_viewer_->camera_top_.Position;
    break;

  case display_utils::VIEW_FRONT:
    camera_point = painter_viewer_->camera_front_.Position;
    break;

  case display_utils::VIEW_RIGHT:
    camera_point = painter_viewer_->camera_right_.Position;
    break;

  case 3:
    break;

  default:
    break;
  }

  updateViewAndProjectionParameter();
  std::vector<GraphicItemBase*> operator_vec;
  std::vector<GraphicItemBase*> measure_vec;

  for (decltype(item_vec_.size()) i = 0; i < item_vec_.size(); i++)
  {
    if (item_vec_[i]->getType() == display_utils::ITEM_TEXT ||
      item_vec_[i]->getType() == display_utils::ITEM_COORDINATE_TEXT ||
      item_vec_[i]->getType() == display_utils::ITEM_3DOPERATOR_TEXT ||
      item_vec_[i]->getType() == display_utils::ITEM_MEASURE_LENGTH_COMPONENT_TEXT ||
      item_vec_[i]->getType() == display_utils::ITEM_MEASURE_ANGLE_COMPONENT_TEXT ||
      item_vec_[i]->getType() == display_utils::ITEM_COOR_LINE_WORLD ||
      item_vec_[i]->getType() == display_utils::ITEM_HORIZON_GRID_LINE)
    {
      continue;
    }
    if (item_vec_[i] == horizon_plane_) continue;
    if (item_vec_[i]->getType() == display_utils::ITEM_MEASURE_LENGTH_COMPONENT_LINE ||
      item_vec_[i]->getType() == display_utils::ITEM_MEASURE_LENGTH_COMPONENT_SPHERE ||
      item_vec_[i]->getType() == display_utils::ITEM_MEASURE_ANGLE_COMPONENT_SPHERE
      )
    {
      if (item_vec_[i]->getVisible())
      {
        measure_vec.push_back(item_vec_[i]);
      }
      continue;
    }

    if (operator_ && operator_->isPartofOperator(item_vec_[i]))
    {
      if (item_vec_[i]->getVisible())
      {
        operator_vec.push_back(item_vec_[i]);
      }
      continue;
    }

    auto iter = find(filter_ids.begin(), filter_ids.end(), item_vec_[i]->getId());
    if (iter != filter_ids.end())
    {
      continue;
    }

    if (!item_vec_[i]->getIsSelectable()) continue;

    renderForPicking(item_vec_[i], picking_shader, camera_point);
  }

  if (measure_vec.size() > 0)
  {
    glDepthFunc(GL_ALWAYS);
    for (int i = 0; i < measure_vec.size(); i++)
    {
      renderForPicking(measure_vec[i], picking_shader, camera_point);
    }
  }

  if (operator_ && operator_->getVisibility())
  {
    glDepthFunc(GL_ALWAYS);
    for (int i = 0; i < operator_vec.size(); i++)
    {
      renderForPicking(operator_vec[i], picking_shader, camera_point);
    }
  }

  picking_texture_.disableWriting();

  return true;
}
void PainterScene::renderForPicking(GraphicItemBase* item, const Shader& picking_shader, const glm::vec3& camera_point)
{
  glm::mat4 matrix_view = glm::rotate(glm::mat4(1.0f), glm::radians(-90.0f), glm::vec3(1.0f, 0.0f,
    0.0f));
  matrix_view = view_ * matrix_view;
  glm::vec3 color;
  idGenerateRGB(item->getId(), color);
  picking_shader.setVec3("color", color);
  picking_shader.setVec3("viewPos", camera_point);
  picking_shader.setMat4("model", item->getModelMatrix());
  picking_shader.setMat4("view", matrix_view);
  picking_shader.setMat4("projection", projection_);
  item->setIsFrameBufferRender(true);
  item->drawCall();
  item->setIsFrameBufferRender(false);
}
void PainterScene::idGenerateRGB(int id, glm::vec3& rgb_color)
{
  float r = (id & 0x000000FF) >> 0;
  float g = (id & 0x0000FF00) >> 8;
  float b = (id & 0x00FF0000) >> 16;

  r /= 255.0f;
  g /= 255.0f;
  b /= 255.0f;

  rgb_color.r = r;
  rgb_color.g = g;
  rgb_color.b = b;

}

void PainterScene::readObjectId(float x, float y, float width, float height, std::set<int>& id_set)
{
  auto vec = picking_texture_.readRectanglePixels(x, y, width, height);

  for (int x = 0; x < width; x++)
  {
    for (int y = 0; y < height; y++)
    {
      auto color = vec[y + x * height];

      if (color.red > 0 || color.green > 0 || color.blue > 0)
      {
        auto id = color.blue * 255 * 256 * 256 + color.green * 255 * 256 + color.red * 255;

        id_set.insert(id);
      }
    }
  }
}

glm::vec3 PainterScene::coordinateTransformation(bool is_need_rotate)
{

  double x_pos, y_pos;

  glfwGetCursorPos(window_ptr_, &x_pos, &y_pos);

  if (index_view_ == V_FOUR_)
  {
    geometry_math_.coordinateMapping(x_pos, y_pos, scr_width_, scr_height_, painter_viewer_->current_active_view_);
  }

  float x_percent = (2.0f * x_pos) / scr_width_ - 1.0f;
  float y_percent = 1.0f - (2.0f * y_pos) / scr_height_;
  float z_percent_two = clicked_z_buffer_ * 2.0 - 1.0; // convert to NDC
  updateViewAndProjectionParameter();
  glm::vec4 ray_clip = glm::vec4(x_percent, y_percent, z_percent_two, 1.0);

  glm::mat4 matrix_view = glm::rotate(glm::mat4(1.0f), glm::radians(-90.0f), glm::vec3(1.0f, 0.0f,
    0.0f));

  if (is_need_rotate)
  {
    matrix_view = view_ * matrix_view;
  }
  else
  {
    matrix_view = view_;
  }

  auto ray_world = glm::inverse(matrix_view) * glm::inverse(projection_) * ray_clip;

  if (ray_world.w != 0.0)
  {
    ray_world.x /= ray_world.w;
    ray_world.y /= ray_world.w;
    ray_world.z /= ray_world.w;
  }

  glm::vec3 cur_position(ray_world);
  return cur_position;
}

glm::vec3 PainterScene::coordinateTransformation(float z_value, bool is_need_rotate)
{
  double x_pos, y_pos;

  glfwGetCursorPos(window_ptr_, &x_pos, &y_pos);

  if (index_view_ == V_FOUR_)
  {
    geometry_math_.coordinateMapping(x_pos, y_pos, scr_width_, scr_height_, painter_viewer_->current_active_view_);
  }

  float x_percent = (2.0f * x_pos) / scr_width_ - 1.0f;
  float y_percent = 1.0f - (2.0f * y_pos) / scr_height_;
  float z_percent_two = z_value * 2.0 - 1.0; // convert to NDC
  updateViewAndProjectionParameter();

  glm::vec4 ray_clip = glm::vec4(x_percent, y_percent, z_percent_two, 1.0);

  glm::mat4 matrix_view = glm::rotate(glm::mat4(1.0f), glm::radians(-90.0f), glm::vec3(1.0f, 0.0f,
    0.0f));

  if (is_need_rotate)
  {
    matrix_view = view_ * matrix_view;
  }
  else
  {
    matrix_view = view_;
  }

  auto ray_world = glm::inverse(matrix_view) * glm::inverse(projection_) * ray_clip;

  if (ray_world.w != 0.0)
  {
    ray_world.x /= ray_world.w;
    ray_world.y /= ray_world.w;
    ray_world.z /= ray_world.w;
  }

  glm::vec3 cur_position(ray_world);
  return cur_position;
}


float PainterScene::getWInWorld()
{
  double x_pos, y_pos;

  glfwGetCursorPos(window_ptr_, &x_pos, &y_pos);
  float z_value = 0.0;
  glReadPixels(x_pos, scr_height_ - y_pos, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &z_value);

  float x = (2.0f * x_pos) / scr_width_ - 1.0f;
  float y = 1.0f - (2.0f * y_pos) / scr_height_;
  float z = z_value * 2.0 - 1.0; // convert to NDC
  updateViewAndProjectionParameter();
  glm::vec4 ray_clip = glm::vec4(x, y, z, 1.0);
  float w = (2.0 * near_ * far_) / (far_ + near_ - z * (far_ - near_));
  auto worldPosition = glm::inverse(view_) * glm::inverse(projection_) * w * ray_clip;
  return w;
}

void PainterScene::modelTranslation()
{

  glm::vec3 cur_position = coordinateTransformation();

  if (first_mouse_left_)
  {
    model_init_position_[0] = cur_position[0];
    model_init_position_[1] = cur_position[1];
    model_init_position_[2] = cur_position[2];
    first_mouse_left_ = false;
  }

  // 存储当前坐标，求差值
  glm::vec3 difference_position = cur_position;
  // 计算差值 位移距离
  difference_position -= model_init_position_;
  for (int i = 0; i < item_vec_.size(); i++)
  {
    if (item_vec_[i] && item_vec_[i]->getIsSelected() &&
      item_vec_[i]->getType() != display_utils::ITEM_LINK_STL &&
      item_vec_[i]->getType() != display_utils::ITEM_COOR_LINE_WORLD &&
      item_vec_[i]->getType() != display_utils::ITEM_COOR_LINE_CUSTOM &&
      item_vec_[i]->getType() != display_utils::ITEM_COOR_SPHERE_CUSTOM
      )
    {

      display_utils::DirectionType type = display_utils::DIRECTION_NONE;

      if (operator_->isPartofOperator(item_vec_[i]->getId(), type))
      {
        operator_->updateRotation(difference_position, type);
        operator_->updatePosition(difference_position, type);
        operator_->followedBy3DOperator(operator_->getFollowedItemId(), difference_position, type);
        glm::vec3 pos = getObjPositionById(operator_->getFollowedItemId());

        //更新吸附
        if (is_adsord_enabled_ && getAdsordable(operator_->getFollowedItemId()))
        {
          if (operator_->getMode() == display_utils::OPERATOR_MOVE)
          {
            updateAdsordLine(pos);
          }
        }

        if (is_left_mouse_pressed_ && operator_->getMode() == display_utils::OPERATOR_MOVE)
        {
          operator_->setDistanceText(difference_position);
        }
      }
      else
      {
        if (is_surface_capture_enabled_)
        {
          moveObject(item_vec_[i]->getId(), difference_position);
        }
      }
    }
  }

  // 存储当前坐标，当做下一次移动时的上一帧的坐标
  model_init_position_ = cur_position;
}

glm::vec3 PainterScene::getObjPositionById(int id)
{
  glm::vec3 position = { 0.0f, 0.0f, 0.0f };
  auto item = searchItemById(id);

  if (item)
  {
    int parent_id = item->getParentID();

    if (parent_id > 0)
    {
      auto grid = searchGridById(parent_id);

      if (grid)
      {
        return position = grid->getItemPosition();
      }

      auto r_model = searchModelById(parent_id);

      if (r_model)
      {
        return position = r_model->getItemPosition();
      }
    }
    else
    {
      return position = item->getItemPosition();
    }

    //
    int base_id = item->getBaseID();

    if (base_id > 0)
    {
      auto base_item = searchItemById(base_id);
      return position = base_item->getItemPosition();
    }
  }

  auto r_model = searchModelById(id);

  if (r_model)
  {
    glm::vec3 pos = r_model->getItemPosition();
    return position = r_model->getItemPosition();
  }

  auto grid = searchGridById(id);

  if (grid)
  {
    return position = grid->getItemPosition();
  }

  return position;

}

int PainterScene::setLineDotted(int id, bool dotted)
{
  for (int i = 0; i < item_vec_.size(); i++)
  {
    if (item_vec_[i] && item_vec_[i]->getId() == id)
    {
      if ((item_vec_[i]->getType() == display_utils::ITEM_LINE))//坐标系相关直线不可设置为虚线
      {
        dynamic_cast<GraphicItemLine*>(item_vec_[i])->setIsDotted(dotted);

        return RP3D_NO_ERROR;
      }
    }
  }

  return RP3D_INTERFACE_DATA_INVALID;
}

void PainterScene::caculateItemsMiddlePoint(glm::vec3& middle_point,
  GraphicItemBase* selected_item, bool is_selected_item)
{
  decltype(item_vec_[0]->getFloatVertices().size()) sum_size = 0;
  glm::vec3 sum_vec(0.0f, 0.0f, 0.0f);

  if (is_selected_item)
  {
    for (auto item : item_vec_)
    {
      if (item->getIsSelected())
      {
        //最后一个了
        selected_item = item;

        auto t = item->getType();

        auto step = item->getLayoutSize() / 4;
        glm::vec3 model_sum_vec;
        //可以区分各个类型，step不同
        auto model = item->getModelMatrix();
        //auto inverse_model = glm::inverse(model);
        geometry_math_.caculate3DCoordinateSumValue(item->getFloatVertices(), model_sum_vec, step);

        std::vector<float> middle_point
        {
          model_sum_vec[0] / (item->getFloatVertices().size() / step),
          model_sum_vec[1] / (item->getFloatVertices().size() / step),
          model_sum_vec[2] / (item->getFloatVertices().size() / step)
        };

        auto model_sum_vec4 = model * glm::vec4(middle_point[0], middle_point[1], middle_point[2], 1.0f);
        model_sum_vec = glm::vec3(model_sum_vec4);
        sum_vec += model_sum_vec;
        sum_size += 1;
      }
    }
  }
  else
  {
    for (auto item : item_vec_)
    {
      if (item->getType() != ITEM_GRID_LINE &&
        item->getType() != ITEM_HORIZON_GRID_LINE &&
        item->getType() != ITEM_LINE &&
        item->getType() != ITEM_COOR_LINE_CORNER &&
        item->getType() != ITEM_COOR_LINE_CUSTOM &&
        item->getType() != ITEM_COOR_SPHERE_CUSTOM &&
        item->getType() != ITEM_COOR_LINE_WORLD &&
        (operator_ && !operator_->isPartofOperator(item)))
      {
        auto step = item->getLayoutSize() / 4;
        glm::vec3 model_sum_vec;
        //可以区分各个类型，step不同
        auto model = item->getModelMatrix();

        geometry_math_.caculate3DCoordinateSumValue(item->getFloatVertices(), model_sum_vec, step);

        if (item->getFloatVertices().size() == 0)
        {
          continue;
        }

        std::vector<float> middle_point
        {
          model_sum_vec[0] / (item->getFloatVertices().size() / step),
          model_sum_vec[1] / (item->getFloatVertices().size() / step),
          model_sum_vec[2] / (item->getFloatVertices().size() / step)
        };

        auto model_sum_vec4 = model * glm::vec4(middle_point[0], middle_point[1], middle_point[2], 1.0f);
        model_sum_vec = glm::vec3(model_sum_vec4);
        sum_vec += model_sum_vec;
        sum_size += 1;
      }
    }
  }

  if (sum_size != 0)
  {
    middle_point.x = sum_vec[0] / (sum_size);
    middle_point.y = sum_vec[1] / (sum_size);
    middle_point.z = sum_vec[2] / (sum_size);
  }

}

//保留这个函数是为了之后可能还会加中心点
void PainterScene::changeCameraPropertyZoomPositonTarget(int zoom_type)
{
  changeZoom(zoom_type);
}

void PainterScene::leftMousePressed()
{

}

void PainterScene::adsordModel(int src_id, int target_id)
{
  std::cout << "target_coor_id is :" << target_id << std::endl;

  if (target_id == -1)
  {
    return;
  }

  if (auto coor = searchCoorById(target_id))
  {
    if (!coor->getIsCanbeAdsorded())
    {
      return;
    }
  }

  glm::mat4 target_model_matrix = glm::mat4(1.0);

  for (int i = 0; i < coor_vec_.size(); i++)
  {
    if (coor_vec_[i]->getId() == target_id)
    {
      target_model_matrix = coor_vec_[i]->getModelMatrix();
    }
  }

  for (int i = 0; i < item_vec_.size(); i++)
  {
    if (item_vec_[i]->getId() == src_id && item_vec_[i]->getIsAdsordable())
    {
      item_vec_[i]->setModelmatrix(target_model_matrix);

      setParentId(src_id, target_id);
      //兄弟 ,兄弟之间有空间上的关联关系
      for (auto id : item_vec_[i]->getBindItemIds())
      {
        for (int j = 0; j < item_vec_.size(); j++)
        {
          if (item_vec_[j]->getId() == id)
          {
            item_vec_[j]->setModelmatrix(target_model_matrix * item_vec_[j]->getToBaseTransform());

            //child
            for (int m = 0; m < item_vec_.size(); m++)
            {
              if (item_vec_[m]->getParentID() == id)
              {
                adsordModelTranform(item_vec_[m]->getId(),
                  target_model_matrix * item_vec_[m]->getToParentTransform());

              }
            }

            for (int m = 0; m < coor_vec_.size(); m++)
            {
              if (coor_vec_[m]->getParentID() == id)
              {
                adsordModelTranform(coor_vec_[m]->getId(),
                  target_model_matrix * coor_vec_[m]->getToParentTransform());
              }
            }
          }
        }
      }

      //子节点

      for (int j = 0; j < item_vec_.size(); j++)
      {
        if (item_vec_[j]->getParentID() == src_id)
        {
          adsordModelTranform(item_vec_[j]->getId(),
            target_model_matrix * item_vec_[j]->getToParentTransform());
        }
      }

      for (int j = 0; j < coor_vec_.size(); j++)
      {
        if (coor_vec_[j]->getParentID() == src_id)
        {
          adsordModelTranform(coor_vec_[j]->getId(),
            target_model_matrix * coor_vec_[j]->getToParentTransform());
        }
      }
    }
  }


  for (int i = 0; i < model_vec_.size(); i++)
  {
    if (model_vec_[i]->getId() == src_id)
    {
      glm::mat4 trans = target_model_matrix;
      dynamic_cast<GraphicUrdfModel*>(model_vec_[i])->adsordObj(trans);

    }
  }

  for (int i = 0; i < grid_vec_.size(); i++)
  {
    if (grid_vec_[i]->getId() == src_id)
    {
      glm::mat4 trans = target_model_matrix;
      dynamic_cast<GraphicGrid*>(grid_vec_[i])->adsordObj(trans);
    }
  }

}

void PainterScene::adsordModelTranform(int id, const glm::mat4& target_model_matrix)
{
  auto obj = searchAllGraphicObject(id);

  if (!obj)
  {
    return;
  }

  obj->setModelmatrix(target_model_matrix);

  //兄弟 ,兄弟之间有空间上的关联关系
  for (auto id : obj->getBindItemIds())
  {
    for (int j = 0; j < item_vec_.size(); j++)
    {
      if (item_vec_[j]->getId() == id)
      {
        item_vec_[j]->setModelmatrix(target_model_matrix * item_vec_[j]->getToBaseTransform());

        //child
        for (int m = 0; m < item_vec_.size(); m++)
        {
          if (item_vec_[m]->getParentID() == id)
          {
            adsordModelTranform(item_vec_[m]->getId(),
              target_model_matrix * item_vec_[m]->getToParentTransform());
          }
        }

        for (int m = 0; m < coor_vec_.size(); m++)
        {
          if (coor_vec_[m]->getParentID() == id)
          {
            adsordModelTranform(coor_vec_[m]->getId(),
              target_model_matrix * coor_vec_[m]->getToParentTransform());
          }
        }
      }
    }
  }

  //子节点

  for (int j = 0; j < item_vec_.size(); j++)
  {
    if (item_vec_[j]->getParentID() == id)
    {
      adsordModelTranform(item_vec_[j]->getId(),
        target_model_matrix * item_vec_[j]->getToParentTransform());
    }
  }

  for (int j = 0; j < coor_vec_.size(); j++)
  {
    if (coor_vec_[j]->getParentID() == id)
    {
      adsordModelTranform(coor_vec_[j]->getId(),
        target_model_matrix * coor_vec_[j]->getToParentTransform());
    }
  }
}

void PainterScene::combinedObjectstranform(int id, const glm::mat4& target_model_matrix)
{
  auto obj = searchAllGraphicObject(id);

  if (!obj)
  {
    return;
  }
  if (obj->getType() == display_utils::ITEM_CUSTOM_COOR)
  {
    dynamic_cast<GraphicLocalCoor*>(obj)->setModelMatrix(target_model_matrix);
  }
  else if (obj->getType() != display_utils::ITEM_COOR_LINE_CUSTOM &&
    obj->getType() != display_utils::ITEM_COOR_SPHERE_CUSTOM)
  {
    obj->setModelmatrix(target_model_matrix);
  }

  //兄弟 ,兄弟之间有空间上的关联关系
  for (auto id : obj->getBindItemIds())
  {
    for (int j = 0; j < item_vec_.size(); j++)
    {
      if (item_vec_[j]->getId() == id)
      {
        item_vec_[j]->setModelmatrix(target_model_matrix * item_vec_[j]->getToBaseTransform());

        //child
        for (int m = 0; m < item_vec_.size(); m++)
        {
          if (item_vec_[m]->getParentID() == id
            && item_vec_[m]->getType() != display_utils::ITEM_COOR_LINE_CUSTOM
            && item_vec_[m]->getType() != display_utils::ITEM_COOR_SPHERE_CUSTOM)
          {
            combinedObjectstranform(item_vec_[m]->getId(),
              target_model_matrix * item_vec_[m]->getToParentTransform());
          }
        }

        for (int m = 0; m < coor_vec_.size(); m++)
        {
          if (coor_vec_[m]->getParentID() == id)
          {
            combinedObjectstranform(coor_vec_[m]->getId(),
              target_model_matrix * coor_vec_[m]->getToParentTransform());
          }
        }
      }

    }
    //兄弟是自定义坐标系
    for (int m = 0; m < coor_vec_.size(); m++)
    {
      if (coor_vec_[m]->getId() == id)
      {
        dynamic_cast<GraphicLocalCoor*>(coor_vec_[m])->setModelMatrix(target_model_matrix * coor_vec_[m]->getToBaseTransform());

        //child
        for (int j = 0; j < item_vec_.size(); j++)
        {
          if (item_vec_[j]->getParentID() == id
            && item_vec_[j]->getType() != display_utils::ITEM_COOR_LINE_CUSTOM
            && item_vec_[j]->getType() != display_utils::ITEM_COOR_SPHERE_CUSTOM)
          {
            combinedObjectstranform(item_vec_[j]->getId(),
              target_model_matrix * item_vec_[j]->getToParentTransform());
          }
        }

        for (int j = 0; j < coor_vec_.size(); j++)
        {
          if (coor_vec_[j]->getParentID() == id)
          {
            combinedObjectstranform(coor_vec_[j]->getId(),
              target_model_matrix * coor_vec_[j]->getToParentTransform());
          }
        }
      }
    }

  }

  //子节点

  for (int j = 0; j < item_vec_.size(); j++)
  {
    if (item_vec_[j]->getParentID() == id
      && item_vec_[j]->getType() != display_utils::ITEM_COOR_LINE_CUSTOM
      && item_vec_[j]->getType() != display_utils::ITEM_COOR_SPHERE_CUSTOM)
    {
      combinedObjectstranform(item_vec_[j]->getId(),
        target_model_matrix * item_vec_[j]->getToParentTransform());
    }
  }

  for (int j = 0; j < coor_vec_.size(); j++)
  {
    if (coor_vec_[j]->getParentID() == id)
    {
      combinedObjectstranform(coor_vec_[j]->getId(),
        target_model_matrix * coor_vec_[j]->getToParentTransform());
    }
  }
}

GraphicItemBase* PainterScene::searchItemById(OBJ_ID id)
{
  for (auto it : item_vec_)
  {
    if (it->getId() == id)
    {
      return it;
    }
  }

  return NULL;
}

GraphicGrid* PainterScene::searchGridById(OBJ_ID id)
{
  for (int i = 0; i < grid_vec_.size(); i++)
  {
    if (grid_vec_[i]->getId() == id)
    {
      return grid_vec_[i];
    }
  }

  return nullptr;
}

GraphicModel* PainterScene::searchModelById(OBJ_ID id)
{
  for (int i = 0; i < model_vec_.size(); i++)
  {
    if (model_vec_[i]->getId() == id)
    {
      return model_vec_[i];
    }
  }

  return nullptr;
}

GraphicLocalCoor* PainterScene::searchCoorById(OBJ_ID id)
{
  for (auto coor : coor_vec_)
  {
    if (coor->getId() == id)
    {
      return coor;
    }
  }

  return nullptr;
}

void PainterScene::setHorizonGridVisible(bool visibility)
{
  horizon_grid_visibility_ = visibility;

  if (visibility)
  {
    switch (view_type_)
    {
    case display_utils::VIEW_LEFT:
    case display_utils::VIEW_RIGHT:
      displayGridByType(display_utils::GRID_LEFT_RIGHT);
      break;

    case display_utils::VIEW_TOP:
    case display_utils::VIEW_BOTTOM:
      displayGridByType(display_utils::GRID_TOP_BOTTOM);
      break;

    case display_utils::VIEW_FRONT:
    case display_utils::VIEW_BACK:
      displayGridByType(display_utils::GRID_FRONT_BACK);
      break;

    case display_utils::VIEW_PERSPECTIVE:
      displayGridByType(display_utils::GRID_TOP_BOTTOM);
      break;

    default:
      break;
    }
  }
  else
  {
    for (int i = 0; i < horizon_grid_vec_.size(); i++)
    {
      horizon_grid_vec_[i]->setVisible(visibility);
    }
  }

  for (int i = 0; i < grid_coor_line_vec_.size(); i++)
  {
    grid_coor_line_vec_[i]->setVisible(visibility);
  }
}

bool PainterScene::getHorizonGridVisibility()
{
  return horizon_grid_visibility_;
}

void PainterScene::enableRenderLoop(bool loopable)
{
  enable_loop_ = loopable;
}

int PainterScene::exitWindow()
{
  exit_ = true;
  return 0;
}

int PainterScene::configureMessage(std::function<int()> fun, GraphicItemBase* item)
{
  std::shared_ptr<MyMessage> fun_msg = std::make_shared<MyMessage>();
  fun_msg->fun_ = fun;
  fun_msg->item_ = item;
  g_fun_mq_.push(fun_msg);
  return 0;
}

int PainterScene::deleteObjThread(int obj_id)
{
  auto obj = searchAllGraphicObject(obj_id);
  if (!obj) return RP3D_OBJECT_NOT_FOUND;
  auto fun = [=]()
  {
    return deleteObj(obj_id);
  };
  configureMessage(fun);
  return RP3D_NO_ERROR;
}

int PainterScene::deleteObjsThread(std::vector<int> ids)
{
  auto fun = [=]()
  {
    return deleteObjs(ids);
  };
  configureMessage(fun);
  return RP3D_NO_ERROR;
}

int PainterScene::deleteObjBoundingBox(std::vector<int> obj_ids)
{
  std::vector<int> item_ids;
  for (int i = 0; i < obj_ids.size(); i++)
  {
    auto item = searchItemById(obj_ids[i]);
    int boundbox_id = graphic_creator_->getBoundingboxIdByItem(item);
    item_ids.push_back(boundbox_id);
  }

  for (int i = 0; i < item_ids.size(); i++)
  {
    graphic_creator_->removeBoundbox(item_ids[i]);
  }

  return deleteObjsThread(item_ids);
}

int PainterScene::deleteObjTag(std::vector<int> obj_ids)
{
  std::vector<int> tag_ids;
  for (int i = 0; i < obj_ids.size(); i++)
  {
    auto item = searchItemById(obj_ids[i]);
    auto tag = graphic_creator_->getTagByItem(item);
    if (!tag)continue;
    int tag_id = graphic_creator_->getTagByItem(item)->getId();
    tag_ids.push_back(tag_id);
  }

  for (int i = 0; i < tag_ids.size(); i++)
  {
    graphic_creator_->removeTag(tag_ids[i]);
  }

  return deleteObjsThread(tag_ids);
}

void PainterScene::zoomExtentsThread()
{
  auto fun = [=]()
  {
    changeZoom(0);
    return 0;
  };
  configureMessage(fun);
}

int PainterScene::addPolylineThread(
  const float* vertex_data,
  int len,
  const float* color,
  bool is_closed,
  float line_width
)
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");
  GraphicItemBase* item = nullptr;
  int id = graphic_creator_->addPolyline(vertex_data, len, color, is_closed, line_width, item, true);

  auto fun = [=]()
  {
    return 0;
  };

  configureMessage(fun, item);
  return id;
}

int PainterScene::addLineThread(
  const float* start_pos,
  const float* end_pos,
  const float* color,
  float line_width
)
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");

  GraphicItemBase* item = nullptr;

  int id = graphic_creator_->addLine(start_pos, end_pos, color, line_width, item, true);

  auto fun = [=]()
  {
    return 0;
  };
  configureMessage(fun, item);
  return id;
}

int PainterScene::addLineThread(const float* start_pos, const float* end_pos, const float* color, float line_width, GraphicItemBase*& line_item)
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");

  GraphicItemBase* item = nullptr;

  int id = graphic_creator_->addLine(start_pos, end_pos, color, line_width, item, true);
  line_item = item;
  auto fun = [=]()
  {
    return 0;
  };
  configureMessage(fun, item);
  return id;
}

int PainterScene::updateLineThread(int id, const float* points, int data_len)
{
  auto line_item = searchItemById(id);

  if (line_item && line_item->getType() != display_utils::ITEM_LINE)
  {
    return RP3D_OBJECT_NOT_FOUND;
  }

  auto fun = [=]()
  {
    dynamic_cast<GraphicItemLine*>(line_item)->update(points, data_len);
    return 0;
  };
  configureMessage(fun);
  return 0;
}

int PainterScene::updateDataThread(int id, const float* points, int data_len)
{
  if (!points)
  {
    LOG_RPENGINE_ERROR("points is null");
    return RP3D_INTERFACE_DATA_INVALID;
  }
  auto item = searchItemById(id);
  std::vector<float> data_vec;
  if (!item)
  {
    std::cout << "failed to find item " << std::endl;
    return 0;
  }
  switch (item->getType())
  {
  case display_utils::ITEM_MESH:
  case display_utils::ITEM_TRIANGLE:
  {
    std::vector<glm::vec3> point_vec;
    int count = 0;

    for (int i = 0; i < data_len / 3; i++)
    {
      glm::vec3 point = { points[count],points[count + 1], points[count + 2] };
      point_vec.push_back(point);
      count += 3;
    }

    //计算法线
    std::vector<glm::vec3> normal_vec;
    if (point_vec.size() % 3 == 1)
    {
      point_vec.push_back(point_vec.back());
      point_vec.push_back(point_vec.back());
    }
    else if (point_vec.size() % 3 == 2)
    {
      point_vec.push_back(point_vec.back());
    }
    int size = point_vec.size() / 3;

    count = 0;

    for (int k = 0; k < size; k++)
    {
      glm::vec3 A = { point_vec[count].x,    point_vec[count].y,  point_vec[count].z };
      glm::vec3 B = { point_vec[count + 1].x,  point_vec[count + 1].y, point_vec[count + 1].z };
      glm::vec3 C = { point_vec[count + 2].x,  point_vec[count + 2].y, point_vec[count + 2].z };
      glm::vec3 BC = point_vec[count + 2] - point_vec[count + 1];
      glm::vec3 BA = point_vec[count] - point_vec[count + 1];
      glm::vec3 normal = glm::normalize(glm::cross(BC, BA));
      normal_vec.push_back(normal);
      count += 3;
    }
    //将法线插入点集
    std::vector<float> data_vec;
    for (int m = 0; m < point_vec.size(); m++)
    {
      data_vec.push_back(point_vec[m].x);
      data_vec.push_back(point_vec[m].y);
      data_vec.push_back(point_vec[m].z);
      int normalIndex = m / 3;
      data_vec.push_back(normal_vec[normalIndex].x);
      data_vec.push_back(normal_vec[normalIndex].y);
      data_vec.push_back(normal_vec[normalIndex].z);
    }
    item->setvertex_data(data_vec);
  }
  break;
  case display_utils::ITEM_LINE:
  case display_utils::ITEM_MULTI_POINT:
  {

    for (int i = 0; i < data_len; i++)
    {
      data_vec.push_back(points[i]);
    }
    item->setvertex_data(data_vec);
  }
  break;
  case display_utils::ITEM_SINGLE_POINT:
    glm::mat4 translate = glm::translate(glm::mat4(1.0f), glm::vec3(points[0], points[1], points[2]));
    item->setModelmatrix(translate);
    break;
  }

  auto fun = [=]()
  {
    return 0;
  };

  configureMessage(fun, item);
  return 0;
}

int PainterScene::addSphereThread(
  const float* center,
  const float r,
  const float* color)
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");
  GraphicItemBase* item = nullptr;
  int id = graphic_creator_->addSphere(center, r, color, item, true);
  auto fun = [=]()
  {
    return 0;
  };
  configureMessage(fun, item);
  return id;
}

int PainterScene::addCircleWithNormalThread(
  const float* center,
  const float r,
  const int sector_count,
  const float* normal,
  const float* color)
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");
  GraphicItemBase* item = nullptr;
  int id = graphic_creator_->addCircleWithNormal(center, r, sector_count, normal, color, item, true);

  auto fun = [=]()
  {
    return 0;
  };
  configureMessage(fun, item);
  return id;
}

int PainterScene::addRingWithNormalThread(const float* center, const float r, const int sector_count, const float* normal, const float* color)
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");
  GraphicItemBase* item = nullptr;
  int id = graphic_creator_->addRingWithNormal(center, r, sector_count, normal, color, item, true);

  auto fun = [=]()
  {
    return 0;
  };
  configureMessage(fun, item);
  return id;
}

int PainterScene::addSectorWithNormalThread(const float* center, const float r, const int sector_count, const float sector_angle, const float* normal, const float* color)
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");
  GraphicItemBase* item = nullptr;
  int id = graphic_creator_->addSectorWithNormal(center, r, sector_count, sector_angle, normal, color, item, true);

  auto fun = [=]()
  {
    return 0;
  };
  configureMessage(fun, item);
  return id;
}

int PainterScene::setObjectColorThread(
  int obj_id,
  float r,
  float g,
  float b,
  float a)
{
  auto fun = [=]()
  {
    return setObjectColor(obj_id, r, g, b, a);
  };
  return configureMessage(fun);
}


int PainterScene::setObjectsColorThread(std::vector<int> obj_ids, std::vector<float> colors)
{
  if (obj_ids.empty() || colors.size() / 4 != obj_ids.size() || colors.size() % 4 != 0)
    return RP3D_INTERFACE_DATA_INVALID;
  // 队列延迟执行，命令必须持有数据，不能捕获调用方的数组指针。
  auto fun = [this, ids = std::move(obj_ids), values = std::move(colors)]()
  {
    return setObjectsColor(ids.data(), values.data(), static_cast<int>(ids.size()));
  };
  return configureMessage(fun);
}

int PainterScene::setTransparencyThread(int obj_id, float transparency)
{
  auto fun = [=]()
  {
    return setTransparency(obj_id, transparency);
  };
  return configureMessage(fun);
}

int PainterScene::addTriangleThread(
  const float* points,
  int len,
  const float* color)
{
  if (!points || !color)
  {
    LOG_RPENGINE_ERROR("PainterScene::addTriangleThread() color or points is null");
    return RP3D_INTERFACE_DATA_INVALID;
  }
  CHECK_NULL(graphic_creator_, "graphic_creator_##");

  GraphicItemBase* item = nullptr;
  int id = graphic_creator_->addTriangle(points, len, color, item, true);

  auto fun = [=]()
  {
    return 0;
  };

  configureMessage(fun, item);

  return id;
}

int PainterScene::addTriangleFaceNormalThread(const float* points, int len, const float* color, float scale)
{
  if (!points || !color)
  {
    LOG_RPENGINE_ERROR("PainterScene::addTriangleFaceNormalThread() color or points is null");
    return RP3D_INTERFACE_DATA_INVALID;
  }
  CHECK_NULL(graphic_creator_, "graphic_creator_##");

  GraphicItemBase* item = nullptr;
  int id = graphic_creator_->addTriangleFaceNormal(points, len, color, item, scale, true);

  auto fun = [=]()
  {
    return 0;
  };

  configureMessage(fun, item);

  return id;
}

int PainterScene::addTriangleThread(
  const float* p1,
  const float* p2,
  const float* p3,
  const float* color)
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");
  GraphicItemBase* item = nullptr;
  int id = graphic_creator_->addTriangle(p1, p2, p3, color, item, true);

  auto fun = [=]()
  {
    return 0;
  };
  configureMessage(fun, item);
  return id;
}

int PainterScene::addTriangleWithNormalThread(
  const float* p1,
  int len,
  const float* color,
  const float* normal)
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");
  GraphicItemBase* item = nullptr;
  int id = graphic_creator_->addTriangleWithNormal(p1, len, color, normal, item, true);

  auto fun = [=]()
  {
    return 0;
  };
  configureMessage(fun, item);

  return id;
}

int  PainterScene::addStlThread(const char* stl_path, float scale)
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");
  GraphicItemBase* item = nullptr;
  int id = graphic_creator_->addStl(stl_path, item, true, scale);

  auto fun = [=]()
  {
    return 0;
  };
  configureMessage(fun, item);
  return id;
}

int PainterScene::addNurbsCurveThread(const Rp3dVec3f* control_points, int control_points_len,
  const float* weights, int weights_len, const float* knots, int knots_len, int degree,
  const Rp3dVec4f* color)
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");
  GraphicItemBase* item = nullptr;
  int id = graphic_creator_->addNurbsCurve(control_points, control_points_len, weights, weights_len, knots, knots_len,
    degree, color, item, true);
  auto fun = [=]()
  {
    return 0;
  };
  configureMessage(fun, item);
  return id;
}

int PainterScene::addBezierThread(const Rp3dVec3f* control_points, int control_points_len,
  int degree, const Rp3dVec4f* color)
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");
  GraphicItemBase* item = nullptr;
  int id = graphic_creator_->addBezier(control_points, control_points_len, degree, color, item, true);

  auto fun = [=]()
  {
    return 0;
  };
  configureMessage(fun, item);
  return id;
}

int PainterScene::addGrid(
  float width,
  float height,
  unsigned int row,
  unsigned int col,
  const float* origin,
  const float* normal,
  const float* axis,
  const float* color,
  int show_coordinate,
  display_utils::ItemType type,
  display_utils::GridType grid_type)
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");
  return graphic_creator_->addGrid(width, height, row, col, origin, normal, axis, color, show_coordinate, type,
    grid_type);
}

int PainterScene::addModel(
  const char* package_path,
  const char* urdf_path,
  display_utils::ModelType type)
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");
  return graphic_creator_->addModel(package_path, urdf_path, type);
}

int PainterScene::addConeWithNormalThread(
  const float* center,
  const float r,
  const int sector_count,
  const float height,
  const float* normal,
  const float* color
)
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");
  GraphicItemBase* item = nullptr;
  int id = graphic_creator_->addConeWithNormal(center, r, sector_count, height, normal, color, item, true);

  auto fun = [=]()
  {
    return 0;
  };
  configureMessage(fun, item);

  return id;
}


int PainterScene::addCylinderThread(const float* center, const float r, const int sector_count, const float height, const float* color)
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");
  GraphicItemBase* item = nullptr;
  int id = graphic_creator_->addCylinder(center, r, sector_count, color, item, true, height);
  auto fun = [=]()
  {
    return 0;
  };
  configureMessage(fun, item);
  return id;
}

int PainterScene::addArrowThread(const float* start, const float* end, const float r, const int sector_count, const float* color)
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");
  GraphicItemBase* item = nullptr;
  int id = graphic_creator_->addArrow(start, end, r, sector_count, color, item, true);
  auto fun = [=]()
  {
    return 0;
  };
  configureMessage(fun, item);
  return id;
}

int PainterScene::addLocalCoordinate(
  const float* origin,
  const float* axis_x,
  const float* axix_y,
  const float scale,
  const bool is_mouse_create,
  bool is_in_thread,
  const int parent_id
)
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");
  return graphic_creator_->addLocalCoordinate(origin, axis_x, axix_y, scale, is_mouse_create, is_in_thread, parent_id);
}

int PainterScene::addTextThread(const char* text_str, int str_len, int screen_x, int screen_y,
  float size, const float* color)
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");
  GraphicItemBase* item = nullptr;
  int id = graphic_creator_->addText(text_str, str_len, screen_x, screen_y, size, color, item, true);
  auto fun = [=]()
  {
    return 0;
  };
  configureMessage(fun, item);
  return id;
}

int PainterScene::addChinaTextThread(const wchar_t* text_str, int str_len, int screen_x, int screen_y, float size, const float* color)
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");
  GraphicItemBase* item = nullptr;
  int id = graphic_creator_->addText(text_str, str_len, screen_x, screen_y, size, color, item, true);
  auto fun = [=]()
  {
    return 0;
  };
  configureMessage(fun, item);
  return id;
}

int PainterScene::setTextPositionThread(int id, int screen_x, int screen_y)
{
  auto fun = [=]()
  {
    return setTextPosition(id, screen_x, screen_y);
  };
  return configureMessage(fun);
}

int PainterScene::setTextStringThread(int id, const char* text_str)
{
  auto fun = [=]()
  {
    return setTextString(id, text_str);
  };
  return configureMessage(fun);
}

int PainterScene::setTextSizeThread(int id, float size)
{
  auto fun = [=]()
  {
    return setTextSize(id, size);
  };
  return configureMessage(fun);
}

int PainterScene::transformObjectByType(int obj_id, const float* matrix4x4,
  TRANSFORM_TYPE transform_type)
{
  if (!matrix4x4)
  {
    LOG_RPENGINE_ERROR("PainterScene::transformObjectThread() matrix4x4 is null");
    return RP3D_INTERFACE_DATA_INVALID;
  }

  if (transform_type == TRANSFORM_TYPE::LOCAL_TRANSFORM ||
    transform_type == TRANSFORM_TYPE::WORLD_TRANSFORM)
  {
    return transformObject(obj_id, matrix4x4, transform_type);
  }
  else if (transform_type == TRANSFORM_TYPE::REFERENCE_TRANSFORM)
  {
    return transformObjectRef(obj_id, matrix4x4);
  }

  return RP3D_NO_ERROR;
}


int PainterScene::setPointSizeThread(int obj_id, int size)
{
  auto fun = [=]()
  {
    return setPointSize(obj_id, size);
  };
  return configureMessage(fun);
}

int PainterScene::setGridSizeThread(int obj_id, float width, float height, int row, int col)
{
  auto fun = [=]()
  {
    return setGridSize(obj_id, width, height, row, col);
  };
  return configureMessage(fun);
}

int PainterScene::setGridSize(int obj_id, float width, float height, int row, int col)
{
  if (width <= 0 || height <= 0 || row <= 0 || col <= 0)
  {
    LOG_RPENGINE_ERROR("PainterScene::setGridSize inputed parameters are invalid,check it out");
    return RP3D_INTERFACE_DATA_INVALID;
  }

  auto grid = searchGridById(obj_id);

  if (grid)
  {
    grid->updateOrdinaryGridSize(width, height, row, col);
    return RP3D_NO_ERROR;
  }

  return RP3D_FAILED;
}

int PainterScene::setHorizonGridSize(int num, float density)
{
  if (num <= 0 || density <= 0)
  {
    LOG_RPENGINE_ERROR("PainterScene::setHorizonGridSize inputed parameters are invalid,check it out");
    return RP3D_INTERFACE_DATA_INVALID;
  }

  for (int i = 0; i < horizon_grid_vec_.size(); i++)
  {
    if (horizon_grid_vec_[i]->getGridType() == display_utils::GRID_FRONT_BACK ||
      horizon_grid_vec_[i]->getGridType() == display_utils::GRID_LEFT_RIGHT ||
      horizon_grid_vec_[i]->getGridType() == display_utils::GRID_TOP_BOTTOM)
    {
      dynamic_cast<GraphicHorizonGrid*>(horizon_grid_vec_[i])->updateHorizonGridSize(num, density);
    }
  }

  return RP3D_NO_ERROR;
}

int PainterScene::createMeasureTool(const glm::vec3& start_pos)
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");
  if (!current_measure_tool_)
  {
    MeasureTool* measure_tool = new MeasureTool(start_pos, shader_base_dir_);
    current_measure_tool_ = measure_tool;
    int id = graphic_creator_->createId();
    measure_tool->setId(id);
    measure_tool->setCurrentViewType(index_view_);
    measure_tools_.push_back(measure_tool);
    //将measure组件装填到item_vec中
    std::vector<GraphicItemBase*> items = measure_tool->getComponentItems();
    measure_tool->setWindowSize(scr_width_, scr_height_);
    for (int i = 0; i < items.size(); i++)
    {
      int id = graphic_creator_->createId();
      items[i]->setId(id);
      item_vec_.push_back(items[i]);
    }
  }
  else
  {
    if (current_measure_tool_->getLengthPointSize() == 1)
    {
      //长度测量相关
      auto item = current_measure_tool_->addNodePoint(start_pos);
      current_measure_tool_->appendLengthControlPoint(item);
      int id = graphic_creator_->createId();
      item->setId(id);
      item_vec_.push_back(dynamic_cast<GraphicItemBase*>(item));
      current_measure_tool_->setIsFinished(true);
      current_measure_tool_->updateLengthLine();
      current_measure_tool_->caculateAxisLength();
      updateMeasureToolText();

      //角度测量相关
      current_measure_tool_->initAngleComponents();
      auto vec = current_measure_tool_->getAngleComponts();
      for (int i = 0; i < vec.size(); i++)
      {
        id = graphic_creator_->createId();
        vec[i]->setId(id);
        item_vec_.push_back(vec[i]);
      }
      current_measure_tool_->updateRelationship();
      current_measure_tool_->setWindowSize(scr_width_, scr_height_);
      current_measure_tool_ = nullptr;
    }
  }

  return 0;
}

int PainterScene::addPlaneWithNormalThread(
  const float* center,
  float length,
  float width,
  const char* texture_path,
  const float* normal,
  const float* color)
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");
  GraphicItemBase* item = nullptr;
  int id = graphic_creator_->addPlaneWithNormal(center, length, width, texture_path, normal, color, item, true);
  auto fun = [=]()
  {
    return 0;
  };
  configureMessage(fun, item);
  return id;
}

int  PainterScene::addPlaneWithNormalAndAixsThread(
  const float* center,
  float length,
  float width,
  const char* texture_path,
  const float* normal,
  const float* axis,
  const float* color)
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");
  GraphicItemBase* item = nullptr;
  int id = graphic_creator_->addPlaneWithNormalAndAixs(center, length, width, texture_path, normal, axis, color, item, true);
  auto fun = [=]()
  {
    return 0;
  };
  return configureMessage(fun, item);
}

int PainterScene::screenShotThread(const std::string dir_path, const std::string name, SnapImgType type)
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");

  auto fun = [=]()
  {
    return screenShot(dir_path, name, type);
  };
  configureMessage(fun, nullptr);
  return RP3D_NO_ERROR;
}

void PainterScene::updateMeasureLengthTool(const glm::vec3& cursor_pos, const int screen_x,
  const int screen_y)
{
  if ((!is_measure_tool_enable_))
  {
    return;
  }
  if (current_measure_tool_ && current_measure_tool_->getLengthPointSize() == 1)
  {
    current_measure_tool_->initUpdateLine(cursor_pos, screen_x, (scr_height_ - screen_y));
  }
}

void PainterScene::clearMeasureTool()
{
  for (int i = 0; i < measure_tools_.size(); i++)
  {
    deleteMeasureTool(measure_tools_[i]->getId());
    delete measure_tools_[i];
  }
  measure_tools_.clear();
}

void PainterScene::setMeasureToolEnableType(int measure_type)
{
  is_measure_tool_enable_ = (bool)measure_type;
  if (!is_measure_tool_enable_)
  {
    if (current_measure_tool_)
    {
      current_measure_tool_->setVisible(false);
      deleteMeasureTool(current_measure_tool_->getId());
      current_measure_tool_ = nullptr;
    }
  }

  if (operator_)
  {
    operator_->setVisible(false);
  }
}

int PainterScene::setSelectable(int id, bool able)
{
  auto item = searchItemById(id);
  if (item)
  {
    item->setSelectable(able);
    if (!able)
    {
      item->setIsSelected(false);
      item->setHighLightState(false);
    }
    return RP3D_NO_ERROR;
  }
  return RP3D_OBJECT_NOT_FOUND;
}

void PainterScene::calculateRayAndPlaneIntersectPoint()
{
#if 1 //测试代码 鼠标发出的射线与相机垂直的面求交
  deleteAll();
  GraphicItemBase* item = nullptr;
  glm::vec3 far_p = coordinateTransformation(1, true);
  glm::vec3 near_p = coordinateTransformation(0, true);
  float start[3] = { near_p.x, near_p.y, near_p.z };
  float end[3] = { far_p.x,far_p.y,far_p.z };
  float line_color[4] = { 1,0,0,1 };
  addLineThread(start, end, line_color, display_utils::ITEM_LINE);
  GeometryMath::Ray ray;
  ray.p0 = near_p;
  ray.u = glm::normalize(far_p - near_p);

  glm::mat4 rotate_matrix = glm::rotate(glm::mat4(1.0f), glm::radians(90.0f), glm::vec3(1.0, 0.0, 0.0));
  glm::vec4 front = rotate_matrix * glm::vec4(painter_viewer_->camera_.Front, 1);

  GeometryMath::Plane plane;
  plane.p1 = glm::vec3(0, 0, 0);
  plane.n = glm::normalize(glm::vec3(front));

  glm::vec3 intersect_point = geometry_math_.RayPlaneIntersection(ray, plane);

  //画平面
  float plane_center[3] = { 0,0,0 };
  float plane_color[4] = { 0,1,0,1 };
  float plane_normal[3] = { front.x,
                           front.y,
                           front.z };
  addPlaneWithNormalThread(plane_center, 100, 100, "", plane_normal, plane_color);

  float result_point[3] = { intersect_point.x ,
                            intersect_point.y ,
                            intersect_point.z };
  float point_color[4] = { 0,0,1,1 };
  int id = addPointThread(result_point, point_color);
  GraphicItemBase* point_item = searchItemById(id);
  dynamic_cast<GraphicItemPoint*>(point_item)->setPointSize(15);
#endif
}

void PainterScene::setTriangleNormalVisible(bool visible)
{
  if (graphic_creator_)
  {
    graphic_creator_->setTriangleNormalVisible(visible);
  }
}

void PainterScene::setHighLightColor(const float* color)
{
  if (!color) return;
  glm::vec3 high_color = { color[0],color[1],color[2] };
  for (int i = 0; i < item_vec_.size(); i++)
  {
    item_vec_[i]->setHighLightColor(high_color);
  }
}

void PainterScene::setCapturePointEnable(bool enable)
{
  is_point_capture_enabled_ = enable;

  if (is_point_capture_enabled_)
  {
    updateCapturePoints();
  }
}

void PainterScene::updateCapturePoints()
{
  updateViewAndProjectionParameter();
  capturePointManager_->updateCapturePoints(view_, projection_, item_vec_, operator_->getFollowedItemId());
}

void PainterScene::capturePointsTranslation(int xpos, int ypos)
{
  glm::vec3 operator_pos = operator_->getPosition();
  updateViewAndProjectionParameter();
  capturePointManager_->capturePointsTranslation(view_, projection_, operator_pos);
}

void PainterScene::getScreenBorderPoint(glm::vec2 p1, glm::vec2 p2, glm::vec2& start, glm::vec2& end)
{
  if (p1.x == p2.x)
  {
    start.x = p1.x;
    start.y = 0;

    end.x = p1.x;
    end.y = scr_height_;
    return;
  }

  if (p1.y == p2.y)
  {
    start.x = 0;
    start.y = p1.y;

    end.x = scr_width_;
    end.y = p1.y;
    return;
  }

  float k = (p1.y - p2.y) / (p1.x - p2.x);
  //斜截式 y = k*x + b
  float b = p1.y - k * p1.x;

  start.x = 0;
  start.y = b;

  end.x = scr_width_;
  end.y = k * scr_width_ + b;
}

void PainterScene::setMeshFeaturePoints(int id, const std::vector<float>& feature_points)
{
  auto item = searchItemById(id);
  std::vector<glm::vec3> points;
  if (item && item->getType() == display_utils::ITEM_MESH && feature_points.size() % 3 == 0)
  {
    for (int i = 0; i < feature_points.size();)
    {
      glm::vec3 p = { feature_points[i],feature_points[i + 1],feature_points[i + 2] };
      i += 3;
      points.push_back(p);
    }
    item->setFeaturePoints(points);
  }
}

void PainterScene::scaleByCursorPoint(int xpos, int ypos)
{
  glm::vec3 current_pos = cursor_point_;
  if (std::isnan(current_pos.x) || std::isnan(current_pos.y) || std::isnan(current_pos.z))
  {
    std::cout << " out of space" << std::endl;
    return;
  }
  glm::vec3 pos1 = glm::rotate(glm::mat4(1.0f), glm::radians(-90.0f), glm::vec3(1.0f, 0.0, 0.0)) * glm::vec4(current_pos, 1.0f);
  painter_viewer_->camera_.scaleCameraByPos(pos1, 0.1, ypos);
}

void PainterScene::setRenderMode(int mode)
{
  CHECK_NULL(render_manager_, "render_manager_##");
  render_manager_->setRenderMode(mode);
}

void PainterScene::setRenderDepthParameter(float d_far, float d_near)
{
  CHECK_NULL(render_manager_, "render_manager_##");
  render_manager_->setRenderDepthParameter(d_far, d_near);
}

void PainterScene::setRenderXrayParameter(float edgefalloff, float intensity, float ambient)
{
  CHECK_NULL(render_manager_, "render_manager_##");
  render_manager_->setRenderXrayParameter(edgefalloff, intensity, ambient);
}

void PainterScene::setDisplayType(int type)
{
  CHECK_NULL(render_manager_, "render_manager_##");
  render_manager_->setDisplayIsFill(0==type);
}

int PainterScene::setWindowSizeThread(int w, int h)
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");
  GraphicItemBase* item = nullptr;
  if (!window_ptr_) return RP3D_FAILED;
  auto fun = [=]()
  {
    glfwSetWindowSize(window_ptr_, w, h);
    return 0;
  };
  configureMessage(fun, item);
  return RP3D_NO_ERROR;
}

int PainterScene::setWindowPosThread(int x, int y)
{
  CHECK_NULL(graphic_creator_, "graphic_creator_##");
  GraphicItemBase* item = nullptr;
  if (!window_ptr_) return RP3D_FAILED;
  auto fun = [=]()
  {
    glfwSetWindowPos(window_ptr_, x, y);
    return 0;
  };
  configureMessage(fun, item);
  return RP3D_NO_ERROR;
}

int PainterScene::addBoundingBoxThread(int id)
{
  if (graphic_creator_->isBoundingBoxExisted(id))  return RP3D_NO_ERROR;

  GraphicItemBase* item = searchItemById(id);
  GraphicItemBase* b_item = nullptr;
  if (item)
  {
   b_item =  graphic_creator_->addBoundingbox(item, true);
   if (b_item)
   {
     b_item->setModelmatrix(item->getModelMatrix());
   }
  }

  auto fun = [=]()
  {
    return 0;
  };

  configureMessage(fun, b_item);
  return RP3D_NO_ERROR;
}

void PainterScene::setBoundingBoxVisible(bool visible)
{
  graphic_creator_->setBoundingBoxVisible(visible);
}

void PainterScene::set3DViewDisplayMode(bool is_ortho)
{
  painter_viewer_->set3DViewIsOrhoDisplay(is_ortho);
}

int PainterScene::addTagThread(int item_id, const wchar_t* text, int str_len, float size ,float* color)
{
  auto item = searchItemById(item_id);
  if (!item) return RP3D_FAILED;

  if (graphic_creator_->isTagExisted(item->getId()))
  {
    //更新名称
    glm::vec4 color0 = { 1.0,1.0,1.0,1.0 };
    if (color)
    {
      color0 = { color[0],color[1],color[2],color[3] };
    }
    graphic_creator_->updateTagText(item->getId(), text, str_len,size,color0);
  }
  else
  {
    GraphicItemBase* text_item = nullptr;
    text_item = graphic_creator_->addTag(item, text, str_len, size, color, true);
    if (text_item)
    {
      updateViewAndProjectionParameter();
      glm::vec3 center = dynamic_cast<GraphicItemText*>(text_item)->getBoundboxCenter();
      glm::vec3 center1 = glm::vec3(item->getModelMatrix() * glm::vec4(center, 1.0f));
      dynamic_cast<GraphicItemText*>(text_item)->setWindowSize(scr_width_, scr_height_);
      glm::vec2 screen_pos = worldPosToScreenPos(center1, view_, projection_, glm::mat4(1.0f));
      dynamic_cast<GraphicItemText*>(text_item)->setOriginPos(screen_pos.x, screen_pos.y);
    }
    auto fun = [=]() {
      return 0;
    };

    configureMessage(fun, text_item);
  }

  return RP3D_NO_ERROR;
}

void PainterScene::setTagVisible(bool visible)
{
  graphic_creator_->setTagsVisible(visible);
}

void PainterScene::updateTagsPos()
{
  updateViewAndProjectionParameter();
  graphic_creator_->updateTagePos(view_, projection_,scr_width_,scr_height_);
}

void PainterScene::createAdsordLine()
{
  if (!adsord_line_)
  {
    adsord_line_ = new AbsordLine(shader_base_dir_);
  }
  CHECK_NULL(graphic_creator_, "graphic_creator_##");
  int id = graphic_creator_->createId();
  adsord_line_->setId(id);
  item_vec_.push_back(adsord_line_->getAbsordLine());
}

void PainterScene::updateAdsordLine(glm::vec3 pos1)
{
  float distance = 1000000;

  GraphicLocalCoor* target_local_coor = nullptr;

  //查找最近的距离及对应的目标坐标系
  for (int i = 0; i < coor_vec_.size(); i++)
  {
    //如果坐标系不可被吸附
    if (!coor_vec_[i]->getIsCanbeAdsorded())
    {
      continue;
    }

    //如果当前坐标系的父id是当前操作的物体
    if (operator_ && coor_vec_[i]->getParentID() == operator_->getFollowedItemId())
    {
      continue;
    }

    float dis = glm::distance(pos1, coor_vec_[i]->getItemPosition());

    if (dis < distance)
    {
      distance = dis;
      target_local_coor = coor_vec_[i];
    }
  }

  bool is_captured = false;

  if (distance <= adsord_distance_ && target_local_coor)
  {

    is_captured = true;

    target_coor_id_ = target_local_coor->getId();

    if (adsord_line_)
    {
      adsord_line_->setVisible(true);

      adsord_line_->update(pos1, target_local_coor->getItemPosition());
    }

  }

  if (!is_captured)
  {
    adsord_line_->setVisible(false);
    target_coor_id_ = -1;

    //如果没被检测到设置当前的物体的baseId对应的物体的parent_id = -1
    int id = -1;

    if (operator_)
    {
      id = operator_->getFollowedItemId();

      auto obj = searchAllGraphicObject(id);

      int base_id = obj->getBaseID();

      auto base_obj = searchAllGraphicObject(base_id);

      if (base_obj->getParentID() > 0)
      {
        base_obj->setParentID(-1);
      }
    }
  }
}

void PainterScene::enableAdsord(bool enable)
{
  is_adsord_enabled_ = enable;

  if (is_adsord_enabled_)
  {
    //显示吸附点
    for (int i = 0; i < coor_vec_.size(); i++)
    {
      if (!coor_vec_[i]->getIsCanbeAdsorded())
      {
        continue;
      }

      coor_vec_[i]->setBasePointVisible(true);
    }
  }
  else
  {
    //隐藏吸附线
    if (adsord_line_)
    {
      adsord_line_->setVisible(false);
    }

    //隐藏吸附点
    for (int i = 0; i < coor_vec_.size(); i++)
    {
      coor_vec_[i]->setBasePointVisible(false);
    }
  }

}

bool PainterScene::getIsAdsordEnable()
{
  return is_adsord_enabled_;
}

void PainterScene::enableCreateCustomLocalCoor(bool enable)
{
  is_create_custom_coor_ = enable;
  follow_cursor_Coor_->setVisible(is_create_custom_coor_);
  selectNoneToResetStatue();
}

void PainterScene::setAdsordDistance(float distance)
{
  adsord_distance_ = distance;
}

void PainterScene::setAdsordable(int id, bool adsordable)
{
  auto item = searchItemById(id);

  if (item)
  {
    item->setIsAdsordable(adsordable);
  }
}

void PainterScene::setCoorCanBeAdsorded(int id, bool is_can)
{
  auto coor = searchCoorById(id);

  if (coor)
  {
    coor->setCanBeAdsorded(is_can);
  }
}

void PainterScene::updateMeasureToolText()
{

  updateViewAndProjectionParameter();

  for (auto& measure : measure_tools_)
  {
    if (measure->getMeasureMode() == display_utils::MeasureToolType::MEASURE_LENGTH)
    {
      std::vector<GraphicItemPoint*> points = measure->getLengthPoints();
      if (points.size() == 2)
      {
        glm::vec3 start_point_world = points[0]->getItemPosition();

        glm::vec3 end_point_world = points[1]->getItemPosition();

        glm::vec3 result_point = end_point_world;
        auto active_item = measure->getActivePoint();
        if (active_item == points[0])
        {
          result_point = start_point_world;
        }
        else if (active_item == points[1])
        {
          result_point = end_point_world;
        }

        glm::vec2 text_point = worldPosToScreenPos(result_point, view_, projection_, points[1]->getModelMatrix());
        measure->setWindowSize(scr_width_, scr_height_);
        measure->updateTextPosition(text_point.x, text_point.y);
      }
    }
    else if (measure->getMeasureMode() == display_utils::MeasureToolType::MEASURE_ANGLE)
    {
      GraphicItemPoint* center_ctr_p = measure->getAngleCenterControlPoint();
      glm::vec3 result_point = center_ctr_p->getItemPosition();
      glm::vec2 text_point = worldPosToScreenPos(result_point, view_, projection_, center_ctr_p->getModelMatrix());
      measure->setWindowSize(scr_width_, scr_height_);
      measure->updateAngleTextPosition(text_point.x, text_point.y);
    }
  }
}

MeasureTool* PainterScene::isMeasureComponent(GraphicItemBase* item)
{
  if (!current_item_) return nullptr;
  int parent_id = item->getParentID();

  auto t = searchMeasureToolById(parent_id);

  if (t)
  {
    return t;
  }

  return nullptr;
}

MeasureTool* PainterScene::searchMeasureToolById(int id)
{
  for (int i = 0; i < measure_tools_.size(); i++)
  {
    if (id == measure_tools_[i]->getId())
    {
      return measure_tools_[i];
    }
  }
  return nullptr;
}

void PainterScene::measureToolTranslation(int x_pos, int y_pos, MeasureTool* tool)
{

  std::vector<display_utils::ItemType> type_vec = { display_utils::ITEM_MEASURE_LENGTH_COMPONENT_SPHERE,
  display_utils::ITEM_MEASURE_LENGTH_COMPONENT_LINE,
  display_utils::ITEM_MEASURE_LENGTH_COMPONENT_TEXT };
  glm::vec3 cur_position = { 0,0,0 };
  if (current_item_->getType() == display_utils::ITEM_MEASURE_LENGTH_COMPONENT_SPHERE)
  {
    //隐藏角度相关组件
    tool->setAngleComponentVisible(false);
    tool->setLengthComponentVisible(true);
    cur_position = updateCursorPointInWorld(type_vec);

    tool->updateLengthLine();
    tool->caculateLength(x_pos, scr_height_ - y_pos, cur_position);
    tool->caculateAxisLength();
    tool->updateTextPosition(x_pos, scr_height_ - y_pos);
    tool->setActivePoint(current_item_);
    //更新角度测量
    tool->resetComponents(true);
  }
  else if (current_item_->getType() == display_utils::ITEM_MEASURE_ANGLE_COMPONENT_SPHERE)
  {
    //隐藏长度相关组件
    tool->setAngleComponentVisible(true);
    tool->setLengthComponentVisible(false);
    type_vec.clear();
    type_vec.push_back(display_utils::ITEM_MEASURE_ANGLE_COMPONENT_SPHERE);
    type_vec.push_back(display_utils::ITEM_MEASURE_ANGLE_COMPONENT_LINE);
    type_vec.push_back(display_utils::ITEM_MEASURE_ANGLE_COMPONENT_TEXT);
    cur_position = updateCursorPointInWorld(type_vec);

    tool->updateAngleLine();
    tool->caculateAngle();
    if (tool->isAngleCenterControlPoint(current_item_))
    {//是中心控制点才跟随移动
      tool->updateAngleTextPosition(x_pos, scr_height_ - y_pos);
    }
    tool->setActivePoint(current_item_);
  }
  else
  {
    return;
  }

  //捕捉状态下选中后将物体的原点移到光标点位置避免穿模
  glm::vec3 origin_position = current_item_->getItemPosition();
  glm::vec3 diff = cur_position - origin_position;
  glm::mat4 translate = glm::translate(glm::mat4(1.0f), diff);
  translate = translate * current_item_->getModelMatrix();
  current_item_->setModelmatrix(translate);

  origin_position = current_item_->getItemPosition();
  glm::mat4 move_to_zero_matrix = glm::mat4(1.0f);
  //根据视图进行设置当前坐标
  switch (tool->getCurrentViewType())
  {
  case display_utils::VIEW_LEFT:
  case display_utils::VIEW_RIGHT:
  {
    float off_set = -origin_position.x;
    move_to_zero_matrix = glm::translate(glm::mat4(1.0f), glm::vec3(off_set, 0, 0));
  }
  break;
  case display_utils::VIEW_TOP:
  case display_utils::VIEW_BOTTOM:
  {
    float off_set = -origin_position.z;
    move_to_zero_matrix = glm::translate(glm::mat4(1.0f), glm::vec3(0, 0, off_set));
  }
  break;
  case display_utils::VIEW_FRONT:
  case display_utils::VIEW_BACK:
  {
    float off_set = -origin_position.y;
    move_to_zero_matrix = glm::translate(glm::mat4(1.0f), glm::vec3(0, off_set, 0));
  }
  break;
  default:
    break;
  }
  translate = move_to_zero_matrix * current_item_->getModelMatrix();
  current_item_->setModelmatrix(translate);
}

bool PainterScene::switchAngleMeasure(bool enable)
{
  if (enable)
  {
    for (int i = 0; i < measure_tools_.size(); i++)
    {
      if (current_item_ && current_item_->getParentID() == measure_tools_[i]->getId() &&
        measure_tools_[i]->isAngleCenterControlPoint(current_item_))
      {
        measure_tools_[i]->setMeasureMode(display_utils::MeasureToolType::MEASURE_ANGLE);
        return true;
      }
    }
  }
  else
  {
    for (int i = 0; i < measure_tools_.size(); i++)
    {
      if (measure_tools_[i]->isAngleCenterControlPoint(current_item_) &&
        measure_tools_[i]->getId() == current_item_->getParentID())
      {
        measure_tools_[i]->setMeasureMode(display_utils::MeasureToolType::MEASURE_LENGTH);
        measure_tools_[i]->setAngleComponentVisible(false);
        measure_tools_[i]->setLengthComponentVisible(true);
        //还原颜色
        current_item_->setIsSelected(false);
        current_item_->setHighLightState(false);
        //重置组件
        measure_tools_[i]->resetComponents(false);
        measure_tools_[i]->updateAngleLine();
        measure_tools_[i]->updateLengthLine();
        updateMeasureToolText();
        return true;
      }
    }
  }
  return false;
}

void PainterScene::setCoorAllCanBeAdsorded(bool is_can)
{
  for (int i = 0; i < coor_vec_.size(); i++)
  {
    if (coor_vec_[i])
    {
      coor_vec_[i]->setCanBeAdsorded(is_can);
    }
  }
}

bool PainterScene::getAdsordable(int id)
{
  bool is_adsordable = false;

  auto item = searchItemById(id);

  if (item)
  {
    return item->getIsAdsordable();
  }

  auto model = searchModelById(id);

  if (model)
  {
    return model->getIsAdsordable();
  }

  auto grid = searchGridById(id);

  if (grid)
  {
    return grid->getIsAdsordable();
  }

  return is_adsordable;
}

void PainterScene::adsordExc()
{
  //吸附
  if (target_coor_id_ > 0)
  {
    if (is_adsord_enabled_)
    {
      adsordModel(operator_->getFollowedItemId(), target_coor_id_);
      target_coor_id_ = -1;
      adsord_line_->setVisible(false);
      operator_->setVisible(false);
    }
  }
}

void PainterScene::updateSurfaceCaptureObject(GraphicItemBase* item)
{

  if (!item)
  {
    return;
  }

  if (item->getType() != display_utils::ITEM_LINK_STL)
  {

    glm::vec3 center = item->getItemPosition();
    glm::vec3 cur_position = capture_cursor_point_;
    glm::vec3 off_set = cur_position - center;

    //通用
    moveObject(item->getId(), off_set);
  }

}

void PainterScene::updateSurfaceCaptureUrdfModel()
{
  //测试机械臂
  if (current_item_ && current_item_->getType() == display_utils::ITEM_LINK_STL)
  {
    auto robot_model = searchModelById(current_item_->getParentID());

    if (robot_model)
    {
      int parent_id = current_item_->getParentID();
      glm::vec3 center = robot_model->getItemPosition();
      glm::vec3 cur_position = capture_cursor_point_;
      glm::vec3 off_set = cur_position - center;
      moveObject(parent_id, off_set);
    }
  }
}

void PainterScene::enableSurfaceCapture(bool enable)
{
  is_surface_capture_enabled_ = enable;

  if (enable)
  {
    operator_->setVisible(false);
  }

  if (enable)
  {
    for (int i = 0; i < combined_objs_.size(); i++)
    {
      combined_objs_[i]->setHighLightState(false);
    }
  }
}

glm::vec3 PainterScene::getCursorPositionNormal(int screen_x, int screen_y)
{

  //1.创建帧缓冲
  normal_texture_.enableWriting();
  glEnable(GL_DEPTH_TEST);
  glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  normal_shader_->use();

  glm::vec3 camera_point = painter_viewer_->camera_.Position;
  float aspect = ((float)scr_width_ / (float)scr_height_);

  switch (painter_viewer_->current_active_view_)
  {
  case display_utils::VIEW_TOP:
    camera_point = painter_viewer_->camera_top_.Position;
    break;
  case display_utils::VIEW_FRONT:
    camera_point = painter_viewer_->camera_front_.Position;
    break;
  case display_utils::VIEW_RIGHT:
    camera_point = painter_viewer_->camera_right_.Position;
    break;
  case display_utils::VIEW_PERSPECTIVE:
    camera_point = painter_viewer_->camera_.Position;
    break;
  default:
    break;
  }

  updateViewAndProjectionParameter();

  for (decltype(item_vec_.size()) i = 0; i < item_vec_.size(); i++)
  {
    if (item_vec_[i]->getType() == display_utils::ITEM_TEXT ||
      item_vec_[i]->getType() == display_utils::ITEM_COOR_LINE_WORLD ||
      item_vec_[i]->getType() == display_utils::ITEM_COOR_LINE_CUSTOM ||
      item_vec_[i]->getType() == display_utils::ITEM_COOR_SPHERE_CUSTOM ||
      item_vec_[i]->getType() == display_utils::ITEM_LINK_STL ||
      item_vec_[i]->getType() == display_utils::ITEM_MEASURE_LENGTH_COMPONENT_LINE ||
      item_vec_[i]->getType() == display_utils::ITEM_MEASURE_LENGTH_COMPONENT_TEXT ||
      item_vec_[i]->getType() == display_utils::ITEM_MEASURE_LENGTH_COMPONENT_SPHERE)
    {
      continue;
    }
    if (is_surface_capture_enabled_)
    {
      auto iter = find(combined_ids_.begin(), combined_ids_.end(), item_vec_[i]->getId());
      if (iter != combined_ids_.end())
      {
        continue;
      }
    }

    glm::mat4 matrix_view = glm::rotate(glm::mat4(1.0f), glm::radians(-90.0f), glm::vec3(1.0f, 0.0f,
      0.0f));
    matrix_view = view_ * matrix_view;
    item_vec_[i]->useShader(normal_shader_);
    normal_shader_->setVec3("viewPos", camera_point);
    normal_shader_->setMat4("model", item_vec_[i]->getModelMatrix());
    normal_shader_->setMat4("view", matrix_view);
    normal_shader_->setMat4("projection", projection_);
    item_vec_[i]->setIsFrameBufferRender(true);
    item_vec_[i]->drawCall();
    item_vec_[i]->setIsFrameBufferRender(false);
  }

  capture_cursor_point_ = updateCursorPointInWorld();

  normal_texture_.disableWriting();

  //3.通过光标点获取当前的法线
  glm::vec4 nor = { 0.0, 0.0, 1.0, 0.0 };
  //让点击的点是当前的正方形的中心点, 用矩形区域是为了能轻易点选线之类的

  auto vec = normal_texture_.readPointPixel(screen_x, scr_height_ - screen_y);

  if (vec.size() >= 9)
  {
    auto normal = vec[5];
    nor.x = (normal.red - 0.5) * 2;
    nor.y = (normal.green - 0.5) * 2;
    nor.z = (normal.blue - 0.5) * 2;

    if (abs(nor.x) < 0.01)
    {
      nor.x = 0;
    }

    if (abs(nor.y) < 0.01)
    {
      nor.y = 0;
    }

    if (abs(nor.z) < 0.01)
    {
      nor.z = 0;
    }

  }

  if (nor.x == -1 && nor.y == -1 && nor.z == -1)
  {
    nor.x = 0;
    nor.y = 0;
    nor.z = 1.0;
  }
  return nor;
}

void PainterScene::setSurfaceCaptureAble(int id, bool able)
{
  auto item = searchAllGraphicObject(id);

  if (item)
  {
    item->setIsSurfaceCaptureable(able);
  }
}

void PainterScene::updateFollowCursorCoor(double x_pos, double y_pos)
{
  glm::vec3 cursor_normal = getCursorPositionNormal(x_pos, y_pos);
  std::vector<GraphicItemBase*> coor_items_vec = follow_cursor_Coor_->getLineVec();
  coor_items_vec.push_back(follow_cursor_Coor_->getBasePoint());

  for (int i = 0; i < coor_items_vec.size(); i++)
  {
    auto coor_item = coor_items_vec[i];
    glm::vec3 center = coor_item->getItemPosition();
    glm::vec3 cur_position = capture_cursor_point_;
    glm::vec3 off_set = cur_position - center;

    glm::mat4 trans = glm::translate(glm::mat4(1.0f), off_set);
    trans = trans * coor_item->getModelMatrix();
    coor_item->setModelmatrix(trans);
  }

#if 1

  if (cursor_normal.x == -1 && cursor_normal.y == -1 && cursor_normal.z == -1)
  {
    return;
  }

  //根据法线进行变换
  float nor[3] = { cursor_normal.x, cursor_normal.y, cursor_normal.z };

  glm::mat4 transform = getNormalTransformMatrix(nor);

  for (int i = 0; i < coor_items_vec.size(); i++)
  {
    auto coor_item = coor_items_vec[i];
    //先变回原点
    glm::vec3 position = coor_item->getItemPosition();
    glm::mat4 transToOrigin = glm::translate(glm::mat4(1.0f), -position);
    glm::mat4 transToBack = glm::translate(glm::mat4(1.0f), position);
    glm::mat4 model = transToBack * transform * coor_item->getInitModelMatrix();
    //沿法线方向平移一点点
    glm::mat4 trans = glm::translate(glm::mat4(1.0f), glm::vec3(cursor_normal.x * 0.005,
      cursor_normal.y * 0.005, cursor_normal.z * 0.005));
    coor_item->setModelmatrix(trans * model);
  }

#endif
}

int PainterScene::getViewIndex()
{
  return index_view_;
}

void PainterScene::getCombinedIds(GraphicObject* followed_obj, std::vector<int>& ids)
{
  if (!followed_obj)
  {
    return;
  }

  ids.push_back(followed_obj->getId());
  //兄弟
  for (auto item_id : followed_obj->getBindItemIds())
  {
    ids.push_back(item_id);

    if (auto bind_item = searchItemById(item_id))
    {

      for (int k = 0; k < item_vec_.size(); k++)
      {
        if (item_vec_[k]->getParentID() == bind_item->getId()
          && item_vec_[k]->getType() != display_utils::ITEM_COOR_LINE_CUSTOM
          && item_vec_[k]->getType() != display_utils::ITEM_COOR_SPHERE_CUSTOM)
        {
          getCombinedIds(item_vec_[k], ids);
        }
      }

      for (int k = 0; k < coor_vec_.size(); k++)
      {
        if (coor_vec_[k]->getParentID() == bind_item->getId())
        {
          getCombinedIds(coor_vec_[k], ids);
        }
      }
    }

    if (auto coor = searchCoorById(item_id))
    {
      for (int k = 0; k < item_vec_.size(); k++)
      {
        if (item_vec_[k]->getParentID() == coor->getId()
          && item_vec_[k]->getType() != display_utils::ITEM_COOR_LINE_CUSTOM
          && item_vec_[k]->getType() != display_utils::ITEM_COOR_SPHERE_CUSTOM)
        {
          getCombinedIds(item_vec_[k], ids);
        }
      }
    }
  }

  //孩子
  for (int k = 0; k < item_vec_.size(); k++)
  {
    if (item_vec_[k]->getParentID() == followed_obj->getId()
      && item_vec_[k]->getType() != display_utils::ITEM_COOR_LINE_CUSTOM
      && item_vec_[k]->getType() != display_utils::ITEM_COOR_SPHERE_CUSTOM)
    {
      getCombinedIds(item_vec_[k], ids);
    }
  }

  for (int k = 0; k < coor_vec_.size(); k++)
  {
    if (coor_vec_[k]->getParentID() == followed_obj->getId())
    {
      getCombinedIds(coor_vec_[k], ids);
    }
  }
}

void PainterScene::setItemBroAndChidrenTransparency(GraphicObject* item, bool highlight,
  float transparency)
{
  if (!item)
  {
    return;
  }

  item->setHighLightState(highlight);
  if (transparency < 1)
  {
    item->setDynamicTransparency(transparency);
  }
  else
  {
    item->setTransparency(item->getStaticTransparency());
  }

  //兄弟
  for (auto item_id : item->getBindItemIds())
  {
    if (auto bind_item = searchItemById(item_id))
    {
      bind_item->setHighLightState(highlight);

      if (transparency < 1)
      {
        bind_item->setDynamicTransparency(transparency);
      }
      else
      {
        bind_item->setTransparency(bind_item->getStaticTransparency());
      }

      for (int k = 0; k < item_vec_.size(); k++)
      {
        if (item_vec_[k]->getParentID() == bind_item->getId())
        {
          setItemBroAndChidrenTransparency(item_vec_[k], highlight, transparency);
        }
      }

      for (int k = 0; k < coor_vec_.size(); k++)
      {
        if (coor_vec_[k]->getParentID() == bind_item->getId())
        {
          setItemBroAndChidrenTransparency(coor_vec_[k], highlight, transparency);
        }
      }
    }

    if (auto coor = searchCoorById(item_id))
    {
      for (int k = 0; k < item_vec_.size(); k++)
      {
        if (item_vec_[k]->getParentID() == coor->getId())
        {
          setItemBroAndChidrenTransparency(item_vec_[k], highlight, transparency);
        }
      }
    }
  }

  //孩子
  for (int k = 0; k < item_vec_.size(); k++)
  {
    if (item_vec_[k]->getParentID() == item->getId())
    {
      setItemBroAndChidrenTransparency(item_vec_[k], highlight, transparency);
    }
  }

  for (int k = 0; k < coor_vec_.size(); k++)
  {
    if (coor_vec_[k]->getParentID() == item->getId())
    {
      setItemBroAndChidrenTransparency(coor_vec_[k], highlight, transparency);
    }
  }

}

int PainterScene::setHorizonGridSizeThread(int num, float density)
{
  auto fun = [=]()
  {
    return setHorizonGridSize(num, density);
  };
  return configureMessage(fun);
}

void PainterScene::setCameraRotationPoint()
{
  glm::vec3 target_position = coordinateTransformation(false);

  setCameraRotationPoint(target_position.x, target_position.y, target_position.z);
}

void PainterScene::setCameraRotationPoint(float x, float y, float z)
{
  if (z_percent_ == 0 || z_percent_ == 1)
  {
    return;
  }

  painter_viewer_->setCameraRotationPoint(x, y, z);
}

void PainterScene::captureTranslation(int x_pos, int y_pos)
{
  if (!current_item_)
  {
    return;
  }

  glm::vec3 normal = getCursorPositionNormal(x_pos, y_pos);
  auto base_item = searchItemById(current_item_->getBaseID());

  updateSurfaceCaptureObject(base_item);

  updateSurfaceCaptureUrdfModel();

  //根据法线进行变换
  float nor[3] = { normal.x, normal.y, normal.z };

  glm::mat4 transform = getNormalTransformMatrix(nor);
  //glm::mat4 transform = getAxisTransformMatrixByAxisType(nor,display_utils::AxisType::AXIS_Z);

  //通用测试
  if (base_item && base_item->getType() != display_utils::ITEM_LINK_STL)
  {
    if (is_frist_capture_move_)
    {
      //捕捉状态下选中后将物体的原点移到光标点位置避免穿模
      glm::vec3 origin_position = current_item_->getItemPosition();
      glm::vec3 diff = cursor_point_ - origin_position;
      moveObject(base_item->getId(), diff);
      is_frist_capture_move_ = false;
    }

    // 先变回原点
    glm::vec3 position = base_item->getItemPosition();
    glm::mat4 transToOrigin = glm::translate(glm::mat4(1.0f), -position);
    glm::mat4 transToBack = glm::translate(glm::mat4(1.0f), position);

    glm::mat4 model = transToBack * transform;

    //沿法线方向平移一点点
    glm::mat4 trans = glm::translate(glm::mat4(1.0f), glm::vec3(normal.x * 0.001, normal.y * 0.001,
      normal.z * 0.001));
    combinedObjectstranform(base_item->getId(), model);

    //处理缩放的问题
    if (combined_objs_.size() == 1)
    {
      for (auto& obj : combined_objs_)
      {
        glm::vec3 position = obj->getItemPosition();
        glm::mat4 transToOrigin = glm::translate(glm::mat4(1.0f), -position);
        glm::mat4 scale = obj->getScaleMatrix();
        glm::mat4 transToBack = glm::translate(glm::mat4(1.0f), position);
        obj->setModelmatrix(transToBack * scale * transToOrigin * obj->getModelMatrix());
      }
    }
  }

  if (current_item_ && current_item_->getType() == display_utils::ITEM_LINK_STL)
  {

    auto robot_model = searchModelById(current_item_->getParentID());

    if (is_frist_capture_move_)
    {
      //捕捉状态下选中后将物体的原点移到光标点位置避免穿模
      glm::vec3 origin_position = robot_model->getItemPosition();
      glm::vec3 diff = cursor_point_ - origin_position;
      moveObject(current_item_->getParentID(), diff);
      is_frist_capture_move_ = false;
    }

    // 先变回原点
    glm::vec3 position = robot_model->getItemPosition();
    glm::mat4 transToOrigin = glm::translate(glm::mat4(1.0f), -position);
    glm::mat4 transToBack = glm::translate(glm::mat4(1.0f), position);
    glm::mat4 model = transToBack * transform;

    if (robot_model)
    {
      dynamic_cast<GraphicUrdfModel*>(robot_model)->applyMatrixToAllLinks2(model);
    }

  }
}

void PainterScene::changeZoom(int zoom_type)
{
  glm::vec3 middle_point = painter_viewer_->camera_.Target;

  if (zoom_type == 0)
  {
    caculateItemsMiddlePoint(middle_point, nullptr, false);
  }
  else
  {
    caculateItemsMiddlePoint(middle_point, nullptr);
  }
  //根据中心点设置目标点
  if (std::isnan(middle_point.x) || std::isnan(middle_point.y) || std::isnan(middle_point.z))
  {
    middle_point = { 0.0,0.0,0.0 };
  }

  //计算包围盒的斜边
  GraphicItemBase* selected_item = nullptr;
  std::vector<float> big_vec;

  if (zoom_type == 0)
  {
    for (auto item : item_vec_)
    {
      if (item->getType() != ITEM_GRID_LINE &&
        item->getType() != ITEM_HORIZON_GRID_LINE &&
        item->getType() != ITEM_LINE &&
        item->getType() != ITEM_COOR_LINE_CUSTOM &&
        item->getType() != ITEM_COOR_SPHERE_CUSTOM &&
        item->getType() != ITEM_COOR_LINE_CORNER &&
        item->getType() != ITEM_COOR_LINE_WORLD &&
        (operator_ && !operator_->isPartofOperator(item)))
      {
        selected_item = item;
        for (decltype(item->getFloatVertices().size()) i = 0; i < item->getFloatVertices().size();
          i += item->getLayoutSize() / 4)
        {
          auto vertex = item->getModelMatrix() * glm::vec4(item->getFloatVertices()[i],
            item->getFloatVertices()[i + 1], item->getFloatVertices()[i + 2], 1);

          big_vec.push_back(vertex[0]);
          big_vec.push_back(vertex[1]);
          big_vec.push_back(vertex[2]);
        }
      }
    }
  }
  else
  {
    for (auto item : item_vec_)
    {
      if (item->getIsSelected() && item->getType() != ITEM_GRID_LINE)
      {
        selected_item = item;

        for (decltype(item->getFloatVertices().size()) i = 0; i < item->getFloatVertices().size();
          i += item->getLayoutSize() / 4)
        {
          auto vertex = item->getModelMatrix() * glm::vec4(item->getFloatVertices()[i],
            item->getFloatVertices()[i + 1], item->getFloatVertices()[i + 2], 1);

          big_vec.push_back(vertex[0]);
          big_vec.push_back(vertex[1]);
          big_vec.push_back(vertex[2]);
        }
      }
    }
  }

  if (!selected_item && zoom_type == 1)
  {
    return;
  }
  //计算包围球半径
  glm::vec2 x, y, z;

  geometry_math_.caculateMaxAndMinCoordinateValue(big_vec, x, y, z, 3);

  float bound_r = glm::distance(glm::vec3(x[0], y[0], z[0]), glm::vec3(x[1], y[1], z[1])) / 2 * 1.5;

  float distance = 1.5f * bound_r / tan(glm::radians(painter_viewer_->camera_.Zoom));

  glm::vec3 direction_vec = glm::normalize(painter_viewer_->camera_.Front);

  glm::vec3 off_set = distance * direction_vec;

  painter_viewer_->camera_.Target += middle_point - off_set;

  //设置旋转一次
  painter_viewer_->camera_.Position -= painter_viewer_->camera_.Target;
  painter_viewer_->camera_.Position.x = painter_viewer_->camera_.R * sin(painter_viewer_->camera_.Yaw) * cos(painter_viewer_->camera_.Pitch);
  painter_viewer_->camera_.Position.y = painter_viewer_->camera_.R * sin(painter_viewer_->camera_.Pitch);
  painter_viewer_->camera_.Position.z = painter_viewer_->camera_.R * cos(painter_viewer_->camera_.Yaw) * cos(painter_viewer_->camera_.Pitch);
  painter_viewer_->camera_.Position += painter_viewer_->camera_.Target;
  painter_viewer_->camera_.Front = glm::normalize(painter_viewer_->camera_.Target - painter_viewer_->camera_.Position);
}

bool PainterScene::bindObjThread(OBJ_ID first_id, OBJ_ID second_id, OBJ_ID base_id)
{
  auto fun = [=]()
  {
    return bindObj(first_id, second_id, base_id);
  };
  return configureMessage(fun);
}

bool PainterScene::bindObj(OBJ_ID first_id, OBJ_ID second_id, OBJ_ID base_id)
{
  GraphicObject* item1 = searchAllGraphicObject(first_id);
  GraphicObject* item2 = searchAllGraphicObject(second_id);

  if (!item1 || !item2)
  {
    std::cout << "please provide correct object's id" << std::endl;
    return false;
  }

  item1->bindItem(second_id);
  item2->bindItem(first_id);
  item1->setBaseID(base_id);
  item2->setBaseID(base_id);

  glm::mat4 to_base_trans = glm::mat4(1.0f);

  GraphicObject* base_obj = searchAllGraphicObject(base_id);

  if (base_obj)
  {

    glm::mat4 base_matrix = base_obj->getModelMatrix();

    to_base_trans = glm::inverse(base_matrix) * item1->getModelMatrix();

    item1->setToBaseTransform(to_base_trans);

    to_base_trans = glm::inverse(base_matrix) * item2->getModelMatrix();

    item2->setToBaseTransform(to_base_trans);

  }

  return true;
}

bool PainterScene::appendBindObj(OBJ_ID id, OBJ_ID base_id)
{
  if (id == base_id)return true;
  if (auto base_obj = searchAllGraphicObject(base_id))
  {
    glm::mat4 to_base_trans = glm::mat4(1.0f);

    glm::mat4 base_matrix = base_obj->getModelMatrix();
    if (auto coor = searchCoorById(id))
    {

      to_base_trans = glm::inverse(base_matrix) * coor->getModelMatrix();

      coor->setToBaseTransform(to_base_trans);

      coor->setBaseID(base_id);
      for (int i = 0; i < item_vec_.size(); i++)
      {
        if (item_vec_[i]->getBaseID() == base_id && item_vec_[i]->getId() != id)
        {
          item_vec_[i]->bindItem(id);
          coor->bindItem(item_vec_[i]->getId());
        }
      }

      for (int i = 0; i < coor_vec_.size(); i++)
      {
        if (coor_vec_[i]->getBaseID() == base_id && coor_vec_[i]->getId() != id)
        {
          coor_vec_[i]->bindItem(id);
          coor->bindItem(coor_vec_[i]->getId());
        }
      }
    }
    else if (auto item = searchItemById(id))
    {

      to_base_trans = glm::inverse(base_matrix) * item->getModelMatrix();

      item->setToBaseTransform(to_base_trans);

      item->setBaseID(base_id);

      for (int i = 0; i < item_vec_.size(); i++)
      {
        if (item_vec_[i]->getBaseID() == base_id && item_vec_[i]->getId() != id)
        {
          item_vec_[i]->bindItem(id);
          item->bindItem(item_vec_[i]->getId());
        }
      }

      for (int i = 0; i < coor_vec_.size(); i++)
      {
        if (coor_vec_[i]->getBaseID() == base_id && coor_vec_[i]->getId() != id)
        {
          coor_vec_[i]->bindItem(id);
          item->bindItem(coor_vec_[i]->getId());
        }
      }
    }
    else
    {
      return false;
    }
  }

  return true;
}

bool PainterScene::romoveBindObj(OBJ_ID id, OBJ_ID base_id)
{
  if (id == base_id)return true;
  if (auto obj = searchAllGraphicObject(base_id))
  {
    if (auto coor = searchCoorById(id))
    {
      coor->setBaseID(coor->getId());
      for (int i = 0; i < item_vec_.size(); i++)
      {
        if (item_vec_[i]->getBaseID() == base_id && item_vec_[i]->getId() != id)
        {
          item_vec_[i]->unbindItem(id);
          coor->unbindItem(item_vec_[i]->getId());
        }
      }

      for (int i = 0; i < coor_vec_.size(); i++)
      {
        if (coor_vec_[i]->getBaseID() == base_id && coor_vec_[i]->getId() != id)
        {
          coor_vec_[i]->unbindItem(id);
          coor->unbindItem(coor_vec_[i]->getId());
        }
      }
    }
    else if (auto item = searchItemById(id))
    {
      item->setBaseID(item->getId());

      for (int i = 0; i < item_vec_.size(); i++)
      {
        if (item_vec_[i]->getBaseID() == base_id && item_vec_[i]->getId() != id)
        {
          item_vec_[i]->unbindItem(id);
          item->unbindItem(item_vec_[i]->getId());
        }
      }

      for (int i = 0; i < coor_vec_.size(); i++)
      {
        if (coor_vec_[i]->getBaseID() == base_id && coor_vec_[i]->getId() != id)
        {
          coor_vec_[i]->unbindItem(id);
          item->unbindItem(coor_vec_[i]->getId());
        }
      }
    }
    else
    {
      return false;
    }
  }

  return true;
}

bool PainterScene::unbindObj(OBJ_ID first_id, OBJ_ID second_id)
{
  GraphicObject* item1 = searchAllGraphicObject(first_id);
  GraphicObject* item2 = searchAllGraphicObject(second_id);

  if (!item1 || !item2)
  {
    std::cout << "please provide correct object's id" << std::endl;
    return false;
  }

  item1->unbindItem(second_id);
  item2->unbindItem(first_id);

  if (item1->getBaseID() == second_id)
  {
    item1->setBaseID(item1->getId());
  }

  if (item2->getBaseID() == first_id)
  {
    item2->setBaseID(item2->getId());
  }

  return true;
}

int PainterScene::unBindObjByBaseId(OBJ_ID base_id)
{
  std::vector<int> bind_vec;
  bool is_find = false;

  for (int i = 0; i < item_vec_.size(); i++)
  {
    if (item_vec_[i]->getBaseID() == base_id)
    {
      bind_vec.push_back(item_vec_[i]->getId());
      item_vec_[i]->setBaseID(item_vec_[i]->getId());
      is_find = true;
    }
  }

  for (int i = 0; i < coor_vec_.size(); i++)
  {
    if (coor_vec_[i]->getBaseID() == base_id)
    {
      bind_vec.push_back(coor_vec_[i]->getId());
      coor_vec_[i]->setBaseID(coor_vec_[i]->getId());
      is_find = true;
    }
  }

  bind_vec.push_back(base_id);

  //unbind
  for (int i = 0; i < item_vec_.size(); i++)
  {
    auto item = std::find(bind_vec.begin(), bind_vec.end(), item_vec_[i]->getId());

    if (item != bind_vec.end())
    {
      for (int j = 0; j < bind_vec.size(); j++)
      {
        item_vec_[i]->unbindItem(bind_vec[j]);
      }
    }
  }

  for (int i = 0; i < coor_vec_.size(); i++)
  {
    auto item = std::find(bind_vec.begin(), bind_vec.end(), coor_vec_[i]->getId());

    if (item != bind_vec.end())
    {
      for (int j = 0; j < bind_vec.size(); j++)
      {
        coor_vec_[i]->unbindItem(bind_vec[j]);
      }
    }
  }


  return is_find ? RP3D_NO_ERROR : RP3D_OBJECT_NOT_FOUND;
}

GraphicObject* PainterScene::searchAllGraphicObject(OBJ_ID id)
{
  if (auto item = searchItemById(id))
  {
    return item;
  }

  if (auto item = searchGridById(id))
  {
    return item;
  }

  if (auto item = searchModelById(id))
  {
    return item;
  }

  if (auto item = searchCoorById(id))
  {
    return item;
  }

  if (auto item = searchMeasureToolById(id))
  {
    return item;
  }

  return nullptr;
}

bool PainterScene::setObjectType(OBJ_ID id, display_utils::ItemType obj_type)
{
  if (auto item = searchAllGraphicObject(id))
  {
    item->setType(obj_type);
    return true;
  }

  return false;
}

bool PainterScene::getObjectType(OBJ_ID id, display_utils::ItemType* obj_type)
{
  if (auto item = searchAllGraphicObject(id))
  {
    *obj_type = item->getType();
    return true;
  }

  return false;
}

void PainterScene::pointSelectCallFun(POINT_SELECT_CALLBACK* callback, void* p)
{
  point_select_callback_ = *callback;
  point_select_pointer_ = p;
}

void PainterScene::frameSelectCallFun(FRAME_SELECT_CALLBACK* callback, void* p)
{
  frame_select_callback_ = *callback;
  frame_select_pointer_ = p;
}

void PainterScene::mouseButtonCallFun(MOUSE_BUTTON_CALLBACK* callback, void* p)
{
  mouse_button_callback_ = *callback;
  mouse_button_pointer_ = p;
}

void PainterScene::rotateCallFun(ROTATE_CALLBACK* callback, void* p)
{
  rotate_callback_ = *callback;
  rotate_pointer_ = p;
}

void PainterScene::surfaceCaptureCallFun(SURFACE_CAPTURE_CALLBACK* callback, void* p)
{
  surface_capture_callback_ = *callback;
  surface_capture_pointer_ = p;
}

void PainterScene::setRenderable(int id, bool enable)
{
  auto obj = searchAllGraphicObject(id);
  if (obj)
  {
    obj->setRenderAble(enable);
  }
}

void PainterScene::setAllRenderable(bool enable)
{
  for (int i = 0; i < item_vec_.size(); i++)
  {
    if (operator_ && operator_->isPartofOperator(item_vec_[i]))
    {
      //3D操作器
      continue;
    }
    else if (item_vec_[i]->getType() == display_utils::ITEM_HORIZON_GRID_LINE ||
      item_vec_[i]->getType() == display_utils::ITEM_COOR_LINE_WORLD ||
      item_vec_[i]->getType() == display_utils::ITEM_COOR_LINE_CORNER ||
      item_vec_[i]->getType() == display_utils::ITEM_COOR_LINE_CUSTOM ||
      item_vec_[i]->getType() == display_utils::ITEM_COOR_SPHERE_CUSTOM)
    {
      //地平面上的网格线及坐标系轴
      continue;
    }
    //过滤操作器，过滤自定义坐标系，过滤地平面网格，过滤世界坐标系
    item_vec_[i]->setRenderAble(enable);
  }

  for (int i = 0; i < coor_vec_.size(); i++)
  {
    coor_vec_[i]->setRenderAble(enable);
  }
}
