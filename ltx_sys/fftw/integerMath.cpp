      /*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 
#include <math.h>
#include "mathConstants.h"

int Gcd (int a, int b)
{
// This function takes in two positive integers a and b and returns their greatest
	// common divisor
	int remainder = 1,gcdVal;
	int c,d;

	c = a;
	d = b;

	// Check for positive integers 
	if ((c <= 0) | (d <= 0))
		return (0);
	
	while (remainder != 0)
	{
		gcdVal = remainder;
		if (c >= d)
		{
			remainder = (c%d);
			c = d;
			d = remainder;
			gcdVal = c;
		}
		else
		{
			remainder = (d%c);
			d = c;
			c = remainder;
			gcdVal = d;
		}
	}
	return (gcdVal);
}

int Lcm (int a, int b)
{
// This function takes in two positive integers a and b and returns their least
	// common multiple
	int gcd = 1,lcmVal;
	int c,d;

	c = a;
	d = b;

	// Check for positive integers 
	if ((c <= 0) | (d <= 0))
		return (0);
	gcd = Gcd(c,d);
	lcmVal = c*(d/gcd);
	return (lcmVal);
}

int Factor(int integer_in, int * prime_factors, int * exponents)
{
	// This function factors the positive integer integer_in and returns two arrays
	// one array is the list of prime factors of integer_in and the second array is 
	// the power to which each prime factor is raised.  The function also returns a 
	// value number_of_prime_factors which would help the user know how many elements
	// are in the two arrays.

	int k,r,number_of_prime_factors;

	k = 1;
	r = integer_in;
	number_of_prime_factors = 0;

	while (r > 1) 
	{
		if (k*k < integer_in)
			k = k + 1;
		else
			k = r;
   
		if ((r%k) == 0)
		{
			number_of_prime_factors++;
			prime_factors[number_of_prime_factors-1] = k;	
			exponents[number_of_prime_factors-1] = 0;
			while ((r%k) == 0)
			{
				exponents[number_of_prime_factors-1]++;
				r = r/k;
			}
		}
	}
	return(number_of_prime_factors);			
}

int PowerOf2(int number)
// This function returns a one if the input number is a power of 2 otherwise
// it returns a zero.
{
	double z;

	z = log((double)number)/log(2.0);

	if ((double)(int(z+0.5)) == z)
		return(1);
	else
		return(0);
}
int decimalValue(int inPoints, bool lsbFirst, int *inArray)
// This function evaluates an input serial data stream (1,0) of inPoints
// length and returns the equivalent decimal value given whether the first
// bit in the sequence is the LSB or the MSB.

{
	int i;
	int currentVal;
	currentVal = 0;
	for (i=0; i<inPoints; i++)
	{
		if (lsbFirst) 
			currentVal = currentVal+inArray[i]*(int)(pow(2.0,(double)(i)));
		else
			currentVal = currentVal+inArray[i]*(int)(pow(2.0,(double)(inPoints - i - 1))); 
	}
	return(currentVal);
}
int greyEncoder(int symbolVal, int bitsPerSymbol)
// this function takes in a decimal value in the range of 0 to 2^bitsPerSymbol-1
// greycodes the value and returns its decimal equivalent.
{
	int *G;
	int i,j,length1,length2,retVal;

	length1 = (int)(pow(2.0,(double)bitsPerSymbol));
	G = new int[length1];
	

	if (bitsPerSymbol > 0)
	{
		switch (bitsPerSymbol)
		{
	    	case 1: // no coding required
				retVal = symbolVal;
				break;

			case 2: // 
				G[0] = 0;
				G[1] = 1;
				G[2] = 3;
				G[3] = 2;
				for (i=0; i<length1; i++)
				{	
					if (symbolVal == G[i])
					{
						retVal = i;
						break;
					}
				}
	    	default: // signal space is 2^bitsPerSymbol
				G[0] = 0;
				G[1] = 1;
				G[2] = 3;
				G[3] = 2;
				for (i=2; i<bitsPerSymbol; i++)
				{
					length2 = (int)(pow(2.0,(double)i));
					for (j=0; j<length2; j++)
					{
						G[length2+j] = length2 + G[(length2-1)-j];
					}
				}
				for (i=0; i<length1; i++)
				{	
					if (symbolVal == G[i])
					{
						retVal = i;
						break;
					}
				}

		}	// end of switch
	}
	else
		retVal = symbolVal;

	delete [] G;
	return(retVal);
	
}
template <class T>
void ratApproxTemplate(T number, int *reducedFraction)
// This function returns the rational approximation of the real number "number"
// reducedFraction is a two element array the first element is the numerator and
// the second is the denominator. 
{
	double eps = 1.0e-6;  // implies 5 significant figures of accuracy in the approximation	
	double x,fp;
	int *r,*s,*ip;
	int maxIterations = 32;
	int i,k;

	ip = new int[maxIterations];
	r = new int[2];
	s = new int[2];

	x = (double)number;
	ip[0] = (int)x;
	fp = x - ip[0];
	if (fp == (T)0)
	{
		r[0] = ip[0];
		r[1] = 1;
		ArrayCopy(2,r,reducedFraction);
	}
	else
	{
		for (i=1; i<maxIterations; i++)
		{
			x = (T)1.0/fp;
			ip[i] = (int) x;
			fp = x - (T)ip[i];
			s[0] = ip[i];
			s[1] = 1;
			for (k = 0; k<i; k++)
			{
				ArrayReverse(2,s,r);
				s[0] = r[1]*ip[i-(k+1)]+r[0];
				s[1] = r[1];
			}

			if (fabs((T)s[0]/(T)s[1] - number) < eps)
			{
				break;
			}
		}
		ArrayCopy(2,s,reducedFraction);
	}
	delete [] r;
	delete [] s;
	delete [] ip;
}

void ratApprox(double number, int *reducedFraction)
{
	ratApproxTemplate(number,reducedFraction);
}
void ratApprox(float number, int *reducedFraction)
{
	ratApproxTemplate(number,reducedFraction);
}
