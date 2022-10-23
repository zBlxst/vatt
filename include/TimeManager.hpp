#ifndef _TIME_MANAGER_HPP_
#define _TIME_MANAGER_HPP_

#include <chrono>

class TimeManager;

class TimePoint{
    friend class TimeManager;
    private:
    friend double operator-(const TimePoint &lhs, const TimePoint &rhs);
    TimeManager *m_parent;
    std::chrono::system_clock::time_point m_time;
    TimePoint(TimeManager *parent, const std::chrono::system_clock::time_point &time);
    public:
    TimePoint();
    unsigned int time_since_epoch() const;
};

class TimeManager {

    friend class TimePoint;

    private:
    double m_scale;    

    public:
    TimeManager(double speed = 1.0);
    const TimePoint getCurrentTime();
    friend double operator-(const TimePoint &lhs, const TimePoint &rhs);

};

#endif