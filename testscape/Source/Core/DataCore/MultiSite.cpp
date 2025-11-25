/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
//---------------------------------------------------------------------------
// MultiSite variables and MultiSiteArrays
//---------------------------------------------------------------------------

#include "StdAfx.h"
//include "DataCore.h"
#include "GDataCore.h"
#include "MultiSite.h"
//include "TraceMessage.h"

//---------------------------------------------------------------------------
// MultiSite base
//---------------------------------------------------------------------------

MultiSite::MultiSite()
{
}

MultiSite::~MultiSite()
{
}
//---------------------------------------------------------------------------
// MultiSite bool
//---------------------------------------------------------------------------

MultiSiteBool::MultiSiteBool()
{
    memset(m_values, 0, sizeof(m_values));
}

MultiSiteBool::~MultiSiteBool()
{
}

BOOL &MultiSiteBool::operator[](SITES site) 
{
	if (site >= 0 && site < MAX_TEST_SITES)
		return m_values[site];
    return m_values[0];
}

MultiSiteBool &MultiSiteBool::operator=(const MultiSiteBool &source) 
{
    for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
    	m_values[i] = source.m_values[i];
	 
    return *this;
}

BOOL MultiSiteBool::operator==(const MultiSiteBool &source) 
{
    for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
          if (m_values[i] != source.m_values[i])
			  return false;
 
    return true;
}

BOOL MultiSiteBool::operator==(BOOL source) 
{
    for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
          if (m_values[i] != source)
			  return false;
 
    return true;
}

//---------------------------------------------------------------------------
// MultiSite double
//---------------------------------------------------------------------------

MultiSiteDouble::MultiSiteDouble()
{
    memset(m_values, 0, sizeof(m_values));
}

MultiSiteDouble::~MultiSiteDouble()
{
}

double &MultiSiteDouble::operator[](SITES site) 
{
    if (site >= 0 && site < MAX_TEST_SITES)
        return m_values[site];
    return m_values[0];
}

MultiSiteDouble &MultiSiteDouble::operator=(const MultiSiteDouble &source) 
{
    for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
         m_values[i] = source.m_values[i];
 
    return *this;
}

MultiSiteDouble &MultiSiteDouble::operator=(const double source) 
{
    for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
         m_values[(SITES)i] = source;
 
    return *this;
}

MultiSiteDouble MultiSiteDouble::operator+(const MultiSiteDouble &source) 
{
	MultiSiteDouble tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
		SITES site = (SITES)i;
		tmp[site] = m_values[site] + source.m_values[site];
	}
 
    return tmp;

}

MultiSiteDouble MultiSiteDouble::operator+(const double source) 
{
	MultiSiteDouble tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
	    tmp[site] = m_values[site] + source;
	}
    return tmp;
}
    
MultiSiteDouble MultiSiteDouble::operator-(const MultiSiteDouble &source) 
{
	MultiSiteDouble tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = m_values[site] - source.m_values[site];
	} 
    return tmp;

}

MultiSiteDouble MultiSiteDouble::operator-(const double source) 
{
	MultiSiteDouble tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = m_values[site] - source;
	} 
    return tmp;
}

MultiSiteDouble MultiSiteDouble::operator*(const MultiSiteDouble &source) 
{
	MultiSiteDouble tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
		tmp[site] = m_values[site] * source.m_values[site];
	} 
    return tmp;

}

MultiSiteDouble MultiSiteDouble::operator*(const double source) 
{
	MultiSiteDouble tmp;
   	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = m_values[site] * source;
	} 
    return tmp;
}

MultiSiteDouble MultiSiteDouble::operator/(const MultiSiteDouble &source) 
{
	MultiSiteDouble tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = m_values[site] / source.m_values[site];
	} 
    return tmp;

}

MultiSiteDouble MultiSiteDouble::operator/(const double source) 
{
	MultiSiteDouble tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = m_values[site] / source;
	} 
    return tmp;
}

MultiSiteBool MultiSiteDouble::operator==(const MultiSiteDouble &source) 
{
	MultiSiteBool tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = m_values[site] == source.m_values[site];
	} 
    return tmp;

}
MultiSiteBool MultiSiteDouble::operator==(const double source) 
{
	MultiSiteBool tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = m_values[site] == source;
	} 
    return tmp;
}

MultiSiteBool MultiSiteDouble::operator<(const MultiSiteDouble &source) 
{
	MultiSiteBool tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = m_values[site] < source.m_values[site];
	} 
    return tmp;
}
MultiSiteBool MultiSiteDouble::operator<(const double source) 
{
	MultiSiteBool tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = m_values[site] < source;
	} 
    return tmp;
}


