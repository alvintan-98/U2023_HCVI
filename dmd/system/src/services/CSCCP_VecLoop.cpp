#include "CSCCP_VecLoop.h"
#include "CSCDPIN96PVB.h"
#include "CSCCP_VecFactory.h"

using namespace std;
using namespace csc;

CSCCP_VecLoop::CSCCP_VecLoop( UINT32 buffLen ):
    CSCCP_VecRec( buffLen ),
    m_uiLoopLevel( 0 ),
    m_uiLoopCnt( 0 )
{

}


CSCCP_VecLoop::CSCCP_VecLoop( CSCCP_VecLoop &src ):
    CSCCP_VecRec( src )
{
    m_uiLoopLevel = src.m_uiLoopLevel;
    m_uiLoopCnt   = src.m_uiLoopCnt;

    vector< CSCCP_VecRec *>::const_iterator iter; 


    for( iter = src.m_vecLoopRec.begin();
         iter !=src.m_vecLoopRec.end();
         ++iter ) {
        m_vecLoopRec.push_back( *iter );
    }

    for( iter = src.m_vecExpLoopRec.begin();
         iter !=src.m_vecExpLoopRec.end();
         ++iter ) {
        m_vecExpLoopRec.push_back( *iter );
    }
}
 
CSCCP_VecLoop::~CSCCP_VecLoop()
{
    clearLoopVec();
    clearExpLoopVec();
}


void CSCCP_VecLoop::clear()
{
    clearLoopVec();
 
}

CSCCP_VecLoop & CSCCP_VecLoop::operator = (CSCCP_VecLoop &rhs )
{
    if ( this != &rhs ) {
        CSCCP_VecRec::operator=(rhs);
    
        m_uiLoopLevel = rhs.m_uiLoopLevel;
        m_uiLoopCnt   = rhs.m_uiLoopCnt;
        clearLoopVec();
        clearExpLoopVec();
        vector< CSCCP_VecRec *>::const_iterator iter; 
        for( iter = rhs.m_vecLoopRec.begin();
             iter !=rhs.m_vecLoopRec.end();
             ++iter ) {
            m_vecLoopRec.push_back( *iter );
        }

        for( iter = rhs.m_vecExpLoopRec.begin();
             iter !=rhs.m_vecExpLoopRec.end();
             ++iter ) {
            m_vecExpLoopRec.push_back( *iter );
        }
    }
    return *this;  
}


void CSCCP_VecLoop::assign( CSCCP_VecRec *pVecRec )
{
    CSCCP_VecRec::operator=(*pVecRec);
    UINT32 opCode = pVecRec->getOpCode();

    if( (opCode == CSCDPIN96PVB::LoopStart1) ||
        (opCode == CSCDPIN96PVB::LoopStart2) ) {

        CSCCP_VecLoop *pLoop = dynamic_cast<CSCCP_VecLoop *>(pVecRec);
        
        m_uiLoopLevel = pLoop->m_uiLoopLevel;
        m_uiLoopCnt   = pLoop->m_uiLoopCnt;
        clearLoopVec();
        clearExpLoopVec();
        vector< CSCCP_VecRec *>::const_iterator iter; 
        for( iter = pLoop->m_vecLoopRec.begin();
             iter !=pLoop->m_vecLoopRec.end();
             ++iter ) {
            m_vecLoopRec.push_back( *iter );
        }

        for( iter = pLoop->m_vecExpLoopRec.begin();
             iter !=pLoop->m_vecExpLoopRec.end();
             ++iter ) {
            m_vecExpLoopRec.push_back( *iter );
        }
    }
}

void CSCCP_VecLoop::setLoopCnt( csc::UINT32 uiLoopCnt )
{
    CSCCP_VecData *pVecData;
    if( !m_vecData.empty() ){
        pVecData = m_vecData.front();  
    }else {
        cerr << "Error: at CSCCP_VecLoop::setLoopCnt" << endl;
        return;
    }

    if( m_bExp == false ) {
        m_uiLoopCnt = uiLoopCnt;       
        pVecData->setOpArg( uiLoopCnt );
    } else {

        if( m_uiLoopCnt != uiLoopCnt ) {
            // expand loop cnt
            pVecData->setOpArg( uiLoopCnt );
            clearExpVecData();
            clearExpLoopVec();
            setExp( true );
        }
    }

}

