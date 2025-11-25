//
//**************************************************************
//
//  PagedNvramBufferInterface.h $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2006
//
//  Version:    1.0
//
//  Author:     Belayneh Zawde
//
//  Description:    
//
//
//--------------------------------------------------------------

#include "PagedNvramBufferInterface.h"

#include <cassert>

//-----------------------------------------------------------------------------
//
using namespace std;
using namespace CSC::Services;

//-----------------------------------------------------------------------------
//

PagedNvramBufferInterface::PagedNvramBufferInterface ( int nvramSize,
						       int nvramSegmentSize )
    : m_nvramSegmentSize ( nvramSegmentSize ),
      m_nvramSize ( nvramSize )
{
    clear ( );
}

PagedNvramBufferInterface::PagedNvramBufferInterface ( PagedNvramBufferInterface& rhs  )
    : m_nvramSegmentSize ( rhs.m_nvramSegmentSize ),
      m_nvramSize ( rhs.m_nvramSize ),
      m_data ( rhs.m_data )
{

}

PagedNvramBufferInterface::~PagedNvramBufferInterface ( )
{

}

void
PagedNvramBufferInterface::clear ( )
{
    m_userDataSize           = 0;
    m_userStartIndexInData  = 0;
    m_nvramStartIndex      = 0;
    m_data.clear ( );
}


unsigned int&
PagedNvramBufferInterface::operator[]( unsigned int userIndex )
{
    assert ( userIndex < m_userDataSize );

    return m_data[ m_userStartIndexInData + userIndex ];
}
   

void 
PagedNvramBufferInterface::print ( std::stringstream& oStream )
{
    oStream << "nvramSize            = " << m_nvramSize            << endl;
    oStream << "nvramSegmentSize     = " << m_nvramSegmentSize     << endl;
    oStream << "userDataSize         = " << m_userDataSize         << endl;
    oStream << "userStartIndexInData = " << m_userStartIndexInData << endl;
    oStream << "nvramStartIndex     = " << m_nvramStartIndex     << endl;
}

//-----------------------------------------------------------------------------
//


//-----------------------------------------------------------------------------
//

