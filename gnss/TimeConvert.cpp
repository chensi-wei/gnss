#include"TimeConvert.h"


CommonTime CivilTime2CommonTime(const CivilTime& civilt) {
    CommonTime ct;
    double jday = convertYMD2JD(civilt.year, civilt.month, civilt.day);
    double mjd_day = jday - MJD_TO_JD;
    double sod = convertHMS2SOD(civilt.hour, civilt.minute, civilt.second
    );
    ct.set(mjd_day, sod);
    return ct;
}

double convertYMD2JD(int Y, int M, int D) {
    int m, y;
    if (M <= 2) {
        m = M + 12;
        y = Y - 1;
    }
    else {
        m = M;
        y = Y;
    }
    double B = 2.0 - floor(y / 100) + floor(y / 400);
    double JD = floor(365.25 * (y + 4716.0)) + floor(30.6001 * (m + 1.0)) + B + D - 1524.5;
    return JD;
}

double convertHMS2SOD(int hh, int mm, double sec) {
    return(sec + 60.0 * (mm + 60.0 * hh));
}