void CSCCP_VecLoop::setExp( bool bExp )
{
    clearExpVecData();
    clearExpLoopVec();
    if( bExp ) {
        // exp algorithm
        if( (m_uiLoopLevel== 1) || (m_uiLoopLevel== 2 )){
        
            vector< CSCCP_VecRec *>::const_iterator iter;
            for( csc::UINT32 i=0; i < m_uiLoopCnt; i++ ) {
                for( iter = m_vecLoopRec.begin();
                     iter != m_vecLoopRec.end();
                     ++iter ) {
                    insert2ExpLoopRec( *iter );
                }
            }

            // expand the sub group
            vector< CSCCP_VecRec *>::const_iterator recIter;
            for( recIter= m_vecExpLoopRec.begin();
                 recIter!=m_vecExpLoopRec.end();
                 ++recIter ) {
                (*recIter)->setExp( true );
            }

            // update vecExpData
            for( recIter= m_vecExpLoopRec.begin();
                 recIter!=m_vecExpLoopRec.end();
                 ++recIter ) {

                vector< CSCCP_VecData *> eachVecRecExpData;
                vector< CSCCP_VecData *>::iterator eachIter;
                (*recIter)->getExpVecData( eachVecRecExpData );
                for( eachIter =  eachVecRecExpData.begin();
                     eachIter != eachVecRecExpData.end();
                     ++eachIter ) {
                    CSCCP_VecData *pVecData = new CSCCP_VecData( *(*eachIter) );
                    m_vecExpData.push_back( pVecData );
                }                
            }

        } 
    }
    m_bExp = bExp;
}

void CSCCP_VecLoop::setExp( bool bExp, csc::CycleCount &currCyc, csc::CycleCount totalCyc )
{
  clearExpVecData();
  clearExpLoopVec();
  if( bExp ) {
    // exp algorithm
    if( (m_uiLoopLevel== 1) || (m_uiLoopLevel== 2 )){
      
      vector< CSCCP_VecRec *>::const_iterator iter;
      for( csc::UINT32 i=0; i < m_uiLoopCnt; i++ ) {
	for( iter = m_vecLoopRec.begin();
	     iter != m_vecLoopRec.end();
	     ++iter ) {
	  insert2ExpLoopRec( *iter );
	}
      }
      
      // expand the sub group
      vector< CSCCP_VecRec *>::const_iterator recIter;
      for( recIter= m_vecExpLoopRec.begin();
	   recIter!=m_vecExpLoopRec.end();
	   ++recIter ) {
	(*recIter)->setExp( true );
      }
      
      // update vecExpData
      for( recIter= m_vecExpLoopRec.begin();
	   recIter!=m_vecExpLoopRec.end();
	   ++recIter ) {
	
	vector< CSCCP_VecData *> eachVecRecExpData;
	vector< CSCCP_VecData *>::iterator eachIter;
	(*recIter)->getExpVecData( eachVecRecExpData );
	for( eachIter =  eachVecRecExpData.begin();
	     eachIter != eachVecRecExpData.end();
	     ++eachIter ) {
	  CSCCP_VecData *pVecData = new CSCCP_VecData( *(*eachIter) );
	  m_vecExpData.push_back( pVecData );
	}                
      }
      
    } 
  }
  m_bExp = bExp;
}

void CSCCP_VecLoop::getExpVecData( vector<CSCCP_VecData *> &expVecData )
{
    expVecData = m_vecExpData;
}

void CSCCP_VecLoop::clearLoopVec()
{
    vector< CSCCP_VecRec *>::iterator iter;
    for( iter =  m_vecLoopRec.begin();
         iter != m_vecLoopRec.end();
         ++iter ) {
        delete *iter;
    }
    m_vecLoopRec.clear();

}

void CSCCP_VecLoop::clearExpLoopVec()
{
    vector< CSCCP_VecRec *>::iterator iter;
    for( iter =  m_vecExpLoopRec.begin();
         iter != m_vecExpLoopRec.end();
         ++iter ) {
        delete *iter;
    }
    m_vecExpLoopRec.clear();
}


void CSCCP_VecLoop::insert2ExpLoopRec( CSCCP_VecRec *pVecRec )
{
    /*
    CSCCP_VecFactory *pVecFactor = CSCCP_VecFactory::getInstance();
    UINT32 opCode = pVecRec->getOpCode();
    CSCCP_VecRec* pMyVecRec =pVecFactor->createVec(opCode);
    pMyVecRec->assign(pVecRec );
    */
    CSCCP_VecRec *pMyVecRec =0;
    if( pVecRec->getSubLeave()) {
        CSCCP_VecFactory *pVecFactor = CSCCP_VecFactory::getInstance();
        UINT32 opCode = pVecRec->getOpCode();
        pMyVecRec =pVecFactor->createVec(opCode);
        pMyVecRec->assign(pVecRec );
    } else {    
        pMyVecRec = new CSCCP_VecRec(*pVecRec);
    }
    pMyVecRec->setExp( false );
    m_vecExpLoopRec.push_back( pMyVecRec );

}

