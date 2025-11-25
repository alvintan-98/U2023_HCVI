// Copyright (C) Trillium A Division of LTX 2001
//               ALL RIGHTS RESERVED
//
// Author: RR Van Tuyl
// Module: engNotation
// Created: October 2001
// Description: Engineering Notation of a value is a representation where the exponent is a 
//              multiple of 3.  Allow conversion of values into engineering notation.
//              Exponents whose absolute value is less than 24 is expressed with a single
//              MKS system character:
//
//                10^3  - K           10^-3  - m                // Note upper case letter
//                10^6  - M           10^-6  - u                //      used for exponents
//                10^9  - G           10^-9  - n                //      greater than 0,
//                10^12 - T           10^-12 - p                //      lower case otherwise
//                10^15 - P           10^-15 - f
//                10^18 - E           10^-18 - a
//                10^21 - Z           10^-21 - z
//                10^24 - Y           10^-24 - y


#ifndef engNotation_hxx
#define engNotation_hxx



// A little class to allow definition of a value with its unit

struct RealUnit {
double val;
char   unit;

  RealUnit() {}
  RealUnit(double Val, char Unit) {val = Val; unit = Unit;}

  };


class EngNotation {
  
int   maxWidth;

char* stg;

public:

  // Instantiate object with the maximum string width that will be needed for the 
  // translation.

  EngNotation()             {maxWidth = 0; stg = 0;}

  EngNotation(int MaxWidth) {stg = 0; set(MaxWidth);}
 ~EngNotation() {delete [] stg;}
  
  // Set width, create string

  void set(int width) 
                   {maxWidth = width; if (stg) delete [] stg; stg = new char[maxWidth + 1];}

private:
  };

#endif
