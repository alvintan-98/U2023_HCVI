

/*

  **   M I S t a t i s t i c s . h
*/

# ifndef CSStatistics_H
# define CSStatistics_H

#include "RFToolsLibrary.h"     // Place before all other Credence header files!

//       1         2         3         4         5         6         7         8
//345678901234567890123456789012345678901234567890123456789012345678901234567890

/*============================================================================*
 |                                                                            |
 |  Copyright (C) 2001, Modulation Instruments, Inc.                          |
 |  7606 N Union Blvd                                                         |
 |  Colorado Springs, CO 80920                                                |
 |                                                                            |
 |  All rights reserved. The source code contained in this file is a          |
 |  proprietary trade secret of Modulation Instruments. No part of this       |
 |  program may be copied, transmitted, or duplicated by any means without    |
 |  prior written approval of Modulation Instruments.                         |
 |                                                                            |
 *============================================================================*/

/*============================================================================*
 |                                                                            |
 |  Description: This is a statistics gathering class. Given a set of data,   |
 |               it will give statistics about the data as a whole. Each      |
 |               piece of data is added with the "addSample" function. Once   |
 |               all the data has been added, you can use any or all of the   |
 |               "get" functions to get different statistical information     |
 |               about the data as a whole.                                   |
 |                                                                            |
 |               Note that the different statistical functions (the "get"s)   |
 |               may or may not be the same as the engineering or electrical  |
 |               concepts of the same name. To help with this, definitions    |
 |               of the non-trivial functions are given in the descriptions.  |
 |                                                                            |
 |  Limitations: During testing of this class, it has been observed that      |
 |               very large sets of data (> 1 Million) cause some results to  |
 |               be incorrect.                                                |
 |                                                                            |
 *============================================================================*/


#include "RFToolsLibrary.h"
#include "CSTypes.h"

INTERNAL_USE_FILE

class RFTOOLS_LINKSPEC CSStatistics
{
public:

//   C o n s t r u c t o r s

    CSStatistics ( ) ;


//   D e s t r u c t o r

    ~CSStatistics ( ) { }


//   P u b l i c   F u n c t i o n s

/*============================================================================*
 |                                                                            |
 |  Description: The "addSample" function is used to add data samples. It     |
 |               should be called multiple times - once with each piece of    |
 |               data. When all the data has been added, use the "get"        |
 |               functions to get different statistics about the data as a    |
 |               whole.                                                       |
 |                                                                            |
 *============================================================================*/

    void AddSample ( CSFloat32 sample ) ;


/*============================================================================*
 |                                                                            |
 |  Description: The "addSample" function is used to add data samples. It     |
 |               should be called multiple times - once with each piece of    |
 |               data. When all the data has been added, use the "get"        |
 |               functions to get different statistics about the data as a    |
 |               whole.                                                       |
 |                                                                            |
 *============================================================================*/

    void AddSample ( CSFloat64 sample ) ;


/*============================================================================*
 |                                                                            |
 |  Description: Returns the coefficient of variation for the set of data     |
 |               added.                                                       |
 |                                                                            |
 |  Definition: ( Standard Deviation / Mean ) * 100%                          |
 |                                                                            |
 *============================================================================*/

    CSFloat64 GetCoefficientOfVariation ( ) const ;


/*============================================================================*
 |                                                                            |
 |  Description: Returns the number of pieces of data added.                  |
 |                                                                            |
 *============================================================================*/

    CSUInt32 GetCount ( ) const { return m_count ; }


/*============================================================================*
 |                                                                            |
 |  Description: Returns piece of data with the maximum value.                |
 |                                                                            |
 *============================================================================*/

    CSFloat64 GetMax ( ) const { return m_max ; }


/*============================================================================*
 |                                                                            |
 |  Description: Returns the mean (or average) of the set of data added.      |
 |                                                                            |
 |  Definition: Sum / Count                                                   |
 |                                                                            |
 *============================================================================*/

    CSFloat64 GetMean ( ) const ;


/*============================================================================*
 |                                                                            |
 |  Description: Returns piece of data with the minimum value.                |
 |                                                                            |
 *============================================================================*/

