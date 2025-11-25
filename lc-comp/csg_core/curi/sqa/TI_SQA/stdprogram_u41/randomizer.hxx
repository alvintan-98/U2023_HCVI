 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : randomizer.hxx                
        VERSION NO.     : 1.3
        FILE CREATED    : 11/29/12 14:31:33
        PREVIOUS DELTA  : 05/30/06 17:58:44
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.randomizer.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  randomizer.hxx                   ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     02/26/04    First TI release of randomizer       ***/
/***  dvo   1.2     05/04/06    Linux compile updates                ***/
/***  dvo   1.3     05/30/06    More Linux updates                   ***/
/***                                                                 ***/
/***********************************************************************/

/*****************************************************************************************

  Copyright (C) LTX Corp. 2000-2003 ALL RIGHTS RESERVED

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
*****************************************************************************************/


#ifndef _RANDOMIZER_HXX_ 
#define _RANDOMIZER_HXX_ 

#include <mtplib/ev_iostream.hxx>	// for ostream
#include <stdio.h>		// for FILE in DebugDump
#include <stdlib.h> 	// for random num functions, ato<x>, abs
#include "std_globs.hxx"
#include "debug_goodies.hxx"
#include <sys/types.h>	// for time
#include <time.h>		// for time



// redundant definitions to eliminate magic numbers & make apparent the explicit relationships in code
const double HUNDRED_PCT = 100.0;


