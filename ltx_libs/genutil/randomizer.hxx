/*****************************************************************************************

  Copyright (C) LTX Corp. 2000-2005 ALL RIGHTS RESERVED

  Module : randomizer.hxx
  Purpose: Utilities for improved random number generation. This module is designed for
           software testing and sophisticated simulation.
		   This module requires that long long be >= 48-bits. This is met by Sun ILP32
		   and LP64 models.

  Tabs   : set at 4 places.

  History:
	2000.05.14 - Michael Holman
		-Moved from sim_util.hxx
	2002.10.22 - Michael Holman
		-Eliminated some magic numbers involved in bit manipulation.
		-Made changes to eliminate truncation warnings in newer compiler.
		-Modifications to better support LP64 model (where long = long long = 64-bits).
		-Added more comments.
	2003.11.18 - Michael Holman
		-Several randomizer function bodies in this header file were missing the inline
		 directive after last mod which was apparently never linked.
		-Fixup includes.
	2005.01.03 - Michael Holman
		-Convert to new C++ standard headers.
		-Made dump functions const.
		-randomizer: Added gaussian functions, reworked the code a little, rearranged
		 things and made the interface a bit cleaner in a few regards. removed set_count
		 and renamed some functions/added aliases (e.g. rand_integer, rand_uinteger).
		 Moved some function bodies to cxx and moved associated includes.
		-Add typedef for rand48_polynomial_t.
	2005.11.03 - Michael Holman
		-Remove DebugDump (dump remains).
	2007.01.25 - Michael Holman
		-Fix warnings about inlines used before declared inline.
*****************************************************************************************/


#ifndef RANDOMIZER_HXX
#define RANDOMIZER_HXX

#include <stdlib.h> 	// for random num functions, ato<x>, abs
#include "std_globs.hxx"
#ifndef STD_STREAMS_INCLUDED
#	include <iostream>
	using std::cerr;
	using std::ostream;
#endif



// redundant definitions to eliminate magic numbers & make apparent the explicit relationships in code
const double HUNDRED_PCT = 100.0;


// Test to see if a random operation should take place. The parameter pct is the rate of occurance
// percentage. Returns TRUE if the event should happen, FALSE otherwise.
inline bool chk_rand_percent(double pct, drand48_data& dDataBuf)
{
	double dResult;
	drand48_r(&dDataBuf, &dResult);
	return (pct >= HUNDRED_PCT || (pct > 0.0 && dResult*HUNDRED_PCT <= pct)) ? true : false;
}
// limit the given percent to 0-100%
inline double limit_percent(double percent)
{	if (percent < 0.0)   { percent = 0.0; }
	if (percent > HUNDRED_PCT) { percent = HUNDRED_PCT; }
	return percent;
}

// Global random number generator functions. To have private random number generators
// where the polynomials can be set and examined (allowing sequences to be independent
// reproducable) use the randomizer class.

// seed the global random number generator
inline void	seed_rand(drand48_data& dDataBuf,
					  drand48_data& lDataBuf,
					  drand48_data& mDataBuf)
{
	srand48_r(static_cast<signed int>(time(0)), &dDataBuf);
	srand48_r(static_cast<signed int>(time(0)), &lDataBuf);
	srand48_r(static_cast<signed int>(time(0)), &mDataBuf);
}
inline void	seed_rand(signed int seed,
					  drand48_data& dDataBuf,
					  drand48_data& lDataBuf,
					  drand48_data& mDataBuf)
{
	srand48_r(seed, &dDataBuf);
	srand48_r(seed, &lDataBuf);
	srand48_r(seed, &mDataBuf);
}

// get a random double value between the given limits
double _rand_val(double min_val, double max_val, drand48_data& dDataBuf);
// this odd code is to avoid compiler using rand_val template below for double
inline double rand_val(double min_val, double max_val, drand48_data& dDataBuf)
{	return _rand_val(min_val, max_val, dDataBuf);
}
// template for getting a random integer type value between the given limits
template<class T> T rand_val(T min_val, T max_val, drand48_data& lDataBuf)
{	if (min_val == max_val) { return min_val; }
	long lResult;
	lrand48_r(&lDataBuf, &lResult);
	return (static_cast<T>(lResult) % (max_val - min_val)) + min_val;
}


// in _LP64 model long long = long = 64 bits
// otherwise we hope long = 32 bits and long long = 64 bits
typedef unsigned long long rand48_polynomial_t;


