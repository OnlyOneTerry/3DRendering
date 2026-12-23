#include "painterEngine/GraphicItemText.h"
#include <ft2build.h>
#include <freetype/freetype.h>
#include <freetype/ftglyph.h>
#ifdef _MSC_VER
#include <direct.h>
#else
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#endif
#include <iostream>

GraphicItemText::GraphicItemText(glm::vec4 color) :
  GraphicItemBase(color)
{
}

GraphicItemText::~GraphicItemText()
{

}

void GraphicItemText::loadFacesByASCII()
{
  // FreeType
  // --------
  FT_Library ft;

  // All functions return a value different than 0 whenever an error occurred
  if (FT_Init_FreeType(&ft))
  {
    std::cout << "ERROR::FREETYPE: Could not init FreeType Library" << std::endl;
    return;
  }

  std::string base_dir = "";
#ifdef  _MSC_VER
  char* path = std::getenv("USERPROFILE");
  base_dir = path + std::string("/resources/");
#else
  char* path = std::getenv("HOME");
  base_dir = path + std::string("/resources/");
#endif

  // find path to font
  std::string font_name = std::string(base_dir + "fonts/simsun.ttc");

  if (font_name.empty())
  {
    std::cout << "ERROR::FREETYPE: Failed to load font_name" << std::endl;
    return;
  }

  // load font as face
  FT_Face face;

  if (FT_New_Face(ft, font_name.c_str(), 0, &face))
  {
    std::cout << "ERROR::FREETYPE: Failed to load font" << std::endl;
    return ;
  }
  else
  {
    // set size to load glyphs as
    FT_Set_Pixel_Sizes(face, 0, 48);
    // disable byte-alignment restriction
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    // load first 128 characters of ASCII set
    for (unsigned char c = 0; c < 128; c++)
    {
      // Load character glyph
      if (FT_Load_Char(face, c, FT_LOAD_RENDER))
      {
        std::cout << "ERROR::FREETYTPE: Failed to load Glyph" << std::endl;
        continue;
      }

      // generate texture
      unsigned int texture;
      glGenTextures(1, &texture);
      glBindTexture(GL_TEXTURE_2D, texture);
      glTexImage2D(
        GL_TEXTURE_2D,
        0,
        GL_RED,
        face->glyph->bitmap.width,
        face->glyph->bitmap.rows,
        0,
        GL_RED,
        GL_UNSIGNED_BYTE,
        face->glyph->bitmap.buffer
      );
      // set texture options
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
      // now store character for later use
      display_utils::Character character =
      {
        texture,
        glm::ivec2(face->glyph->bitmap.width, face->glyph->bitmap.rows),
        glm::ivec2(face->glyph->bitmap_left, face->glyph->bitmap_top),
        face->glyph->advance.x
      };

      characters_.insert(std::pair<char, display_utils::Character>(c, character));
    }

    glBindTexture(GL_TEXTURE_2D, 0);
  }

  // destroy FreeType once we're finished
  FT_Done_Face(face);
  FT_Done_FreeType(ft);
}

void GraphicItemText::loadFacesByUnicode()
{
   FT_Library ft;

  if (FT_Init_FreeType(&ft))
  {
    std::cout << "ERROR::FREETYPE: Could not init FreeType Library" << std::endl;
    return;
  }

  std::string base_dir = "";
#ifdef  _MSC_VER
  char* path = std::getenv("USERPROFILE");
  base_dir = path + std::string("/resources/");
#else
  char* path = std::getenv("HOME");
  base_dir = path + std::string("/resources/");
#endif

  // find path to font
  std::string font_name = std::string(base_dir + "fonts/simsun.ttc");

  if (font_name.empty())
  {
    std::cout << "ERROR::FREETYPE: Failed to load font_name" << std::endl;
    return;
  }
  // load font as face
  FT_Face face;

  if (FT_New_Face(ft, font_name.c_str(), 0, &face))
  {
    std::cout << "ERROR::FREETYPE: Failed to load font" << std::endl;
  }
  else
  {
    // set size to load glyphs as
    FT_Set_Pixel_Sizes(face, 0, 48);
    if (FT_Select_Charmap(face, ft_encoding_unicode))
    {
      std::cout << "ERROR:FT_Select_Charmap" << std::endl;
    }
    // disable byte-alignment restriction
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    for (int i = 0; i < ch_size_; i++)
    {
      // Load character glyph
      if (FT_Load_Glyph(face, FT_Get_Char_Index(face, ch_txt_[i]), FT_LOAD_RENDER))
      {
        std::cout << "ERROR::FREETYTPE: Failed to load Glyph" << std::endl;
        continue;
      }

      // generate texture
      unsigned int texture;
      glGenTextures(1, &texture);
      glBindTexture(GL_TEXTURE_2D, texture);
      glTexImage2D(
        GL_TEXTURE_2D,
        0,
        GL_RED,
        face->glyph->bitmap.width,
        face->glyph->bitmap.rows,
        0,
        GL_RED,
        GL_UNSIGNED_BYTE,
        face->glyph->bitmap.buffer
      );

      // set texture options
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
      // now store character for later use
      display_utils::Character character =
      {
        texture,
        glm::ivec2(face->glyph->bitmap.width, face->glyph->bitmap.rows),
        glm::ivec2(face->glyph->bitmap_left, face->glyph->bitmap_top),
        face->glyph->advance.x
      };
      ch_characters_.push_back(character);
    }
    glBindTexture(GL_TEXTURE_2D, 0);
  }
  // destroy FreeType once we're finished
  FT_Done_Face(face);
  FT_Done_FreeType(ft);
}