    CSFloat64 GetMin ( ) const { return m_min ; }


/*============================================================================*
 |                                                                            |
 |  Description: Returns the number of pieces of data added.                  |
 |                                                                            |
 *============================================================================*/

    CSUInt32 GetN ( ) const { return m_count ; }


/*============================================================================*
 |                                                                            |
 |  Description: Returns the signal to noise ratio for the set of data        |
 |               added. Note: this is a statistical definition of signal to   |
 |               noise, not an engineering or electrical definition.          |
 |                                                                            |
 |  Definition: Mean / Standard Deviation                                     |
 |                                                                            |
 *============================================================================*/

    CSFloat64 GetSignalToNoiseRatio ( ) const ;


/*============================================================================*
 |                                                                            |
 |  Description: Returns the standard deviation for the set of data added.    |
 |                                                                            |
 |  Definition: sqrt( ( SumOfSquares - Sum^2 / Count ) / ( Count - 1 ) )      |
 |                                                                            |
 *============================================================================*/

    CSFloat64 GetStandardDeviation ( ) const ;


/*============================================================================*
 |                                                                            |
 |  Description: Returns the typical error for the set of data added.         |
 |                                                                            |
 |  Definition: Standard Deviation / sqrt( Count )                            |
 |                                                                            |
 *============================================================================*/

    CSFloat64 GetTypicalError ( ) const ;


/*============================================================================*
 |                                                                            |
 |  Description: Returns the variance for the set of data added.              |
 |                                                                            |
 |  Definition: ( SumOfSquares - Sum^2 / Count ) / ( Count - 1 )              |
 |  Definition: Standard Deviation ^ 2                                        |
 |                                                                            |
 *============================================================================*/

    CSFloat64 GetVariance ( ) const ;


/*============================================================================*
 |                                                                            |
 |  Description: This will "reset" all the statistics. It will cause the      |
 |               statistics object to behave as if no data samples had been   |
 |               added to it - just like when it was first created. After     |
 |               resetting, more data can be added with "addSample".          |
 |                                                                            |
 *============================================================================*/

    void Reset ( ) ;


private:

//   P r i v a t e   A t t r i b u t e s

    CSUInt32  m_count        ; // Number of data samples.
    CSFloat64 m_max          ; // Maximum of all data samples.
    CSFloat64 m_min          ; // Mimimum of all data samples.
    CSFloat64 m_sum          ; // Sum of all data samples.
    CSFloat64 m_sumOfSquares ; // Sum of all data samples squared.
} ; // class CSStatistics


//   I n l i n e   F u n c t i o n   D e f i n i t i o n s

/*============================================================================*
 |                                                                            |
 |  Description: Call the "AddSample" function that takes a 64-bit float.     |
 |                                                                            |
 *============================================================================*/

inline void CSStatistics::AddSample ( CSFloat32 sample )
{
    AddSample( ( CSFloat64 ) sample ) ;
}


/*============================================================================*
 |                                                                            |
 |  Description: When each new data sample is added we 1) increment the       |
 |               count, 2) increase the sum by sample, and 3) increase the    |
 |               sum of the squares by sample^2 (sample * sample). Also, we   |
 |               keep track of the maximum and minimum sample values.         |
 |                                                                            |
 |  Note: In the event that "m_count" wraps (gets too big and goes back to    |
 |        zero), this will automatically reset "m_max", "m_min", "m_sum",     |
 |        and "m_sumOfSquares" - which effectively resets all statistics.     |
 |                                                                            |
 *============================================================================*/

inline void CSStatistics::AddSample ( CSFloat64 sample )
{
    m_count++ ;

    if ( m_count == 1 )
    {
        m_max = m_min = sample ;
        m_sum = sample ;
        m_sumOfSquares = sample * sample ;
    }
    else
    {
        if ( sample > m_max ) m_max = sample ;
        if ( sample < m_min ) m_min = sample ;
        m_sum += sample ;
        m_sumOfSquares += sample * sample ;
    }
}

# endif // CSStatistics_H
