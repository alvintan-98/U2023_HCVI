
#include <iostream>
#include "climits"
#include "DPIN96VPM.h"
#include <vector>
#include "CException.h"
#include "dmd_addr.h"
#include "UtilImpl.h"
#include <string>

#include <sys/time.h>
#include <sys/timeb.h>

#include <cassert>

#include "DPIN96_BI.h"
#include "instrument_generic/generic/Instrument.h"       // LTXC::Core::Resource::Instrument
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"       // for Core::ThreadInfo

/*
#define CSC_BENCHMARK_EN
#include "CSCTracer.h"
*/
using namespace std;
using namespace csc;
using namespace dpin96;
using namespace LTXC;

const UINT32 ALL_EVEN_CHAN   = 0x00555555;
const UINT32 ALL_ODD_CHAN    = 0x00AAAAAA;
const UINT32 ALL_UTIL_CHAN   = 0x0F000000;
const UINT32 ALL_IO_CHAN     = 0x00FFFFFF;
const UINT32 UTIL_CHAN_A     = 0x01000000;
const UINT32 UTIL_CHAN_B     = 0x02000000;


const UINT32 BD_EVEN_OFFSET         = 0;
const UINT32 BD_ODD_OFFSET          = 1;
const UINT32 BD_ALL_OFFSET          = 2;
const UINT32 BD_UTIL_OFFSET         = 3;
const UINT32 BD_ALL_WITH_UTIL_OFFSET= 4;

const UINT32 MAX_BI_BUFF            = 256;

inline UINT32 getByteOffs(UINT32 uiBit)
{
    //  return uiBit / BYTE_SIZE
    return (uiBit >> 3);
}   
    
inline UINT32 getBitOffs(UINT32 uiBit)
{
    return (uiBit & 0x07);
}   


CSCDPIN96VPM::CSCDPIN96VPM(Core::InstrumentInfo const *instInfo, UINT32 slot, UINT32 brdOffset,
                           UINT32 userVPMStart):
    m_pInstInfo(instInfo),
    m_dmdBus(instInfo->getInstr().getBus().getRegisterBus("DmdBus")),
    m_u32Slot(slot),
    m_uiBrdOffset(brdOffset),
    m_uiMaxDiagMapGrpOffset(95),
    m_uiUserVPMStart(userVPMStart),
    m_bOneChannel(false)
{

    unsigned int i = 0;

    m_uiIODiagSigMap_start    = m_uiBrdOffset * IC_VPM_IO_CHAN_NUM;
    m_uiUtilDiagSigMap_start  = IC_VPM_SYS_Util_Start + m_uiBrdOffset * IC_VPM_SYS_Util_NUM/32 ;
    m_uiBrdOffset_start       = IC_VPM_SYS_BRD_DEF_Start + m_uiBrdOffset * IC_VPM_SYS_BRD_DEF_NUM;

    int VPMRamSysSize = (m_uiUserVPMStart + 2 ) * sizeof(UINT32);

    for (i=0; i < MAX_IC_VPM_RAM_NUM; i++) {
        m_pVPMRamSys[i] = new char [ VPMRamSysSize ];
        memset( m_pVPMRamSys[i], 0 , VPMRamSysSize );
    }

    int VPMRamUserSize = (IC_VPM_GRP_MAX - m_uiUserVPMStart  ) * sizeof(UINT32);
    for (i=0; i < MAX_IC_VPM_RAM_NUM; i++) {
        m_pVPMRamUser[i] = new char [ VPMRamUserSize ];
        memset( m_pVPMRamUser[i], 0 , VPMRamUserSize );
    }


#ifdef DSIM_SIMULATION
    if (getenv("DMD_ONECHANNEL_MODE") != NULL){
        m_bOneChannel = true;
    }
#endif

    //CSCTRACER_SETCLKRATE_EXT;
}

//##ModelId=40E0648F02A1
void CSCDPIN96VPM::clear()
{

    unsigned int i = 0;
    for(  i=0; i < dpin96::MAX_IC_VPM_RAM_NUM; i++ ){
        delete [] m_pVPMRamSys[i];
        m_pVPMRamSys[i] = 0;
    }

    for (i=0; i < MAX_IC_VPM_RAM_NUM; i++) {
        delete [] m_pVPMRamUser[i];
        m_pVPMRamUser[i] = 0;
    }

}

CSCDPIN96VPM::~CSCDPIN96VPM()
{
  clear();
 
}


CSCDPIN96VPM::CSCDPIN96VPM ( const CSCDPIN96VPM  &param_in ) : m_dmdBus(param_in.m_dmdBus)
{  }


//##ModelId=4090500E031E
void  CSCDPIN96VPM::setBrdOffset(csc::UINT32 brdOffset)
{
    m_uiBrdOffset             = brdOffset;
    m_uiIODiagSigMap_start    = m_uiBrdOffset * IC_VPM_IO_CHAN_NUM;
    m_uiUtilDiagSigMap_start  = IC_VPM_SYS_Util_Start + m_uiBrdOffset * IC_VPM_SYS_Util_NUM/32 ;
    m_uiBrdOffset_start       = IC_VPM_SYS_BRD_DEF_Start + m_uiBrdOffset * IC_VPM_SYS_BRD_DEF_NUM;

    writeDPIN96Reg( dpin96::Page_IC_0,  A_BI_DPIN96_ID ,  m_uiBrdOffset );

}

bool CSCDPIN96VPM::init(csc::UINT32 brdOffset)
{
  setBrdOffset(brdOffset);
  if( sys_Assign() == false ) {
    return false;
  }

  return true;
}

//##ModelId=4058D1CB0194
csc::UINT32 CSCDPIN96VPM::getIO_DiagMapOffset()
{
    return m_uiIODiagSigMap_start;
}

//##ModelId=4058D1CB0195
csc::UINT32 CSCDPIN96VPM::getUtil_DiagMapOffset()
{
    return m_uiUtilDiagSigMap_start;
}

  
//##ModelId=4058D1CB01A4
csc::UINT32 CSCDPIN96VPM::getBoardEven()
{
    return m_uiBrdOffset_start + BD_EVEN_OFFSET ;
}

//##ModelId=4058D1CB01A5
csc::UINT32 CSCDPIN96VPM::getBoardOdd()
{
    return m_uiBrdOffset_start + BD_ODD_OFFSET ;
}

csc::UINT32 CSCDPIN96VPM::getBoardAll()
{
    return m_uiBrdOffset_start + BD_ALL_OFFSET ;
}

csc::UINT32 CSCDPIN96VPM::getBoardUtil()
{
    return m_uiBrdOffset_start + BD_UTIL_OFFSET ;
}


csc::UINT32 CSCDPIN96VPM::getBoardAllWithUtil()
{
    return  m_uiBrdOffset_start + BD_ALL_WITH_UTIL_OFFSET ;
}


