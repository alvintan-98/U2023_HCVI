/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#ifndef INTEGER_MATH_H
#define INTEGER_MATH_H
int Gcd (int a, int b);
int Lcm (int a, int b);
int Factor(int integer_in, int * prime_factors, int * exponents);
int PowerOf2(int number);
int decimalValue(int inPoints, bool lsbFirst, int *inArray);
int  greyEncoder(int symbolVal, int bitsPerSymbol);
void ratApprox(double number, int *reducedFraction);
void ratApprox(float number, int *reducedFraction);
#endif
