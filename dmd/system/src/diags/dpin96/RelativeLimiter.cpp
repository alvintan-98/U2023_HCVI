//
// RelativeLimiter.cpp
// January 6, 2012
// Kurt Bunce
// 
// Making a useful chunk of code more widely available.
// It does a more user friendly job of picking limits when we want to check
// for the spread between values with the data logger.
//
#include "RelativeLimiter.h"
#include <set>
#include <numeric>

using namespace CSC::Diag;

RelativeLimiter::RelativeLimiter (void)
{
    m_sum = 0;
}
RelativeLimiter::~RelativeLimiter (void)
{
}
void RelativeLimiter::add (U32 sz, REAL *vallist)
{
    REAL *en = &vallist[sz];

    m_set.insert(vallist, en);
    m_sum += accumulate(vallist, en, 0.0);
}
void RelativeLimiter::add (REAL value)
{
    m_set.insert(value);
    m_sum += value;
}
double RelativeLimiter::tweak (double spread)
{
    if(m_set.empty())
        return 100e6; // try to force a data log failure.
    multiset<float>::iterator 
        lit = m_set.begin(),
        hit = m_set.end();
    int sz = m_set.size();
    double 
        sum = m_sum,
        mid = (*--hit + *lit) / 2;
    while ((*hit - *lit) > spread)
    {
        double avg = sum / sz;

        if (avg > mid)
            sum -= *lit++;
        else
            sum -= *hit--;
        --sz;
        mid = (*hit + *lit) / 2;
    }
    return mid;
}
void RelativeLimiter::eat (RelativeLimiter &food)
{
    m_set.insert(food.m_set.begin(), food.m_set.end());
    m_sum += food.m_sum;
}
bool RelativeLimiter::empty(void)
{
    return m_set.empty();
}
