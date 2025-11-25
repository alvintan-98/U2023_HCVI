#include "Checking.h"
#include "include/UTL_TracerExtensions.h"
#include "UnisonInclude.h"
#include "vector"
#include "UTLErrorHandlerSA.hxx"
#include "UnisonErrors.h"
#include "include/VarSupport.h"


bool LTXC::Vp::checkFuncParams(int inArr1Size, int inArr2Size, int outArrSize,
							const UnsignedS& Incr1, const UnsignedS& Incr2, const UnsignedS& Incr3, 
							const UnsignedS& Len, const StringS& funcName, SITE site)
{
	UTL_ErrorValueList values;
    bool ret = true;
    int lastIndex1 = 0;
    int lastIndex2 = 0;

    if (Len > 0)
    {	
       	lastIndex1 = (Len - 1)*Incr1;
		if (inArr2Size != -1)
		{
			lastIndex2 = (Len - 1)*Incr2;
		}
    }
	if (inArr1Size == 0)
	{	
	    values.push_back( UTL_ErrorValueInfo("Input Array1 size", IntS(inArr1Size)) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Input Array1 size cannot be zero", UTL_VOID,
	    site, values, __FILE__, __LINE__);
	    ret = false;
	}
	if (inArr2Size == 0)
	{	
	    values.push_back( UTL_ErrorValueInfo("Input Array2 size", IntS(inArr2Size)) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Input Array2 size cannot be zero", UTL_VOID,
	    site, values, __FILE__, __LINE__);
	    ret = false;
	}
	if (outArrSize == 0)
	{	
	    values.push_back( UTL_ErrorValueInfo("Array3 size", IntS(outArrSize)) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Output Array3 size cannot be zero", UTL_VOID,
	    site, values, __FILE__, __LINE__);
	    ret = false;
	}
    if (Incr1 == 0)
    {	
	    values.push_back( UTL_ErrorValueInfo("Incr1", Incr1) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Incr1 must be greater of 0", UTL_VOID,
	    site, values, __FILE__, __LINE__);
	    ret = false;
    }    
    if (inArr2Size != -1 && Incr2 == 0)
    {	
	    values.push_back( UTL_ErrorValueInfo("Incr2", Incr2) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Incr2 must be greater of 0", UTL_VOID,
	    site, values, __FILE__, __LINE__);
	    ret = false;
    }    
    if (outArrSize != -1 && Incr3 == 0)
    {	
	    values.push_back( UTL_ErrorValueInfo("Incr3", Incr1) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Incr3 must be greater of 0", UTL_VOID,
	    site, values, __FILE__, __LINE__);
	    ret = false;
    }    
    if (Len == 0)
    {	
	    values.push_back( UTL_ErrorValueInfo("Len", Len) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Len must be greater of 0", UTL_VOID,
	    site, values, __FILE__, __LINE__);
	    ret = false;
    }    
	if ( inArr1Size <= lastIndex1  )
	{	
	    values.push_back( UTL_ErrorValueInfo("Array1 size", UnsignedS(inArr1Size)) );
	    values.push_back( UTL_ErrorValueInfo("Last index", UnsignedS(lastIndex1)) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Last index value must be less than size of Array1", UTL_VOID,
	    site, values, __FILE__, __LINE__);
	    ret = false;
	}
	if ( inArr2Size != -1 && inArr2Size <= lastIndex2  )
	{	
	    values.push_back( UTL_ErrorValueInfo("Array2 size", UnsignedS(inArr2Size)) );
	    values.push_back( UTL_ErrorValueInfo("Last index", UnsignedS(lastIndex2)) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Last index value must be less than size of Array2", UTL_VOID,
	    site, values, __FILE__, __LINE__);
	    ret = false;
	}
	if ( outArrSize != -1 && outArrSize <= (Len-1)*Incr3  )
	{
	    values.push_back( UTL_ErrorValueInfo("Array3 size", UnsignedS(outArrSize)) );
	    values.push_back( UTL_ErrorValueInfo("Last index",  (Len-1)*Incr2) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Last index value must be less than size of Array3", UTL_VOID,
	    site, values, __FILE__, __LINE__);
	    return false;
	}
	return ret;
}

/*
* Shows an error message in case of invalid length and sizes
*/

