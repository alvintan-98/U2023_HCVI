///////////////////////////////////////////////////////////////////
// Name:          ModDemodAveragingFilters.cpp
// Purpose:       Various Averaging Implementations
// Author:        James Kondel
// Copyright:     (c) LTXC 2015
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Jan 6, 2015   Created
///////////////////////////////////////////////////////////////////
#include "UTL_ModDemodAveragingFilters.h"


namespace UTL {
    namespace APPS {

ModMovingAvgerageFilter::ModMovingAvgerageFilter()
{
    m_NCount      = 0;
    m_NLimit      = 10;
    m_accumulated = 0.0;
    m_momentum    = 0.0;
}

ModMovingAvgerageFilter::~ModMovingAvgerageFilter() {}

void ModMovingAvgerageFilter::SetNLimit(const IntM &limit) { m_NLimit = limit; }

void ModMovingAvgerageFilter::AddValue(const FloatM &value)
{
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        if (value[*siterator] != UTL_VOID)
        {
            if (m_NCount[*siterator] < m_NLimit[*siterator])
                ++m_NCount[*siterator];

            m_momentum[*siterator] = m_accumulated[*siterator]; // prev
            m_accumulated[*siterator] =
                (((m_NCount[*siterator] - 1) * m_accumulated[*siterator]) + value[*siterator]) / m_NCount[*siterator];
            m_momentum[*siterator] = m_accumulated[*siterator] - m_momentum[*siterator];
        }
    }
}

    }; // namespace APPS
};     // namespace UTL         
