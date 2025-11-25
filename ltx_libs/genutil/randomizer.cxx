/*****************************************************************************************

  Copyright (C) LTX Corp. 2000-2002 ALL RIGHTS RESERVED

  Module : randomizer.cxx
  Purpose: Utilities for random number generation.

  Tabs   : set at 4 places.

  History:
	2000.05.14 - Michael Holman
		-Moved from sim_util.cxx
	2002.10.22 - Michael Holman
		-Eliminated some magic numbers involved in bit manipulation.
		-Made changes to eliminate truncation warnings in newer compiler.
	2003.11.18 - Michael Holman
		-Fixup includes.
	2004.12.16 - Michael Holman
		-Convert to new C++ standard headers.
		-Made dump functions const.

*****************************************************************************************/


#include "randomizer.hxx"
#include <cctype>		// for isspace
#include <sys/types.h>	// for time used in randomizer::seed_time()
#include <ctime>		// for time used in randomizer::seed_time()
#include <cmath>		// for sqrt & log in gaussian algorithm
#include "debug_goodies.hxx"

using namespace std;


// redundant definitions to eliminate magic numbers & make apparent the explicit relationships in code
const int SHIFT_16 = 16;


double _rand_val(double min_val, double max_val, drand48_data& dDataBuf)
{	if (min_val == max_val) { return min_val; }
	double dResult;
	drand48_r(&dDataBuf, &dResult);
	return (dResult * (max_val - min_val)) + min_val;
}



/*****************************************************************************
* *** rand48_params ***

	Handles polynomial parameters for rand48 functions.
          X sub (n+1) = (aX sub n + c) sub (mod m)       n>=0.
	NOTE: Counterintuitive 48-bit word order in xac array.
*****************************************************************************/
void rand48_params::set_x(rand48_polynomial_t x)
{
	xac[XAC_X_POS_LO] = low16(x);				// least significant
	xac[XAC_X_POS_MD] = low16(x >> SHIFT_16);
	xac[XAC_X_POS_HI] = low16(x >> SHIFT_16);	// most significant
}

void rand48_params::set_a(rand48_polynomial_t a)
{
	xac[XAC_A_POS_LO] = low16(a);				// least significant
	xac[XAC_A_POS_MD] = low16(a >> SHIFT_16);
	xac[XAC_A_POS_HI] = low16(a >> SHIFT_16);	// most significant
}

rand48_polynomial_t rand48_params::get_x() const
{
	rand48_polynomial_t x  = xac[XAC_X_POS_HI];	// most significant
	x <<= SHIFT_16;    x += xac[XAC_X_POS_MD];
	x <<= SHIFT_16;    x += xac[XAC_X_POS_LO];	// least significant
	return x;
}

rand48_polynomial_t rand48_params::get_a() const
{
	rand48_polynomial_t a  = xac[XAC_A_POS_HI];	// most significant
	a <<= SHIFT_16;    a += xac[XAC_A_POS_MD];
	a <<= SHIFT_16;    a += xac[XAC_A_POS_LO];	// least significant
	return a;
}


void rand48_params::dump(ostream& ost, int indent) const
{
	DUMP_BEGIN(ost, indent, "rand48_params");
	DUMP(get_x());
	DUMP(get_a());
	DUMP(get_c());
	DUMP_END();
}



/*****************************************************************************
* *** randomizer ***

	Class to use a cover for rand48 (drand48, lrand48 etc.) functions.
*****************************************************************************/
randomizer::randomizer()
{
	set_a();
	set_c();
	seed_time();
	initialize();
}
randomizer::randomizer(signed int seedval)
{
	set_a();
	set_c();
	seed(seedval);
	initialize();
}

void randomizer::initialize()
{
	count = 0;
 	y2_flag = false;
	lcong();
}

double randomizer::rand_val(double min_val, double max_val)
{
	if (min_val == max_val) { return min_val; }
	return (rand() * (max_val - min_val)) + min_val;
}

char randomizer::rand_val(char min_val, char max_val)
{
	if (min_val == max_val) { return min_val; }
	return (static_cast<char>(rand_uinteger()) % (max_val - min_val)) + min_val;
}

int randomizer::rand_val(int min_val, int max_val)
{
	if (min_val == max_val) { return min_val; }
	return (static_cast<int>(rand_uinteger()) % (max_val - min_val)) + min_val;
}

long randomizer::rand_val(long min_val, long max_val)
{
	if (min_val == max_val) { return min_val; }
	return (rand_uinteger() % (max_val - min_val)) + min_val;
}

char randomizer::rand_val(unsigned char min_val, unsigned char max_val)
{
	if (min_val == max_val) { return min_val; }
	return (static_cast<unsigned char>(rand_uinteger()) % (max_val - min_val)) + min_val;
}

int randomizer::rand_val(unsigned int min_val, unsigned int max_val)
{
	if (min_val == max_val) { return min_val; }
	return (static_cast<unsigned int>(rand_uinteger()) % (max_val - min_val)) + min_val;
}

long randomizer::rand_val(unsigned long min_val, unsigned long max_val)
{
	if (min_val == max_val) { return min_val; }
	return (static_cast<unsigned long>(rand_uinteger()) % (max_val - min_val)) + min_val;
}


void randomizer::seed(unsigned int seedval)
{
#if defined(_LP64)
	// in _LP64 model long long = long = 64 bits
	set_x(static_cast<rand48_polynomial_t>(seedval));
#else
	// otherwise we hope long = 32 bits and long long = 64 bits
	set_x((static_cast<rand48_polynomial_t>(seedval) << SHIFT_16)); // if long is 32-bits then make 48-bit value
#endif
	initialize();
}


void randomizer::seed_time()
{
#if defined(_LP64)
	seed(static_cast<rand48_polynomial_t>(time(0)));
#else
	seed(static_cast<unsigned int>(time(0)));
#endif
}

#ifdef NEVER
                    /* ftp://www.taygeta.com/pub/c/boxmuller.c */
                    /* boxmuller.c
                    Implements the Polar form of
                    the Box-Muller Transformation

                    (c) Copyright 1994, Everett F. Carter Jr.
                      Permission is granted by the author to use
                      this software for any application provided
                      this copyright notice is preserved.
                    */

                    float box_muller(float m, float s)
                    /* normal random variate generator */
                    /* mean m, standard deviation s */
                    {
                      float x1, x2, w, y1;
                      static float y2;
                      static int use_last = 0;

                      if (use_last) /* use value from previous call */
                      {
                        y1 = y2;
                        use_last = 0;
                      }
                      else
                      {
                        do {
                          x1 = 2.0 * ranf() - 1.0;
                          x2 = 2.0 * ranf() - 1.0;
                          w = x1 * x1 + x2 * x2;
                        } while ( w >= 1.0 );

                        w = sqrt( (-2.0 * log( w ) ) / w );
                        y1 = x1 * w;
                        y2 = x2 * w;
                        use_last = 1;
                      }

                      return( m + y1 * s );
                    }
#endif



void randomizer::dump(ostream& ost, int indent) const
{
	DUMP_BEGIN(ost, indent, "randomizer");
	DUMP(seed_val);
	DUMP(count);
	params.dump(ost, indent+1);
	DUMP_END();
}




