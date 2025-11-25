#include "CSCCP_VecScan.h"
#include "CSCDPIN96PVB.h"
#include <fstream>                      // ofstream, ifsream
using namespace csc;
using namespace std;

CSCCP_VecScan::CSCCP_VecScan( UINT32 bufflen ):
  CSCCP_VecRec( bufflen ),
    m_uiRepeatCnt(0),
    m_uiScanWaveEngine(false),
    m_uiScanShiftLength(0),
    m_uiScanChainCount(0),
    m_uiScanAddrOffset(0),
    m_uiScanAbsAddr(0),
    m_uiScanLastAddr(0)
{


}

CSCCP_VecScan::CSCCP_VecScan( CSCCP_VecScan & src ):
  CSCCP_VecRec( src )
{

    m_uiRepeatCnt = src.m_uiRepeatCnt;
    m_uiScanWaveEngine= src. m_uiScanWaveEngine;
    m_uiScanShiftLength = src.m_uiScanShiftLength;
    m_uiScanChainCount=src.m_uiScanChainCount;
    m_uiScanAddrOffset=src.m_uiScanAddrOffset;
    m_uiScanAbsAddr=src.m_uiScanAbsAddr;
    m_uiScanLastAddr=src.m_uiScanLastAddr;

    m_uiScanChannel=src.m_uiScanChannel;
    m_uiScanChanBit=src.m_uiScanChanBit;
    m_uiScanChanType=src.m_uiScanChanType;
    m_uiScanChainBusAddr=src.m_uiScanChainBusAddr;
    m_uiScanChainBusID=src.m_uiScanChainBusID;
    csc::UINT32 i;
    for(i=0;i<32;i++){
      m_scanShiftData[i]=src.m_scanShiftData[i];
    }
}

CSCCP_VecScan::~CSCCP_VecScan() 
{
  m_uiScanChannel.clear();
  m_uiScanChanBit.clear();
  m_uiScanChanType.clear();
  m_uiScanChainBusAddr.clear();
  m_uiScanChainBusID.clear();
  csc::UINT32 i;
  for(i=0;i<32;i++){
      m_scanShiftData[i].clear();
  }
  
}

CSCCP_VecScan& CSCCP_VecScan::operator = (CSCCP_VecScan &rhs )
{
  if ( this != &rhs ) {
    CSCCP_VecRec::operator=(rhs);
    m_uiRepeatCnt  = rhs.m_uiRepeatCnt;
    m_uiScanWaveEngine= rhs.m_uiScanWaveEngine;
    m_uiScanShiftLength  = rhs.m_uiScanShiftLength;
    m_uiScanChannel=rhs.m_uiScanChannel;
    m_uiScanChanBit=rhs.m_uiScanChanBit;
    m_uiScanChanType=rhs.m_uiScanChanType;
    m_uiScanChainBusAddr=rhs.m_uiScanChainBusAddr;
    m_uiScanChainBusID=rhs.m_uiScanChainBusID;
    csc::UINT32 i;
    for(i=0;i<32;i++){
      m_scanShiftData[i]=rhs.m_scanShiftData[i];
    }
  }
  return *this;  
}

void CSCCP_VecScan::assign( CSCCP_VecRec *pVecRec )
{
    CSCCP_VecRec::operator=(*pVecRec);
    if( pVecRec->getOpCode() == CSCDPIN96PVB::Return ){
        m_uiScanShiftLength = dynamic_cast<CSCCP_VecScan *>(pVecRec)->getScanChainLength();
    }
}

