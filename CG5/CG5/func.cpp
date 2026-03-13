#include "func.hpp"
#include "EditText.hpp"
#include "Axis.hpp"

//#include "Bezier.hpp"
//#include "ComboBox.hpp"
//#include "ListBox.hpp"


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

sf::Vector2f operator*(const sf::Vector2f& left,  sf::Vector2f right[2]) {
    return { left.x * right[0].x + left.y * right[1].x,left.x * right[0].y + left.y * right[1].y };
}

sf::Vector2f operator*(const sf::Vector2f& left, const sf::Vector2f& right) {
    return { left.x * right.x,left.y * right.y };
}

sf::Vector2f operator/(const sf::Vector2f& left, const sf::Vector2f& right) {
    if (right.x == 0)
    {
        if (right.y == 0)
            return { INFINITY, INFINITY };

        return { INFINITY, left.y / right.y };
    }
    else if (right.y == 0)
        return { left.x / right.x, INFINITY };

    return { left.x * right.x,left.y * right.y };
}

std::vector<sf::Vector2f> getPointsInTime(TimeInfo& timeInfo, std::vector<sf::Vector2f>& points, sf::Vector2f changeMatrix[2], float& scaleFactor, float& timeWindow, bool& is_moving) {
    std::vector<sf::Vector2f> drawnPoints(3, sf::Vector2f());
    sf::Vector2f fullyTransformedPoints[3]{};
    sf::Vector2f fullChangeMatrix[2] = { scaleFactor * changeMatrix[0], scaleFactor * changeMatrix[1] };
    if (is_moving)
    {
        float timerClock = timeInfo.manualTimer;
        timerClock += timeInfo.timer.getElapsedTime().asSeconds();
        if ((timerClock - timeInfo.evenClockPeriod * timeWindow) / timeWindow >= 1)
        {
            if (timeInfo.evenClockPeriod) {
                timeInfo.manualTimer = 0;
                timeInfo.timer.restart();
            }
            timeInfo.evenClockPeriod++;
            timeInfo.evenClockPeriod %= 2;
            timeInfo.direction = !timeInfo.direction;
        }
        timeInfo.time_place = fmod(timerClock, timeWindow) / timeWindow;
        timeInfo.lastTimerClock = timerClock;
    }

    for (int i = 0; i < 3; i++)
    {
        fullyTransformedPoints[i] = points[i] * fullChangeMatrix;
        drawnPoints[i] = points[i] + (fullyTransformedPoints[i] - points[i]) * ((timeInfo.direction) ? ((1 - timeInfo.time_place)) : ((timeInfo.time_place)));
    }
    return drawnPoints;
}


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

float VectorLen(sf::Vector2f vec) {
    return sqrtf(vec.x * vec.x + vec.y * vec.y);
}

float cos_triangle(float A, float B, float C) {
    return  (pow(A, 2) + pow(B, 2) - pow(C, 2)) / (2 * A * B);
}

bool loadFont(sf::Font& font) {
    return font.loadFromFile("GARABD.TTF");
}

unsigned factorial(unsigned x) {
    if (x == 0)
        return 1;
    if (x == 1 || x == 2)
        return x;

    unsigned result = x--;
    while (x != 1)
        result *= x--;

    return result;
}

long binomial(int n, int k) {
    return factorial(n) / (factorial(k) * factorial(n - k));
}

float polynomial_i(int i, int n, double t) {
    return binomial(n, i) * std::pow(1 - t, n - i) * std::pow(t, i);
}

sf::Vector2f computeBezierPointParam(std::vector<sf::Vector2f> control_Points, double t) {
    int n = control_Points.size() - 1;
    sf::Vector2f point;

    for (int i = 0; i <= n; ++i)
        point += polynomial_i(i, n, t) * control_Points[i];

    return point;
}

sf::Vector2f computeBezierPointMatrix(std::vector<sf::Vector2f> controlPoints, double t) {
    int n = controlPoints.size() - 1;
    sf::Vector2f point(0.0f, 0.0f);

    // Створюємо матрицю коефіцієнтів Бернштейна
    std::vector<std::vector<float>> matrix(n + 1, std::vector<float>(n + 1, 0.0f));

    // Ініціалізуємо перший стовпець матриці як 1
    for (int i = 0; i <= n; ++i) {
        matrix[i][0] = 1.0f;
    }

    // Обчислюємо решту матриці Бернштейна
    for (int i = 0; i <= n; ++i) {
        for (int j = 0; j <= i; ++j) {
            matrix[i][j] = binomial(i, j) * pow(t, j) * pow(1 - t, i - j);
        }
    }


    // Обчислюємо точку на кривій Безьє
    for (int i = 0; i <= n; ++i)
        point += matrix[n][i] * controlPoints[i];


    return point;
}

sf::Vector2f computeBezierPointRecursion(std::vector<sf::Vector2f> control_Points, double t)
{
    // Базовий випадок - якщо у нас лише одна контрольна точка, повертаємо її
    if (control_Points.size() == 1)
        return control_Points[0];


    std::vector<sf::Vector2f> newControlPoints;

    // Обчислюємо нові опорні точки
    for (int i = 0; i < control_Points.size() - 1; ++i) {
        double newX = (1 - t) * control_Points[i].x + t * control_Points[i + 1].x;
        double newY = (1 - t) * control_Points[i].y + t * control_Points[i + 1].y;
        newControlPoints.push_back({ (float)newX, (float)newY });
    }

    // Рекурсивно обчислюємо точку кривої Безьє
    return computeBezierPointRecursion(newControlPoints, t);
}



int EditText::timeCounter = 0;
sf::Clock EditText::vertscore_tick;
std::wstring EditText::str;
EditText* EditText::current = NULL;
std::set<EditText*> EditText::All;


////