bool CSCDPIN96VPM ::updateHWPinGrp( char   *arrSigMap,
                                    UINT32 uiWidth,
                                    UINT32 uiDepth,
                                    UINT32 grpID         )
{
    UINT32 *pData       = (UINT32 *) arrSigMap;
    UINT32      ii      = 0;
    UINT32 hi_addr      = 0;
    UINT32 pageNum      = dpin96::Page_IC_0; 
    UINT32 addr         = 0;
    UINT32 indexNum     = m_uiUserVPMStart + ( grpID & 0xfff );

    bool   fstatus      = false;

    grpID = grpID & 0xfff;
    if( uiDepth < grpID ) {
        return false;
    }

    disableMultiSite();    

#ifdef VPM_DEBUG_MODE

    fstream  fOut;
    bool     debugFlag      = false;
    char     tempBuff[64];

    sprintf(tempBuff,"DPIN96UpdateHWPinGrp_s%d.txt",(int)getSlot());
    fOut.open(tempBuff, ios::out ); 
    fOut << showbase << hex << endl;

    pData       = (UINT32 *) arrSigMap;
    for( ii = m_uiUserVPMStart; ii  < (m_uiUserVPMStart + uiDepth); ii++ ) {
        
        fOut << "addr= " << pData << "\tdata= " << *pData << endl;
        pData++;
    }
#endif

    #ifdef VPM_DEBUG_MODE
        fOut << "Load VPM to IC chip " << endl;
    #endif
 
    pData       = (UINT32 *) arrSigMap;
    pageNum     = dpin96::Page_IC_0;

    pData = pData + ( grpID << 2 );
    for( ii= 0; ii < MAX_IC_VPM_RAM_NUM; ii++ ) {
        switch( ii ){
        case 0:
            hi_addr = A_IC_VP_MAP_RAM;
            break;
        case 1:
            hi_addr = A_IC_VP_MAP_RAM1;
            break;
        case 2:
            hi_addr = A_IC_VP_MAP_RAM2;
            break;
        case 3:
            hi_addr = A_IC_VP_MAP_RAM3;
            break;
        default:
            return false;
        }

        addr    = hi_addr |  ( indexNum  << 2 );
        fstatus = fstatus || (!writeDPIN96Reg( pageNum, addr, *pData));
        #ifdef VPM_DEBUG_MODE
            fOut << hex;           
            fOut << "page= " << pageNum << "\tpci_addr= " << setw(10) << addr;
            fOut << "mem_addr=\t" << setw(10) << pData << "\tData= " << *pData  << endl;
        #endif
 
        pData++;
    }

    #ifdef VPM_DEBUG_MODE
        fOut << "Load VPM to Omni chip " << endl;
    #endif
 
    pData  = (UINT32 *) arrSigMap;
    pData  = pData + ( grpID << 2 );

    for (ii= 0; ii < MAX_IC_VPM_RAM_NUM; ii++ ) {
        switch( ii ){
        case 0:
            hi_addr = A_OM_VP_RAM0;
            pageNum = dpin96::Page_Omni_0;
            break;
        case 1:
            hi_addr = A_OM_VP_RAM1;
            pageNum = dpin96::Page_Omni_0;
            break;
        case 2:
            hi_addr = A_OM_VP_RAM0;
            pageNum = dpin96::Page_Omni_1;
            break;
        case 3:
            hi_addr = A_OM_VP_RAM1;
            pageNum = dpin96::Page_Omni_1;
            break;
        default:
            return false;
        }
        addr    = hi_addr | (indexNum << 2 );
        fstatus = fstatus || (!writeDPIN96Reg( pageNum, addr, *pData));
        #ifdef VPM_DEBUG_MODE
                                 
                fOut << "page= " << setw(4) <<  pageNum;
                fOut << "\tpci_addr= " << setw(10) << addr;
                fOut << "\tmem_addr= " << setw(10) << pData;
                fOut << "\tData= " << setw(10) << *pData  << endl;
        #endif
 
        pData++;
    }
 
    enableMultiSite();

    #ifdef VPM_DEBUG_MODE
        fOut.close();
    #endif
 
    return (!fstatus );
}

bool CSCDPIN96VPM ::user_Assign( char   *arrSigMap, 
                                 UINT32 uiSigMapWidth, 
                                 UINT32 uiTotalSigMapDepth )
{

    bool     fstatus        = false;   
    UINT32   pageNum        = dpin96::Page_IC_0;
    UINT32   addr           = 0x0;

#ifdef VPM_DEBUG_MODE
    fstream  fOut;
    bool     debugFlag      = false;
    char     tempBuff[64];
#endif


    UINT32 *pData = (UINT32*) arrSigMap;

#ifdef VPM_DEBUG_MODE
    // for debuggging purpose only
    // it should remove
    //if( getenv("DMD_SERVICE_DEBUG") != NULL ){
        debugFlag = true;
        sprintf(tempBuff,"DPIN96sigMapStream_s%d.txt", (int)getSlot());
        fOut.open(tempBuff, ios::out ); 
        fOut << showbase << hex << endl;
        fOut << "Map width = " << uiSigMapWidth << endl;
        fOut << "Map depth = " << uiTotalSigMapDepth << endl;
    //}
#endif

    //csc::UINT32 uiSigMapWidthInBits = 0;
    //uiSigMapWidthInBits = uiSigMapWidth * 8;

    // UOD
    if( uiSigMapWidth != 4 * sizeof(UINT32) ){
        return false;
    }
    
    UINT32 i       = 0;
    UINT32 hi_addr = 0;
    UINT32 indexNum= 0;

    disableMultiSite();     

#define UOD_DEFINE
#ifdef UOD_DEFINE
    pageNum = dpin96::Page_IC_0;
    for( indexNum = m_uiUserVPMStart; 
         indexNum < (m_uiUserVPMStart + uiTotalSigMapDepth ); 
         indexNum++ ){
        for( i= 0; i < MAX_IC_VPM_RAM_NUM; i++ ) {
            switch( i ){
            case 0:
                hi_addr = A_IC_VP_MAP_RAM;
                break;
            case 1:
                hi_addr = A_IC_VP_MAP_RAM1;
                break;
            case 2:
                hi_addr = A_IC_VP_MAP_RAM2;
                break;
            case 3:
                hi_addr = A_IC_VP_MAP_RAM3;
                break;
            default:
                return false;
            }
        
            addr = hi_addr | (indexNum << 2);
            fstatus = fstatus || (!writeDPIN96Reg( pageNum, addr, *pData));
            #ifdef VPM_DEBUG_MODE
            if( debugFlag == true ){ 
                fOut << hex;           
                fOut << "page= " << pageNum << "\taddr= " << addr << "\tData= " << *pData  << endl;
            }
            #endif
            pData++;
        }   // for i
    }


    #ifdef VPM_DEBUG_MODE
        fOut << "Load VPM to Omni chip " << endl;
    #endif
 
    pData = (UINT32*) arrSigMap;
    for( indexNum = m_uiUserVPMStart; 
         indexNum < (m_uiUserVPMStart + uiTotalSigMapDepth ); 
         indexNum++ ){

        for (i= 0; i < MAX_IC_VPM_RAM_NUM; i++ ) {
            switch( i ){
            case 0:
                 hi_addr = A_OM_VP_RAM0;
                 pageNum = dpin96::Page_Omni_0;
                 break;
            case 1:
                 hi_addr = A_OM_VP_RAM1;
                 pageNum = dpin96::Page_Omni_0; 
                 break;
            case 2:
                 hi_addr = A_OM_VP_RAM0;
                 pageNum = dpin96::Page_Omni_1;
                 break;
            case 3:
                 hi_addr = A_OM_VP_RAM1;
                 pageNum = dpin96::Page_Omni_1;
                 break;
            default:
                 return false;
            }
        
            addr = hi_addr | (indexNum << 2);
            fstatus = fstatus || (!writeDPIN96Reg( pageNum, addr, *pData));
            #ifdef VPM_DEBUG_MODE
            if( debugFlag == true ){
                                 
                fOut << "page= " << setw(4) <<  pageNum;
                fOut << "\taddr= " << setw(10) << addr;
                fOut << "\tData= " << setw(10) << *pData  << endl;
            }
            #endif
            pData++;
        }
    }
       
 
#endif  //UOD_DEFINE


#ifdef OLD_DIAMOND

    UINT32   uiSigMapDepth  = uiTotalSigMapDepth / dpin96::MAX_IC_VPM_RAM_NUM;
    // load sigmap to IC
    for (i= 0; i < MAX_IC_VPM_RAM_NUM; i++ ) {

        switch( i ){
            case 0:
                hi_addr = A_IC_VP_MAP_RAM;
                break;
            case 1:
                hi_addr = A_IC_VP_MAP_RAM1;
                break;
            case 2:
                hi_addr = A_IC_VP_MAP_RAM2;
                break;
            case 3:
                hi_addr = A_IC_VP_MAP_RAM3;
                break;
            default:
                return false;
        }

        for( indexNum = m_uiUserVPMStart; indexNum < (m_uiUserVPMStart + uiSigMapDepth); 
             indexNum++ ){

            addr = hi_addr | indexNum * 4;
            pageNum        = dpin96::Page_IC_0;
            fstatus = fstatus || (!writeDPIN96Reg( pageNum, addr, *pData));
            #ifdef VPM_DEBUG_MODE
            if( debugFlag == true ){            
                fOut << "page= " << pageNum << "\taddr= " << addr << "\tData= " << *pData  << endl;
            }
            #endif
            pData++;
           
        }
    }

    #ifdef VPM_DEBUG_MODE
    if( debugFlag == true ){
        fOut << "Load VPM to Omni chip " << endl;
    }
    #endif
 
    pData = (UINT32*) arrSigMap;
    for (i= 0; i < MAX_IC_VPM_RAM_NUM; i++ ) {

        switch( i ){
            case 0:
                 hi_addr = A_OM_VP_RAM0;
                 pageNum = dpin96::Page_Omni_0;
                 break;
             case 1:
                 hi_addr = A_OM_VP_RAM1;
                 pageNum = dpin96::Page_Omni_0;
                 break;
             case 2:
                 hi_addr = A_OM_VP_RAM0;
                 pageNum = dpin96::Page_Omni_1;
                 break;
             case 3:
                 hi_addr = A_OM_VP_RAM1;
                 pageNum = dpin96::Page_Omni_1;
                 break;
             default:
                 return false;
         }

        #ifdef VPM_DEBUG_MODE
        if( debugFlag == true ){
            fOut << "Load VPM to Omni chip " << endl;
        }
        #endif
        
        for( indexNum = m_uiUserVPMStart; indexNum < (m_uiUserVPMStart + uiSigMapDepth); 
             indexNum++ ){

             addr = hi_addr | indexNum * 4;
             fstatus = fstatus || (!writeDPIN96Reg( pageNum, addr, *pData));
             #ifdef VPM_DEBUG_MODE
             if( debugFlag == true ){                   
                 fOut << "page= " << pageNum << "\taddr= " << addr << "\tData= " << *pData  << endl;
             }
             #endif
             pData++;

         }
    }
#endif // OLD_DIAMOND

    if( fstatus == true ){
        return false;
    }



#ifdef VPM_DEBUG_MODE
    if( debugFlag == true ){    
        fOut.close();
    }
#endif
    
    enableMultiSite();
    return (!fstatus);
}

