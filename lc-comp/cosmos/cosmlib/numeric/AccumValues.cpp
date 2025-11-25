/*************************************************************************\    
* (c) Copyright 2002-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "AccumValues.h" // Assure can build standalone
#include <ostream>
#include <limits>
#include <cmath>

using LTXC::Cosmos::AccumValues;

AccumValues::~AccumValues() 
{
}

AccumValues::AccumValues(const std::string &n):
	_min(1e100), _max(-1e100), _sum(0), _sumsq(0), _num(0), _name(n)
{
}

void AccumValues::init(const std::string &n)
{
	_name  = n;
	_num   = 0;
	_sum   = 0;
	_sumsq = 0;
	_min   =  1e100;
	_max   = -1e100;
}

AccumValues::AccumValues(const AccumValues &rhs):
	_min(rhs._min), _max(rhs._max), 
	_sum(rhs._sum), _sumsq(rhs._sumsq), 
	_num(rhs._num), _name(rhs._name)
{
}

AccumValues &AccumValues::operator=(const AccumValues &rhs)
{
	if (this != &rhs) {
		_min = rhs._min; _max = rhs._max; _sum = rhs._sum; _sumsq = rhs._sumsq;
		_num = rhs._num; _name = rhs._name;
	}
	return *this;
}

AccumValues &AccumValues::operator+=(const AccumValues &rhs)
{
	_num   += rhs._num;
	_sum   += rhs._sum; 
	_sumsq += rhs._sumsq;
	if (rhs._min < _min) _min = rhs._min;
	if (rhs._max > _max) _max = rhs._max;
	return *this;
}

AccumValues &AccumValues::operator+=(double val)
{
	_num++;
	_sum   += val;
	_sumsq += val*val;
	if (val < _min) _min = val;
	if (val > _max) _max = val;
	return *this;
}

