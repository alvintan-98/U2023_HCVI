// ****************************** Unison ***************************************
// CodecFcts.cpp
// Source for codec functions 
// ****************************** Unison ***************************************

#include <MtStack.h>
#include "vector"
#include "UnisonErrors.h"
#include <UTL_TracerExtensions.h>
#include <Profiler/ProfilerTimer.hxx>
#include <errno.h>
#include <math.h>

namespace UTL {

static void Codec_ACodeCore( const double* Expression, 
                       unsigned nCount, int* results );

static void Codec_ADecodeCore( const int* Expression, 
                            unsigned nCount, double* results, SITE site = NO_SITES);

static void Codec_MuCodeCore( const double* pExpression,
                              unsigned nCount, int* pResults );

static void Codec_MuDecodeCore( const int* pExpression,
                              unsigned nCount, double* pResults, SITE site = NO_SITES);

UTL_CODEC CODEC; // useless since all methods are static be still define for completeness

// Look-up tables used for decoding mu-255 (mudec) and A-law (adec).

double mu255Table[] = {
     0.0,     2.0,     4.0,     6.0,     8.0,    10.0,    12.0,    14.0,
    16.0,    18.0,    20.0,    22.0,    24.0,    26.0,    28.0,    30.0,
    33.0,    37.0,    41.0,    45.0,    49.0,    53.0,    57.0,    61.0,
    65.0,    69.0,    73.0,    77.0,    81.0,    85.0,    89.0,    93.0,
    99.0,   107.0,   115.0,   123.0,   131.0,   139.0,   147.0,   155.0,
   163.0,   171.0,   179.0,   187.0,   195.0,   203.0,   211.0,   219.0,
   231.0,   247.0,   263.0,   279.0,   295.0,   311.0,   327.0,   343.0,
   359.0,   375.0,   391.0,   407.0,   423.0,   439.0,   455.0,   471.0,
   495.0,   527.0,   559.0,   591.0,   623.0,   655.0,   687.0,   719.0,
   751.0,   783.0,   815.0,   847.0,   879.0,   911.0,   943.0,   975.0,
  1023.0,  1087.0,  1151.0,  1215.0,  1279.0,  1343.0,  1407.0,  1471.0,
  1535.0,  1599.0,  1663.0,  1727.0,  1791.0,  1855.0,  1919.0,  1983.0,
  2079.0,  2207.0,  2335.0,  2463.0,  2591.0,  2719.0,  2847.0,  2975.0,
  3103.0,  3231.0,  3359.0,  3487.0,  3615.0,  3743.0,  3871.0,  3999.0,
  4191.0,  4447.0,  4703.0,  4959.0,  5215.0,  5471.0,  5727.0,  5983.0,
  6239.0,  6495.0,  6751.0,  7007.0,  7263.0,  7519.0,  7775.0,  8031.0,
     0.0,    -2.0,    -4.0,    -6.0,    -8.0,   -10.0,   -12.0,   -14.0,
   -16.0,   -18.0,   -20.0,   -22.0,   -24.0,   -26.0,   -28.0,   -30.0,
   -33.0,   -37.0,   -41.0,   -45.0,   -49.0,   -53.0,   -57.0,   -61.0,
   -65.0,   -69.0,   -73.0,   -77.0,   -81.0,   -85.0,   -89.0,   -93.0,
   -99.0,  -107.0,  -115.0,  -123.0,  -131.0,  -139.0,  -147.0,  -155.0,
  -163.0,  -171.0,  -179.0,  -187.0,  -195.0,  -203.0,  -211.0,  -219.0,
  -231.0,  -247.0,  -263.0,  -279.0,  -295.0,  -311.0,  -327.0,  -343.0,
  -359.0,  -375.0,  -391.0,  -407.0,  -423.0,  -439.0,  -455.0,  -471.0,
  -495.0,  -527.0,  -559.0,  -591.0,  -623.0,  -655.0,  -687.0,  -719.0,
  -751.0,  -783.0,  -815.0,  -847.0,  -879.0,  -911.0,  -943.0,  -975.0,
 -1023.0, -1087.0, -1151.0, -1215.0, -1279.0, -1343.0, -1407.0, -1471.0,
 -1535.0, -1599.0, -1663.0, -1727.0, -1791.0, -1855.0, -1919.0, -1983.0,
 -2079.0, -2207.0, -2335.0, -2463.0, -2591.0, -2719.0, -2847.0, -2975.0,
 -3103.0, -3231.0, -3359.0, -3487.0, -3615.0, -3743.0, -3871.0, -3999.0,
 -4191.0, -4447.0, -4703.0, -4959.0, -5215.0, -5471.0, -5727.0, -5983.0,
 -6239.0, -6495.0, -6751.0, -7007.0, -7263.0, -7519.0, -7775.0, -8031.0
};

double alawTable[]  = { 
     2.0,     6.0,    10.0,    14.0,    18.0,    22.0,    26.0,    30.0,
    34.0,    38.0,    42.0,    46.0,    50.0,    54.0,    58.0,    62.0,
    66.0,    70.0,    74.0,    78.0,    82.0,    86.0,    90.0,    94.0,
    98.0,   102.0,   106.0,   110.0,   114.0,   118.0,   122.0,   126.0,
   132.0,   140.0,   148.0,   156.0,   164.0,   172.0,   180.0,   188.0,
   196.0,   204.0,   212.0,   220.0,   228.0,   236.0,   244.0,   252.0,
   264.0,   280.0,   296.0,   312.0,   328.0,   344.0,   360.0,   376.0,
   392.0,   408.0,   424.0,   440.0,   456.0,   472.0,   488.0,   504.0,
   528.0,   560.0,   592.0,   624.0,   656.0,   688.0,   720.0,   752.0,
   784.0,   816.0,   848.0,   880.0,   912.0,   944.0,   976.0,  1008.0,
  1056.0,  1120.0,  1184.0,  1248.0,  1312.0,  1376.0,  1440.0,  1504.0,
  1568.0,  1632.0,  1696.0,  1760.0,  1824.0,  1888.0,  1952.0,  2016.0,
  2112.0,  2240.0,  2368.0,  2496.0,  2624.0,  2752.0,  2880.0,  3008.0,
  3136.0,  3264.0,  3392.0,  3520.0,  3648.0,  3776.0,  3904.0,  4032.0,
  4224.0,  4480.0,  4736.0,  4992.0,  5248.0,  5504.0,  5760.0,  6016.0,
  6272.0,  6528.0,  6784.0,  7040.0,  7296.0,  7552.0,  7808.0,  8064.0,
    -2.0,    -6.0,   -10.0,   -14.0,   -18.0,   -22.0,   -26.0,   -30.0,
   -34.0,   -38.0,   -42.0,   -46.0,   -50.0,   -54.0,   -58.0,   -62.0,
   -66.0,   -70.0,   -74.0,   -78.0,   -82.0,   -86.0,   -90.0,   -94.0,
   -98.0,  -102.0,  -106.0,  -110.0,  -114.0,  -118.0,  -122.0,  -126.0,
  -132.0,  -140.0,  -148.0,  -156.0,  -164.0,  -172.0,  -180.0,  -188.0,
  -196.0,  -204.0,  -212.0,  -220.0,  -228.0,  -236.0,  -244.0,  -252.0,
  -264.0,  -280.0,  -296.0,  -312.0,  -328.0,  -344.0,  -360.0,  -376.0,
  -392.0,  -408.0,  -424.0,  -440.0,  -456.0,  -472.0,  -488.0,  -504.0,
  -528.0,  -560.0,  -592.0,  -624.0,  -656.0,  -688.0,  -720.0,  -752.0,
  -784.0,  -816.0,  -848.0,  -880.0,  -912.0,  -944.0,  -976.0, -1008.0,
 -1056.0, -1120.0, -1184.0, -1248.0, -1312.0, -1376.0, -1440.0, -1504.0,
 -1568.0, -1632.0, -1696.0, -1760.0, -1824.0, -1888.0, -1952.0, -2016.0,
 -2112.0, -2240.0, -2368.0, -2496.0, -2624.0, -2752.0, -2880.0, -3008.0,
 -3136.0, -3264.0, -3392.0, -3520.0, -3648.0, -3776.0, -3904.0, -4032.0,
 -4224.0, -4480.0, -4736.0, -4992.0, -5248.0, -5504.0, -5760.0, -6016.0,
 -6272.0, -6528.0, -6784.0, -7040.0, -7296.0, -7552.0, -7808.0, -8064.0
};

// ################################################################
// ##########  ACode  #############################################
// ################################################################

IntS1D UTL_CODEC::ACode
(
    const FloatS1D& Expression
)
{
    UTL_TRACE_BIFS_SSITE();

    IntS1D Results( Expression.GetSize(), 0 );

    // Get the pointers to the Expression array.
    const double* pExpressionFrom = NULL;
    const double* pExpressionTo = NULL;

    if (UTL_SV_Helpers::GetPointers(Expression, pExpressionFrom, pExpressionTo) != true)
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
            "The Expression argument has not been properly initialized.",
            UTL_VOID, NO_SITES, "Expression size", IntS(Expression.GetSize()),
            __FILE__, __LINE__ );
        return Results;
    }

    // Get the pointers from the return array.  
    int* pResultsFrom = NULL;
    int* pResultsTo = NULL;
    UTL_SV_Helpers::GetPointers(Results, pResultsFrom, pResultsTo);

    Codec_ACodeCore( pExpressionFrom, Expression.GetSize(), pResultsFrom );

    return Results;

} // ACode IntS1D

