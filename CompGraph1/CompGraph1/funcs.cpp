
#include "funcs.h"



bool loadFont(sf::Font &font) {
    if (!font.loadFromFile("GARABD.TTF"))
        return 0;
    else
        return 1;
}

float cos_triangle(float A, float B, float C) {
    return  (pow(A, 2) + pow(B, 2) - pow(C, 2)) / (2 * A * B);
}

sf::ConvexShape CreateTriangle(sf::Vector2f a, sf::Vector2f b, sf::Vector2f c) {
    sf::ConvexShape triangle;
    triangle.setPointCount(3);
    triangle.setOutlineColor(sf::Color::Black);
    triangle.setOutlineThickness(-2);
    triangle.setPoint(0, a);
    triangle.setPoint(1, b);
    triangle.setPoint(2, c);
    return triangle;
}

//curvature must be a number from 0 to 1, where 0 is a plain rectangle and 1 is an oval.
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

//The coordinates must be in the order of connecting them
sf::ConvexShape CreateShapeByCoordinates(std::vector<sf::Vector2f> coordinates) {
    sf::ConvexShape shape;
    shape.setPosition({ 0,0 });
    if (coordinates.size() == 0) {
        shape.setPointCount(1);
        shape.setPoint(0, { 0,0 });
        return shape;
    }

    shape.setPointCount(coordinates.size());
    for (int i = 0; i < coordinates.size(); i++)
        shape.setPoint(i, coordinates[i]);
    return shape;
}

float VectorLen(sf::Vector2f vec) {
    return sqrtf(vec.x * vec.x + vec.y * vec.y);
}

float TrAngleCos(sf::Vector2f vecA, sf::Vector2f vecB, sf::Vector2f vecC) {
    float a = VectorLen(vecA);
    float b = VectorLen(vecB);
    float c = VectorLen(vecC);

    return ((a * a + b * b - c * c) / (2 * a * b));
}

//returns 1 if points are valid, 0 if not.
bool getLinesVectors(sf::Vector2f n[6], sf::Vector2f A, sf::Vector2f B, sf::Vector2f C, sf::Vector2f D)
{
    bool state = 1;
    n[0] = A - B;
    n[1] = B - C;
    n[2] = C - D;
    n[3] = A - D;
    n[4] = A - C;
    n[5] = B - D;

    if (n[0].x == 0 && n[0].y == 0)  //Check if points are overlapping
        state = 0;
    else if (n[1].x == 0 && n[1].y == 0)
        state = 0;
    else if (n[2].x == 0 && n[2].y == 0)
        state = 0;
    else if (n[3].x == 0 && n[3].y == 0)
        state = 0;
    else if (n[4].x == 0 && n[4].y == 0)
        state = 0;
    else if (n[5].x == 0 && n[5].y == 0)
        state = 0;


    //if (fabs(TrAngleCos(n[0], n[1], n[2])) == 1)  //Check if points aren't on the same line
    //    state = 0;
    //else if (fabs(TrAngleCos(n[1], n[2], n[3])) == 1)
    //    state = 0;
    //else if (fabs(TrAngleCos(n[2], n[3], n[0])) == 1)
    //    state = 0;
    //else if (fabs(TrAngleCos(n[3], n[0], n[1])) == 1)
    //    state = 0;

    return state;
}

bool is_parallelogram(sf::Vector2f A, sf::Vector2f B, sf::Vector2f C, sf::Vector2f D, int& i, int& j) {
    sf::Vector2f n[6]{};
    if (!getLinesVectors(n, A, B, C, D));


    i = 0;
    j = 1;
    int i1 = 0, j1 = 0;
    while (i < 6)
    {
        for (j = i + 1; j < 6; j++)
            if (n[i].x / n[j].x == n[i].y / n[j].y) //look for the first 2 parallel vectors
                break;

        if (j == 6)
            i++;
        else
            break;
    }

    if (i == 6 || (i == 4 && j == 5) || i == 5) //if not any return 0
        return 0;
    else
    {
        i1 = i;
        for (j1 = j + 1; j1 < 6; j1++)
            if (n[i1].x / n[j1].x == n[i1].y / n[j1].y) //
                break;
        if (j1 == 6)
        {
            i1++;
            while (i1 < 6)
            {
                for (j1 = i1 + 1; j1 < 6; j1++)
                    if (n[i1].x / n[j1].x == n[i1].y / n[j1].y) //look for the second two parallel vectors
                        break;

                if (j == 6)
                    i1++;
                else
                    break;
            }
            if (i1 == 6 || i1 == 5)
                return 0;
            else
                return 1;
        }
        else
            return 1;
    }

    return 0;
}

sf::Vector2f LastParallelogramPoint(sf::Vector2f a, sf::Vector2f b, sf::Vector2f c, short option) {

    if (option < 1 || option > 3)
        option = 1;

    switch (option)
    {
    case 1: // (a;b) - symmetry line
        return c + (b - a);

    case 2: // (b;c) - symmetry line
        return a + (c - b);

        // (a;c) - symmetry line
    case 3:
        return b + (a - c);

    }
}

std::vector<sf::Vector2f> getOrderedPoints_parallelogram(sf::Vector2f A, sf::Vector2f B, sf::Vector2f C, short option) {
    if (option < 1 || option > 3)
        option = 1;

    sf::Vector2f D = LastParallelogramPoint(A, B, C, option);

    switch (option) {
    case 1:
        return { A,B,D,C };

    case 2:
        return { A,B,C,D };

    case 3:
        return { A,C,B,D };
    }

}


bool CreateParallelogram(sf::ConvexShape& shape, sf::Vector2f A, sf::Vector2f B, sf::Vector2f C, short option) {
    if ((B.x - A.x) * (C.y - A.y) - (B.y - A.y) * (C.x - A.x) == 0)
        return 0;

    shape = CreateShapeByCoordinates(getOrderedPoints_parallelogram({ A.x,-A.y }, { B.x,-B.y }, { C.x,-C.y }, option));
    return 1;
}