bool CSCDPIN96VPM ::sys_Assign()
{
    

    if( setSysDiagMap() == false ){
        return false;
    }

    if( setSysDefMap() == false ){
        return false;
    }

    if( setBrdDefMap() == false ) {
        return false;
    }

    if( loadSysVPM() == false ){
        return false;
    }

    return true;

}

void CSCDPIN96VPM ::setIcVpinMap (  unsigned int address, 
				    const std::vector<int>& channels )
{
    if ( channels.size ( ) == 0 ) return;

    assert ( address <= IC_VPM_GRP_MAX );

    // set the virtual pin map for this pin in the scratch vpn memory
    UINT32 vpmData[ 4 ];
    memset ( vpmData, 0 , sizeof (vpmData) );

    std::vector<int>::const_iterator itor = channels.begin ();
    for ( ; itor != channels.end( ); ++itor ) {

	int chnlNumber = *itor;

	assert ( chnlNumber >= 0 && chnlNumber <= 96 );
	int vpmDataIndex = chnlNumber / 24; // 24 channels per vp map memory
	int chnlOffset   = chnlNumber % 24;
	vpmData[ vpmDataIndex ] |= 1 << chnlOffset;
	
    }

    int vpnOffset = address * 4;
    writeDPIN96Reg( dpin96::Page_IC_0, A_IC_VP_MAP_RAM  + vpnOffset,  vpmData[ 0 ] );
    writeDPIN96Reg( dpin96::Page_IC_0, A_IC_VP_MAP_RAM1 + vpnOffset,  vpmData[ 1 ] );
    writeDPIN96Reg( dpin96::Page_IC_0, A_IC_VP_MAP_RAM2 + vpnOffset,  vpmData[ 2 ] );
    writeDPIN96Reg( dpin96::Page_IC_0, A_IC_VP_MAP_RAM3 + vpnOffset,  vpmData[ 3 ] );

} 


bool CSCDPIN96VPM::setMapBit(csc::UINT32 uiGroup, csc::UINT32 uiBit )
{
       
    if ((uiGroup <= m_uiIODiagSigMap_start+ m_uiMaxDiagMapGrpOffset) && (getByteOffs(uiBit) < dpin96::IC_VPM_GRP_WIDTH)  )
    {
        UINT32 uiOffset        = 0x0;   
        UINT32 uiMask          = 0x0;   
        UINT32 ram_sizeInBit   = 24;
        if( (uiBit >= 0 ) && (uiBit < (ram_sizeInBit * 1))  ){
            // RAM 0
            uiOffset = getByteOffs( uiBit);
            uiMask   = ( 1 << getBitOffs(uiBit));
            m_pVPMRamSys[0][ uiGroup * sizeof(UINT32) + uiOffset] |=  uiMask;

        }else if (( uiBit >= (ram_sizeInBit * 1) ) && (uiBit < (ram_sizeInBit * 2 )) ) {
            // RAM 1
            uiBit = uiBit - (ram_sizeInBit * 1);
            uiOffset = getByteOffs(uiBit);
            uiMask   = ( 1 << getBitOffs(uiBit));
            m_pVPMRamSys[1][ uiGroup * sizeof(UINT32) + uiOffset] |=  uiMask;


        }else if (( uiBit >= (ram_sizeInBit * 2) ) && (uiBit < (ram_sizeInBit * 3 )) ) {
            // RAM 2      
            uiBit = uiBit - (ram_sizeInBit * 2 );
            uiOffset = getByteOffs(uiBit);
            uiMask   = ( 1 << getBitOffs(uiBit));
            m_pVPMRamSys[2][ uiGroup * sizeof(UINT32) + uiOffset] |=  uiMask;


        }else if (( uiBit >= (ram_sizeInBit * 3) )&& (uiBit < (ram_sizeInBit * 4))  ) {
            // RAM 3
            uiBit = uiBit - (ram_sizeInBit * 3 );
            uiOffset = getByteOffs(uiBit);
            uiMask   = ( 1 << getBitOffs(uiBit));
            m_pVPMRamSys[3][ uiGroup * sizeof(UINT32) + uiOffset] |=  uiMask;
        }       
    }else {
        return false;
    }
    return true;
}

 
//##ModelId=403CFC37016A
bool CSCDPIN96VPM::readDPIN96Reg( csc::UINT32 pageNum, csc::UINT32 addr, csc::UINT32 &data)
{
    // change each caller to use XDB register *.h file as they call the readDPIN96Reg directly
    // pageSel is not need with the new *.h file

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( m_dmdBus );
    reg.write(BI_PAGE, pageNum);
    data = reg.read(addr);

    return true; 
}