// ###############################################################
// ####### ACode Single Site routine for Multithreaded use #######
// ###############################################################

void ACode_ss
(
    UTL_MT_StackS& stack
)
{
    const double* pExpFrom = NULL;
    const double* pExpTo = NULL;

    int* pResultsFrom = NULL;
    int* pResultsTo = NULL;

    unsigned nCount = 0;

    stack.PopConstFloat(pExpFrom, pExpTo);
    stack.PopInt(pResultsFrom, pResultsTo);
    nCount = stack.PopIntS();

    Codec_ACodeCore(pExpFrom, nCount, pResultsFrom);

} // ACode_ss

// ################################################################
// ################################################################

IntM1D UTL_CODEC::ACode
(
    const FloatM1D& Expression
)
{
    UTL_TRACE_BIFS_MSITE();

    IntM1D Results( Expression.GetSize(), 0 );

    //Results.SetOffset( Expression.GetOffSet() );

    UTL_MT_Stack stack;
    stack.Push( Expression );
    stack.Push( Results );
    IntS samplesSize = Expression.GetSize();
    stack.Push( samplesSize );

    UTL_MT_Execute( ACode_ss, stack );

    return Results;
} // ACode IntM1D

// ################################################################
// ################################################################

void Codec_ACodeCore
(
    const double* pExpression,
    unsigned nCount,
    int* pResults
)
{
    // Do the work here.  The code below is from compenc.c, and was changed to
    // support the pointers.
    //TCArray<DOUBLE> input;
    //TCArray<WORD> result;
    unsigned n = 0;     // LCOUNT
    int chordtmp = 0;   // WORD
    int negative = 0;   // WORD
    int value = 0; // COUNT

    for (n = 0; n < nCount; n++)
    {
        //value = (COUNT) input[n];
        value = (int)(*pExpression);

        if ((negative = (value < 0)))
        {
            value *= -1;
        }

        if (value > 8191)
        {
            //result[n] = negative ? 255 : 127;
            *pResults = negative ? 255 : 127;
        }
        else
        {
            for (chordtmp=7; (chordtmp > 1) && ((value & 0170000) == 0) ; chordtmp--)
            {
                value *= 2;
            }

            if ((chordtmp == 1) && (value < 010000))
            {
                //result[n] = (0200 * negative) + (value & 07400)/0400;
                *pResults = (0200 * negative) + (value & 07400)/0400;
            }
            else
            {
                //result[n] = (020 * chordtmp) + (0200 * negative) + (value & 07400)/0400;
                *pResults = (020 * chordtmp) + (0200 * negative) + (value & 07400)/0400;
            }
        }
        pExpression++;
        pResults++;
    }
} // ACodeCore