void CSCCP_VecScan::setExp( bool bExp )
{
    // if bExp == false
    // m_vecExpData also need to be deleted 
    clearExpVecData();
    if( bExp ) {

//#define _DEBUG_SCAN_EXP 
#ifdef _DEBUG_SCAN_EXP  
   char tempBuff[256];
   UINT32 offset=getScanAddrOffset();
   VecMemAddr scanAbsAddr=getScanAbsAddr();
   sprintf( tempBuff, "VecScanSetExpLog_%d_%d.txt",(unsigned int)scanAbsAddr,(unsigned int)offset);
   ofstream logs( tempBuff, fstream::out );
    if (!logs.is_open()){
       cerr << "Error can not open ScanLogFile.txt" << endl;
       return ;
    }
#endif

      // expan algorithm for repeat
      if( !m_vecData.empty() ){   
        csc::UINT32 i,k,bitLoc;
        csc::UINT32 scanIDIndex,scanMask;
        csc::UINT08 scanData;
        unsigned char bitData_a,bitData_b,bitData_c;
#ifdef _DEBUG_SCAN_EXP 
 char str[256]; 
        for(i=0;i<MAX_SCAN_CHAIN_PER_VMC*2;i++){
            if(m_scanShiftData[i].size()){
               logs<<"m_scanShiftData[index=%d] "<<i<<endl;
               for (UINT32  j=0; j <m_scanShiftData[i].size(); j++ ) {
                  sprintf(str, "%02d ", (unsigned char )(m_scanShiftData[i][j]));
                  logs <<str; 
                  if(!((j+1)%82)) logs << endl;
               }
               logs << endl;
            }
        }
#endif
        for( i=0; i < m_uiScanShiftLength; i++ ){

            CSCCP_VecData *pVecData = new CSCCP_VecData(getBuffSizeInBit());
            getVecData( *pVecData  );

#ifdef _DEBUG_SCAN_EXP 
      logs<<"CSCCP_VecScan::setExp i="<<i<<endl;
      logs<<*pVecData;
      
#endif
            for(k=0; k < m_uiScanChannel.size(); k++ ){
                if(m_uiScanChannel[k]<48){
                   scanIDIndex=m_uiScanChainBusID[k];
                }
                else {
                   scanIDIndex=m_uiScanChainBusID[k]+MAX_SCAN_CHAIN_PER_VMC;
                }
                if(!(m_scanShiftData[scanIDIndex].size())){
                   cerr << " Error: incorrect m_scanShiftData with scanIDIndex="<<scanIDIndex << endl;
                   return;
                }
                // 1:ScanIn, 2:ScanOut, 3:ScanIO only for half Scan
                if(m_uiScanChainCount<=8){ //Old scan, each channel has three bits 
                       scanMask=0x7;
                }
                else {
                  if(m_uiScanChanType[k]==1){
                    scanMask=0x1 ; 
                  }
                  else if(m_uiScanChanType[k]==2){
                    scanMask=0x6;
                  }

                }
                if(m_uiScanChanType[k]==2){
                    //scanMask=0x6;
                    scanData=(m_scanShiftData[scanIDIndex][i]& scanMask)>>1;
                    bitData_a=0;
                    bitData_b=scanData&0x1;
                    bitData_c=(scanData&0x2)>>1;

                 }
                 else{
                     if(m_uiScanChanType[k]==1){
                        // scanMask=0x1 ;
                         scanData=m_scanShiftData[scanIDIndex][i]& scanMask;
                         bitData_a=scanData&0x1;
                         bitData_b=0;
                         bitData_c=0;
                     }
                     else{
                        // scanMask=0x7;
                         scanData=m_scanShiftData[scanIDIndex][i]& scanMask;
                         bitData_a=scanData&0x1;
                         bitData_b=(scanData&0x2)>>1;
                         bitData_c=(scanData&0x4)>>2;

                     }

                 }
                 bitLoc=m_uiScanChanBit[k];
#ifdef _DEBUG_SCAN_EXP 
logs<<"i="<<i<<"k="<<k<<",chan="<< m_uiScanChannel[k]<<",IDIndex="<<scanIDIndex<<"Type="<<m_uiScanChanType[k]<< endl;
logs<<"scanMask="<<scanMask <<"scanShiftData[IDIndex][i]="<<(unsigned long ) m_scanShiftData[scanIDIndex][i] << endl;
logs<<"bitLoc="<<bitLoc<<",Data_a="<<(unsigned long )bitData_a <<",Data_b="<<(unsigned long )bitData_b<<",Data_c="<< (unsigned long )bitData_c << endl;
#endif
                 pVecData->setBuffDataBitByPos(bitData_a,bitData_b,bitData_c,bitLoc);

            }
  
#ifdef _DEBUG_SCAN_EXP 
      logs<<"CSCCP_VecScan::setExp After Scan mask data"<<i<<endl;
      logs<<*pVecData;
#endif

            m_vecExpData.push_back( pVecData );


        }
 
        } else {
            //error out
            cerr << "Error:: CSCCP_VecScan::setExp() " << endl;
        }

#ifdef _DEBUG_SCAN_EXP 
      logs.close();
#endif

    }
  m_bExp = bExp;
}

