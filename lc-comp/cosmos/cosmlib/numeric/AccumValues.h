/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

/*! @file
This file contains a simple statistic min/max collector.
  to print doubles in Engineering format, e.g: x.xxxAT

 Where A = T(e12), G(e9), M(e6), k(e3), m(e-3), u(e-6), n(e-9), p(e-12) or a(e-15)
       T = type character. E.g: Eng = None. Seconds = 's', Voltage = 'V', etc.
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#include <string>

namespace LTXC
{
	namespace Cosmos {

		//--------------------------------------------------------------------
		// Simple accumulator statisitic collector usefull to collect min/max info.
		class AccumValues {
			friend std::ostream &operator<<(std::ostream&, const AccumValues&);
			double _min, _max, _sum, _sumsq;
			unsigned int _num;
			std::string _name;
		public:
			virtual ~AccumValues();
			AccumValues(const AccumValues&);
			AccumValues(const std::string&);

			AccumValues &operator=(const AccumValues&);
			AccumValues &operator+=(const AccumValues&);
			virtual AccumValues &operator+=(double);

			virtual void init(const std::string& n="");

			const std::string &name() const { return _name; }
			unsigned int     getNum() const { return _num; }
			double           getMin() const { return _min; }
			double           getMax() const { return _max; }
			double           getSum() const { return _sum; }
			double         getSumSq() const { return _sumsq; }
		};
	}
}