// ################################################################
// ##########  ADecode  ###########################################
// ################################################################

FloatS1D UTL_CODEC::ADecode
(
    const IntS1D& Expression
)
{
    UTL_TRACE_BIFS_SSITE();

    FloatS1D Results( Expression.GetSize(), 0 );

    // Get the pointers to the Expression array.
    const int* pExpressionFrom = NULL;
    const int* pExpressionTo = NULL;

    if (UTL_SV_Helpers::GetPointers(Expression, pExpressionFrom, pExpressionTo) != true)
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
            "The Expression argument has not been properly initialized.",
            UTL_VOID, NO_SITES, "Expression size", IntS(Expression.GetSize()),
            __FILE__, __LINE__ );
        return Results;
    }

    // Get the pointers from the return array.  
    double* pResultsFrom = NULL;
    double* pResultsTo = NULL;
    UTL_SV_Helpers::GetPointers(Results, pResultsFrom, pResultsTo);
    Codec_ADecodeCore( pExpressionFrom, Expression.GetSize(), pResultsFrom );

    return Results;

} // ADecode IntS1D

// ################################################################
// ################################################################

FloatS1D UTL_CODEC::ADecode
(
    const UnsignedS1D& Expression
)
{
    UTL_TRACE_BIFS_SSITE();

    FloatS1D Results( Expression.GetSize(), 0.0 );

    // Get the pointers to the Expression array.
    const unsigned* pExpressionFrom = NULL;
    const unsigned* pExpressionTo = NULL;

    if (UTL_SV_Helpers::GetPointers(Expression, pExpressionFrom, pExpressionTo) != true)
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
            "The Expression argument has not been properly initialized.",
            UTL_VOID, NO_SITES, "Expression size", IntS(Expression.GetSize()),
            __FILE__, __LINE__ );
        return Results;
    }

    // Convert the unsigned input to integers to call the core routine.
    // Results are always doubles so no conversion necessary later.
    int tExp[Expression.GetSize()];
    const unsigned* ptu = pExpressionFrom;
    unsigned n = 0;
    while (ptu < pExpressionTo)
    {
        tExp[n++] = *ptu++;
    }

    // Get the pointers from the return array.  
    double* pResultsFrom = NULL;
    double* pResultsTo = NULL;
    UTL_SV_Helpers::GetPointers(Results, pResultsFrom, pResultsTo);

    Codec_ADecodeCore( tExp, Expression.GetSize(), pResultsFrom );

    return Results;

} // ADecode UnsignedS1D