//##ModelId=403CFC370199
bool CSCDPIN96VPM::writeDPIN96Reg( csc::UINT32 pageNum, csc::UINT32 addr, csc::UINT32 data)
{
    // change each caller to use XDB register *.h file as they call the writeDPIN96Reg directly
    // pageSel is not need with the new *.h file
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( m_dmdBus );
    reg.write(BI_PAGE, pageNum);
    reg.write(addr, data);
    return true;
}



//##ModelId=40A8E8EA0112
bool CSCDPIN96VPM::burstWrite(csc::UINT32 pageSel, csc::UINT32 addr, csc::UINT32 nElements, csc::UINT32 *Data) 
{ 
    // change each caller to use XDB register *.h file as they call the writeDPIN96Reg directly
    // pageSel is not need with the new *.h file
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( m_dmdBus );
    reg.write(BI_PAGE, pageSel);
    Cosmos::ArrayOfInt data((int*) Data, nElements, false);
    //reg.postMemBlkWrite(addr, data);
    for(int i(0); i < data.size(); ++i)
        reg.write(addr + i*4, data[i]);
    return true;
}


//##ModelId=4058D1CB01B4
bool CSCDPIN96VPM::setSysDiagMap()
{

    UINT32 indexNum = 0;
    UINT32 bitPos = 0;

    for( indexNum= m_uiIODiagSigMap_start, bitPos= 0; 
         indexNum <= m_uiIODiagSigMap_start + IC_VPM_IO_CHAN_NUM; 
         indexNum++,  bitPos++ ){        
        setMapBit(indexNum, bitPos );
        
    }

    // utility diagonal map
    indexNum = m_uiUtilDiagSigMap_start;
    UINT32 *pData;

    // util channel A Omni 0
    pData = (UINT32 *) m_pVPMRamSys[1];
    pData[indexNum ] = UTIL_CHAN_A;
    indexNum++;

    // util channel B Omni 0
    pData = (UINT32 *) m_pVPMRamSys[1];
    pData[indexNum ] = UTIL_CHAN_B;
    indexNum++;

    // util channel A Omni 1
    pData = (UINT32 *) m_pVPMRamSys[3];
    pData[indexNum ] = UTIL_CHAN_A;
    indexNum++;

    // util channel B Omni 1
    pData = (UINT32 *) m_pVPMRamSys[3];
    pData[indexNum ] = UTIL_CHAN_B;


    return true;
}
    

//##ModelId=4058D1CB01B5
bool CSCDPIN96VPM::setSysDefMap()
{

    unsigned int i=0;

    UINT32 *pData;

    
    //IC_VPM_SYS_EVEN
    for( i=0; i < dpin96::MAX_IC_VPM_RAM_NUM; i++ ){
        pData  = (UINT32 *)m_pVPMRamSys[i];
        pData[dpin96::IC_VPM_SYS_EVEN ] = ALL_EVEN_CHAN;
    }

    // SysOdd
    for( i=0; i < dpin96::MAX_IC_VPM_RAM_NUM; i++ ){
        pData  = (UINT32 *)m_pVPMRamSys[i];
        pData[dpin96::IC_VPM_SYS_ODD ] = ALL_ODD_CHAN;
    }

    // SysAll
    for( i=0; i < dpin96::MAX_IC_VPM_RAM_NUM; i++ ){
        pData  = (UINT32 *)m_pVPMRamSys[i];
        pData[dpin96::IC_VPM_SYS_ALL ] = ALL_IO_CHAN;
    }

    // SysUtil

    pData  = (UINT32 *)m_pVPMRamSys[0];
    pData[dpin96::IC_VPM_SYS_UTIL ]= 0x0; 
    pData  = (UINT32 *)m_pVPMRamSys[1];
    pData[dpin96::IC_VPM_SYS_UTIL ] = ALL_UTIL_CHAN;
    pData  = (UINT32 *)m_pVPMRamSys[2];
    pData[dpin96::IC_VPM_SYS_UTIL ]= 0x0; 
    pData  = (UINT32 *)m_pVPMRamSys[3];
    pData[dpin96::IC_VPM_SYS_UTIL ] = ALL_UTIL_CHAN;   

    // SysAllwithUtil
    pData  = (UINT32 *)m_pVPMRamSys[0];
    pData[dpin96::IC_VPM_SYS_ALL_WITH_UTIL ]= ALL_IO_CHAN;
    pData  = (UINT32 *)m_pVPMRamSys[1];
    pData[dpin96::IC_VPM_SYS_ALL_WITH_UTIL ]= ALL_IO_CHAN | ALL_UTIL_CHAN;
    pData  = (UINT32 *)m_pVPMRamSys[2];
    pData[dpin96::IC_VPM_SYS_ALL_WITH_UTIL ]= ALL_IO_CHAN;
    pData  = (UINT32 *)m_pVPMRamSys[3];
    pData[dpin96::IC_VPM_SYS_ALL_WITH_UTIL ]= ALL_IO_CHAN | ALL_UTIL_CHAN;

    // SysNone
    // default is 0


    // Job Section  
    //
    //IC_VPM_SYS_JOB_EVEN
    for( i=0; i < dpin96::MAX_IC_VPM_RAM_NUM; i++ ){
         pData  = (UINT32 *)m_pVPMRamSys[i];
         pData[dpin96::IC_VPM_SYS_JOB_EVEN ] = ALL_EVEN_CHAN;
    }

    //  Job Odd
    for( i=0; i < dpin96::MAX_IC_VPM_RAM_NUM; i++ ){
         pData  = (UINT32 *)m_pVPMRamSys[i];
         pData[dpin96::IC_VPM_SYS_JOB_ODD ] = ALL_ODD_CHAN;
    }

    // Job All
    for( i=0; i < dpin96::MAX_IC_VPM_RAM_NUM; i++ ){
         pData  = (UINT32 *)m_pVPMRamSys[i];
         pData[dpin96::IC_VPM_SYS_JOB_ALL ] = ALL_IO_CHAN;
    }
 
    
    // Job Util
    pData  = (UINT32 *)m_pVPMRamSys[0];
    pData[dpin96::IC_VPM_SYS_JOB_UTIL ]= 0x0; 
    pData  = (UINT32 *)m_pVPMRamSys[1];
    pData[dpin96::IC_VPM_SYS_JOB_UTIL ] = ALL_UTIL_CHAN;
    pData  = (UINT32 *)m_pVPMRamSys[2];
    pData[dpin96::IC_VPM_SYS_JOB_UTIL ]= 0x0; 
    pData  = (UINT32 *)m_pVPMRamSys[3];
    pData[dpin96::IC_VPM_SYS_JOB_UTIL ] = ALL_UTIL_CHAN;   

    // Job AllwithUtil
    pData  = (UINT32 *)m_pVPMRamSys[0];
    pData[dpin96::IC_VPM_SYS_JOB_ALL_WITH_UTIL ]= ALL_IO_CHAN;
    pData  = (UINT32 *)m_pVPMRamSys[1];
    pData[dpin96::IC_VPM_SYS_JOB_ALL_WITH_UTIL ]= ALL_IO_CHAN | ALL_UTIL_CHAN;
    pData  = (UINT32 *)m_pVPMRamSys[2];
    pData[dpin96::IC_VPM_SYS_JOB_ALL_WITH_UTIL ]= ALL_IO_CHAN;
    pData  = (UINT32 *)m_pVPMRamSys[3];
    pData[dpin96::IC_VPM_SYS_JOB_ALL_WITH_UTIL ]= ALL_IO_CHAN | ALL_UTIL_CHAN;

    // Job All without shared channels
    for( i=0; i < dpin96::MAX_IC_VPM_RAM_NUM; i++ ){
         pData  = (UINT32 *)m_pVPMRamSys[i];
         pData[dpin96::IC_VPM_SYS_JOB_ALL_WITHOUT_SHARED ] = ALL_IO_CHAN;
    }
    return true;
}


