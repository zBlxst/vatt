// -*- lsst-c++ -*-

#ifndef _GRAPHIC_COMPONENT_HPP
#define _GRAPHIC_COMPONENT_HPP

#include "Vector2d.hpp"
#include "components/Component.hpp"
#include <SFML/Graphics.hpp>
#include <filesystem>
#include <map>
#include <string>

class RectangleEntity;

#ifdef _WIN32
typedef std::string filesystem_path;
#else
typedef std::filesystem::path filesystem_path;
#endif

/**
 * This component provides methods for game objects
 * that use textures to display.
 */
class GraphicComponent : public Component {

public:
  /**
   * Construct a new GraphicComponent object
   *
   * @param path The path of the texture that will appear
   * at the location of the rectangle entity to display.
   */
  GraphicComponent();

  void nextFrame();
  sf::Texture &getTexture();
  void setTexture(const filesystem_path &path);
  void animate(const std::vector<filesystem_path> &paths, int framesPerTexture);
  void setAnimationFrame(int id);

  void load(const filesystem_path &path);
  void load(const std::vector<filesystem_path> &paths);

private:
  std::map<filesystem_path, sf::Texture> m_textures;

  unsigned int m_frame_per_texture = 1;
  std::vector<filesystem_path> m_paths;
  unsigned int m_current_animation_frame = 0;
  unsigned int m_frame_count = 0;

  bool isLoaded(const filesystem_path &path) const;
};

#endif