// default polynomial parameters for rand48 functions
const rand48_polynomial_t DFLT_LCONG48_A = 0x5DEECE66DLL;
const rand48_polynomial_t DFLT_LCONG48_C = 0xB;


/*****************************************************************************
* *** rand48_params ***

	Handles polynomial parameters for rand48 functions to simplify the interface.
          X sub (n+1) = (aX sub n + c) sub (mod m)       n>=0.
		  a and X are 48-bit values; c is a 16-bit value
*****************************************************************************/
struct rand48_params
{
	enum
	{
		SEED_SIZE = 3,				// size in short ints (16 bits) of 48-bit seed value
		XAC_SIZE = 7,				// size in short ints (16 bits) of array for polynomial parameters
		// NOTE: Counterintuitive 48-bit word order in XAC array.
		XAC_X_POS = 0,				// position in XAC array of 'X' parameter
		XAC_X_POS_LO = XAC_X_POS,	// least significant (low 16-bits of the 48-bits)
		XAC_X_POS_MD,				// mid word (middle 16-bits of the 48-bits)
		XAC_X_POS_HI,				// most significant (high 16-bits of the 48-bits)
		XAC_A_POS = 3,				// position in XAC array of 'a' parameter
		XAC_A_POS_LO = XAC_A_POS,	// least significant (low 16-bits of the 48-bits)
		XAC_A_POS_MD,				// mid word (middle 16-bits of the 48-bits)
		XAC_A_POS_HI,				// most significant (high 16-bits of the 48-bits)
		XAC_C_POS = 6				// position in XAC array of 'c' parameter
	};
	void set_x(rand48_polynomial_t x);
	void set_a(rand48_polynomial_t a = DFLT_LCONG48_A);
	void set_c(rand48_polynomial_t c = DFLT_LCONG48_C)	{ xac[XAC_C_POS] = low16(c); }
	rand48_polynomial_t get_x() const;
	rand48_polynomial_t get_a() const;
	rand48_polynomial_t get_c() const	{ return xac[XAC_C_POS]; }

	void seed(rand48_polynomial_t seedval)	{ set_x(seedval); }
	unsigned short *get_xac()   			{ return xac; }
	const unsigned short *get_xac() const	{ return xac; }
	virtual void dump(ostream& ost, int indent) const;

	// helper function that has does not directly use any class data
	unsigned short	low16(rand48_polynomial_t ull) const
	{	return static_cast<unsigned short>(ull & 0xFFFF);
	}

	unsigned short  xac[XAC_SIZE];	// least 16-bits of: [0]-[2] = x, [3]-[5] = a, [6] = c
}; // rand48_params



/*****************************************************************************
* *** randomizer ***

Class to use a cover for rand48 (drand48, lrand48 etc.) functions and to
provide independent random number streams that can have the number generation
parameters examined and set. Also maintains a count of the number of times a
random number has been requested. This allows for the development of
sophisticated simulation and software testing routines.

Since the polynomials can be set/examined it is possible to re-run a sequence
to reproduce an event.

From rand48 man page:
     This family of  functions  generates  pseudo-random  numbers
     using  the  well-known linear congruential algorithm and 48-
     bit integer arithmetic.

     All the routines work by generating  a  sequence  of  48-bit
     integer  values,  X[i], according to the linear congruential
     formula

          X sub (n+1) = (aX sub n + c) sub (mod m)       n>=0.

     The parameter m=2**48; hence 48-bit  integer  arithmetic  is
     performed.   Unless  lcong48()  has been invoked, the multi-
     plier value a and the addend value c are given by

           a = 5DEECE66D base 16 = 273673163155 base 8
           c = B base 16 = 13 base 8.
*****************************************************************************/
class randomizer
{
public:
	randomizer();
	randomizer(signed int seedval);
	randomizer(rand48_params& xac)
	{	lcong(xac);
	}
	virtual ~randomizer() {}

	// reset the count and gaussian values and init the polynomial
	// called by seed, and lcong functions; must be called after changing any of the individual polynomial values
	void initialize();