//##ModelId=4058D1CB01C3
bool CSCDPIN96VPM::setBrdDefMap()
{
    UINT32 i        = 0;
    UINT32 indexNum = 0;
    UINT32 *pData;
    // BD EVEN
    indexNum= getBoardEven();
    for( i=0; i < dpin96::MAX_IC_VPM_RAM_NUM; i++ ){
        pData  = (UINT32 *)m_pVPMRamSys[i];
        pData[indexNum ] = ALL_EVEN_CHAN;
    }

    // SysOdd
    indexNum = getBoardOdd();
    for( i=0; i < dpin96::MAX_IC_VPM_RAM_NUM; i++ ){
        pData  = (UINT32 *)m_pVPMRamSys[i];
        pData[indexNum ] = ALL_ODD_CHAN;
    }

    // SysAll
    indexNum = getBoardAll();
    for( i=0; i < dpin96::MAX_IC_VPM_RAM_NUM; i++ ){
        pData  = (UINT32 *)m_pVPMRamSys[i];
        pData[indexNum ] = ALL_IO_CHAN;
    }

    // SysUtil
    indexNum = getBoardUtil();
    pData  = (UINT32 *)m_pVPMRamSys[1];
    pData[indexNum ] = ALL_UTIL_CHAN;
    pData  = (UINT32 *)m_pVPMRamSys[3];
    pData[indexNum ] = ALL_UTIL_CHAN;   

    // BoardAllwithUtil
    indexNum = getBoardAllWithUtil();
    pData  = (UINT32 *)m_pVPMRamSys[0];
    pData[indexNum ]= ALL_IO_CHAN;
    pData  = (UINT32 *)m_pVPMRamSys[1];
    pData[indexNum ]= ALL_IO_CHAN | ALL_UTIL_CHAN;
    pData  = (UINT32 *)m_pVPMRamSys[2];
    pData[indexNum ]= ALL_IO_CHAN;
    pData  = (UINT32 *)m_pVPMRamSys[3];
    pData[indexNum ]= ALL_IO_CHAN | ALL_UTIL_CHAN;

    return true;
}