// ################################################################
// ###### ADecode Single Site routines for Multithreaded use ######
// ################################################################

void ADecode_int_ss
(
    UTL_MT_StackS& stack
)
{
    const int* pExpFrom = NULL;
    const int* pExpTo = NULL;

    double* pResultsFrom = NULL;
    double* pResultsTo = NULL;

    unsigned nCount = 0;

    stack.PopConstInt(pExpFrom, pExpTo);
    stack.PopFloat(pResultsFrom, pResultsTo);
    nCount = stack.PopIntS();

    Codec_ADecodeCore(pExpFrom, nCount, pResultsFrom, stack.GetSite());

} // ADecode_int_ss

// ################################################################
// ################################################################

void ADecode_unsigned_ss
(
    UTL_MT_StackS& stack
)
{
    const unsigned* pExpFrom = NULL;
    const unsigned* pExpTo = NULL;

    double* pResultsFrom = NULL;
    double* pResultsTo = NULL;

    unsigned nCount = 0;

    stack.PopConstUnsigned(pExpFrom, pExpTo);
    stack.PopFloat(pResultsFrom, pResultsTo);
    nCount = stack.PopIntS();
 
    // Convert the unsigned input to integers to call the core routine.
    // Results are always doubles so no conversion necessary later.
    int tExp[nCount];
    const unsigned* ptu = pExpFrom;
    unsigned n = 0;
    while (ptu < pExpTo)
    {
        tExp[n++] = *ptu++;
    }

    Codec_ADecodeCore(tExp, nCount, pResultsFrom, stack.GetSite());

} // ADecode_unsigned_ss