void GraphicItemText::initVAOVBO()
{
  glGenVertexArrays(1, &vao_);
  glGenBuffers(1, &vbo_);
  glBindVertexArray(vao_);
  glBindBuffer(GL_ARRAY_BUFFER, vbo_);
  glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 6 * 4, NULL, GL_DYNAMIC_DRAW);
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), 0);
  glBindBuffer(GL_ARRAY_BUFFER, 0);
  glBindVertexArray(0);

}

void GraphicItemText::drawCall()
{
  if (!is_renderable_)
  {
    return;
  }

  shader_->use();
  glm::mat4  projection = glm::ortho(0.0f, static_cast<float>(scr_width_), 0.0f,
                                     static_cast<float>(scr_height_));
  shader_->setMat4("projection", projection);
  glm::vec2 viewport = {scr_width_,scr_height_};

  renderText(*shader_, ch_txt_, ch_size_, x_, y_, scale_, item_color_,viewport);
  renderText(*shader_, text_, x_, y_, scale_, item_color_);
}

void GraphicItemText::setAscIIText(const std::string& txt)
{
  text_ = txt;
}

void GraphicItemText::setUnicodeText(const wchar_t* text, int size)
{
  delete ch_txt_;
  ch_txt_ = nullptr;
  ch_txt_ = new wchar_t[size];
  ch_size_ = size;
  wcsncpy(ch_txt_, text, size);
}

void GraphicItemText::setOriginPos(float x, float y)
{
  x_ = x;
  y_ = y;
}

void GraphicItemText::setScale(float scale)
{
  scale_ = scale;
}

void GraphicItemText::setWindowSize(int width, int height)
{
  if (width <= 0 || height <= 0)
  {
    LOG_RPENGINE_ERROR("GraphicItemText::setWindowSize is must postive");
    return;
  }
  scr_width_ = width;
  scr_height_ = height;
}

wchar_t* GraphicItemText::getChineseStr()
{
  return ch_txt_;
}

int GraphicItemText::getChineseSize()
{
  return ch_size_;
}

void GraphicItemText::renderText(Shader& shader, std::string text, float x, float y, float scale,
                                 glm::vec3 color)
{
  shader.use();
  shader.setVec3("textColor", color);
  glActiveTexture(GL_TEXTURE0);
  glBindVertexArray(vao_);

  //iterate through all characters
  std::string::const_iterator c = text.begin();

  for (; c != text.end(); c++)
  {
    display_utils::Character ch = characters_[*c];
    float xpos = x + ch.Bearing.x * scale;
    float ypos = y - (ch.Size.y - ch.Bearing.y) * scale;

    float w = ch.Size.x * scale;
    float h = ch.Size.y * scale;

    //update VBO for each character
    float verteices[6][4] =
    {
      {xpos, ypos + h, 0.0, 0.0f},
      {xpos, ypos,    0.0f, 1.0f},
      {xpos + w, ypos, 1.0f, 1.0f},

      {xpos, ypos + h, 0.0f, 0.f},
      { xpos + w, ypos, 1.0f, 1.0f},
      {xpos + w, ypos + h, 1.0f, 0.0f}
    };
    //render glyph texture over quad
    glBindTexture(GL_TEXTURE_2D, ch.TextureID);
    //update content of VBO memory
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(verteices), verteices);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    //render quad
    glPolygonMode(GL_FRONT_AND_BACK,GL_FILL);
    glDrawArrays(GL_TRIANGLES, 0, 6);

    x += (ch.Advance >> 6) * scale;

  }

  glBindVertexArray(0);
  glBindTexture(GL_TEXTURE_2D, 0);
}

void GraphicItemText::renderText(Shader& shader, const wchar_t* text, int text_len, float x, float y, float scale, glm::vec3 color, glm::vec2 viewport)
{
  // 激活合适的渲染状态
  shader.use();
  shader.setVec3("textColor", color);

  for(int i = 0; i < ch_characters_.size(); i++)
  {
    display_utils::Character  ch = ch_characters_[i];
    GLfloat xpos = x + ch.Bearing.x * scale;
    GLfloat ypos = y - (ch.Size.y - ch.Bearing.y) * scale;

    GLfloat w = ch.Size.x * scale;
    GLfloat h = ch.Size.y * scale;

    // 当前字符的VBO
    GLfloat vertices[6][4] = {
            { xpos,     ypos + h,   0.0, 0.0 },
            { xpos,     ypos,       0.0, 1.0 },
            { xpos + w, ypos,       1.0, 1.0 },

            { xpos,     ypos + h,   0.0, 0.0 },
            { xpos + w, ypos,       1.0, 1.0 },
            { xpos + w, ypos + h,   1.0, 0.0 }
    };

    // 在方块上绘制字形纹理
    glBindVertexArray(vao_);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, ch.TextureID);
    // 更新当前字符的VBO
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    // 绘制方块
    glDrawArrays(GL_TRIANGLES, 0, 6);
    // 更新位置到下一个字形的原点，注意单位是1/64像素
    x += (ch.Advance >> 6) * scale; //(2^6 = 64)

  }
  glBindVertexArray(0);
  glBindTexture(GL_TEXTURE_2D, 0);
}
