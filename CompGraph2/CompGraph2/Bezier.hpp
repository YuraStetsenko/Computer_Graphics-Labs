#ifndef BEZIER_H_YURA
#define BEZIER_H_YURA

#include <SFML/Graphics.hpp>
#include <vector>
#include "func.hpp"

#define TIMEWINDOW_TO_SET_POINT 150 //in milliseconds

class Bezier {
private:
    sf::VertexArray controlPoints;
    sf::VertexArray drawnPoints;
    float t1 = 0;
    float t2 = 1;
    int steps = 100;

    unsigned PointsToPlot;
    sf::Color curveColor;
    sf::Color controlColor;
    sf::Clock pressed0at;
    sf::Clock pressed1at;
    unsigned fncIndx = 0;
    const wchar_t* methods[3] = {L"Recursion",L"Matrix",L"Parameter"};

    sf::CircleShape marker = sf::CircleShape(5.f);

    sf::Vector2f(*pBzrFunc[3])(std::vector<sf::Vector2f>, double) = { computeBezierPointRecursion, computeBezierPointMatrix, computeBezierPointParam };
    
    int getTimerClock() {
        return pressed0at.getElapsedTime().asMilliseconds();
    }
    
public:
    Bezier() = delete;
    Bezier(std::vector<sf::Vector2f> points, sf::Color CurveColor, sf::Color ControlColor, unsigned PtsToPlot): curveColor (CurveColor), controlColor (ControlColor), PointsToPlot (PtsToPlot) {
        
        if (PtsToPlot < 3)
            PtsToPlot = 3;
        
        controlPoints.setPrimitiveType(sf::LinesStrip);
        drawnPoints.setPrimitiveType(sf::LinesStrip);
        marker.setFillColor(ControlColor);

        if (points.size() == 0)
            return;


        for (auto IT = points.begin(); IT != points.end(); IT++)
            controlPoints.append(sf::Vertex(*IT, sf::Color::Red));

        double t;
        for (int i = 0; i <= PtsToPlot; i++) {
            t = i / (double)PtsToPlot;
            drawnPoints.append((*pBzrFunc[fncIndx])(points, t));
        }
    }

    int N_coeffM() {
        return controlPoints.getVertexCount() - 1;
    }

    const wchar_t* getCalcMethod() {
        return methods[fncIndx];
    }

    int coeffMatrix(std::vector<std::vector<float>>& Matrix, double t, int i1, int j1, int i2, int j2) {
        t = (t2 - t1) * (t / PointsToPlot);

        int n = controlPoints.getVertexCount() - 1;

        if (i1 < 0 || i1 > n || i2 < 0 || i2 > n ||
            j1 < 0 || j1 > n || j2 < 0 || j2 > n)
            return 0;

        int returnVal = 1;
        if (i1 > i2 || j1 > j2) {
            returnVal = -1;

            if (i1 > i2)
                std::swap(i1, i2);
            if (j1 > j2)
                std::swap(j1, j2);
        }


        // Створюємо матрицю коефіцієнтів Бернштейна
        std::vector<std::vector<float>> matrix(n + 1, std::vector<float>(n + 1, 0.0f));

        // Ініціалізуємо перший стовпець матриці як 1
        for (int i = 0; i <= n; ++i) {
            matrix[i][0] = 1.0f;
        }

        // Обчислюємо решту матриці Бернштейна
        for (int i = 0; i <= n; ++i) {
            for (int j = 0; j <= i; ++j) {
                matrix[i][j] = (float)(binomial(i, j) * pow(t, j) * pow(1 - t, i - j));
            }
        }


        //Переміщаємо блок матриці у зовнішній масив
        Matrix.clear();
        for (int i = i1, i_M = 0; i <= i2; i++, i_M++) {
            //створили рядок
            Matrix.push_back(std::vector<float>());

            //заповнили рядок
            for (int j = j1; j <= j2; j++)
                Matrix[i_M].push_back(matrix[i][j]);
        }

        return n;
    }

    void AddNewPoint(sf::Vector2f point, unsigned pos) {
        if (pos >= controlPoints.getVertexCount() && controlPoints.getVertexCount() != 0)
            return;

        if (controlPoints.getVertexCount() == 0) {
            recalculateDrawn({ point });
            return;
        }


        std::vector<sf::Vector2f> NewCtrlPoints;
        for (int i = 0, k = 0; i < controlPoints.getVertexCount() + 1; i++)
            if (i != pos + 1)
                NewCtrlPoints.push_back(controlPoints[k++].position);
            else
                NewCtrlPoints.push_back(point);


        recalculateDrawn(NewCtrlPoints);

    }
    void RemovePoint(unsigned pos) {
        if (pos >= controlPoints.getVertexCount())
            return;
        if (controlPoints.getVertexCount() == 1) {
            controlPoints.clear();
            drawnPoints.clear();
            return;
        }

        std::vector<sf::Vector2f> NewCtrlPoints;
        for (int i = 0; i < controlPoints.getVertexCount(); i++)
            if (i != pos)
                NewCtrlPoints.push_back(controlPoints[i].position);


        recalculateDrawn(NewCtrlPoints);

    }