// ################################################################
// ################################################################

FloatM1D UTL_CODEC::ADecode
(
    const IntM1D& Expression
)
{
    UTL_TRACE_BIFS_MSITE();

    FloatM1D Results( Expression.GetSize(), 0 );

    UTL_MT_Stack stack;
    stack.Push( Expression );
    stack.Push( Results );
    IntS samplesSize = Expression.GetSize();
    stack.Push( samplesSize );

    UTL_MT_Execute( ADecode_int_ss, stack );

    return Results;
} // ADecode IntM1D

// ################################################################
// ################################################################

FloatM1D UTL_CODEC::ADecode
(
    const UnsignedM1D& Expression
)
{
    UTL_TRACE_BIFS_MSITE();

    FloatM1D Results( Expression.GetSize(), 0 );

    UTL_MT_Stack stack;
    stack.Push( Expression );
    stack.Push( Results );
    IntS samplesSize = Expression.GetSize();
    stack.Push( samplesSize );

    UTL_MT_Execute( ADecode_unsigned_ss, stack );

    return Results;

} // ADecode IntM1D

// ################################################################
// ################################################################

void Codec_ADecodeCore
(
    const int* pExpression,
    unsigned nCount,
    double* pResults,
    SITE site
)
{
    unsigned i, n = 0;
    for (n=0; n < nCount; n++)
    {
    	i = (unsigned)*pExpression;
        if (i <= 255)
        {
            //result[n] = alaw_table[ input[n] ];
            *pResults = alawTable[i];
        }
        else
        {  // invalid input
            //result[n] = 1.0;  /* this is what the 'old' code does... */
            *pResults = 1.0; // This is what the 'old old' code does...

            UTL_ErrorValueList  value_list;
            value_list.push_back (UTL_ErrorValueInfo("Value", IntS(*pExpression)));
            value_list.push_back (UTL_ErrorValueInfo("Expression index", IntS(n)));
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                "The Expression argument has an illegal value.",
                UTL_VOID, site, value_list, __FILE__, __LINE__ );
        }

        pExpression++;
        pResults++;
    }
} // Codec_ADecodeCore


// ################################################################
// ##########  MuCode  ############################################
// ################################################################

IntS1D UTL_CODEC::MuCode
(
    const FloatS1D& Expression
)
{
    UTL_TRACE_BIFS_SSITE();

    IntS1D Results( Expression.GetSize(), 0 );

    // Get the pointers to the Expression array.
    const double* pExpressionFrom = NULL;
    const double* pExpressionTo = NULL;

    if (UTL_SV_Helpers::GetPointers(Expression, pExpressionFrom, pExpressionTo) != true)
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
            "The Expression argument has not been properly initialized.",
            UTL_VOID, NO_SITES, "Expression size", IntS(Expression.GetSize()),
            __FILE__, __LINE__ );
        return Results;
    }

    // Get the pointers from the return array.  
    int* pResultsFrom = NULL;
    int* pResultsTo = NULL;
    UTL_SV_Helpers::GetPointers(Results, pResultsFrom, pResultsTo);

    Codec_MuCodeCore( pExpressionFrom, Expression.GetSize(), pResultsFrom );

    return Results;

} // MuCode S1D

// ###############################################################
// ###### MuCode Single Site routine for Multithreaded use #######
// ###############################################################

void MuCode_ss
(
    UTL_MT_StackS& stack
)
{
    const double* pExpFrom = NULL;
    const double* pExpTo = NULL;

    int* pResultsFrom = NULL;
    int* pResultsTo = NULL;

    unsigned nCount = 0;

    stack.PopConstFloat(pExpFrom, pExpTo);
    stack.PopInt(pResultsFrom, pResultsTo);
    nCount = stack.PopIntS();

    Codec_MuCodeCore(pExpFrom, nCount, pResultsFrom);

} // MuCode_ss