void CSCCP_VecLoop::insertVecData( CSCCP_VecData *pVecData )
{
    setExp( false );
    UINT32 uiLoopLevel  = 0;
    //UINT32 uiStopOpcode = 0;
    switch( pVecData->getOpCode()) {
    case CSCDPIN96PVB::LoopStart1:
        uiLoopLevel  = 1;
        //uiStopOpcode = CSCDPIN96PVB::LoopEnd1;
        break;
    case CSCDPIN96PVB::LoopStart2:
        uiLoopLevel  = 2;
        //uiStopOpcode = CSCDPIN96PVB::LoopEnd2;
        break;
    }

    CSCCP_VecData *pVecDataImp = new CSCCP_VecData(*pVecData);   
    m_vecData.push_back( pVecDataImp );
    setLoopCnt( pVecData->getOpArg() );
    setLoopLevel( uiLoopLevel );
    setOpCode( pVecData->getOpCode() );
    // new 9/24
    /*
    CSCCP_VecRec *pVecRec = new CSCCP_VecRec( );
    pVecRec->insertVecData( pVecData );
    pVecRec->setExp( false );
    m_vecLoopRec.push_back( pVecRec );
    */
    /*
    for(   ;
         uiStopOpcode== (*iter)->getOpCode();
         ++iter) {
        if( iter == vecData.end() ) {
            cerr << "Error:: End of vector" << endl;
            return;
        }

        CSCCP_VecData *pVecData = new CSCCP_VecData(*(*iter));   
        m_vecData.push_back( pVecData );
    
    } 
    setExp( true );
    */
}


void CSCCP_VecLoop::insertVecRec( vector< CSCCP_VecRec *> &vecRec )
{
    CSCCP_VecFactory *pVecFactor = CSCCP_VecFactory::getInstance();
    vector< CSCCP_VecRec *>::iterator iter;
    for( iter =  vecRec.begin();
         iter != vecRec.end();
         ++iter ) {
        //CSCCP_VecRec *pVecRec = new CSCCP_VecRec( *(*iter) );
        
        UINT32 opCode = (*iter)->getOpCode();
        CSCCP_VecRec* pVecRec =pVecFactor->createVec( opCode );
        pVecRec->assign( *iter );        
        m_vecLoopRec.push_back( pVecRec );        
    }

    if( m_vecData.empty() ) {
        vector< CSCCP_VecRec *>::iterator recIter = vecRec.begin();
        if( recIter != vecRec.end()){            
            CSCCP_VecData *pVecData = new CSCCP_VecData(96);
            (*recIter)->getVecData( *pVecData );
            insertVecData( pVecData );
            delete pVecData; 
        }
    }
}

csc::UINT32 CSCCP_VecLoop::getSubLeave()
{
    return m_vecLoopRec.size();
}

std::ostream& operator << (std::ostream &os, CSCCP_VecLoop &obj )
{
    os << "CSCCP_VecLoop:" << endl;
    os << "m_uiLoopLevel = " << obj.m_uiLoopLevel << endl;
    os << "m_uiLoopCnt   = " << obj.m_uiLoopCnt   << endl;

    CSCCP_VecRec *pVecRec = dynamic_cast<CSCCP_VecRec *>( &obj );   
    os << *pVecRec;

    std::vector< CSCCP_VecRec *>::iterator iter;
    int i= 0;

    os << "m_vecLoopRec: " << endl;
    i= 0;
    for( iter  = obj.m_vecLoopRec.begin();
         iter != obj.m_vecLoopRec.end();
         ++iter ) {
        os << "\t m_vecLoopRec[ " << i << " ]" << endl;
        os << "\t\t" << *(*iter);
        i++;
    }

    os << "m_vecExpLoopRec: " << endl;
    i= 0;
    for( iter  = obj.m_vecExpLoopRec.begin();
         iter != obj.m_vecExpLoopRec.end();
         ++iter ) {
        os << "\t m_vecExpLoopRec[ " << i << " ]" << endl;
        os << "\t\t" << *(*iter);
        i++;
    }

    return os;
}
