#include "CSCCP_VecRepeat.h"
#include "CSCDPIN96PVB.h"
using namespace csc;
using namespace std;

CSCCP_VecRepeat::CSCCP_VecRepeat( UINT32 bufflen ):
  CSCCP_VecRec( bufflen ),
  m_uiRepeatCnt(0)
{


}

CSCCP_VecRepeat::CSCCP_VecRepeat( CSCCP_VecRepeat & src ):
  CSCCP_VecRec( src )
{
    m_uiRepeatCnt = src.m_uiRepeatCnt;
}

CSCCP_VecRepeat::~CSCCP_VecRepeat() 
{

}

CSCCP_VecRepeat& CSCCP_VecRepeat::operator = (CSCCP_VecRepeat &rhs )
{
  if ( this != &rhs ) {
    CSCCP_VecRec::operator=(rhs);
    m_uiRepeatCnt  = rhs.m_uiRepeatCnt;
  }
  return *this;  
}

void CSCCP_VecRepeat::assign( CSCCP_VecRec *pVecRec )
{
    CSCCP_VecRec::operator=(*pVecRec);
    if( pVecRec->getOpCode() == CSCDPIN96PVB::Return ){
        m_uiRepeatCnt = dynamic_cast<CSCCP_VecRepeat *>(pVecRec)->getRepeatCnt();
    }
}

void CSCCP_VecRepeat::setExp( bool bExp )
{
    // if bExp == false
    // m_vecExpData also need to be deleted 
    clearExpVecData();
    if( bExp ) {    
        // expan algorithm for repeat
        if( !m_vecData.empty() ){   
            csc::UINT32 i;
            for( i=0; i < m_uiRepeatCnt; i++ ){
                CSCCP_VecData *pVecData = new CSCCP_VecData(getBuffSizeInBit());
                getVecData( *pVecData  );        
                m_vecExpData.push_back( pVecData );
            }
        } else {
            //error out
            cerr << "Error:: CSCCP_VecRepeat::setExp() " << endl;
        }
    }
  m_bExp = bExp;
}

void CSCCP_VecRepeat::setExp( bool bExp, csc::CycleCount &currCyc, csc::CycleCount totalCyc )
{
  clearExpVecData();
  if( bExp ) {    
    // expan algorithm for repeat
    if( !m_vecData.empty() ){   
      csc::UINT32 i;
      for( i=0; i < m_uiRepeatCnt; i++ ){
	CSCCP_VecData *pVecData = new CSCCP_VecData(getBuffSizeInBit());
	getVecData( *pVecData  );        
	m_vecExpData.push_back( pVecData );
      }
    } else {
      //error out
      cerr << "Error:: CSCCP_VecRepeat::setExp() " << endl;
    }
  }  
    m_bExp = bExp;
}

void CSCCP_VecRepeat::getExpVecData( std::vector< CSCCP_VecData *> &vecExpData )
{
    vecExpData = m_vecExpData;
}

void CSCCP_VecRepeat::setRepeatCnt( csc::UINT32 uiRepeat )
{
    CSCCP_VecData *pVecData;
  
    if( m_vecData.empty() ){
        cerr << "Error::empty vector CSCCP_VecRepeat::setRepeatCnt" << endl;
        return;
    }
    pVecData =m_vecData[0];
    if( m_bExp == false ) {
        m_uiRepeatCnt = uiRepeat;       
        pVecData->setOpArg( uiRepeat );
    } else {

        if( m_uiRepeatCnt != uiRepeat ) {

            // repeat variable has been change
            // delete exp vectors and regenerate
            pVecData->setOpArg( uiRepeat );
            clearExpVecData();
            setExp( true );
        }

    }
}

void CSCCP_VecRepeat::setVecData( CSCCP_VecData &vecData )
{
    m_uiRepeatCnt = vecData.getOpArg();
    CSCCP_VecData *pVecData = new CSCCP_VecData( vecData);
    clearExpVecData();    
    m_vecData.push_back( pVecData );
    if( m_bExp ) {
        setExp( true );
    }
}

void CSCCP_VecRepeat::insertVecData( CSCCP_VecData *pVecData )
{
    CSCCP_VecData *pVecDataImp = new CSCCP_VecData(*pVecData);
    setExp( false );

    if( m_vecData.empty() ){
        m_vecData.push_back( pVecDataImp );
        setRepeatCnt ( pVecData->getOpArg());
        return;
    } 
    m_vecData[0] = pVecDataImp;
    setRepeatCnt ( pVecData->getOpArg());
}

void CSCCP_VecRepeat::insertVecRec( std::vector< CSCCP_VecRec *> &vecRec )
{
    vector< CSCCP_VecRec *>::iterator iter = vecRec.begin();
    if( iter != vecRec.end()){            
        CSCCP_VecData *pVecData = new CSCCP_VecData(96);
        (*iter)->getVecData( *pVecData );
        insertVecData( pVecData );
    }
}

csc::UINT32 CSCCP_VecRepeat::getSubLeave()
{
    return 1;
}

std::ostream& operator << (std::ostream &os, CSCCP_VecRepeat &obj )
{
  
    os << "CSCCP_VecRepeat:" << endl;
    os << "m_uiRepeatCnt = " << obj.m_uiRepeatCnt << endl;

    CSCCP_VecRec *pVecRec = dynamic_cast<CSCCP_VecRec *>( &obj );
    os << *pVecRec;
    return os;
}
