#include "CSCCP_VecRec.h"
#include "CDPIN96RegDef.h"
#include "climits"

using namespace csc;
using namespace std;

CSCCP_VecRec::CSCCP_VecRec():
    m_bExp( false )
{
    m_vecData.clear();
    m_vecExpData.clear();
}


CSCCP_VecRec::CSCCP_VecRec(UINT32 buffBitLen):
    m_bExp( false )
{
    m_vecData.clear();
    m_vecExpData.clear();
}

CSCCP_VecRec::CSCCP_VecRec( CSCCP_VecRec &src )
{
    m_bExp = src.m_bExp;

    vector< CSCCP_VecData *>::iterator iter;
    clearOrgVecData();
    clearExpVecData();
    for( iter =  src.m_vecExpData.begin();
         iter != src.m_vecExpData.end();
         ++iter ) {
         m_vecExpData.push_back( *iter );
    }

    for( iter =  src.m_vecData.begin();
         iter != src.m_vecData.end();
         ++iter ) {
         m_vecData.push_back( *iter );
    }            
}

CSCCP_VecRec:: ~CSCCP_VecRec()
{
    clearOrgVecData();
    clearExpVecData();
}

void CSCCP_VecRec:: clear()
{
    clearOrgVecData();
    
}

CSCCP_VecRec & CSCCP_VecRec::operator = (CSCCP_VecRec & rhs )
{
    if ( this != &rhs ) {
        m_bExp = rhs.m_bExp;        
        vector< CSCCP_VecData *>::iterator iter;
        clearOrgVecData();
        clearExpVecData();
        for( iter =  rhs.m_vecExpData.begin();
             iter != rhs.m_vecExpData.end();
             ++iter ) {
            m_vecExpData.push_back( *iter );
        }

        for( iter =  rhs.m_vecData.begin();
             iter != rhs.m_vecData.end();
             ++iter ) {
            m_vecData.push_back( *iter );
        }            
    }
    return *this;
}


void CSCCP_VecRec::assign( CSCCP_VecRec *pVecRec )
{
    CSCCP_VecRec::operator=(*pVecRec);
}

void CSCCP_VecRec::clearOrgVecData()
{
    vector< CSCCP_VecData *>::iterator iter;
    for ( iter =  m_vecData.begin();
          iter != m_vecData.end();
          ++iter) {
        //cout<<hex<<"CSCCP_VecRec::clearOrgVecData delete:"<<(*iter)<<endl;
        delete *iter;
    }
    m_vecData.clear();
}


void CSCCP_VecRec::clearExpVecData()
{
    vector< CSCCP_VecData *>::iterator iter;
    for( iter =  m_vecExpData.begin();
         iter != m_vecExpData.end();
         ++iter ) {
        //cout<<hex<<"CSCCP_VecRec::clearExpVecData delete:"<<(*iter)<<endl;
        delete *iter;
    }
    m_vecExpData.clear();
}

void CSCCP_VecRec::setExp( bool bExp )
{
    if( bExp == true ) {
 
        clearExpVecData();
        vector< CSCCP_VecData *>::iterator iter;
        for( iter =  m_vecData.begin();
             iter != m_vecData.end();
             ++iter ) {
            CSCCP_VecData *pVecData = new CSCCP_VecData(*(*iter));
            //cout<<"CSCCP_VecRec::setExp new="<<pVecData<<endl;
            m_vecExpData.push_back( pVecData );
        }
    } 
    m_bExp = bExp;
}

void CSCCP_VecRec::setExp( bool bExp, csc::CycleCount &currCyc, csc::CycleCount totalCyc )
{
  if( bExp == true ) {
    
    clearExpVecData();
    vector< CSCCP_VecData *>::iterator iter;
    for( iter =  m_vecData.begin();
	 iter != m_vecData.end();
	 ++iter ) {
      CSCCP_VecData *pVecData = new CSCCP_VecData(*(*iter));
      m_vecExpData.push_back( pVecData );
      currCyc++;
    }
  } 
  m_bExp = bExp;
}

void CSCCP_VecRec::setVecData( CSCCP_VecData &vecData )
{
    CSCCP_VecData *pVecData = new CSCCP_VecData(vecData);
    //cout<<"CSCCP_VecRec::setVecData New="<<pVecData<<endl;
    if( m_vecData.empty() ){
        m_vecData.push_back( pVecData );
        return;
    } 

    m_vecData[0] = pVecData;
}

void CSCCP_VecRec::getVecData( CSCCP_VecData &vecData  )
{
    if( !m_vecData.empty() ){
        vecData = *(m_vecData[0]);
        return;
    }

    cerr << "Error:: CSCCP_VecRec::getVecData" << endl;
}

void CSCCP_VecRec::insertVecData( CSCCP_VecData *pVecData )
{
    setExp( false );
    CSCCP_VecData *pVecDataImp = new CSCCP_VecData(*pVecData);
    //cout<<"CSCCP_VecRec::insertVecData New="<<pVecDataImp<<endl;
    if( m_vecData.empty() ){
        m_vecData.push_back( pVecDataImp );
        return;
    } 
    m_vecData[0] = pVecDataImp;
}

void CSCCP_VecRec::insertVecRec( std::vector< CSCCP_VecRec *> &vecRec )
{
    vector< CSCCP_VecRec *>::iterator iter = vecRec.begin();
    if( iter != vecRec.end()){    
        CSCCP_VecData *pVecData = new CSCCP_VecData(96);
        //cout<<"CSCCP_VecRec::insertVecRec New="<<pVecData<<endl;
        (*iter)->getVecData( *pVecData );
        insertVecData( pVecData );
       // cout<<"CSCCP_VecRec::insertVecRec delete="<<pVecData<<endl;
        delete pVecData;
    }
}

csc::UINT32 CSCCP_VecRec::getBuffSizeInBit()
{ 

    if( !m_vecData.empty() ){
        CSCCP_VecData *pVecData = m_vecData.front();   
        return (pVecData->getBuffSizeInByte());
    }
    return 0;
}

void CSCCP_VecRec::setOpCode(UINT32 opCode){
    if( m_vecData.size() <= 0 ) {
        cerr << "Error:: out of range " << endl;
    }
    m_vecData[0]->setOpCode(opCode);
}

UINT32 CSCCP_VecRec::getOpCode(){
    if( m_vecData.size() > 0 ) {
        return (m_vecData[0]->getOpCode());
    }

    cerr << "Error:: out of range " << endl;
    return 0;
}

csc::UINT32 CSCCP_VecRec::getSubLeave() {
    return 0;
}

std::ostream& operator << (std::ostream &os, const CSCCP_VecRec &obj )
{
    os << "CSCCP_VecRec::" << endl;
    if( obj.m_bExp ) {
        os << "m_bExp= true" << endl;
    } else {
        os << "m_bExp= false" << endl;
    }

    vector< CSCCP_VecData *>::const_iterator iter;
    os << "m_vecData: " << endl;
    int i =0;
    for( iter =  obj.m_vecData.begin(), i=0;
         iter != obj.m_vecData.end();
         ++iter, i++ ) {
        os << "\tm_vecData[ " << i << " ]" << endl;
        os <<"m_vecData="<< *iter<<endl;
        os << *(*iter);
    }

    os << "m_vecExpData: " << endl;
    for ( iter = obj.m_vecExpData.begin(), i=0;
         iter != obj.m_vecExpData.end();
         ++iter, i++ ) {
        os << "\tm_vecExpData[ " << i << " ]" << endl;
        os <<"m_vecExpData="<< *iter<<endl;
        os << *(*iter);
    }
    return os;
}
