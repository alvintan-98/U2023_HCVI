// Engineering Notation of a value is a representation where the exponent is a multiple of 3
// Allow conversion of values into engineering notation.

#include <stdio.h>
#include <string.h>


//#define no_elements(a) (sizeof(a)/sizeof(a[0]))


static double boundaries[] = {1e0, 1e3, 1e6, 1e9, 1e12, 1e15, 1e18, 1e21, 1e24};
static char   posExp[]     = {0,   'K', 'M', 'G', 'T',  'P',  'E',  'Z',  'Y'};
static char   negExp[]     = {0,   'm', 'u', 'n', 'p',  'f',  'a',  'z',  'y'};