//##ModelId=4058D1CB01C4
bool CSCDPIN96VPM::loadSysVPM()
{
/*
std::cout << "CSCDPIN96VPM::loadSysVPM(): slot=" << m_u32Slot  << std::endl;
*/
    bool   fstatus = false;
    unsigned int i = 0;
    UINT32 addr    = 0x0;
    UINT32 hi_addr = 0x0;
    UINT32 indexNum= 0;
    UINT32 pageNum = dpin96::Page_IC_0;

    UINT32 *pData;
 
    if( m_bOneChannel ){
        // this is for One channel simulation only
#ifdef DSIM_SIMULATION

        // IC VPM RAM firt ram, first location
        pageNum = dpin96::Page_IC_0;
        addr    = A_IC_VP_MAP_RAM;
        pData   = (UINT32 *)m_pVPMRamSys[0];
        writeDPIN96Reg(pageNum, addr,  *pData);

        pageNum = dpin96::Page_IC_0;
        addr    = A_IC_VP_MAP_RAM1;
        pData   = (UINT32 *)m_pVPMRamSys[1];
        writeDPIN96Reg(pageNum, addr,  *pData);

        pageNum = dpin96::Page_IC_0;
        addr    = A_IC_VP_MAP_RAM2;
        pData   = (UINT32 *)m_pVPMRamSys[2];
        writeDPIN96Reg(pageNum, addr,  *pData);

        pageNum = dpin96::Page_IC_0;
        addr    = A_IC_VP_MAP_RAM3;
        pData   = (UINT32 *)m_pVPMRamSys[3];
        writeDPIN96Reg(pageNum, addr,  *pData);


        // Omni 0, RAM 0
        pageNum = dpin96::Page_Omni_0;
        addr    = A_OM_VP_RAM0;
        pData   = (UINT32 *)m_pVPMRamSys[0];
        writeDPIN96Reg(pageNum, addr,  *pData);

        // Omni 0, RAM 1
        pageNum = dpin96::Page_Omni_0;
        addr    = A_OM_VP_RAM1;
        pData   = (UINT32 *)m_pVPMRamSys[1];
        writeDPIN96Reg(pageNum, addr,  *pData);

        // Omni 1, RAM 0
        pageNum = dpin96::Page_Omni_1;
        addr    = A_OM_VP_RAM0;
        pData   = (UINT32 *)m_pVPMRamSys[2];
        writeDPIN96Reg(pageNum, addr,  *pData);

        // Omni 1, RAM 1
        pageNum = dpin96::Page_Omni_1;
        addr    = A_OM_VP_RAM1;
        pData   = (UINT32 *)m_pVPMRamSys[3];
        writeDPIN96Reg(pageNum, addr,  *pData);


        //
        // IC VPM RAM firt ram, Sys All
        pageNum = dpin96::Page_IC_0;
        addr    = A_IC_VP_MAP_RAM + dpin96::IC_VPM_SYS_ALL * 4;
        pData   = (UINT32 *)m_pVPMRamSys[0];
        writeDPIN96Reg(pageNum, addr,  pData[dpin96::IC_VPM_SYS_ALL] );

        pageNum = dpin96::Page_IC_0;
        addr    = A_IC_VP_MAP_RAM1 + dpin96::IC_VPM_SYS_ALL * 4;
        pData   = (UINT32 *)m_pVPMRamSys[1];
        writeDPIN96Reg(pageNum, addr,  pData[dpin96::IC_VPM_SYS_ALL]);

        pageNum = dpin96::Page_IC_0;
        addr    = A_IC_VP_MAP_RAM2 + dpin96::IC_VPM_SYS_ALL * 4;
        pData   = (UINT32 *)m_pVPMRamSys[2];
        writeDPIN96Reg(pageNum, addr,  pData[dpin96::IC_VPM_SYS_ALL]);

        pageNum = dpin96::Page_IC_0;
        addr    = A_IC_VP_MAP_RAM3 + dpin96::IC_VPM_SYS_ALL * 4;
        pData   = (UINT32 *)m_pVPMRamSys[3];
        writeDPIN96Reg(pageNum, addr,  pData[dpin96::IC_VPM_SYS_ALL]);


        // Omni 0, RAM 0, sys all
        pageNum = dpin96::Page_Omni_0;
        addr    = A_OM_VP_RAM0 + dpin96::IC_VPM_SYS_ALL * 4;
        pData   = (UINT32 *)m_pVPMRamSys[0];
        writeDPIN96Reg(pageNum, addr,  pData[dpin96::IC_VPM_SYS_ALL]);

        // Omni 0, RAM 1
        pageNum = dpin96::Page_Omni_0;
        addr    = A_OM_VP_RAM1 + dpin96::IC_VPM_SYS_ALL * 4;
        pData   = (UINT32 *)m_pVPMRamSys[1];
        writeDPIN96Reg(pageNum, addr,  pData[dpin96::IC_VPM_SYS_ALL]);

        // Omni 1, RAM 0
        pageNum = dpin96::Page_Omni_1;
        addr    = A_OM_VP_RAM0 + dpin96::IC_VPM_SYS_ALL * 4;
        pData   = (UINT32 *)m_pVPMRamSys[2];
        writeDPIN96Reg(pageNum, addr,  pData[dpin96::IC_VPM_SYS_ALL]);

        // Omni 1, RAM 1
        pageNum = dpin96::Page_Omni_1;
        addr    = A_OM_VP_RAM1 + dpin96::IC_VPM_SYS_ALL * 4;
        pData   = (UINT32 *)m_pVPMRamSys[3];
        writeDPIN96Reg(pageNum, addr,  pData[dpin96::IC_VPM_SYS_ALL]);

        //
        // IC VPM RAM firt ram, sys all with util all
        pageNum = dpin96::Page_IC_0;
        addr    = A_IC_VP_MAP_RAM + dpin96::IC_VPM_SYS_ALL_WITH_UTIL * 4;
        pData   = (UINT32 *)m_pVPMRamSys[0];
        writeDPIN96Reg(pageNum, addr,  pData[dpin96::IC_VPM_SYS_ALL] );

        pageNum = dpin96::Page_IC_0;
        addr    = A_IC_VP_MAP_RAM1 + dpin96::IC_VPM_SYS_ALL_WITH_UTIL * 4;
        pData   = (UINT32 *)m_pVPMRamSys[1];
        writeDPIN96Reg(pageNum, addr,  pData[dpin96::IC_VPM_SYS_ALL]);

        pageNum = dpin96::Page_IC_0;
        addr    = A_IC_VP_MAP_RAM2 + dpin96::IC_VPM_SYS_ALL_WITH_UTIL * 4;
        pData   = (UINT32 *)m_pVPMRamSys[2];
        writeDPIN96Reg(pageNum, addr,  pData[dpin96::IC_VPM_SYS_ALL]);

        pageNum = dpin96::Page_IC_0;
        addr    = A_IC_VP_MAP_RAM3 + dpin96::IC_VPM_SYS_ALL_WITH_UTIL * 4;
        pData   = (UINT32 *)m_pVPMRamSys[3];
        writeDPIN96Reg(pageNum, addr,  pData[dpin96::IC_VPM_SYS_ALL_WITH_UTIL]);


        // Omni 0, RAM 0, sys all with util all
        pageNum = dpin96::Page_Omni_0;
        addr    = A_OM_VP_RAM0 + dpin96::IC_VPM_SYS_ALL_WITH_UTIL * 4;
        pData   = (UINT32 *)m_pVPMRamSys[0];
        writeDPIN96Reg(pageNum, addr,  pData[dpin96::IC_VPM_SYS_ALL_WITH_UTIL]);

        // Omni 0, RAM 1 sys all with util all
        pageNum = dpin96::Page_Omni_0;
        addr    = A_OM_VP_RAM1 + dpin96::IC_VPM_SYS_ALL_WITH_UTIL * 4;
        pData   = (UINT32 *)m_pVPMRamSys[1];
        writeDPIN96Reg(pageNum, addr,  pData[dpin96::IC_VPM_SYS_ALL_WITH_UTIL]);

        // Omni 1, RAM 0, sys all with util all
        pageNum = dpin96::Page_Omni_1;
        addr    = A_OM_VP_RAM0 + dpin96::IC_VPM_SYS_ALL_WITH_UTIL * 4;
        pData   = (UINT32 *)m_pVPMRamSys[2];
        writeDPIN96Reg(pageNum, addr,  pData[dpin96::IC_VPM_SYS_ALL_WITH_UTIL]);

        // Omni 1, RAM 1 sys all with util all
        pageNum = dpin96::Page_Omni_1;
        addr    = A_OM_VP_RAM1 + dpin96::IC_VPM_SYS_ALL_WITH_UTIL * 4;
        pData   = (UINT32 *)m_pVPMRamSys[3];
        writeDPIN96Reg(pageNum, addr,  pData[dpin96::IC_VPM_SYS_ALL_WITH_UTIL]);


        // System NULL

        //
        // IC VPM RAM firt ram, System NULL
        pageNum = dpin96::Page_IC_0;
        addr    = A_IC_VP_MAP_RAM + dpin96::IC_VPM_SYS_NULL * 4;
        pData   = (UINT32 *)m_pVPMRamSys[0];
        writeDPIN96Reg(pageNum, addr,  pData[dpin96::IC_VPM_SYS_NULL] );

        pageNum = dpin96::Page_IC_0;
        addr    = A_IC_VP_MAP_RAM1 + dpin96::IC_VPM_SYS_NULL * 4;
        pData   = (UINT32 *)m_pVPMRamSys[1];
        writeDPIN96Reg(pageNum, addr,  pData[dpin96::IC_VPM_SYS_NULL]);

        pageNum = dpin96::Page_IC_0;
        addr    = A_IC_VP_MAP_RAM2 + dpin96::IC_VPM_SYS_NULL * 4;
        pData   = (UINT32 *)m_pVPMRamSys[2];
        writeDPIN96Reg(pageNum, addr,  pData[dpin96::IC_VPM_SYS_NULL]);

        pageNum = dpin96::Page_IC_0;
        addr    = A_IC_VP_MAP_RAM3 + dpin96::IC_VPM_SYS_NULL * 4;
        pData   = (UINT32 *)m_pVPMRamSys[3];
        writeDPIN96Reg(pageNum, addr,  pData[dpin96::IC_VPM_SYS_NULL]);


        // Omni 0, RAM 0, System NULL
        pageNum = dpin96::Page_Omni_0;
        addr    = A_OM_VP_RAM0 + dpin96::IC_VPM_SYS_NULL * 4;
        pData   = (UINT32 *)m_pVPMRamSys[0];
        writeDPIN96Reg(pageNum, addr,  pData[dpin96::IC_VPM_SYS_NULL]);

        // Omni 0, RAM 1  System NULL
        pageNum = dpin96::Page_Omni_0;
        addr    = A_OM_VP_RAM1 + dpin96::IC_VPM_SYS_NULL * 4;
        pData   = (UINT32 *)m_pVPMRamSys[1];
        writeDPIN96Reg(pageNum, addr,  pData[dpin96::IC_VPM_SYS_NULL]);

        // Omni 1, RAM 0, System NULL
        pageNum = dpin96::Page_Omni_1;
        addr    = A_OM_VP_RAM0 + dpin96::IC_VPM_SYS_NULL * 4;
        pData   = (UINT32 *)m_pVPMRamSys[2];
        writeDPIN96Reg(pageNum, addr,  pData[dpin96::IC_VPM_SYS_NULL]);

        // Omni 1, RAM 1 System NULL
        pageNum = dpin96::Page_Omni_1;
        addr    = A_OM_VP_RAM1 + dpin96::IC_VPM_SYS_NULL * 4;
        pData   = (UINT32 *)m_pVPMRamSys[3];
        writeDPIN96Reg(pageNum, addr,  pData[dpin96::IC_VPM_SYS_NULL]);
#endif
    } else {
    
        for (i= 0; i < MAX_IC_VPM_RAM_NUM; i++ ) {

            pData = (UINT32 *) m_pVPMRamSys[i];

            switch( i ){
                case 0:
                    hi_addr = A_IC_VP_MAP_RAM;
                    break;
                case 1:
                    hi_addr = A_IC_VP_MAP_RAM1;
                    break;
                case 2:
                    hi_addr = A_IC_VP_MAP_RAM2;
                    break;
                case 3:
                    hi_addr = A_IC_VP_MAP_RAM3;
                    break;
                default:
                    return false;
            }

            /*
            for( indexNum =0; indexNum < m_uiUserVPMStart ; indexNum++ ){
                addr = hi_addr | indexNum * 4;
                fstatus = fstatus || (!writeDPIN96Reg( pageNum, addr, *pData));
                pData++;

            }
            if( fstatus == true ){
                return false;
            }
            */

            pageNum = dpin96::Page_IC_0;
            for( unsigned int sect=0; sect < (4096/MAX_BI_BUFF ); sect++ ){
        
                fstatus  = fstatus || (!waitCleanBIBuffer());
                indexNum = sect  * MAX_BI_BUFF; 
                addr = hi_addr | indexNum * 4; 
                fstatus = fstatus || (!burstWrite(pageNum, addr, MAX_BI_BUFF, pData));
                if( fstatus == true ){
                    return false;
                }
                pData = pData + MAX_BI_BUFF;
                CSCUtilImpl::DMD_wait(0.00001);
            }
        }


        // load to omni chip
        for (i= 0; i < MAX_IC_VPM_RAM_NUM; i++ ) {

            pData = (UINT32 *) m_pVPMRamSys[i];

            switch( i ){
                case 0:
                    hi_addr = A_OM_VP_RAM0;
                    pageNum = dpin96::Page_Omni_0;
                    break;
                case 1:
                    hi_addr = A_OM_VP_RAM1;
                    pageNum = dpin96::Page_Omni_0;
                    break;
                case 2:
                    hi_addr = A_OM_VP_RAM0;
                    pageNum = dpin96::Page_Omni_1;
                    break;
                case 3:
                    hi_addr = A_OM_VP_RAM1;
                    pageNum = dpin96::Page_Omni_1;
                    break;
                default:
                    return false;
            }


            for( unsigned int sect=0; sect < (4096/MAX_BI_BUFF ); sect++ ){
        
                waitCleanBIBuffer();
                indexNum = sect  * MAX_BI_BUFF; 
                addr = hi_addr | indexNum * 4; 
                fstatus = fstatus || (!burstWrite(pageNum, addr, MAX_BI_BUFF, pData));
                if( fstatus == true ){
                    return false;
                }
                pData = pData + MAX_BI_BUFF;
                CSCUtilImpl::DMD_wait(0.00001);
            }
        }
    } 




    return true;
}