// ################################################################
// ################################################################

IntM1D UTL_CODEC::MuCode
(
    const FloatM1D& Expression
)
{
    UTL_TRACE_BIFS_MSITE();

    IntM1D Results( Expression.GetSize(), 0 );

    //Results.SetOffset( Expression.GetOffSet() );

    UTL_MT_Stack stack;
    stack.Push( Expression );
    stack.Push( Results );
    IntS samplesSize = Expression.GetSize();
    stack.Push( samplesSize );

    UTL_MT_Execute( MuCode_ss, stack );

    return Results;
} // MuCode IntM1D


// ################################################################
// ################################################################

void Codec_MuCodeCore
(
    const double* pExpression,
    unsigned nCount,
    int* pResults
)
{
    int chordtmp = 0;   // WORD
    int negative = 0;   // WORD
    int value = 0; // COUNT
    unsigned n = 0;

    for (n = 0; n < nCount; n++)
    {
    	//value = (COUNT) input[n];
    	value = (int)(*pExpression);

    	if ((negative = (value < 0)))
        {
    		value *= -1;
        }
	
        if ((value += 33) > 8191)
        {
            //result[n] = negative ? 255 : 127;
            *pResults = negative ? 255 : 127;
        }
        else
        {
            for (chordtmp = 7 ; chordtmp && ((value & 0170000) == 0) ; chordtmp--)
            {
                value *= 2;
            }

            //result[n] = (0200 * negative) + (020 * chordtmp) + (value & 07400)/0400;
            *pResults = (0200 * negative) + (020 * chordtmp) + (value & 07400)/0400;
        }

        pExpression++;
        pResults++;
    }

} // Codec_MuCodeCore

// ################################################################
// ##########  MuDecode  ##########################################
// ################################################################

FloatS1D UTL_CODEC::MuDecode
(
    const IntS1D& Expression
)
{
    UTL_TRACE_BIFS_SSITE();

    FloatS1D Results( Expression.GetSize(), 0 );

    // Get the pointers to the Expression array.
    const int* pExpressionFrom = NULL;
    const int* pExpressionTo = NULL;

    if (UTL_SV_Helpers::GetPointers(Expression, pExpressionFrom, pExpressionTo) != true)
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
            "The Expression argument has not been properly initialized.",
            UTL_VOID, NO_SITES, "Expression size", IntS(Expression.GetSize()),
            __FILE__, __LINE__ );
        return Results;
    }

    // Get the pointers from the return array.  
    double* pResultsFrom = NULL;
    double* pResultsTo = NULL;
    UTL_SV_Helpers::GetPointers(Results, pResultsFrom, pResultsTo);

    // Call the core routine.
    Codec_MuDecodeCore( pExpressionFrom, Expression.GetSize(), pResultsFrom );

    return Results;

} // MuDecode IntS1D

// ################################################################
// ################################################################

FloatS1D UTL_CODEC::MuDecode
(
    const UnsignedS1D& Expression
)
{
    UTL_TRACE_BIFS_SSITE();

    FloatS1D Results( Expression.GetSize(), 0.0 );

    // Get the pointers to the Expression array.
    const unsigned* pExpressionFrom = NULL;
    const unsigned* pExpressionTo = NULL;

    if (UTL_SV_Helpers::GetPointers(Expression, pExpressionFrom, pExpressionTo) != true)
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
            "The Expression argument has not been properly initialized.",
            UTL_VOID, NO_SITES, "Expression size", IntS(Expression.GetSize()),
            __FILE__, __LINE__ );
        return Results;
    }

    // Get the pointers from the return array.  
    double* pResultsFrom = NULL;
    double* pResultsTo = NULL;
    UTL_SV_Helpers::GetPointers(Results, pResultsFrom, pResultsTo);

    // Convert the unsigned input to integers to call the core routine.
    // Results are always doubles so no conversion necessary later.
    int tExp[Expression.GetSize()];
    const unsigned* ptu = pExpressionFrom;
    unsigned n = 0;
    while (ptu < pExpressionTo)
    {
        tExp[n++] = *ptu++;
    }

    Codec_MuDecodeCore( tExp, Expression.GetSize(), pResultsFrom );

    return Results;

} // MuDecode UnsignedS1D