MultiSiteBool MultiSiteDouble::operator<=(const MultiSiteDouble &source) 
{
	MultiSiteBool tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = m_values[site] <= source.m_values[site];
	} 
    return tmp;

}
MultiSiteBool MultiSiteDouble::operator<=(const double source) 
{
	MultiSiteBool tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = m_values[site] <= source;
	} 
    return tmp;
}

MultiSiteBool MultiSiteDouble::operator>(const MultiSiteDouble &source) 
{
	MultiSiteBool tmp;
  	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = m_values[site] > source.m_values[site];
	} 
    return tmp;

}
MultiSiteBool MultiSiteDouble::operator>(const double source) 
{
	MultiSiteBool tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = m_values[site] > source;
	} 
    return tmp;
}


MultiSiteBool MultiSiteDouble::operator>=(const MultiSiteDouble &source) 
{
	MultiSiteBool tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = m_values[site] >= source.m_values[site];
	} 
    return tmp;

}
MultiSiteBool MultiSiteDouble::operator>=(const double source) 
{
	MultiSiteBool tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = m_values[site] >= source;
	} 
    return tmp;
}

void MultiSiteDouble::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{	// Store
        for (int i = 0 ; i < MAX_TEST_SITES ; i++)
            ar << m_values[(SITES)i];
	}
	else
	{	// loading
        for (int i = 0 ; i < MAX_TEST_SITES ; i++)
            ar >> m_values[(SITES)i];
	}
}

//---------------------------------------------------------------------------
// MultiSite float
//---------------------------------------------------------------------------

MultiSiteFloat::MultiSiteFloat()
{
    memset(m_values, 0, sizeof(m_values));
}

MultiSiteFloat::~MultiSiteFloat()
{
}
    
float &MultiSiteFloat::operator[](SITES site) 
{
  if (site >= 0 && site < MAX_TEST_SITES)
        return m_values[site];
    return m_values[0];
}

MultiSiteFloat &MultiSiteFloat::operator=(const MultiSiteFloat &source) 
{
    for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
         m_values[i] = source.m_values[i];
 
    return *this;
}

MultiSiteFloat &MultiSiteFloat::operator=(const float source) 
{
    for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
         m_values[i] = source;
 
    return *this;
}

MultiSiteFloat MultiSiteFloat::operator+(const MultiSiteFloat &source) 
{
	MultiSiteFloat tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = m_values[site] + source.m_values[site];
	} 
    return tmp;

}

MultiSiteFloat MultiSiteFloat::operator+(const float source) 
{
	MultiSiteFloat tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = m_values[site] + source;
	} 
    return tmp;
}
    
MultiSiteFloat MultiSiteFloat::operator-(const MultiSiteFloat &source) 
{
	MultiSiteFloat tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = m_values[site] - source.m_values[site];
	} 
 
    return tmp;

}

MultiSiteFloat MultiSiteFloat::operator-(const float source) 
{
	MultiSiteFloat tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = m_values[site] - source;
	} 
 
    return tmp;
}

MultiSiteFloat MultiSiteFloat::operator*(const MultiSiteFloat &source) 
{
	MultiSiteFloat tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = m_values[site] * source.m_values[site];
	} 
 
    return tmp;

}

MultiSiteFloat MultiSiteFloat::operator*(const float source) 
{
	MultiSiteFloat tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = m_values[site] * source;
	} 
 
    return tmp;
}

MultiSiteFloat MultiSiteFloat::operator/(const MultiSiteFloat &source) 
{
	MultiSiteFloat tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = m_values[site] / source.m_values[site];
	} 
 
    return tmp;

}

MultiSiteFloat MultiSiteFloat::operator/(const float source) 
{
	MultiSiteFloat tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = m_values[site] / source;
	} 
 
    return tmp;
}

MultiSiteBool MultiSiteFloat::operator==(const MultiSiteFloat &source) 
{
	MultiSiteBool tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] == source.m_values[site]);
	} 
 
    return tmp;

}
MultiSiteBool MultiSiteFloat::operator==(const float source) 
{
	MultiSiteBool tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] == source);
	} 
  
    return tmp;
}

MultiSiteBool MultiSiteFloat::operator<(const MultiSiteFloat &source) 
{
	MultiSiteBool tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] < source.m_values[site]);
	} 
 
    return tmp;

}
MultiSiteBool MultiSiteFloat::operator<(const float source) 
{
	MultiSiteBool tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] < source);
	} 
  
    return tmp;
}


MultiSiteBool MultiSiteFloat::operator<=(const MultiSiteFloat &source) 
{
	MultiSiteBool tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] <= source.m_values[site]);
	} 
 
    return tmp;

}
MultiSiteBool MultiSiteFloat::operator<=(const float source) 
{
	MultiSiteBool tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] <= source);
	} 
 
    return tmp;
}