//##ModelId=4064B27700A3
bool CSCDPIN96VPM::siteMap_Assign( char *arrSiteMap, UINT32 uiSiteMapWidth, UINT32 uiTotalSiteMapDepth )
{
  bool     fstatus        = false;   
  UINT32   pageNum        = dpin96::Page_IC_0;
  UINT32   addr           = A_IC_SITE_ID;
  
#ifdef VPM_DEBUG_MODE
  fstream fOut;
  char tempBuff[64];
  sprintf(tempBuff,"DPIN96SiteMapStream_s%d.txt", (int)getSlot());
  fOut.open(tempBuff, ios::out ); 
  fOut << showbase << hex << endl;
  fOut << "Map width = " << uiSiteMapWidth << endl;
  fOut << "Map depth = " << uiTotalSiteMapDepth << endl;
#endif    
 
  disableMultiSite();     
  UINT32 *pData = (UINT32*) arrSiteMap;
  
  for( unsigned int i=0; i < uiTotalSiteMapDepth; i++ ) {
    *pData  = *pData & M_IC_SITE_ID;
    fstatus = fstatus || (!writeDPIN96Reg( pageNum, addr, *pData));    
    addr   += 4;
#ifdef VPM_DEBUG_MODE
    fOut << showbase << hex;
    fOut << "page= " << pageNum << "\taddr= " << addr << "\tData= " <<*pData << endl;
#endif
    pData++;
  }
  
  if( fstatus == true ) {
    cerr << "Error load siteMap " << endl;
    return false;
  }
  
#ifdef VPM_DEBUG_MODE
  fOut.close();
#endif
  enableMultiSite();
  return true;
}