void CSCCP_VecScan::setExp( bool bExp, csc::CycleCount &currCyc, csc::CycleCount totalCyc )
{
    clearExpVecData();
    if( bExp ) {
      // expan algorithm for repeat
        if( !m_vecData.empty() ){   
            csc::UINT32 i;
            for( i=0; i < m_uiScanShiftLength; i++ ){
                CSCCP_VecData *pVecData = new CSCCP_VecData(getBuffSizeInBit());
                getVecData( *pVecData  );        
                m_vecExpData.push_back( pVecData );
            }
        } else {
      //error out
      cerr << "Error:: CSCCP_VecScan::setExp() " << endl;
        }
    }
   
    m_bExp = bExp;

}

void CSCCP_VecScan::getExpVecData( std::vector< CSCCP_VecData *> &vecExpData )
{
    vecExpData = m_vecExpData;
}


void CSCCP_VecScan::setScanChainLength( csc::UINT32 uiRepeat )
{
    CSCCP_VecData *pVecData;
  
    if( m_vecData.empty() ){
        cerr << "Error::empty vector CSCCP_VecScan::setScanChainLength" << endl;
        return;
    }
    pVecData =m_vecData[0];
    if( m_bExp == false ) {
        m_uiScanShiftLength = uiRepeat;       
        pVecData->setOpArg( uiRepeat );
    } else {

        if( m_uiScanShiftLength != uiRepeat ) {

            // repeat variable has been change
            // delete exp vectors and regenerate
            pVecData->setOpArg( uiRepeat );
            clearExpVecData();
            setExp( true );
        }

    }
}

void CSCCP_VecScan::setVecData( CSCCP_VecData &vecData )
{
    m_uiScanShiftLength = vecData.getOpArg();
    CSCCP_VecData *pVecData = new CSCCP_VecData( vecData);
    clearExpVecData();    
    m_vecData.push_back( pVecData );
    if( m_bExp ) {
        setExp( true );
    }
}

void CSCCP_VecScan::insertVecData( CSCCP_VecData *pVecData )
{
    CSCCP_VecData *pVecDataImp = new CSCCP_VecData(*pVecData);
    //cout<<"CSCCP_VecScan::insertVecData New="<<pVecDataImp<<endl;
    setExp( false );
    std::vector<csc::UINT32>scanVector;
    if( m_vecData.empty() ){
        m_vecData.push_back( pVecDataImp );
        setScanWaveEngine(pVecDataImp->getScanWaveEngine());
        setScanChainLength ( pVecDataImp->getScanChainLength());
        setScanChainCount( pVecDataImp->getScanChainCount());        
        setScanAddrOffset( pVecDataImp->getScanAddrOffset()); 
        setScanAbsAddr( pVecDataImp->getScanAbsAddr()); 
        setScanLastAddr(pVecDataImp->getScanLastAddr()); 
        pVecDataImp->getScanChannel(scanVector);
        setScanChannel( scanVector); 
        pVecDataImp->getScanChanBit(scanVector);
        setScanChanBit( scanVector);
        pVecDataImp->getScanChanType(scanVector);
        setScanChanType( scanVector); 
        pVecDataImp->getScanChainBusAddr(scanVector);
        setScanChainBusAddr( scanVector); 
        pVecDataImp->getScanChainBusID(scanVector);
        setScanChainBusID( scanVector); 
        return;
    } 
    m_vecData[0] = pVecDataImp;
    setScanWaveEngine(pVecDataImp->getScanWaveEngine());
    setScanChainLength ( pVecDataImp->getScanChainLength());
    setScanChainCount( pVecDataImp->getScanChainCount());        
    setScanAddrOffset( pVecDataImp->getScanAddrOffset()); 
    setScanAbsAddr( pVecDataImp->getScanAbsAddr()); 
    setScanLastAddr(pVecDataImp->getScanLastAddr()); 
    pVecDataImp->getScanChannel(scanVector);
    setScanChannel( scanVector); 
    pVecDataImp->getScanChanBit(scanVector);
    setScanChanBit( scanVector);
    pVecDataImp->getScanChanType(scanVector);
    setScanChanType( scanVector); 
    pVecDataImp->getScanChainBusAddr(scanVector);
    setScanChainBusAddr( scanVector); 
    pVecDataImp->getScanChainBusID(scanVector);
    setScanChainBusID( scanVector); 
}

