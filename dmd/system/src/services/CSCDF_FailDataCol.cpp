#include "CSCDF_FailDataCol.h"

using namespace std;
using namespace csc;

CSCDF_FailDataCol::CSCDF_FailDataCol()
{

}


CSCDF_FailDataCol::CSCDF_FailDataCol( CSCDF_FailDataCol &src )
{
  map<UINT64, CSCDF_FailData *>::iterator iter;
  for( iter =  src.m_mapFailData.begin();
       iter != src.m_mapFailData.end();
       ++iter ) {
    m_mapFailData.insert( make_pair( iter->first, iter->second));
  }
}

CSCDF_FailDataCol::~CSCDF_FailDataCol()
{
  map<UINT64, CSCDF_FailData *>::iterator iter;
  for( iter =  m_mapFailData.begin();
       iter != m_mapFailData.end();
       ++iter ) {
    delete iter->second;
  }
  m_mapFailData.clear();

}

CSCDF_FailDataCol & CSCDF_FailDataCol::operator = ( CSCDF_FailDataCol& rhs )
{
  if( this != &rhs ){
    map<UINT64, CSCDF_FailData *>::iterator iter;
    for( iter =  rhs.m_mapFailData.begin();
	 iter != rhs.m_mapFailData.end();
	 ++iter ) {
      m_mapFailData.insert( make_pair( iter->first, iter->second));
    }
  }
  return *this;
}

