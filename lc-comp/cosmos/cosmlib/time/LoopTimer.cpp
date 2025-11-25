/*************************************************************************\
* (c) Copyright 2002-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "LoopTimer.h" // Assure can build standalone
#include "cosmlib/numeric/EngValue.h"

using namespace LTXC;
using Cosmos::LoopTimer;

namespace {
	double measOffset = 0.0;
}

//-----------------------------------------------------------------------------
LoopTimer::LoopTimer():
	_name("<empty>"), _testLimit(0.0), _startCount(-1), _currentCount(-1),
	_start(0), _prev(0), _min(0), _max(0), _total(0)
{
}

LoopTimer::LoopTimer(const std::string &name, double perLoopTestLimit):
	_name(name), _testLimit(perLoopTestLimit), _startCount(-1), _currentCount(-1),
	_start(0), _prev(0), _min(0), _max(0), _total(0)
{
}

LoopTimer::LoopTimer(const LoopTimer &rhs):
	_name(rhs._name), _testLimit(rhs._testLimit), 
    _startCount(rhs._startCount), _currentCount(rhs._currentCount),
	_start(rhs._start), _prev(rhs._prev), 
    _min(rhs._min), _max(rhs._max), _total(rhs._total)
{
}

LoopTimer::~LoopTimer()
{
}

//-----------------------------------------------------------------------------
LoopTimer &LoopTimer::operator=(const LoopTimer &rhs)
{
    if (this != &rhs) {
        _name         = rhs._name;
        _testLimit    = rhs._testLimit;
        _startCount   = rhs._startCount;
        _currentCount = rhs._currentCount;
        _start        = rhs._start;
        _prev         = rhs._prev;
        _min          = rhs._min;
        _max          = rhs._max;
        _total        = rhs._total;
    }
    return *this;
}

LoopTimer &LoopTimer::operator=(const std::string &name)
{
	_name         = name;
	_testLimit    = 0.0;
	_startCount   = -1;
	_currentCount = -1;
	return (*this);
}

LoopTimer &LoopTimer::operator=(double perLoopTestLimit)
{
	_testLimit  = perLoopTestLimit;
	return (*this);
}

//-----------------------------------------------------------------------------
bool LoopTimer::loop(int val)
{
	_currentCount--;
	if ((val > 0) && ((_startCount != val) || (_currentCount < 0))) {
		_start.tag();
		_prev  = _start;
		_min   = 0;
		_max   = 0;
		_total = 0;
		_startCount   = val;
		_currentCount = val;
	}
	else if ((val <= 0) || (_currentCount == 0)) {
		TimeVal current;
		current.tag();
		current -= _start;
		_total = current;
		_max   = current;
		_min   = current;
		_startCount -= _currentCount;
		return false;
	}
	return true;
}

bool LoopTimer::loopTag(int val)
{
	TimeVal current;
	current.tag();
	_currentCount--;
	if ((val > 0) && ((_startCount != val) || (_currentCount < 0))) {
		_start = current;
		_prev  = current;
		_min   = 0;
		_max   = 0;
		_total = 0;
		_startCount   = val;
		_currentCount = val;
	}
	else {
		TimeVal loopTime(current);
		loopTime -= _prev;
		if (_max <= 0) {
			_max = loopTime;
			_min = loopTime;
		}
		else {
			if (_max < loopTime) _max = loopTime;
			if (_min > loopTime) _min = loopTime;
		}
		_prev = current;

		if ((val <= 0) || (_currentCount == 0)) {
			current -= _start;
			_total = current;
			return false;
		}
	}
	return true;
}

//-----------------------------------------------------------------------------
void LoopTimer::startTag(bool init)
{
    if (init || (_currentCount < 0)) {
		_min   = 0;
		_max   = 0;
		_total = 0;
		_startCount   = 0;
		_currentCount = 0;
	}
    _prev.tag();
}

void LoopTimer::stopTag()
{
	TimeVal current;
    TimeVal loopTime(current);
    loopTime -= _prev;
    if (_max <= 0) {
        _max = loopTime;
        _min = loopTime;
    }
    else {
        if (_max < loopTime) _max = loopTime;
        if (_min > loopTime) _min = loopTime;
    }
    _prev   = current;
    _total += loopTime;
    _startCount++;
}

//-----------------------------------------------------------------------------
bool LoopTimer::failed() const
{
	if ((_startCount > 0) && (_testLimit > 0.0)) {
		double durTime(_total.time() - (measOffset * _startCount));
		double avgTime(durTime / _startCount);
		return avgTime > _testLimit;
	}
	return false;
}

//-----------------------------------------------------------------------------
std::ostream &LoopTimer::print(std::ostream &str) const
{
	str << _name << ":";
	if (_startCount <= 0) str << "Empty loopCounter";
	else {
		SecondsValue durTime(_total.time() - (measOffset * _startCount));
		SecondsValue avgTime(durTime / _startCount);
		SecondsValue minTime(_min.time() - measOffset);
		SecondsValue maxTime(_max.time() - measOffset);

		if (_startCount == 1) str << durTime;
		else {
			str << durTime << " / " << _startCount << " =" << avgTime;
			if (minTime < maxTime) str << ", (min/max:" << minTime << " /" << maxTime << ')';
			if ((_testLimit > 0.0) && (avgTime > _testLimit))
				str <<" **** TestLimit("<<SecondsValue(_testLimit)<<") exceeded ****";
		}
	}
	return (str);
}

//-----------------------------------------------------------------------------
