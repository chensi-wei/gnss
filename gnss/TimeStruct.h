#pragma once
#include<iostream>
using namespace std;
#include"Const.h"
class TimeSystem
{
public:
    enum SystemType {

        Unknown = 0,
        GPS, // GPS system time
        GLO, // glonass system time
        GAL, // Galileo system time
        BDT, // BDS system time
        QZS, // qzss time
        UTC, // utc
        TAI,
        TT,
        count // the number of systems

    };

    TimeSystem(const SystemType sys = GPS) {
        if (sys >= count)
            system = GPS;
        else
            system = sys;
    }

    SystemType system;

    bool operator!=(const TimeSystem& right)const {

        return (!operator==(right));
    }

    bool operator==(const TimeSystem& right) const {
        if (system == right.system)
            return true;
        else
            return false;
    }
};


//通用时间，便于计算
class CommonTime {
public:
    CommonTime() {
        m_day = 0;
        m_sod = 0;
        m_timeSystem = TimeSystem::GPS;
    }

    CommonTime(long day,
        double sod = 0.0,
        TimeSystem timesystem = TimeSystem::GPS) {
        m_day = day;
        m_sod = sod;
        m_timeSystem = TimeSystem::GPS;
    }

    CommonTime(const CommonTime& right)
        :m_day(right.m_day), m_sod(right.m_sod), m_timeSystem(right.m_timeSystem) {
    }

    virtual ~CommonTime() {}


    void set(long day, double sod = 0.0, TimeSystem timesystem = TimeSystem::GPS) {
        m_day = day;
        m_sod = sod;
        m_timeSystem = timesystem;
    }

    bool operator<(const CommonTime& right) const {
        if (m_day < right.m_day)
            return true;
        if (m_day > right.m_day)
            return false;
        //if (m_day != right.m_day) {
        //    return m_day < right.m_day ? true : false;
        //}
        //else {
        //    return m_sod < right.m_sod ? true : false;
        //}
        if (m_sod < right.m_sod)
            return true;
        return false;
    }
    /* CommonTime& operator=(const CommonTime& right) {
         m_day = right.m_day;
         m_sod = right.m_sod;
         m_timeSystem = right.m_timeSystem;
         return *this;
     };*/
    double operator-(const CommonTime& right) const {
        if (m_timeSystem != right.m_timeSystem) {
            cout << "wrong timesystem";
        }
        return 86400.0 * static_cast<double>(m_day - right.m_day) +
            m_sod - right.m_sod;
    }

    double operator/(double t)const {
        return m_sod / t;
    }

    long m_day;    //Modified Julian Day
    double m_sod;  //seconds of day
    TimeSystem m_timeSystem;
};


//常用时间，生活中常见，便于人看
class CivilTime {
public:
    CivilTime(
        int yr = 0,
        int mo = 0,
        int dy = 0,
        int hr = 0,
        int mn = 0,
        double s = 0.0,
        TimeSystem ts = TimeSystem::GPS) : year(yr), month(mo), day(dy), hour(hr), minute(mn), second(s), timesystem(ts) {
    }

    CivilTime(const CivilTime& right)
        : year(right.year), month(right.month), day(right.day),
        hour(right.hour), minute(right.minute), second(right.second),
        timesystem(right.timesystem) {
    }


    int year,
        month,
        day,
        hour,
        minute;

    double second;

    TimeSystem timesystem;

};


class JulianDate {

};


class YDSTime {

};

class MJD {

};

class MJD2020 {

};

class WeekSecond {

};

class GPSWeekSecond :public WeekSecond {

};

class BDSWeekSecond :public WeekSecond {

};

