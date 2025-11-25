#include "CSCCP_VecFactory.h"
#include "CSCDPIN96PVB.h"
#include "CSCWaveSchemeException.h"

using namespace std;
CSCCP_VecFactory* CSCCP_VecFactory::m_pInstance = 0;

CSCCP_VecFactory::CSCCP_VecFactory()
{
}


CSCCP_VecFactory::~CSCCP_VecFactory()
{
    m_callbackMap.clear();
    if( m_pInstance != 0 ) {
        delete m_pInstance; 
         m_pInstance=0;
    }
}

CSCCP_VecFactory* CSCCP_VecFactory::getInstance()
{
    if( m_pInstance == 0 ) {
        m_pInstance = new CSCCP_VecFactory();
    }
    return m_pInstance;
}

bool CSCCP_VecFactory::registerVec( unsigned int opCodeID, CreateVecCallback createFn )
{
    map<unsigned int, CreateVecCallback >::iterator iter;
    iter = m_callbackMap.find( opCodeID );
    if( iter != m_callbackMap.end() ) {
        return false;
    }

    m_callbackMap.insert( make_pair( opCodeID, createFn ) );
    return true;
}

bool CSCCP_VecFactory::unregisterVec( unsigned int opCodeID )
{
    return m_callbackMap.erase( opCodeID ) == 1;
}

CSCCP_VecRec* CSCCP_VecFactory::createVec( unsigned int opCodeID )
{
    map<unsigned int, CreateVecCallback >::const_iterator iter;
    iter =  m_callbackMap.find( opCodeID );
    if( iter == m_callbackMap.end() ) {
#if 0
      CSCErrorWaveSchemeUnsupportedOpCode e(" CSCCP_VecFactory::createVec");	  
      e.setFormattedMessage(e.getFormat(), opCodeID);
      THROW_FORMAT(e); 
      //cerr << "Warning: Opcode ID " << showbase << hex << opCodeID << "\tnot found ";
      //cerr << endl;
      //iter =m_callbackMap.find( CSCDPIN96PVB::Inc  );                                                                     
#endif
        // throw the exception. Because it causes the data wrong.
        CSCErrorWaveformUnsupportedOpcode e("CSCCP_VecFactory::unregisterVec");
        string name;
        CSCDPIN96PVB::getOpCodeName(opCodeID, name);
        e.setFormattedMessage(e.getFormat(), name.c_str());
        THROW_FORMAT(e); 
    }
    return (iter->second)();
}

