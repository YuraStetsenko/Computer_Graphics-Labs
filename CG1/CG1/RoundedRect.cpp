#include "RoundedRect.h"

constexpr double pi = 3.14159265358979323846;

void CreateRoundedRectangle(sf::ConvexShape& RoundedRect, sf::Vector2f Position, sf::Vector2f Size, float curvature, unsigned pointsPerRoundSide) {
    if (curvature < 0)
        curvature = 0;
    else if (curvature > 1)
        curvature = 1;
    if (pointsPerRoundSide == 0)
        pointsPerRoundSide = 1;

    RoundedRect.setPosition(Position);

    if (curvature == 0) {
        RoundedRect.setPointCount(4);
        RoundedRect.setPoint(0, Position);
        RoundedRect.setPoint(1, { Position.x + Size.x, Position.y });
        RoundedRect.setPoint(2, { Position.x + Size.x, Position.y + Size.y });
        RoundedRect.setPoint(3, { Position.x, Position.y + Size.y });
        return;
    }
    else if (curvature == 1) {
        RoundedRect.setPointCount(pointsPerRoundSide * 4);
        float angle;
        float xPoint;
        float yPoint;
        for (int i = 0; i < pointsPerRoundSide * 4; i++)
        {
            angle = (i * 2 * pi) / (pointsPerRoundSide * 4); // Angle between points
            xPoint = Position.x + Size.x / 2 + cos(angle) * (Size.x / 2);
            yPoint = Position.y + Size.y / 2 + sin(angle) * (Size.y / 2);
            RoundedRect.setPoint(i, sf::Vector2f(xPoint, yPoint));
        }
        return;
    }

    RoundedRect.setPointCount(pointsPerRoundSide * 4 + 4);
    sf::Vector2f RectVertices[4];
    RectVertices[0] = Position;
    RectVertices[1] = { Position.x + Size.x, Position.y };
    RectVertices[2] = { Position.x + Size.x, Position.y + Size.y };
    RectVertices[3] = { Position.x, Position.y + Size.y };

    float angle;
    float smallestHalfSide = std::min(Size.x, Size.y) / 2;
    sf::Vector2f newPoint;
    for (int i = 0; i < 4; i++)
    {
        sf::Vector2f relativeCentre = {
            RectVertices[i].x + curvature * (float)smallestHalfSide * ((i == 0 || i == 3) ? ((float)1) : ((float)-1)),
            RectVertices[i].y + curvature * (float)smallestHalfSide * ((i == 0 || i == 1) ? ((float)1) : ((float)-1))
        };
        for (int j = 0; j < pointsPerRoundSide; j++)
        {
            angle = ((2 - i) * pi / 2) - (j * pi / (2 * pointsPerRoundSide));
            newPoint = {
                relativeCentre.x + cos(angle) * curvature * smallestHalfSide,
                relativeCentre.y - sin(angle) * curvature * smallestHalfSide
            };
            RoundedRect.setPoint(i * pointsPerRoundSide + j + i, newPoint);
        }
        RoundedRect.setPoint(i * pointsPerRoundSide + pointsPerRoundSide + i, {
            RectVertices[i].x + ((i == 0 || i == 2) ? (curvature * smallestHalfSide * ((i == 0) ? (1) : (-1))) : (0)),
            RectVertices[i].y + ((i == 1 || i == 3) ? (curvature * smallestHalfSide * ((i == 1) ? (1) : (-1))) : (0))
            });
    }
}
