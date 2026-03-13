#include "Axis.hpp"
#include "Menu.hpp"
#include "MessageBox.hpp"

void adjustTriangle(sf::ConvexShape& triangle, Axis& axis, sf::Color triangleColor, sf::Color outlineColor);

void handleStartStop(Menu& menu, MessageBox& msgErr, TimeInfo& timeInfo, bool& to_draw, bool& is_moving);

void handleTextEntered(sf::RenderWindow& window, Menu& menu, Axis& axis, sf::ConvexShape& triangle, std::vector<float>& params, std::vector<sf::Vector2f>& points, TimeInfo& timeInfo, sf::Vector2f changeMatrix[2], bool& to_draw, bool& is_moving);