bool LTXC::Vp::checkArithmFuncParams(unsigned int inArray1Size, unsigned int Incr1, 
						 unsigned int inArray2Size, unsigned int Incr2,
						 unsigned int outArraySize, unsigned int Incr3, unsigned int Len,
		const StringS& funcName, SITE site)
{
	UTL_ErrorValueList values;
    bool ret = true;
    unsigned int lastIndex1 = (Len - 1)*Incr1;
	unsigned int lastIndex2 = (Len - 1)*Incr2;
	unsigned int lastIndex3 = (Len - 1)*Incr3;

    if (Incr1 == 0)
    {	
	    values.push_back( UTL_ErrorValueInfo("Incr1", UnsignedS(Incr1)) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Incr1 must be greater than 0", UTL_VOID,
	    site, values, __FILE__, __LINE__);
	    ret = false;
		values.clear();
    }    
    if (Incr2 == 0)
    {	
	    values.push_back( UTL_ErrorValueInfo("Incr2", UnsignedS(Incr2)) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Incr2 must be greater than 0", UTL_VOID,
	    site, values, __FILE__, __LINE__);
	    ret = false;
		values.clear();
    }    
	if (Incr3 == 0)
    {	
	    values.push_back( UTL_ErrorValueInfo("Incr3", UnsignedS(Incr3)) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Incr3 must be greater than 0", UTL_VOID,
	    site, values, __FILE__, __LINE__);
	    ret = false;
		values.clear();
    }    
    
    if (Len == 0)
    {	
	    values.push_back( UTL_ErrorValueInfo("Len", UnsignedS(Len)) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Len must be greater than 0", UTL_VOID,
	    site, values, __FILE__, __LINE__);
	    ret = false;
		values.clear();
    }else
	{
	
		if ( inArray1Size <= lastIndex1  )
		{	
			values.push_back( UTL_ErrorValueInfo("Array1 size", UnsignedS(inArray1Size)) );
			values.push_back( UTL_ErrorValueInfo("Last index", UnsignedS(lastIndex1)) );
			UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
			funcName + " function - "
			"Last index value of the first array must be less than size of Array1", UTL_VOID,
			site, values, __FILE__, __LINE__);
			ret = false;
			values.clear();
		}

	
		if ( inArray2Size <= lastIndex2  )
		{	
			values.push_back( UTL_ErrorValueInfo("Array2 size", UnsignedS(inArray2Size)) );
			values.push_back( UTL_ErrorValueInfo("Last index", UnsignedS(lastIndex2)) );
			UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
			funcName + " function - "
			"Last index value of the second array must be less than size of Array2", UTL_VOID,
			site, values, __FILE__, __LINE__);
			ret = false;
			values.clear();
		}


	
		if ( outArraySize <= lastIndex3 )
		{	
			values.push_back( UTL_ErrorValueInfo("outArraySize size", UnsignedS(outArraySize)) );
			values.push_back( UTL_ErrorValueInfo("Last index", UnsignedS(lastIndex3)) );
			UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
			funcName + " function - "
			"Last index value of output array must be less than size of outArraySize", UTL_VOID,
			site, values, __FILE__, __LINE__);
			ret = false;
			values.clear();
		}    
	}
	return ret;
}

bool LTXC::Vp::checkCommonParams(unsigned int inArrSize,unsigned int outArrSize,
		const UnsignedS& Incr1,const UnsignedS& Incr2, const UnsignedS& Len,
		const StringS& funcName)
{
	UTL_ErrorValueList values;
    bool ret = true;
	if (inArrSize == 0)
	{	
	    values.push_back( UTL_ErrorValueInfo("Array1 size", IntS(inArrSize)) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Input Array1 size cannot be zero", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
	}
	if (outArrSize == 0)
	{	
	    values.push_back( UTL_ErrorValueInfo("Array2 size", IntS(outArrSize)) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Output Array2 size cannot be zero", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
	}
    if (Incr1 == 0)
    {	
	    values.push_back( UTL_ErrorValueInfo("Incr1", Incr1) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Incr1 must be greater of 0", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
    }    
    if (Incr2 == 0)
    {	
	    values.push_back( UTL_ErrorValueInfo("Incr2", Incr2) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Incr2 must be greater of 0", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
    }    
    if (Len == 0)
    {	
	    values.push_back( UTL_ErrorValueInfo("Len", Len) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Len must be greater of 0", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
    }    
	return ret;
}

bool LTXC::Vp::checkFuncParams(unsigned int inArrSize,unsigned int outArrSize,
		const UnsignedS& Incr1,const UnsignedS& Incr2, const UnsignedS& Len,
		const StringS& funcName)
{
	UTL_ErrorValueList values;
    bool ret = true;
    unsigned int lastIndex1 = 0;
    
    if (!checkCommonParams(inArrSize,outArrSize,Incr1,Incr2,Len,funcName))
      return false;
    
    if (Len > 0)
       	lastIndex1 = (Len - 1)*Incr1;

    if ( inArrSize <= lastIndex1 )
	{	
	    values.push_back( UTL_ErrorValueInfo("Array1 size", UnsignedS(inArrSize)) );
	    values.push_back( UTL_ErrorValueInfo("Last index", UnsignedS(lastIndex1)) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Array1 size must be greater of Last index value", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
	}
	if ( outArrSize <= (Len-1)*Incr2)
	{
	    values.push_back( UTL_ErrorValueInfo("Array2 size", UnsignedS(outArrSize)) );
	    values.push_back( UTL_ErrorValueInfo("Last index",  (Len-1)*Incr2) );
	    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
	    funcName + " function - "
	    "Array2 size must be greater of Last index value", UTL_VOID,
	    NO_SITES, values, __FILE__, __LINE__);
	    ret = false;
	}
	return ret;
}

