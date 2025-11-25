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
This file contains auto initializing:
  int           = AutoInt
  unsigned int  = AutoUInt
  long64        = AutoLong
  ulong64       = AutoULong
  double        = AutoDouble

  These are for usage in std::maps as needed.
*/

namespace LTXC
{
	namespace Cosmos {

		typedef long long long64;
		typedef unsigned long long ulong64;

		class AutoInt {
			int _val;
		public:
			~AutoInt() {}
			AutoInt(): _val(0) {}
			AutoInt(int v): _val(v) {}
			AutoInt(const AutoInt &rhs): _val(rhs._val) {}
			AutoInt &operator=(const AutoInt &rhs) {
				if (&rhs != this) _val = rhs._val;
				return *this;
			}
			operator int &() { return _val; }
			operator const int &() const { return _val; }
		};

		class AutoUInt {
			unsigned int _val;
		public:
			~AutoUInt() {}
			AutoUInt(): _val(0) {}
			AutoUInt(unsigned int v): _val(v) {}
			AutoUInt(const AutoUInt &rhs): _val(rhs._val) {}
			AutoUInt &operator=(const AutoUInt &rhs) {
				if (&rhs != this) _val = rhs._val;
				return *this;
			}
			operator unsigned int &() { return _val; }
			operator const unsigned int &() const { return _val; }
		};

		class AutoLong {
			Cosmos::long64 _val;
		public:
			~AutoLong() {}
			AutoLong(): _val(0) {}
			AutoLong(Cosmos::long64 v): _val(v) {}
			AutoLong(const AutoLong &rhs): _val(rhs._val) {}
			AutoLong &operator=(const AutoLong &rhs) {
				if (&rhs != this) _val = rhs._val;
				return *this;
			}
			operator Cosmos::long64 &() { return _val; }
			operator const Cosmos::long64 &() const { return _val; }
		};

		class AutoULong {
			Cosmos::ulong64 _val;
		public:
			~AutoULong() {}
			AutoULong(): _val(0) {}
			AutoULong(Cosmos::ulong64 v): _val(v) {}
			AutoULong(const AutoULong &rhs): _val(rhs._val) {}
			AutoULong &operator=(const AutoULong &rhs) {
				if (&rhs != this) _val = rhs._val;
				return *this;
			}
			operator Cosmos::ulong64 &() { return _val; }
			operator const Cosmos::ulong64 &() const { return _val; }
		};

		class AutoDouble {
			double _val;
		public:
			~AutoDouble() {}
			AutoDouble(): _val(0) {}
			AutoDouble(double v): _val(v) {}
			AutoDouble(const AutoDouble &rhs): _val(rhs._val) {}
			AutoDouble &operator=(const AutoDouble &rhs) {
				if (&rhs != this) _val = rhs._val;
				return *this;
			}
			operator double &() { return _val; }
			operator const double &() const { return _val; }
		};
	}
}