// Test to see if a random operation should take place. The parameter pct is the rate of occurance
// percentage. Returns TRUE if the event should happen, FALSE otherwise.
inline bool chk_rand_percent(double pct)
{	return (pct >= HUNDRED_PCT || (pct > 0.0 && drand48()*HUNDRED_PCT <= pct)) ? true : false;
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
inline void	seed_rand()
{	srand48(static_cast<long>(time(0)));
}
inline void	seed_rand(long seed)
{	srand48(seed);
}

// get a random double value between the given limits
double _rand_val(double min_val, double max_val);
// this odd code is to avoid compiler using rand_val template below for double
inline double rand_val(double min_val, double max_val)
{	return _rand_val(min_val, max_val);
}
// template for getting a random integer type value between the given limits
template<class T> T rand_val(T min_val, T max_val)
{	if (min_val == max_val) { return min_val; }
	return (static_cast<T>(lrand48()) % (max_val - min_val)) + min_val;
}



// default polynomial parameters for rand48 functions
const unsigned long long DFLT_LCONG48_A = 0x5DEECE66DLL;
const unsigned long long DFLT_LCONG48_C = 0xB;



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
	void set_x(unsigned long long x);
	void set_a(unsigned long long a = DFLT_LCONG48_A);
	void set_c(unsigned long long c = DFLT_LCONG48_C)	{ xac[XAC_C_POS] = low16(c); }
	unsigned long long get_x() const;
	unsigned long long get_a() const;
	unsigned long long get_c() const	{ return xac[XAC_C_POS]; }

	void seed(unsigned long long seedval)	{ set_x(seedval); }
	void seed(unsigned short seedv16[SEED_SIZE]);
	void lcong(unsigned short param[XAC_SIZE]);
	unsigned short *get_xac()   			{ return xac; }
	const unsigned short *get_xac() const	{ return xac; }
	virtual void dump(ostream& ost, int indent);

	unsigned short	low16(unsigned long long ull)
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
	 randomizer(long seedval);
	 randomizer(unsigned long long x, unsigned long long a = DFLT_LCONG48_A, unsigned long long c = DFLT_LCONG48_C)
	 {   count = 0;
	 	 lcong(x, a, c);
	 }
	 randomizer(const char* xac_str)
	 {   count = 0;
	 	 lcong(xac_str);
	 }
	 randomizer(rand48_params& xac)
	 {   count = 0;
	 	 lcong(xac);
	 }
	 virtual ~randomizer() {}

	// Test to see if a random operation should take place. The parameter pct is the rate of occurance
	// percentage. Returns TRUE if the event should happen, FALSE otherwise.
	boolean chk_rand_percent(double pct)
	{	return (pct > 0.0 && drand()*HUNDRED_PCT <= pct) ? TRUE : FALSE;
	}
	// get random value between limits given
	double rand_val(double min_val, double max_val);
	char   rand_val(char min_val, char max_val);
	int    rand_val(int min_val, int max_val);
	long   rand_val(long min_val, long max_val);
	char   rand_val(unsigned char min_val, unsigned char max_val);
	int    rand_val(unsigned int min_val, unsigned int max_val);
	long   rand_val(unsigned long min_val, unsigned long max_val);
	// get random floating point numbers: 0.0 to 1.0
	double drand();
	// get random unsigned integers: 0 to 2**31
	long lrand();
	// get random signed integers: -2**31 to 2**31
	long slrand();

	// Seed/configure/query the random number generator polynomial
	void seed_time();
	void seed(const char* seedstr)			{ set_x(seedstr); }
	void seed(long seedval) 				{ seed(static_cast<unsigned long>(seedval)); }
	void seed(unsigned long seedval);
	void seed(long long seedval) 			{ seed(static_cast<unsigned long long>(seedval)); }
	void seed(unsigned long long seedval)	{ set_x(seedval); }
	void lcong(rand48_params& newparams)
	{	params = newparams;
		seed_val = get_x();
	}
	void lcong(const char* xac_str);	// space and/or comma separated "x,a,c"
	void lcong(unsigned long long x, unsigned long long a = DFLT_LCONG48_A, unsigned long long c = DFLT_LCONG48_C);
	void lcong()
	{	lcong48(params.get_xac());
	}
	void set_x(const char* x)		{ if (VERIFY(x != NULL)) { set_x(strtoull(x, 0, 0)); } }
	void set_a(const char* a)		{ if (VERIFY(a != NULL)) { set_a(strtoull(a, 0, 0)); } }
	void set_c(const char* c)		{ if (VERIFY(c != NULL)) { set_c(strtoull(c, 0, 0)); } }
	void set_x(unsigned long long x)
	{	params.set_x(x);
		seed_val = x;
	}
	void set_a(unsigned long long a = DFLT_LCONG48_A)
	{	params.set_a(a);
	}
	void set_c(unsigned long long c = DFLT_LCONG48_C)
	{	params.set_c(c);
	}
	unsigned long long get_seed()	const	{ return seed_val; }
	unsigned long long get_x()		const	{ return params.get_x(); }
	unsigned long long get_a()		const	{ return params.get_a(); }
	unsigned long long get_c()		const	{ return params.get_c(); }
	const rand48_params& get_params()const	{ return params; }
	rand48_params&	get_params()   			{ return params; }
	const unsigned short *get_xac() const	{ return params.get_xac(); }
	unsigned short *get_xac()   			{ return params.get_xac(); }

	// count - the number of calls to random number functions
	void reset_count()					{ count = 0; }
	void set_count(unsigned long val)	{ count = val; }
	unsigned long get_count() 			{ return count; }
	virtual void dump(ostream& ost = cerr, int indent = 0);
	virtual void DebugDump(FILE *fout = stderr, int indent = 0) { dump(cerr, indent); }

private:
	rand48_params   	params;
	unsigned long long	seed_val;
	unsigned long		count;	// incremented every time a random number is generated
}; // randomizer


// randomizer class inline bodies

// get random floating point numbers: 0.0 to 1.0
inline double randomizer::drand()
{	++count;
	return(erand48(params.get_xac()));
}
// get random unsigned integers: 0 to 2**31
inline long randomizer::lrand()
{	++count;
	return(nrand48(params.get_xac()));
}
// get random signed integers: -2**31 to 2**31
inline long randomizer::slrand()
{	++count;
	return(jrand48(params.get_xac()));
}

inline void randomizer::seed_time()
{
#if defined(_LP64)
	seed(static_cast<unsigned long long>(time(0)));
#else
	seed(static_cast<unsigned long>(time(0)));
#endif
}


// global operators associated with randomizer class

inline ostream& operator<<(ostream& ost, const randomizer& obj)
{	return ost << "randomizer: XAC: " << obj.get_x() << ", " << obj.get_a() << ", " << obj.get_c();
}


#endif // _RANDOMIZER_HXX_



/*                                     ////
                                      |. .|
                                     <| ^ |>
                                     (  -  )
                               ooo   -------   ooo
********************************************************************************/


