#include "HandleActions.hpp"


void adjustTriangle(sf::ConvexShape& triangle, Axis& axis, sf::Color triangleColor, sf::Color outlineColor) {
    triangle.setOutlineThickness(-2.f / axis.getM());
    triangle.setOutlineColor(outlineColor);
    triangle.setFillColor(triangleColor);
    triangle.setScale(axis.getM(), -axis.getM());
    triangle.setPosition(axis.getCentre());
}

void handleStartStop(Menu& menu, MessageBox& msgErr, TimeInfo& timeInfo, bool& to_draw, bool& is_moving) {
    std::vector<float>_params = menu.getParams();
    if (_params.size() == 0)
    {
        msgErr.setString(L"Fill all the prompts");
        msgErr.Call();
        return;
    }
    sf::Vector2f _points[3]{};
    sf::Vector2f sideVectors[3]{};
    for (int i = 0; i < 3; i++)
        _points[i] = { _params[i * 2], -_params[i * 2 + 1] };
    for (int i = 0; i < 3; i++) {
        if (_points[i] == _points[(i + 1) % 3])
        {
            msgErr.setString(L"Points must not overlap.");
            msgErr.Call();
            break;
        }
        sideVectors[i] = _points[i] - _points[(i + 1) % 3];
    }
    if (!to_draw)
        return;
    if (sideVectors[0].x / sideVectors[1].x == sideVectors[0].y / sideVectors[1].y)
    {
        msgErr.setString(L"Points must not be on the same line.");
        msgErr.Call();
        return;
    }
    if (_params[6] == 0)
    {
        msgErr.setString(L"Time can't be zero.");
        msgErr.Call();
        return;
    }
    if (_params[7] == 0)
    {
        msgErr.setString(L"Scale Factor can't be zero.");
        msgErr.Call();
        return;
    }


    is_moving = !is_moving;
    if (is_moving)
        timeInfo.timer.restart();
    else 
        timeInfo.manualTimer = timeInfo.lastTimerClock;
}

void handleTextEntered(sf::RenderWindow& window, Menu& menu, Axis& axis, sf::ConvexShape& triangle, std::vector<float>& params, std::vector<sf::Vector2f>& points, TimeInfo& timeInfo, sf::Vector2f changeMatrix[2], bool& to_draw, bool& is_moving) {
    to_draw = 1;
    params = menu.getParams();
    if (!params.size())
    {
        is_moving = 0;
        to_draw = 0;
        timeInfo.manualTimer = timeInfo.lastTimerClock;
        return;
    }
    sf::Vector2f sideVectors[3];
    for (int i = 0; i < 3; i++)
        points[i] = { params[i * 2], params[i * 2 + 1] };
    for (int i = 0; i < 3; i++) {
        if (points[i] == points[(i + 1) % 3])
        {
            to_draw = 0;
            timeInfo.manualTimer = timeInfo.lastTimerClock;
            is_moving = 0;
            break;
        }
        sideVectors[i] = points[i] - points[(i + 1) % 3];
    }
    if (!to_draw)
        return;
    if (sideVectors[0].x / sideVectors[1].x == sideVectors[0].y / sideVectors[1].y)
    {
        to_draw = 0;
        timeInfo.manualTimer = timeInfo.lastTimerClock;
        is_moving = 0;
        return;
    }
    if (params[6] == 0)
    {
        timeInfo.manualTimer = timeInfo.lastTimerClock;
        is_moving = 0;
    }
    else if (params[7] == 0)
    {
        timeInfo.manualTimer = timeInfo.lastTimerClock;
        is_moving = 0;
    }

    if (to_draw)
    {

        triangle = CreateShapeByCoordinates(getPointsInTime(timeInfo, points, changeMatrix, params[7], params[6], is_moving));
        adjustTriangle(triangle, axis, sf::Color::Cyan, sf::Color::Black);
        window.draw(triangle);
    }
}