void CSCCP_VecScan::insertVecRec( std::vector< CSCCP_VecRec *> &vecRec )
{
    vector< CSCCP_VecRec *>::iterator iter = vecRec.begin();
    if( iter != vecRec.end()){            
        CSCCP_VecData *pVecData = new CSCCP_VecData(96);
        //cout<<"CSCCP_VecScan::insertVecData New="<<pVecData<<endl;
        (*iter)->getVecData( *pVecData );
        insertVecData( pVecData );

        CSCCP_VecScan *pVecScan = dynamic_cast<CSCCP_VecScan *>(*iter);
        vector<UINT08>scanShiftData;
        for(UINT32 k=0;k<MAX_SCAN_CHAIN_PER_VMC*2;k++){
             pVecScan->getScanShiftData(scanShiftData,k); 
             if(scanShiftData.size()){
                setScanShiftData(scanShiftData,k); 
             }
        }
        //cout<<"CSCCP_VecScan::insertVecRec delete="<<pVecData<<endl;
        delete pVecData;
    }
}

csc::UINT32 CSCCP_VecScan::getSubLeave()
{
    return 1;
}

std::ostream& operator << (std::ostream &os, CSCCP_VecScan &obj )
{

    UINT32 i;
    char str[256];
    os << "CSCCP_VecScan:" << endl;
    os << "m_uiRepeatCnt = " << obj.m_uiRepeatCnt << endl;
    vector<UINT32> scanChannel=obj.m_uiScanChannel;
    if(scanChannel.size()){

        os << "m_uiScanWaveEngine= " << dec << showbase << obj.m_uiScanWaveEngine;
        os << endl;
        os << "m_uiScanShiftLength= " << dec << showbase << obj.m_uiScanShiftLength;
        os << endl;
        os << "m_uiScanChainCount  = " << dec << showbase << obj.m_uiScanChainCount;
        os << endl;
        os << "m_uiScanAbsAddr = " << dec << showbase << obj.m_uiScanAbsAddr;
        os << "\tm_uiScanAddrOffset= " << dec << showbase << obj.m_uiScanAddrOffset;
        os << endl;

        os << "m_uiScanChannel= ";
        //vector<UINT32> scanChannel=obj.m_uiScanChannel;
        for ( i=0; i < scanChannel.size(); i++ ) {
            sprintf(str, "%02d ", (unsigned char )scanChannel[i]);
            os << str;       
        }
        os << endl;

        os << "m_uiScanChanBit= ";
        vector<UINT32> scanChanBit=obj.m_uiScanChanBit;
        for ( i=0; i < scanChanBit.size(); i++ ) {
            sprintf(str, "%02d ", (unsigned char )scanChanBit[i]);
            os << str;       
        }
        os << endl;

        os << "m_uiScanChanType= ";
        vector<UINT32>scanChanType=obj.m_uiScanChanType;
        for ( i=0; i < scanChanType.size(); i++ ) {
            sprintf(str, "%02d ", (unsigned char )scanChanType[i]);
            os << str;       
        }
        os << endl;

        os << "m_uiScanChainBusID= ";
        vector<UINT32> scanChainBusID=obj.m_uiScanChainBusID;
        for ( i=0; i < scanChainBusID.size(); i++ ) {
            sprintf(str, "%02d ", (unsigned char )scanChainBusID[i]);
            os << str;       
        }
        os << endl;


        os << "m_uiScanChainBusAddr= ";
        vector<UINT32> scanChainBusAddr=obj.m_uiScanChainBusAddr;
        for ( i=0; i < scanChainBusAddr.size(); i++ ) {
            sprintf(str, "%02d ", (unsigned char )scanChainBusAddr[i]);
            os << str;       
        }
        os << endl;
        std::vector<csc::UINT08> scanShiftData[MAX_SCAN_CHAIN_PER_VMC*2];

        for(i=0;i<MAX_SCAN_CHAIN_PER_VMC*2;i++){
            scanShiftData[i]=obj.m_scanShiftData[i];
            if(scanShiftData[i].size()){
               os<<"m_scanShiftData[index=%d] "<<i<<endl;
               for (UINT32  j=0; j <scanShiftData[i].size(); j++ ) {
                  sprintf(str, "%02d ", (unsigned char )(scanShiftData[i][j]));
                  os <<str; 
                  if(!((j+1)%50)) os << endl;
               }
               os << endl;
            }
        }

    }
    CSCCP_VecRec *pVecRec = dynamic_cast<CSCCP_VecRec *>( &obj );
    os << *pVecRec;
    return os;
}
