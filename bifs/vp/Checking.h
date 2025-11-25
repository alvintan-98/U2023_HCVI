#ifndef CHECKING_H_
#define CHECKING_H_

#include "Unison.h"

namespace LTXC
{
	//-----------------------------------------------------------------------------
	//!
	//! This is the interface definitions for a common functions for vector processing library.
	//!
	//-----------------------------------------------------------------------------

	namespace Vp
	{
	

	bool checkFuncParams(int inArr1Size, int inArr2Size, int outArrSize,
						const UnsignedS& Incr1, const UnsignedS& Incr2, const UnsignedS& Incr3, 
						const UnsignedS& Len, const StringS& funcName, SITE site);

	bool checkArithmFuncParams(unsigned int inArray1Size, unsigned int Incr1, 
							 unsigned int inArray2Size, unsigned int Incr2,
							 unsigned int outArraySize, unsigned int Incr3, unsigned int Len,
							 const StringS& funcName, SITE site);
	
	bool checkCommonParams(unsigned int inArrSize,unsigned int outArrSize,
			const UnsignedS& Incr1,const UnsignedS& Incr2, const UnsignedS& Len,
			const StringS& funcName);
	
	bool checkFuncParams(unsigned int inArrSize,unsigned int outArrSize,
			const UnsignedS& Incr1,const UnsignedS& Incr2, const UnsignedS& Len,
			const StringS& funcName);

	};

};



#endif /*CHECKING_H_*/
