#include "CSCRT_DPIN96PGChanMuxRT.h"
using namespace std;
using namespace csc;

DPIN96PGChanMuxRT::DPIN96PGChanMuxRT( DPIN96ReaderWriterRT* pReaderWriter,
                                      DPIN96VirtualPinmapRT* pVPRT):
    m_pReaderWriter(pReaderWriter),
    m_pVPRT(pVPRT)  

{

}

DPIN96PGChanMuxRT::~DPIN96PGChanMuxRT()
{
}

