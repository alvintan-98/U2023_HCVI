/** \file ModDemodAveragingFilters.h
 * @brief Averaging Classes
 * 
 */
///////////////////////////////////////////////////////////////////
//Name:          ModDemodAveragingFilters.h
//Purpose:       Averaging Implementations
//Author:        James Kondel
//Copyright:     (c) LTXC 2015
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           Jan 6, 2015   Created
///////////////////////////////////////////////////////////////////

#include "Unison.h"

 

class ModMovingAvgerageFilter
{

    public:
        ModMovingAvgerageFilter();
        ~ModMovingAvgerageFilter();
        
        void SetNLimit(const IntM &limit);
        void AddValue (const FloatM &value);
         
        FloatM GetValue(){return(m_accumulated);};
        FloatM GetMomentum(){return(m_momentum);};


    private:
        IntM m_NCount;
        IntM m_NLimit;
        FloatM m_accumulated;
        FloatM m_momentum;          //moving average momentum


};
