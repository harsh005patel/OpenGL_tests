#pragma once

#ifndef SPLINE_H
#define SPLINE_H

#include <vector>
#include <glad/glad.h>

struct Point2
{
    float x;
    float y;
};

std::vector<Point2> LoadPoints(const char* filename);
Point2 CatmullRom(Point2 p0, Point2 p1, Point2 p2, Point2 p3, float t);
std::vector<Point2> GenerateSpline(
    const std::vector<Point2>& points,
    int samplesPerSegment = 30);
float FitCurveToScreen(std::vector<Point2>& curve);
std::vector<GLfloat> GenerateRibbonVertices(
    const std::vector<Point2>& curve,
    float width);
std::vector<GLuint> GenerateRibbonIndices(int vertexCount);

#endif
