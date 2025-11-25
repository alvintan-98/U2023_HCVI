#include "CSCDF_FailData.h"

using namespace csc;
using namespace std;

const UINT32 CSCDF_FailData::MASK_VEC_TAG     = 0xffff;
const UINT32 CSCDF_FailData::MASK_TAG_OFFSET  = 0xfffffff;

CSCDF_FailData::CSCDF_FailData():
  m_uiVecTag(0), 
  m_uiTagOffset(0)
{

}

CSCDF_FailData::CSCDF_FailData( CSCDF_FailData & src )
{
  m_uiVecTag     = src.m_uiVecTag;
  m_uiTagOffset  = src.m_uiTagOffset;
  vector<Channel>::iterator chanIter;

  m_vecChannel.clear();
  for( chanIter =  src.m_vecChannel.begin();
       chanIter != src.m_vecChannel.end();
       ++chanIter ) {
    m_vecChannel.push_back( *chanIter );
  }

  vector<SignalID>::iterator sigIter;
  m_vecSigID.clear();
  for( sigIter =  src.m_vecSigID.begin();
       sigIter != src.m_vecSigID.end();
       ++sigIter ) {
    m_vecSigID.push_back( *sigIter );
  }

}

CSCDF_FailData::~CSCDF_FailData()
{
  m_vecChannel.clear();
  m_vecSigID.clear();

}

CSCDF_FailData& CSCDF_FailData::operator = (CSCDF_FailData & rhs )
{
  if ( this != &rhs ) {
    m_uiVecTag     = rhs.m_uiVecTag;
    m_uiTagOffset  = rhs.m_uiTagOffset;
    vector<Channel>::iterator chanIter;
    
    m_vecChannel.clear();
    for( chanIter =  rhs.m_vecChannel.begin();
	 chanIter != rhs.m_vecChannel.end();
	 ++chanIter ) {
      m_vecChannel.push_back( *chanIter );
    }
    
    vector<SignalID>::iterator sigIter;
    m_vecSigID.clear();
    for( sigIter =  rhs.m_vecSigID.begin();
	 sigIter != rhs.m_vecSigID.end();
	 ++sigIter ) {
      m_vecSigID.push_back( *sigIter );
    }
    
  }
  return *this;
}

