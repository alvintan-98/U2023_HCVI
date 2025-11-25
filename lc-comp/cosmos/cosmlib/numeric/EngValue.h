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

/*!
 * @file
 * @brief Helper classes for printing / parsing doubles in engineering format.
 * @ingroup CosmLib
 *
 *   Supports std::setw(width) and std::precision(digits) settings.
 *
 *   value:  -xxxx.yyyyAT
 * 
 *  Where A = T(e12), G(e9), M(e6), k(e3), m(e-3), u(e-6), n(e-9), p(e-12) or a(e-15)
 *        T = type character. E.g: Eng = None. Seconds = 's', Voltage = 'V', etc.
 *
 * @{
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#include <ostream>

namespace LTXC
{
	namespace Cosmos {

		//! Helper baseclass: 
		//  @Note, this class cannot be instantiated directly.
		//   Only one of its subclasses for specific units can be instantiated.
		class BaseEngValue {

			//! The redirect operator is allowed to access our print method.
			friend std::ostream &operator<<(std::ostream &stream, const BaseEngValue &rhs);

		public:
			//! Doesn't do much.
			virtual ~BaseEngValue() {}

			//! Sets the value.
			BaseEngValue &operator=(double val) { _val = val; return *this; }

			//! Gets the value.
			operator double() const { return _val; }

			//! Is value legal (not Nan, +-Inf).
			bool isFinite() const;
			//! Value is Not A Number.
			bool isNan()  const;
			//! Value is +/- Infinite
			bool isInf()  const;
			//! Value is 0.
			bool isZero() const;

			//! Get the unit type.
			const std::string &getUnit() { return _unit;}

			//! Get value as a string.
			std::string str() const;

			//! The usual copy constructor. Copies the value and the units.
			BaseEngValue(BaseEngValue const &engValue) : _val(engValue._val), _unit(engValue._unit) {}

			//! The usual equal operator, sets the value and the units.
			BaseEngValue &operator=(BaseEngValue const &engValue)
			{
				if (this != &engValue)
				{
					_val = engValue._val;
					_unit = engValue._unit;
				}
				return (*this);
			}

		protected:
			//! Allows derived classes to be constructed.
			BaseEngValue(double val, const std::string &unit) : _val(val), _unit(unit) {}

			//! Parses the value from the given input string.
			//  if offs is non-zero, will be updated to next parse character.
			//  if offs not given, entire string must be consumed to be valid.
			//  if err, offs will contain 0 and returns dflt value.
			BaseEngValue(const std::string &val, double dflt, unsigned int *offs, const std::string &unit);

			//! Prints the engineering value to a stream.
			void print(std::ostream &str) const;

			//! Worst case value. Anything less than this is considered to be zero.
			virtual double zeroPrecision() const {return (1e-18);}

			double _val;	///< The numeric value.
			std::string _unit;	///< The engineering unit type. E.g: A for amps, etc.
		};


		//! This can be used for any real value without a type.

		class RealValue : public BaseEngValue {
		public:
			//! Constructs an engineering value without a type.
			RealValue(double val = 0.0, const std::string &unit = "") : BaseEngValue(val, unit) {}
			//! Parses a value with a type. See BaseEngValue for parsing info.
			RealValue(const std::string &val, double dflt=0.0, unsigned int *offs=0, const std::string &unit=""):
				BaseEngValue(val,dflt,offs,unit) {}

			//! Set the unit type.
			void setUnit(const std::string &unit) { _unit = unit;}
		};


		//! This can be used for frequency values.

		class FrequencyValue : public BaseEngValue {
		public:
			//! Sets the unit to be "Hz".
			FrequencyValue(double val = 0.0) : BaseEngValue(val, "Hz") {}
			//! Parses a frequency value. See BaseEngValue for parsing info.
			FrequencyValue(const std::string &val, double dflt=0.0, unsigned int *offs=0):
				BaseEngValue(val,dflt,offs,"Hz") {}
		};

		//! This can be used for time values.
		class SecondsValue : public BaseEngValue {
		public:
			//! Sets the unit to be "s".
			SecondsValue(double val = 0.0) : BaseEngValue(val, "s") {}
			//! Parses a seconds value. See BaseEngValue for parsing info.
			SecondsValue(const std::string &val, double dflt=0.0, unsigned int *offs=0):
				BaseEngValue(val,dflt,offs,"s") {}
		};

		//! This can be used for voltage values.
		class VoltageValue : public BaseEngValue {
		public:
			//! Sets the unit to be "V".
			VoltageValue(double val = 0.0) : BaseEngValue(val, "V") {}
			//! Parses a voltage value. See BaseEngValue for parsing info.
			VoltageValue(const std::string &val, double dflt=0.0, unsigned int *offs=0):
				BaseEngValue(val,dflt,offs,"V") {}

		private:
		};

		//! This can be used for current values.
		class AmperageValue : public BaseEngValue {
		public:
			//! Sets the unit to be "A" for amps.
			AmperageValue(double val = 0.0) : BaseEngValue(val, "A") {}
			//! Parses an amperage value. See BaseEngValue for parsing info.
			AmperageValue(const std::string &val, double dflt=0.0, unsigned int *offs=0):
				BaseEngValue(val,dflt,offs,"A") {}

		private:
		};

		//! Operator to print the engineering value into a stream.
		inline std::ostream &operator<<(std::ostream &stream, BaseEngValue const &rhs)
		{
			rhs.print(stream);
			return (stream);
		}

	}
}

/** @} */
