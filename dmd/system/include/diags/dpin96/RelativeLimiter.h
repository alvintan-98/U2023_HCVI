//
// RelativeLimiter.h
// January 6, 2012
// Kurt Bunce
// 
// Making a useful chunk of code more widely available.
// It does a more user friendly job of picking limits when we want to check
// for the spread between values with the data logger.
// 

#if !defined( _CSC_RELATIVE_LIMITER_H )
#define _CSC_RELATIVE_LIMITER_H

#include "CSCDynamicFormatLogic.h"
#include "map"
#include <string>
#include "string"
namespace CSC
{
    namespace Diag
    {
        class RelativeLimiter
        {
            multiset<float> m_set;
            double m_sum;
        public:
            RelativeLimiter (void);
            virtual ~RelativeLimiter (void);
            void add (U32 sz, REAL *vallist);
            void add (REAL value);
            double tweak (double spread);
            void eat (RelativeLimiter &food);
            bool empty(void);
        };
    }
}
#endif // _CSC_RELATIVE_LIMITER_H
