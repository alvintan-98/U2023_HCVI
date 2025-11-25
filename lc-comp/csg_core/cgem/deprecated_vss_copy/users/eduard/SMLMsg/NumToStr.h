#ifndef NumToStr_h
#define NumToStr_h

#include <string>
#include "SECS2Msg.h"

#ifdef WIN32

	#define int64 __int64 		

#else

	#define int64 long long		

#endif

/**			
* Translates 32 byte integer to string.
* @param number is 32 byte integer.
* @return number as a string.
*/
std::string toString(int number);

/**			
* Translates string to 32 byte integer.
* @param number is string.
* @return number as a 32 byte integer.
*/
int toNumber(const std::string& str);

/**
* Changes number form octal or hexadecimal bases to decimal.
* param@ str is number to change. 
* If it is octal number than it starts with 0.
* If it is hexadecimal number than it starts with 0x.
* @return number in decimal notation.
*/
int64 changeToDecimal(const std::string& str);



#endif // #ifndef NumToStr_h