MultiSiteBool MultiSiteFloat::operator>(const MultiSiteFloat &source) 
{
	MultiSiteBool tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] > source.m_values[site]);
	} 
 
    return tmp;

}
MultiSiteBool MultiSiteFloat::operator>(const float source) 
{
	MultiSiteBool tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] > source);
	} 
 
    return tmp;
}


MultiSiteBool MultiSiteFloat::operator>=(const MultiSiteFloat &source) 
{
	MultiSiteBool tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] >= source.m_values[site]);
	} 
 
    return tmp;

}
MultiSiteBool MultiSiteFloat::operator>=(const float source) 
{
	MultiSiteBool tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] >= source);
	} 
 
    return tmp;
}
void MultiSiteFloat::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{	// Store
        for (int i = 0 ; i < MAX_TEST_SITES ; i++)
            ar << m_values[i];
	}
	else
	{	// loading
        for (int i = 0 ; i < MAX_TEST_SITES ; i++)
            ar >> m_values[i];
	}
}

//---------------------------------------------------------------------------
// MultiSite int
//---------------------------------------------------------------------------

MultiSiteInt::MultiSiteInt()
{
    memset(m_values, 0, sizeof(m_values));
}

MultiSiteInt::~MultiSiteInt()
{
}


int &MultiSiteInt::operator[](SITES site) 
{
  if (site >= 0 && site < MAX_TEST_SITES)
        return m_values[site];
    return m_values[0];
}

MultiSiteInt &MultiSiteInt::operator=(const MultiSiteInt &source) 
{
    for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
         m_values[i] = source.m_values[i];
 
    return *this;
}

MultiSiteInt &MultiSiteInt::operator=(const int source) 
{
    for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
         m_values[i] = source;
 
    return *this;
}

MultiSiteInt MultiSiteInt::operator+(const MultiSiteInt &source) 
{
	MultiSiteInt tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] + source.m_values[site]);
	} 
 
    return tmp;

}

MultiSiteInt MultiSiteInt::operator+(const int source) 
{
	MultiSiteInt tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] + source);
	} 
 
    return tmp;
}
    
MultiSiteInt MultiSiteInt::operator-(const MultiSiteInt &source) 
{
	MultiSiteInt tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] - source.m_values[site]);
	} 
 
    return tmp;

}

MultiSiteInt MultiSiteInt::operator-(const int source) 
{
	MultiSiteInt tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] - source);
	} 
 
    return tmp;
}

MultiSiteInt MultiSiteInt::operator*(const MultiSiteInt &source) 
{
	MultiSiteInt tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] * source.m_values[site]);
	} 
 
    return tmp;

}

MultiSiteInt MultiSiteInt::operator*(const int source) 
{
	MultiSiteInt tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] * source);
	} 
 
    return tmp;
}

MultiSiteInt MultiSiteInt::operator/(const MultiSiteInt &source) 
{
	MultiSiteInt tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] / source.m_values[site]);
	} 
 
    return tmp;

}

MultiSiteInt MultiSiteInt::operator/(const int source) 
{
	MultiSiteInt tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = m_values[site] / source;
	} 
 
    return tmp;
}

MultiSiteBool MultiSiteInt::operator==(const MultiSiteInt &source) 
{
	MultiSiteBool tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] == source.m_values[site]);
	} 
 
    return tmp;

}
MultiSiteBool MultiSiteInt::operator==(const int source) 
{
	MultiSiteBool tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] == source);
	} 
 
    return tmp;
}

MultiSiteBool MultiSiteInt::operator<(const MultiSiteInt &source) 
{
	MultiSiteBool tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] < source.m_values[site]);
	} 
 
    return tmp;

}
MultiSiteBool MultiSiteInt::operator<(const int source) 
{
	MultiSiteBool tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] < source);
	} 
 
    return tmp;
}


MultiSiteBool MultiSiteInt::operator<=(const MultiSiteInt &source) 
{
	MultiSiteBool tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] <= source.m_values[site]);
	} 
  
    return tmp;

}
MultiSiteBool MultiSiteInt::operator<=(const int source) 
{
	MultiSiteBool tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] <= source);
	} 
 
    return tmp;
}

MultiSiteBool MultiSiteInt::operator>(const MultiSiteInt &source) 
{
	MultiSiteBool tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] > source.m_values[site]);
	} 
 
    return tmp;

}
MultiSiteBool MultiSiteInt::operator>(const int source) 
{
	MultiSiteBool tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] > source);
	} 
 
    return tmp;
}


MultiSiteBool MultiSiteInt::operator>=(const MultiSiteInt &source) 
{
	MultiSiteBool tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] >= source.m_values[site]);
	} 
 
    return tmp;

}
MultiSiteBool MultiSiteInt::operator>=(const int source) 
{
	MultiSiteBool tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] >= source);
	} 
 
    return tmp;
}

