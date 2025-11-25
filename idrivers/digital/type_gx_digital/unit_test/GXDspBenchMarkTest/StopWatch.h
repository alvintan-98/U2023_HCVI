#pragma once
#include <cstdint>
#include <stdio.h>
#include <unistd.h>

////////////////////////////////////////////////////////////////////////////////
struct StopWatch
{
    StopWatch();
    void clear();
    void start();
    void stop();
    double time();
    double delta();
    static double rdtsc(void);

    static void calibrate();

private:
    double m_start;
    double m_stop;
    double m_time;
    double m_delta;
public:
    static double m_value;
};

/////////////////////////////////////////////////////////////////////////////
StopWatch::StopWatch() :
        m_start(0),
        m_stop(0),
        m_delta(0),
        m_time(0)
{
}

void StopWatch::clear()
{
    m_time = 0;
}

void StopWatch::start()
{
    m_start = rdtsc();
}

void StopWatch::stop()
{
    m_stop = rdtsc();
    m_delta = m_stop - m_start;
    m_time += m_delta;
}

double StopWatch::time()
{
    return m_time;
}
double StopWatch::delta()
{
    return m_delta;
}

double StopWatch::rdtsc(void)
{
    unsigned long long ticks = LTXC::Cosmos::CpuTickTime::readCpuClockCount();  // 32_to_64_porting
    return 1.0e-6 / m_value * ticks;
    /*
    unsigned hi, lo;
    __asm__ __volatile__ ("rdtsc" : "=a"(lo), "=d"(hi));
    return 1.0e-6 / m_value * ((unsigned long long) lo | ((unsigned long long) hi << 32));
    */
}

void StopWatch::calibrate()
{
    StopWatch temp;
    m_value = 1;
    temp.start();
    sleep(1);
    temp.stop();
    m_value = temp.time();
}

//    double StopWatch::m_value = 2804.23;
//    double StopWatch::m_value = 2793.2814376354;
