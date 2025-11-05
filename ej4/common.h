#ifndef COMMON_H
#define COMMON_H

#include <iostream>
#include <chrono>
#include <iomanip>

double getTime();
void initMatrix(float* M, int N, float value);
void printCorners(const float* C, int N);
float computeSum(const float* C, int N);

#endif
