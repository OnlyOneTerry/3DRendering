#include "painterEngine/GraphicModel.h"

GraphicModel::GraphicModel(display_utils::ModelType mType) : GraphicObject()
{
  model_type_ = mType;
}

GraphicModel::~GraphicModel()
{

}

display_utils::ModelType GraphicModel::getModelType()
{
  return model_type_;
}

int GraphicModel::roateObjectByAxis(float angle, display_utils::DirectionType axis_type,
                                    bool isRotation)
{
  return 0;
}

int GraphicModel::roateObjectByAxis(float angle, const glm::vec3& axis, bool isRotation)
{
  return 0;
}

void GraphicModel::transformByMatrix(glm::mat4& transform)
{

}

