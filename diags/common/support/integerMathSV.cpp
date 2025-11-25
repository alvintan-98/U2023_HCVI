#include "DiagCommonSupport.h"

IntS Gcd (IntS a, IntS b)
{
	int aa = a, bb=b;
	return(Gcd(aa,bb));
}
IntS Lcm (IntS a, IntS b)
{
	int aa = a, bb=b;
	return(Lcm(aa,bb));
}
IntS Factor(IntS integer_in, IntS1D &prime_factors, IntS1D &exponents)
{
	unsigned int sz, sz2;
	int lValue = integer_in,number_of_primefactors;
	int *lArray;
	int *lArray2;
	sz = prime_factors.GetSize();
	sz2 = exponents.GetSize();
	lArray = new int[sz];
	lArray2 = new int[sz2];
	number_of_primefactors = Factor(lValue,lArray,lArray2);
	iArray2svIntS1D (lArray,prime_factors);
	iArray2svIntS1D (lArray2,exponents);
	delete [] lArray;
	delete [] lArray2;
	return(number_of_primefactors);
}
IntS PowerOf2(IntS number)
{
	int aa = number;
	return(PowerOf2(aa));
}
IntS decimalValue(IntS inPoints, bool lsbFirst, IntS1D &inArray)
{
	int sz,result;
	int aa = inPoints;
	int *lArray;
	sz = inArray.GetSize();
	lArray = new int[sz];
	result = decimalValue(aa,lsbFirst, lArray);
	delete [] lArray;
	return(result);
}
IntS  greyEncoder(IntS symbolVal, IntS bitsPerSymbol)
{
	int aa = symbolVal, bb = bitsPerSymbol;
	return(greyEncoder(aa,bb));
}
void ratApprox(FloatS number, IntS1D &reducedFraction)
{
	double lValue = number;
	int lArray[2];
	ratApprox(lValue,lArray);
	iArray2svIntS1D (lArray,reducedFraction);
}
