#pragma once

#ifdef MATHDLL_EXPORTS
#define MATH_API extern "C" __declspec(dllexport)
#else
#define MATH_API extern "C" __declspec(dllimport)
#endif

MATH_API double MySin(double x);
MATH_API double MyCos(double x);
MATH_API double MyTan(double x);
MATH_API double MyLn(double x);
MATH_API double MyAsin(double x);
MATH_API double MyAtan(double x);
