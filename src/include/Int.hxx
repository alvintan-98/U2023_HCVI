#ifndef INT_HXX
#define INT_HXX

/***************************************************************************
    Copyright (C) Trillium A Division of LTX 1991. All rights reserved.
 ***************************************************************************/


#include <tr_typedefs.h>

class EV_Int			/* This class is intended to be used as a base class for things that are
						integer based (such as array indexes) so that the compiler can do stricter type
						checking (i.e. if you have a function that needs an index to an array, you
						could derive a class from this called MyArrayIndex : public EV_Int such that
						the constructor which takes an integer could do range checking). Otherwise
						this should behave just like a normal integer. */
{
	private:
		int Value;
		static const int Default;
						/* Default is set at compile time in the module $ms/rtm/globals.cxx to
						be zero. Note that derived class might want a different default value,
						and should then declare one and define what it is there. */
	public:
		EV_Int() { Value = Default; }
		EV_Int(int val) { Value = val; }
		EV_Int(const EV_Int &val) { Value = val.Value; }
		void Zap() { Value = Default; }

		const EV_Int &operator=(const EV_Int &val) { Value = val.Value; return *this; }

		EV_Int operator+(const EV_Int &val) const { return EV_Int(Value + val.Value); }
		EV_Int operator-(const EV_Int &val) const { return EV_Int(Value - val.Value); }
		EV_Int operator*(const EV_Int &val) const { return EV_Int(Value * val.Value); }
		EV_Int operator/(const EV_Int &val) const { return EV_Int(Value / val.Value); }
		EV_Int operator%(const EV_Int &val) const { return EV_Int(Value % val.Value); }
		EV_Int operator&(const EV_Int &val) const { return EV_Int(Value & val.Value); }
		EV_Int operator|(const EV_Int &val) const { return EV_Int(Value | val.Value); }
		EV_Int operator<<(const EV_Int &val) const { return EV_Int(Value << val.Value); }
		EV_Int operator>>(const EV_Int &val) const { return EV_Int(Value >> val.Value); }
		EV_Int operator~() const { return EV_Int(~Value); }

		const EV_Int &operator+=(const EV_Int &val) { *this = *this + val; return *this; }
		const EV_Int &operator-=(const EV_Int &val) { *this = *this - val; return *this; }
		const EV_Int &operator*=(const EV_Int &val) { *this = *this * val; return *this; }
		const EV_Int &operator/=(const EV_Int &val) { *this = *this / val; return *this; }
		const EV_Int &operator%=(const EV_Int &val) { *this = *this % val; return *this; }
		const EV_Int &operator&=(const EV_Int &val) { *this = *this & val; return *this; }
		const EV_Int &operator|=(const EV_Int &val) { *this = *this | val; return *this; }
		const EV_Int &operator<<=(const EV_Int &val) { *this = *this << val; return *this; }
		const EV_Int &operator>>=(const EV_Int &val) { *this = *this >> val; return *this; }

		const EV_Int &operator++() { return *this += 1; }
		const EV_Int &operator--() { return *this -= 1; }

		boolean operator==(const EV_Int &val) const { return boolean(Value == val.Value); }
		boolean operator!=(const EV_Int &val) const { return boolean(Value != val.Value); }
		boolean operator<(const EV_Int &val) const { return boolean(Value < val.Value); }
		boolean operator>(const EV_Int &val) const { return boolean(Value > val.Value); }
		boolean operator<=(const EV_Int &val) const { return boolean(Value <= val.Value); }
		boolean operator>=(const EV_Int &val) const { return boolean(Value >= val.Value); }

		operator int()	const	{ return Value; }
};

#endif
