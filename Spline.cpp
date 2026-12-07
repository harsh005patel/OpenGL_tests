#include "Spline.h"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

std::vector<Point2> LoadPoints(const char* filename)
{
    std::vector<Point2> points;
    std::ifstream file(filename);

    if (!file.is_open())
    {
        std::cout << "Cannot open points file: "
            << filename << std::endl;
        return points;
    }

    std::string line;

    while (std::getline(file, line))
    {
        if (line.empty())
            continue;

        std::stringstream ss(line);

        Point2 p;
        char comma;

        if (ss >> p.x >> comma >> p.y && comma == ',')
        {
            points.push_back(p);
        }
        else
        {
            std::cout << "Invalid point line: "
                << line << std::endl;
            points.clear();
            return points;
        }
    }

    if (points.size() < 4)
    {
        std::cout << "At least 4 control points required.\n";
        points.clear();
    }

    return points;
}

Point2 CatmullRom(
    Point2 p0, Point2 p1,
    Point2 p2, Point2 p3,
    float t)
{
    float t2 = t * t;
    float t3 = t2 * t;

    Point2 result;

    result.x = 0.5f * (
        2.0f * p1.x +
        (-p0.x + p2.x) * t +
        (2 * p0.x - 5 * p1.x + 4 * p2.x - p3.x) * t2 +
        (-p0.x + 3 * p1.x - 3 * p2.x + p3.x) * t3
        );

    result.y = 0.5f * (
        2.0f * p1.y +
        (-p0.y + p2.y) * t +
        (2 * p0.y - 5 * p1.y + 4 * p2.y - p3.y) * t2 +
        (-p0.y + 3 * p1.y - 3 * p2.y + p3.y) * t3
        );

    return result;
}

std::vector<Point2> GenerateSpline(
    const std::vector<Point2>& points,
    int samplesPerSegment)
{
    std::vector<Point2> curve;

    for (int i = 0; i < (int)points.size() - 1; i++)
    {
        Point2 p0 = points[
            (i == 0) ? 0 : i - 1
        ];

        Point2 p1 = points[i];
        Point2 p2 = points[i + 1];

        Point2 p3 = points[
            (i + 2 >= (int)points.size())
                ? points.size() - 1
                : i + 2
        ];

        for (int j = 0; j < samplesPerSegment; j++)
        {
            float t = (float)j / samplesPerSegment;

            curve.push_back(
                CatmullRom(p0, p1, p2, p3, t)
            );
        }
    }

    curve.push_back(points.back());

    return curve;
}

float FitCurveToScreen(std::vector<Point2>& curve)
{
    float minX = curve[0].x;
    float maxX = curve[0].x;
    float minY = curve[0].y;
    float maxY = curve[0].y;

    for (const Point2& p : curve)
    {
        minX = std::min(minX, p.x);
        maxX = std::max(maxX, p.x);
        minY = std::min(minY, p.y);
        maxY = std::max(maxY, p.y);
    }

    float rangeX = maxX - minX;
    float rangeY = maxY - minY;
    float largestRange = std::max(rangeX, rangeY);

    if (largestRange < 0.0001f)
        return 1.0f;

    float scale = 1.6f / largestRange;
    float centerX = (minX + maxX) / 2.0f;
    float centerY = (minY + maxY) / 2.0f;

    for (Point2& p : curve)
    {
        p.x = (p.x - centerX) * scale;
        p.y = (p.y - centerY) * scale;
    }

    return scale;
}

std::vector<GLfloat> GenerateRibbonVertices(
    const std::vector<Point2>& curve,
    float width)
{
    std::vector<GLfloat> vertices;

    float totalLength = 0.0f;
    std::vector<float> distances(curve.size(), 0.0f);

    for (int i = 1; i < (int)curve.size(); i++)
    {
        float dx = curve[i].x - curve[i - 1].x;
        float dy = curve[i].y - curve[i - 1].y;

        totalLength += std::sqrt(dx * dx + dy * dy);
        distances[i] = totalLength;
    }

    for (int i = 0; i < (int)curve.size(); i++)
    {
        Point2 tangent;

        if (i == 0)
        {
            tangent.x = curve[1].x - curve[0].x;
            tangent.y = curve[1].y - curve[0].y;
        }
        else if (i == (int)curve.size() - 1)
        {
            tangent.x = curve[i].x - curve[i - 1].x;
            tangent.y = curve[i].y - curve[i - 1].y;
        }
        else
        {
            tangent.x = curve[i + 1].x - curve[i - 1].x;
            tangent.y = curve[i + 1].y - curve[i - 1].y;
        }

        float len = std::sqrt(
            tangent.x * tangent.x +
            tangent.y * tangent.y
        );

        if (len < 0.00001f)
            continue;

        tangent.x /= len;
        tangent.y /= len;

        Point2 normal = {
            -tangent.y,
             tangent.x
        };

        float halfWidth = width / 2.0f;
        Point2 left = {
            curve[i].x + normal.x * halfWidth,
            curve[i].y + normal.y * halfWidth
        };
        Point2 right = {
            curve[i].x - normal.x * halfWidth,
            curve[i].y - normal.y * halfWidth
        };

        float v = distances[i] / width;
        vertices.insert(vertices.end(), {
            left.x, left.y, 0.0f,
            1.0f, 1.0f, 1.0f,
            v, 0.0f
            });

        vertices.insert(vertices.end(), {
            right.x, right.y, 0.0f,
            1.0f, 1.0f, 1.0f,
            v, 1.0f
            });
    }

    return vertices;
}

std::vector<GLuint> GenerateRibbonIndices(int vertexCount)
{
    std::vector<GLuint> indices;
    int pairs = vertexCount / 2;

    for (int i = 0; i < pairs - 1; i++)
    {
        GLuint left0 = i * 2;
        GLuint right0 = i * 2 + 1;
        GLuint left1 = (i + 1) * 2;
        GLuint right1 = (i + 1) * 2 + 1;

        indices.insert(indices.end(), {
            left0, left1, right0,
            right0, left1, right1
            });
    }

    return indices;
}