    void retreiveParams(std::vector<float> vec) {
        t1 = vec[0];
        t2 = vec[1];
        PointsToPlot = static_cast<unsigned>(vec[2]) - 1;
    }
    void recalculateDrawn() {
        if (!controlPoints.getVertexCount()) {
            controlPoints.clear();
            drawnPoints.clear();
            return;
        }

        std::vector<sf::Vector2f> NewCtrlPoints;
        for (int i = 0; i < controlPoints.getVertexCount(); i++)
            NewCtrlPoints.push_back(controlPoints[i].position);


        drawnPoints.clear();
        float t;
        for (int i = 0; i <= PointsToPlot; i++) {
            t = t1 + (t2 - t1) * (i / (float)PointsToPlot);
            drawnPoints.append({ (*pBzrFunc[fncIndx])(NewCtrlPoints, t), curveColor });
        }

    }
    //Recalculates by inputed control points
    void recalculateDrawn(std::vector<sf::Vector2f> NewCtrlPoints) {
        if (!NewCtrlPoints.size()) {
            drawnPoints.clear();
            controlPoints.clear();
            return;
        }


        drawnPoints.clear();
        float t;
        for (int i = 0; i <= PointsToPlot; i++) {
            t = t1 + (t2 - t1) * (i / (float)(PointsToPlot));
            drawnPoints.append({ (*pBzrFunc[fncIndx])(NewCtrlPoints, t), curveColor });
        }

        controlPoints.clear();
        for (int i = 0; i < NewCtrlPoints.size(); i++)
            controlPoints.append({ NewCtrlPoints[i], controlColor});
    }

    sf::VertexArray& getControlPoints() {
        return controlPoints;
    }
    sf::VertexArray& getDrawnPoints() {
        return drawnPoints;
    }

    void changeCalculationMethod(bool next_or_prev) {
        fncIndx = (fncIndx + ((next_or_prev)?((1)) :((2))) ) % 3;
    }

    void draw(sf::RenderWindow* window, int M, sf::Vector2f axis_centre) {
        sf::VertexArray TMPcontrolPoints = controlPoints;
        sf::VertexArray TMPdrawnPoints = drawnPoints;
        for (int i = 0; i < TMPcontrolPoints.getVertexCount(); i++)
        {
            TMPcontrolPoints[i].position.x *= M;
            TMPcontrolPoints[i].position.y *= -M;
            TMPcontrolPoints[i].position += axis_centre; //+ sf::Vector2f({ (float)window->getSize().x / 2, (float)window->getSize().y / 2 }) ;
            marker.setPosition(TMPcontrolPoints[i].position - sf::Vector2f({ 5.f,5.f }));
            window->draw(marker);
        }
        for (int i = 0; i < TMPdrawnPoints.getVertexCount(); i++)
        {
            TMPdrawnPoints[i].position.x *= M;
            TMPdrawnPoints[i].position.y *= -M;
            TMPdrawnPoints[i].position += axis_centre; //+ sf::Vector2f({ (float)window->getSize().x / 2, (float)window->getSize().y / 2 });
        }
        window->draw(TMPdrawnPoints);
        window->draw(TMPcontrolPoints);
    }

    bool proc(sf::Window* window, float M, sf::Vector2f axis_centre, sf::Event event, bool mode) {

            if (event.type == sf::Event::MouseButtonPressed)
            {
                if (event.mouseButton.button == 0)
                    pressed0at.restart();
                else if (event.mouseButton.button == 1)
                    pressed1at.restart();
            }
            else if (event.type == sf::Event::MouseButtonReleased)
            {
                if (event.mouseButton.button == 0) {
                    if (pressed0at.getElapsedTime().asMilliseconds() < TIMEWINDOW_TO_SET_POINT)
                    {
                        AddNewPoint({ ((float)event.mouseButton.x - axis_centre.x) / M,-(((float)event.mouseButton.y - axis_centre.y) / M) }, controlPoints.getVertexCount() - 1);
                        return 1;
                    }
                }
                else if (event.mouseButton.button == 1) {
                    if (pressed1at.getElapsedTime().asMilliseconds() < TIMEWINDOW_TO_SET_POINT)
                    {
                        RemovePoint(controlPoints.getVertexCount() - 1);
                        return 1;
                    }
                }
            }


        return 0;

    }

};


#endif