void MultiSiteInt::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{	// Store
        for (int i = 0 ; i < MAX_TEST_SITES ; i++)
            ar << m_values[i];
	}
	else
	{	// loading
        for (int i = 0 ; i < MAX_TEST_SITES ; i++)
            ar >> m_values[i];
	}
}

//---------------------------------------------------------------------------
// MultiSite short
//---------------------------------------------------------------------------

MultiSiteShort::MultiSiteShort()
{
    memset(m_values, 0, sizeof(m_values));
}

MultiSiteShort::~MultiSiteShort()
{
}

short &MultiSiteShort::operator[](SITES site) 
{
   if (site >= 0 && site < MAX_TEST_SITES)
        return m_values[site];
    return m_values[0];
}

MultiSiteShort &MultiSiteShort::operator=(const MultiSiteShort &source) 
{
    for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
         m_values[i] = source.m_values[i];
 
    return *this;
}

MultiSiteShort &MultiSiteShort::operator=(const short source) 
{
    for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
         m_values[i] = source;
 
    return *this;
}

MultiSiteShort MultiSiteShort::operator+(const MultiSiteShort &source) 
{
	MultiSiteShort tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] + source.m_values[site]);
	} 
 
    return tmp;

}

MultiSiteShort MultiSiteShort::operator+(const short source) 
{
	MultiSiteShort tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] + source);
	} 
  
    return tmp;
}
    
MultiSiteShort MultiSiteShort::operator-(const MultiSiteShort &source) 
{
	MultiSiteShort tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] - source.m_values[site]);
	} 
 
    return tmp;

}

MultiSiteShort MultiSiteShort::operator-(const short source) 
{
	MultiSiteShort tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] - source);
	} 
 
    return tmp;
}

MultiSiteShort MultiSiteShort::operator*(const MultiSiteShort &source) 
{
	MultiSiteShort tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] * source.m_values[site]);
	} 
 
    return tmp;

}

MultiSiteShort MultiSiteShort::operator*(const short source) 
{
	MultiSiteShort tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] * source);
	} 
 
    return tmp;
}

MultiSiteShort MultiSiteShort::operator/(const MultiSiteShort &source) 
{
	MultiSiteShort tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] / source.m_values[site]);
	} 
 
    return tmp;

}

MultiSiteShort MultiSiteShort::operator/(const short source) 
{
	MultiSiteShort tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] / source);
	} 
 
    return tmp;
}

MultiSiteBool MultiSiteShort::operator==(const MultiSiteShort &source) 
{
	MultiSiteBool tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] == source.m_values[site]);
	} 
 
    return tmp;

}
MultiSiteBool MultiSiteShort::operator==(const short source) 
{
	MultiSiteBool tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] == source);
	} 
 
    return tmp;
}

MultiSiteBool MultiSiteShort::operator<(const MultiSiteShort &source) 
{
	MultiSiteBool tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] < source.m_values[site]);
	} 
 
    return tmp;

}
MultiSiteBool MultiSiteShort::operator<(const short source) 
{
	MultiSiteBool tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] < source);
	} 
 
    return tmp;
}


MultiSiteBool MultiSiteShort::operator<=(const MultiSiteShort &source) 
{
	MultiSiteBool tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] <= source.m_values[site]);
	} 
  
    return tmp;

}
MultiSiteBool MultiSiteShort::operator<=(const short source) 
{
	MultiSiteBool tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] <= source);
	} 
 
    return tmp;
}

MultiSiteBool MultiSiteShort::operator>(const MultiSiteShort &source) 
{
	MultiSiteBool tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] > source.m_values[site]);
	} 
 
    return tmp;

}
MultiSiteBool MultiSiteShort::operator>(const short source) 
{
	MultiSiteBool tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] > source);
	} 
 
    return tmp;
}


MultiSiteBool MultiSiteShort::operator>=(const MultiSiteShort &source) 
{
	MultiSiteBool tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] >= source.m_values[site]);
	} 
 
    return tmp;

}
MultiSiteBool MultiSiteShort::operator>=(const short source) 
{
	MultiSiteBool tmp;
    
	for (UINT i = 0 ; i < MAX_TEST_SITES ; i++)
	{
    	SITES site = (SITES)i;
        tmp[site] = (m_values[site] >= source);
	} 
 
    return tmp;
}
    
void MultiSiteShort::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{	// Store
        for (int i = 0 ; i < MAX_TEST_SITES ; i++)
            ar << m_values[i];
	}
	else
	{	// loading
        for (int i = 0 ; i < MAX_TEST_SITES ; i++)
            ar >> m_values[i];
	}
}