// ################################################################
// ##### MuDecode Single Site routines for Multithreaded use ######
// ################################################################

void MuDecode_int_ss
(
    UTL_MT_StackS& stack
)
{
    const int* pExpFrom = NULL;
    const int* pExpTo = NULL;

    double* pResultsFrom = NULL;
    double* pResultsTo = NULL;

    unsigned nCount = 0;

    stack.PopConstInt(pExpFrom, pExpTo);
    stack.PopFloat(pResultsFrom, pResultsTo);
    nCount = stack.PopIntS();

    Codec_MuDecodeCore(pExpFrom, nCount, pResultsFrom, stack.GetSite());

} // MuDecode_int_ss

// ################################################################
// ################################################################

void MuDecode_unsigned_ss
(
    UTL_MT_StackS& stack
)
{
    const unsigned* pExpFrom = NULL;
    const unsigned* pExpTo = NULL;

    double* pResultsFrom = NULL;
    double* pResultsTo = NULL;

    unsigned nCount = 0;

    stack.PopConstUnsigned(pExpFrom, pExpTo);
    stack.PopFloat(pResultsFrom, pResultsTo);
    nCount = stack.PopIntS();
 
    // Convert the unsigned input to integers to call the core routine.
    // Results are always doubles so no conversion necessary later.
    int tExp[nCount];
    const unsigned* ptu = pExpFrom;
    unsigned n = 0;
    while (ptu < pExpTo)
    {
        tExp[n++] = *ptu++;
    }

    Codec_MuDecodeCore(tExp, nCount, pResultsFrom, stack.GetSite());

} // MuDecode_unsigned_ss

// ################################################################
// ################################################################

FloatM1D UTL_CODEC::MuDecode
(
    const IntM1D& Expression
)
{
    UTL_TRACE_BIFS_MSITE();

    FloatM1D Results( Expression.GetSize(), 0 );

    UTL_MT_Stack stack;
    stack.Push( Expression );
    stack.Push( Results );
    IntS samplesSize = Expression.GetSize();
    stack.Push( samplesSize );

    UTL_MT_Execute( MuDecode_int_ss, stack );

    return Results;
} // MuDecode IntM1D

// ################################################################
// ################################################################

FloatM1D UTL_CODEC::MuDecode
(
    const UnsignedM1D& Expression
)
{
    UTL_TRACE_BIFS_MSITE();

    FloatM1D Results( Expression.GetSize(), 0 );

    UTL_MT_Stack stack;
    stack.Push( Expression );
    stack.Push( Results );
    IntS samplesSize = Expression.GetSize();
    stack.Push( samplesSize );

    UTL_MT_Execute( MuDecode_unsigned_ss, stack );

    return Results;

} // MuDecode IntM1D


// ################################################################
// ################################################################

void Codec_MuDecodeCore
(
    const int* pExpression,
    unsigned nCount,
    double* pResults,
    SITE site
)
{
    unsigned i, n = 0;
    for (n=0; n < nCount; n++)
    {
        //if (input[n] <= 255)
    	i = (unsigned)*pExpression;
        if (i <= 255)
        {
            //result[n] = alaw_table[ input[n] ];
            *pResults = mu255Table[i];
        }
        else
        {  // invalid input
            //result[n] = 1.0;  /* this is what the 'old' code does... */
            *pResults = 1.0; // This is what the 'old old' code does...

            UTL_ErrorValueList  value_list;
            value_list.push_back (UTL_ErrorValueInfo("Value", IntS(*pExpression)));
            value_list.push_back (UTL_ErrorValueInfo("Expression index", IntS(n)));
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                "The Expression argument has an illegal value.",
                UTL_VOID, site, value_list, __FILE__, __LINE__ );
        }

        pExpression++;
        pResults++;
    }

} // Codec_MuDecodeCore


} // UTL namespace
