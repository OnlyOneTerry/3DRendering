#include "GraphicItemPoint.h"

class GraphicItemToolPoint : public GraphicItemPoint
{
public:
  GraphicItemToolPoint(glm::vec4 color = glm::vec4(1.0f, 1.0f, 0.0f, 1.0f));
  ~GraphicItemToolPoint();

  void setBelongToItem(GraphicItemBase* m_unique_belong_to_item);

  std::vector<float> getCurrentFloatVertices();

  GraphicItemBase* getBelongToItem();

private:
  GraphicItemBase* m_unique_belong_to_item_ = nullptr;

};