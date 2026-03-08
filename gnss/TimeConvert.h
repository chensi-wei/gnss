#pragma once
#include"TimeStruct.h"
#include"Const.h"

CommonTime CivilTime2CommonTime(const CivilTime& civilt);


double convertYMD2JD(int Y, int M, int D);

double convertHMS2SOD(int hh, int mm, double sec);