bool CSCDPIN96VPM::jobSigMap_Assign(char *arrJobSigMap, UINT32 uiWidth,
				    UINT32 uiDepth )
{
  
  bool     fstatus        = false;   
  UINT32   pageNum        = dpin96::Page_IC_0;
  UINT32   addr           = 0x0;
  UINT32   uiSigMapDepth  = uiDepth / dpin96::MAX_IC_VPM_RAM_NUM;
  
  UINT32 *pData = (UINT32*) arrJobSigMap;
  // uiSigMapDepth is the depth of 4 VPM depth
  // it has to be the multiple of 4
  if( uiSigMapDepth > dpin96::IC_VPM_SYS_JOB_DEF_NUM ){
      return false;
  }
  
  UINT32 i       = 0;
  UINT32 hi_addr = 0;
  UINT32 indexNum= 0;
 
  disableMultiSite();
 
#define UOD_DEFINE
#ifdef UOD_DEFINE
    pageNum = dpin96::Page_IC_0;
    for( indexNum = 0; indexNum < dpin96::IC_VPM_SYS_JOB_DEF_NUM;
         indexNum++ ){
        for( i= 0; i < MAX_IC_VPM_RAM_NUM; i++ ) {
            switch( i ){
            case 0:
                hi_addr = A_IC_VP_MAP_RAM;
                break;
            case 1:
                hi_addr = A_IC_VP_MAP_RAM1;
                break;
            case 2:
                hi_addr = A_IC_VP_MAP_RAM2;
                break;
            case 3:
                hi_addr = A_IC_VP_MAP_RAM3;
                break;
            default:
                return false;
            }

            hi_addr += dpin96::IC_VPM_SYS_JOB_DEF_Start << 2;

            addr = hi_addr + (indexNum << 2);
            fstatus = fstatus || (!writeDPIN96Reg( pageNum, addr, *pData));
            #ifdef VPM_DEBUG_MODE
            if( debugFlag == true ){
                fOut << hex;
                fOut << "page= " << pageNum << "\taddr= " << addr << "\tData=" << *pData << endl;
            }
            #endif
            pData++;
        }   // for i
    }


    #ifdef VPM_DEBUG_MODE
        fOut << "Load VPM to Omni chip " << endl;
    #endif
    pData = (UINT32*) arrJobSigMap;
    for( indexNum = 0; indexNum < dpin96::IC_VPM_SYS_JOB_DEF_NUM;
         indexNum++ ){

        for (i= 0; i < MAX_IC_VPM_RAM_NUM; i++ ) {
            switch( i ){
            case 0:
                 hi_addr = A_OM_VP_RAM0;
                 pageNum = dpin96::Page_Omni_0;
                 break;
            case 1:
                 hi_addr = A_OM_VP_RAM1;
                 pageNum = dpin96::Page_Omni_0;
                 break;
            case 2:
                 hi_addr = A_OM_VP_RAM0;
                 pageNum = dpin96::Page_Omni_1;
                 break;
            case 3:
                 hi_addr = A_OM_VP_RAM1;
                 pageNum = dpin96::Page_Omni_1;
                 break;
            default:
                 return false;
            }
            hi_addr += dpin96::IC_VPM_SYS_JOB_DEF_Start << 2;

            addr = hi_addr + (indexNum << 2);
            fstatus = fstatus || (!writeDPIN96Reg( pageNum, addr, *pData));
            #ifdef VPM_DEBUG_MODE
            if( debugFlag == true ){

                fOut << "page= " << setw(4) <<  pageNum;
                fOut << "\taddr= " << setw(10) << addr;
                fOut << "\tData= " << setw(10) << *pData  << endl;
            }
            #endif
            pData++;
        }
    }


#endif  //UOD_DEFINE


#ifdef OLD_DIAMOND

  // load sigmap to IC
  for (i= 0; i < MAX_IC_VPM_RAM_NUM; i++ ) {
    
    switch( i ){
    case 0:
      hi_addr = A_IC_VP_MAP_RAM;
      break;
    case 1:
      hi_addr = A_IC_VP_MAP_RAM1;
      break;
    case 2:
      hi_addr = A_IC_VP_MAP_RAM2;
      break;
    case 3:
      hi_addr = A_IC_VP_MAP_RAM3;
      break;
    default:
      return false;
    }
    hi_addr += dpin96::IC_VPM_SYS_JOB_DEF_Start * 4;
    
    for( indexNum = 0; indexNum < dpin96::IC_VPM_SYS_JOB_DEF_NUM; 
	 indexNum++ ){
      
      addr = hi_addr + (indexNum * 4);
      pageNum = dpin96::Page_IC_0;
      fstatus = fstatus || (!writeDPIN96Reg( pageNum, addr, *pData));
      pData++;
      
    }
  }
    
  pData = (UINT32*) arrJobSigMap;
  for (i= 0; i < MAX_IC_VPM_RAM_NUM; i++ ) {
    
    switch( i ){
    case 0:
      hi_addr = A_OM_VP_RAM0;
      pageNum = dpin96::Page_Omni_0;
      break;
    case 1:
      hi_addr = A_OM_VP_RAM1;
      pageNum = dpin96::Page_Omni_0;
      break;
    case 2:
      hi_addr = A_OM_VP_RAM0;
      pageNum = dpin96::Page_Omni_1;
      break;
    case 3:
      hi_addr = A_OM_VP_RAM1;
      pageNum = dpin96::Page_Omni_1;
      break;
    default:
      return false;
    }
    hi_addr += dpin96::IC_VPM_SYS_JOB_DEF_Start * 4;
    for( indexNum = 0; indexNum < dpin96::IC_VPM_SYS_JOB_DEF_NUM; 
	 indexNum++ ){
      
      addr = hi_addr + (indexNum * 4);
      fstatus = fstatus || (!writeDPIN96Reg( pageNum, addr, *pData));
      pData++;
      
    }
  }
#endif
  if( fstatus == true ){
    return false;
  }

  enableMultiSite();
  return true;
}



//##ModelId=407C995400E3
bool CSCDPIN96VPM::writeVPMChanReg( csc::UINT32 chnRegValue )
{

    bool fstatus = false;
    // write chn_reg in Instrument Controller

    UINT32 pageSelect =  dpin96::Page_IC_0 ;
    UINT32 addr       =  A_BI_PAGE;
    UINT32 data       =  dpin96::Page_IC_0 & M_BI_PAGE;

    // force page address to update
    fstatus = fstatus || (!writeDPIN96Reg( pageSelect, addr, data));

    pageSelect =  dpin96::Page_IC_0 ;
    addr       =  A_IC_CH_REG ; 
    data       =  chnRegValue;
    fstatus = fstatus || (!writeDPIN96Reg( pageSelect,addr ,data ));
    if( fstatus == true ){
        return false;
    }
    return true;

}


//##ModelId=40A8E8EA0170
UINT32 CSCDPIN96VPM::getBIInstBuffDepth()
{
    UINT32 data;
    UINT32 addr= A_BI_FF_DPTH;
    UINT32 page= dpin96::Page_IC_0;

    readDPIN96Reg( page, addr, data );
    data = data & M_BI_FF_DPTH;
    return data;
}

//##ModelId=40A8E8EA0171
bool CSCDPIN96VPM::waitCleanBIBuffer()
{
//UINT32 data;
      //UINT32 addr= A_BI_FF_DPTH;
      //UINT32 page= dpin96::Page_IC_0;
    UINT32 biBufferDepth = 0x0;
    UINT32 timeOut = 0x0;

    CSCUtilImpl::DMD_wait(0.00001);
    biBufferDepth = getBIInstBuffDepth();

    if( biBufferDepth > 0 ){
        //cout << "BI_bufferDepth = " << biBufferDepth << endl;
        for( timeOut =0; timeOut < 100; timeOut++ ){
            CSCUtilImpl::DMD_wait(0.00001);
            biBufferDepth = getBIInstBuffDepth();
            if( biBufferDepth == 0 ){
             break;
            }
        }
        if (timeOut >= 100) {
            return false; 
        }
    }
    return true;
}

bool CSCDPIN96VPM::enableMultiSite()
{
  //hcai since DMD_MULTISITE_ENV_VAR == "DMD_DPIN96_MULTISITELESS"
  //if this variable is set, then DO NOT enable multisite
  //if this variable is not set then DO enable multisite
  //if (getenv(dpin96::DMD_MULTISITE_ENV_VAR.c_str()) != 0){

  //cko 12/6/05 env variable checking move to DPIN96CardImp
  //            so there is a single place checking env variable
  //if (getenv(dpin96::DMD_MULTISITE_ENV_VAR.c_str()) == 0){
    UINT32 pageNum =  dpin96::Page_IC_0;;
    UINT32 addr    =  A_IC_VPM_XFER_DEST0;
    UINT32 data    =  A_OM_VP_RAM0 | (8191 *4);
    bool   fstatus =  false;
    
    fstatus = fstatus || (!writeDPIN96Reg( pageNum, addr, data ));
    
    addr = A_IC_VPM_XFER_DEST1;
    data = A_OM_VP_RAM1 | (8191 * 4 );
    fstatus = fstatus || (!writeDPIN96Reg( pageNum, addr, data));
    
    // enable transfer
    addr = A_IC_VPM_XFER_CONTROL;
    data = 1;
    fstatus = fstatus || (!writeDPIN96Reg( pageNum, addr, data ));
    
    return (!fstatus);
    //}
}

bool CSCDPIN96VPM::disableMultiSite()
{
  UINT32 pageNum =  dpin96::Page_IC_0; ;
  UINT32 addr    =  A_IC_VPM_XFER_CONTROL;
  UINT32 data    =  0;
  return( writeDPIN96Reg( pageNum, addr, data ));
  
}