	// Test to see if a random operation should take place. The parameter pct is the rate of occurance
	// percentage. Returns TRUE if the event should happen, FALSE otherwise.
	bool chk_rand_percent(double pct)
	{	return (pct > 0.0 && rand()*HUNDRED_PCT <= pct) ? TRUE : FALSE;
	}
	// get random value between limits given (inclusive)
	double rand_val(double min_val, double max_val);
	char   rand_val(char min_val, char max_val);
	int    rand_val(int min_val, int max_val);
	long   rand_val(long min_val, long max_val);
	char   rand_val(unsigned char min_val, unsigned char max_val);
	int    rand_val(unsigned int min_val, unsigned int max_val);
	long   rand_val(unsigned long min_val, unsigned long max_val);
	// get random floating point numbers: 0.0 to 1.0
	double rand()
	{	++count;
		double dResult;
		erand48_r(params.get_xac(), &dataBuf, &dResult);
		return(dResult);
	}
	double drand()			{ return rand(); } // alias harkening to ::drand48
	// get random signed integers: -2**31 to 2**31
	long rand_integer()
	{	++count;
		long lResult;
		jrand48_r(params.get_xac(), &dataBuf, &lResult);
		return(lResult);
	}
	// get random unsigned integers: 0 to 2**31
	long rand_uinteger()
	{	++count;
	    long lResult;
		nrand48_r(params.get_xac(), &dataBuf, &lResult);
		return(lResult);
	}
	long lrand()			{ return rand_uinteger(); } // alias harkening to ::lrand48


	// Seed/configure/query the random number generator polynomial
	// seed and set_x functions reset the count etc via initialize()
	void seed_time();	// get a "random" seed based on the current time
	void seed(signed int seedval) 				{ seed(static_cast<unsigned int>(seedval)); }
	void seed(long long seedval) 			{ seed(static_cast<rand48_polynomial_t>(seedval)); }
	void seed(unsigned int seedval);
	void seed(rand48_polynomial_t seedval)	{ set_x(seedval); initialize(); }
	// inspectors
	rand48_polynomial_t seed()		const	{ return seed_val; }
	rand48_polynomial_t get_seed()	const	{ return seed_val; }

	// count - the number of calls to random number functions. initialized to zero when seed is changed
	void reset_count()						{ count = 0; }
	unsigned int get_count() 		const	{ return count; }

	// low-level routines for configuring the linear congruential polynomial
	// individually using the set_x, set_a or set_c functions
	// functions that affect the seed (x value) reset the count

	// init the random number generator; must be called after setting up polynomial parameters
	// called by initialize() which is called by seed() etc.
	void lcong()
	{
		lcong48_r(params.get_xac(), &dataBuf);
	}
	// routines to set up the polynomial
	void lcong(rand48_params& newparams)
	{	params = newparams;
		seed_val = get_x();
		initialize();
	}


	void set_x(rand48_polynomial_t x)
	{	params.set_x(x);
		seed_val = x;
	}
	void set_a(rand48_polynomial_t a = DFLT_LCONG48_A)
	{	params.set_a(a);
	}
	void set_c(rand48_polynomial_t c = DFLT_LCONG48_C)
	{	params.set_c(c);
	}
	// low-level inspectors
	rand48_polynomial_t get_x()		const	{ return params.get_x(); }
	rand48_polynomial_t get_a()		const	{ return params.get_a(); }
	rand48_polynomial_t get_c()		const	{ return params.get_c(); }
	const rand48_params& get_params()const	{ return params; }
	rand48_params&	get_params()   			{ return params; }
	const unsigned short *get_xac() const	{ return params.get_xac(); }
	unsigned short *get_xac()   			{ return params.get_xac(); }

	// debugging
	virtual void dump(ostream& ost = cerr, int indent = 0) const;

private:
	rand48_params   	params; 	// polynomial container
	rand48_polynomial_t	seed_val;	// initial x value of the polynomial
	unsigned int		count;		// incremented every time a random number is generated
	double				y2; 		// 2nd value for box muller gaussian (byproduct: algorithm makes 2 values at a time)
	bool				y2_flag;	// y2 is available

	struct drand48_data dataBuf;
}; // randomizer


// global operators associated with randomizer class

inline ostream& operator<<(ostream& ost, const randomizer& obj)
{	return ost << "randomizer: XAC: " << obj.get_x() << ", " << obj.get_a() << ", " << obj.get_c();
}


#endif // RANDOMIZER_HXX



/*                                     ////
                                      |. .|
                                     <| ^ |>
                                     (  -  )
                               ooo   -------   ooo
********************************************************************************/


