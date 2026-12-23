#ifndef CAMERA_H
#define CAMERA_H

#define GLM_ENABLE_EXPERIMENTAL

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <glm/gtx/quaternion.hpp>
#include <glm/gtc/quaternion.hpp>

#include <vector>
#include <ctype.h>
#include <iostream>
#define M_PI 3.14159265358979323846

// Defines several possible options for camera movement. Used as abstraction to stay away from window-system specific input methods
enum Camera_Movement
{
  FORWARD,
  BACKWARD,
  LEFT,
  RIGHT
};

// Default camera values
const float YAW = 0.0f;
const float PITCH = 0.0f;
const float SPEED = 10.5f;
const float SENSITIVITY = 0.01f;
const float ZOOM = 40.0f;


// An abstract camera class that processes input and calculates the corresponding Euler Angles, Vectors and Matrices for use in OpenGL
class Camera
{
public:

  // constructor with vectors
  Camera(glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f),
         float yaw = YAW, float pitch = PITCH) : Front(glm::vec3(0.0f, 0.0f, -1.0f)), MovementSpeed(SPEED),
    MouseSensitivity(SENSITIVITY), Zoom(ZOOM)
  {
    Position = position;
    WorldUp = up;
    Yaw = yaw;
    Pitch = pitch;
    R = pow(pow(Position.z, 2) + pow(Position.y, 2) + pow(Position.x, 2), 0.5);

    Front = glm::normalize(Target - position);
    // also re-calculate the Right and Up vector
    Right = glm::normalize(glm::cross(Front,
                                      WorldUp));  // normalize the vectors, because their length gets closer to 0 the more you look up or down which results in slower movement.
    Up = glm::normalize(glm::cross(Right, Front));
  }
  // constructor with scalar values
  Camera(float posX, float posY, float posZ, float upX, float upY, float upZ, float yaw,
         float pitch) : Front(glm::vec3(0.0f, 0.0f, -1.0f)), MovementSpeed(SPEED),
    MouseSensitivity(SENSITIVITY), Zoom(ZOOM)
  {
    Position = glm::vec3(posX, posY, posZ);
    WorldUp = glm::vec3(upX, upY, upZ);
    Yaw = yaw;
    Pitch = pitch;
    R = pow(pow(Position.z, 2) + pow(Position.y, 2) + pow(Position.x, 2), 0.5);
    updateCameraVectors();
  }

  // returns the view matrix calculated using Euler Angles and the LookAt Matrix
  glm::mat4 GetViewMatrix()
  {
    //camera/view transformation
    return glm::lookAt(Position, Position + Front, Up);
    //return glm::ortho<float>(-100, (float)100, -100, (float)100, 0.1f, 100.0f);

  }

  // processes input received from any keyboard-like input system. Accepts input parameter in the form of camera defined ENUM (to abstract it from windowing systems)
  void ProcessKeyboard(Camera_Movement direction, float deltaTime)
  {
    glm::vec3 vec = Position - Target;
    float length = glm::length(vec);
    float velocity = MovementSpeed * deltaTime * (length / 10.0 + 0.1);

    if (direction == FORWARD)
    {
      Position += Front * velocity;
      R = pow(pow(Position.z, 2) + pow(Position.y, 2) + pow(Position.x, 2), 0.5);
    }

    if (direction == BACKWARD)
    {
      Position -= Front * velocity;
      R = pow(pow(Position.z, 2) + pow(Position.y, 2) + pow(Position.x, 2), 0.5);
    }

    if (direction == LEFT)
    {
      Position -= Right * velocity;
      Target -= Right * velocity;

      Position  -= Target;
      Position.x = R * sin(Yaw) * cos(Pitch);
      Position.y = R * sin(Pitch);
      Position.z = R * cos(Yaw) * cos(Pitch);
      Position += Target;
      Front = glm::normalize(Target - Position);
    }

    if (direction == RIGHT)
    {
      Position += Right * velocity;
      Target += Right * velocity;

      Position -= Target;
      Position.x = R * sin(Yaw) * cos(Pitch);
      Position.y = R * sin(Pitch);
      Position.z = R * cos(Yaw) * cos(Pitch);
      Position += Target;
      Front = glm::normalize(Target - Position);
    }

  }

  // processes input received from a mouse input system. Expects the offset value in both the x and y direction.
  void ProcessMouseMovement(float xoffset, float yoffset, GLboolean constrainPitch = true)
  {
    xoffset *= MouseSensitivity;
    yoffset *= MouseSensitivity;

    Yaw += xoffset;
    Pitch += yoffset;

    // make sure that when pitch is out of bounds, screen doesn't get flipped
    if (constrainPitch)
    {
      if (Pitch > 89.0f)
      {
        Pitch = 89.0f;
      }

      if (Pitch < -89.0f)
      {
        Pitch = -89.0f;
      }
    }

    // update Front, Right and Up Vectors using the updated Euler angles
    updateCameraVectors();
  }

  void ProcessMouseRotate(float xoffset, float yoffset,float delta_time)
  {
    //std::cout << "ProcessMouseRotate Position    is :" << Position.x <<" "<< Position.y << " " << Position.z <<
    //  std::endl;

    xoffset *= MouseSensitivity;
    yoffset *= MouseSensitivity;

    Yaw += xoffset;
    Pitch -= yoffset;
    // make sure that when pitch is out of bounds, screen doesn't get flipped

    if (Pitch > 150.0f * MouseSensitivity)
    {
      Pitch = 150.0f * MouseSensitivity;
    }

    if (Pitch < -150.0f * MouseSensitivity)
    {
      Pitch = -150.0f * MouseSensitivity;
    }

    Position -= Target;
    Position.x = (double)R * sin(Yaw) * cos(Pitch);
    Position.y = (double)R * sin(Pitch);
    Position.z = (double)R * cos(Yaw) * cos(Pitch);
    Position += Target;

    Front = glm::normalize(Target - Position);
    Right = glm::normalize(glm::cross(Front, WorldUp));
    Up = glm::normalize(glm::cross(Right, Front));

  }

  void updateCameraVectorsByQuat(float xoffset, float yoffset)
  {
    glm::mat4 ry = glm::rotate(glm::mat4(1.0f), glm::radians(xoffset * 0.3f), WorldUp);
    glm::mat4 rx = glm::rotate(glm::mat4(1.0f), glm::radians(yoffset * 0.3f), Right);

    glm::mat4 modeltemp = rx * ry;

    Position = modeltemp * glm::vec4(Position - Target, 1.0f);
    Position += Target;

    Front = modeltemp * glm::vec4(Front, 1.0f);
    Right = modeltemp * glm::vec4(Right, 1.0f);
    Right.y = 0.0f;
    Up = glm::normalize(glm::cross(Right, Front));
    Right = glm::normalize(glm::cross(Front, Up));
  }

  // processes input received from a mouse scroll-wheel event. Only requires input on the vertical wheel-axis
  void ProcessMouseScroll(float yoffset)
  {
    glm::vec3 vec = Position - Target;

    Position -= vec * 0.1f*yoffset;

    R = glm::length(Position - Target);
    return;
  }

  void scaleCameraByPos(const glm::vec3& pos,float percent,float yoffset)
  {

    float flag = yoffset > 0 ? 1.0 : -1.0;

    glm::vec3 vec = pos - Position;
    float length = glm::length(vec);
    Position += vec * percent * flag;

    glm::vec3 dir = pos+vec*0.01f - Target;
    Target +=  dir * percent * flag ;

    R = glm::length(Position - Target);
  }


  void updatePos(float x,float y,float deltaTime)
  {
#if 0
    glm::vec3 f =  Target - Position;
    float length = glm::length(f);
    float velocity = MovementSpeed * deltaTime * (length / 100.0 + 0.1);

    glm::mat4 rotate = glm::rotate(glm::mat4(1.0f), Pitch, Right);
    glm::vec3 front = rotate*glm::vec4(Front, 1.0f);
    glm::vec3 normal_front = glm::normalize(front);
    glm::vec3 normal_right = glm::normalize(Right);
    //float velocity = 0.5;

     glm::vec3 off_set = -y * normal_front + x * normal_right;

    Position += off_set*velocity;

    Target += off_set*velocity;
#else

    glm::vec3 normal_up = glm::normalize(Up);
    glm::vec3 normal_right = glm::normalize(Right);

    glm::vec3 front = Target - Position;

    float length = glm::length(front);
    float velocity =  deltaTime * (length / 50.0 + 0.1);

    glm::vec3 off_set = -y* normal_up + x * normal_right;

    Position += off_set * velocity;

    Target += off_set * velocity;
#endif
  }

  void setCameraPosition(float posX, float posY, float posZ, float upX, float upY, float upZ,
                         float yaw, float pitch)
  {
    Position = glm::vec3(posX, posY, posZ);
    WorldUp = glm::vec3(upX, upY, upZ);
    Yaw = yaw;
    Pitch = pitch;
    updateCameraVectors();
  }

  void resetPosition(float posX, float posY, float posZ)
  {
    Position = glm::vec3(posX, posY, posZ);
    WorldUp = glm::vec3(0.0f, 1.0f, 0.0f);
    updateCameraVectors();
  }

  // 获取相机参数
  void getCamera(glm::vec3& cameraPosition, glm::vec3& cameraTarget, glm::vec3& cameraUp)
  {
    cameraPosition = Position;
    cameraTarget = glm::normalize(Front + Position);
    cameraUp = Up;
  }

  void setCameraView(glm::vec3 cameraPosition, glm::vec3 cameraTarget, glm::vec3 cameraUp)
  {
    Position = cameraPosition;
    Target = cameraTarget;
    Front = glm::normalize(cameraTarget - cameraPosition);
    Up = cameraUp;
    R = glm::length(Position - Target);
  }

  float getFieldOfViewRadians()
  {
    return Zoom * (float)M_PI / 180.0f;
  }

  void setTarget(glm::vec3 rotation_point)
  {
    Target = rotation_point;
  }

  void setPositionMatrix(glm::mat4x4& position_matrix)
  {
    glm::vec4 pos(Position, 1.0f);
    pos = position_matrix * pos;
    Position = { pos.x, pos.y, pos.z };
    position_matrix_ = position_matrix;
  }

  glm::mat4x4& getPositionMatrix()
  {
    return position_matrix_;
  }

  void reset()
  {
    x_pos = 0;
    y_pos = 0;
  }

  void setPosition(float posX, float posY, int type)
  {
    x_pos += posX;
    y_pos += posY;

    switch (type)
    {
      case 0: // T
        Position = glm::vec3(x_pos * 0.02, Position.y, y_pos * 0.02);
        break;

      case 1: // F
        Position = glm::vec3(x_pos * 0.02, y_pos * 0.02, Position.z);
        break;

      case 2: // R
        Position = glm::vec3(Position.x, y_pos * 0.02, x_pos * 0.02);
        break;

      case 3: // P
        Position = glm::vec3(x_pos * 0.02, y_pos * 0.02, Position.z);
        break;

      default:
        break;
    }

  }
  //get the distance from camera to the Target
  float getDistanceToTarget()
  {
    glm::vec3 vec = Position - Target;
    float length = glm::length(vec);
    return length;
  }

  void setIsDisplayOrtho(bool ortho) { is_display_ortho_ = ortho; };
  bool getIsDisplayOrtho() { return is_display_ortho_; };

private:
  // calculates the front vector from the Camera's (updated) Euler Angles
  glm::mat4x4 position_matrix_;

  void updateCameraVectors()
  {
#if 1//注：此方式在任意旋转相机时会存在问题，目前在ProcessMouseRotate旋转的方式使用此方法。
    Front = glm::normalize(Target - Position);
    Right = glm::normalize(glm::cross(Front,WorldUp));  // normalize the vectors, because their length gets closer to 0 the more you look up or down which results in slower movement.
    Up = glm::normalize(glm::cross(Right, Front));
#endif
  }
  public:
  // camera Attributes
  glm::vec3 Position;
  glm::vec3 Front;
  glm::vec3 Up;
  glm::vec3 Right;
  glm::vec3 WorldUp;
  float R;
  // euler Angles
  float Yaw;
  float Pitch;
  // camera options
  float MovementSpeed;
  float MouseSensitivity;
  float Zoom;
  // 投影方法的选择
  bool is_display_ortho_=false;
  // 相机旋转目标点
  glm::vec3 Target = { 0, 0, 0 };

  float x_pos = 0, y_pos = 0;
};
#endif