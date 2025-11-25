#include <iostream>                                            

#include <fstream>

#include "dmd_addr.h"
#include "CInstrumentInfo.h"
#include "CException.h"
#include "CSCGenericException.h"

#include "CDPIN96RegDef.h"
#include "DPIN96CardImp.h"
#include "DPIN96VPM.h"
#include "CInstrumentManager.h"

#include "CSCMessageDriverInterface.h"

#include "UT_ServicesUtil.h"

#include "testerbus/instrument/InstrumentInfo.h"
#include "testerbus/hwaccess/RegisterBus.h"
#include "DPIN96_BI.h"
#include "testerbus/hwaccess/HWContext.h"       // HWContext
#include "instrument_generic/generic/Instrument.h"       // LTXC::Core::Resource::Instrument
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/ThreadInfo.h"       // for Core::ThreadInfo
                          
#ifdef DIAMOND_LINUX
	#include <unistd.h>
	#include <sys/types.h>
	#include <sys/stat.h>
    #include <errno.h>
#endif

#include "cosmlib/time/MicroSecDelay.h"

using namespace std;
using namespace LTXC;
using LTXC::Cosmos::MicroSecDelay;

//<unitTestName>UT_DPIN96BrdInit</unitTestName>
//<unitTestFiles>
//DPIN96CardImp.h
//DPIN96CardImp.cpp
//DPIN96VPM.h
//DPIN96VPM.cpp
//</unitTestFiles>

//bool isOnline();
bool pateInitCheck( std::iostream& fOut , int mod, int slot, int brdOffset, Core::InstrumentInfo const * instInfo, Core::RegisterBus & dmdBus ) 
        throw (domain_error);

bool readPateReg(csc::UINT32 pateAddr, csc::UINT32 &pateData, Core::RegisterBus & dmdBus);
bool dummyRead(Core::RegisterBus & dmdBus);
bool isPeBusy( Core::RegisterBus & dmdBus ) throw (domain_error);
bool setChnReg( Core::RegisterBus & dmdBus, csc::UINT32 indexNum );


bool checkPateOffsetValue(std::iostream& fOut, int mod, int slot, int brdOffset, Core::InstrumentInfo const * instInfo, Core::RegisterBus & dmdBus );
bool checkPateGainValue(std::iostream& fOut, int mod, int slot, int brdOffset, Core::InstrumentInfo const * instInfo, Core::RegisterBus & dmdBus );
bool checkPateZeroVolt(std::iostream& fOut, int mod, int slot, int bordOffset, Core::InstrumentInfo const * instInfo, Core::RegisterBus & dmdBus );






int main()
{

    cout << "UT_DPIN96BRDINIT " << endl;
    int result = 0;


    CSCMessageDriverInterface *pMsgDrvIf = CSCMessageDriverInterface::getInstance();
    vector<CSCTHConfigMap::SlotConfigMap> slotConfigMapVec;

    pMsgDrvIf->getTestHeadConfig( slotConfigMapVec );

    try {
        int mod    = 0;
        int slot   = 6;
        int brdOffset = 0;
        char filNameBuff[64];
        fstream fOut;
 
        sprintf( filNameBuff, "D96BrdInitOut_m%d_s%d.txt", mod, slot);
             
        fOut.open( filNameBuff, fstream::out);

        #ifdef DIAMOND_LINUX
        chmod( filNameBuff ,S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH ); 
        #endif
        Core::InstrumentInfo const * instInfo(pMsgDrvIf->getInstInfoObj( mod, slot));
        CSCDPIN96CardImp *p96CardImp= new CSCDPIN96CardImp(instInfo,  mod,  slot,"");
        if( p96CardImp->init( brdOffset ) == false ){
            result = 1;
        }

        fOut.close();

        if( p96CardImp ){
            delete p96CardImp;
            p96CardImp = 0;
        }
    } catch (CSCErrorException &e ) {
        result = 10;

    } catch (std::domain_error &ex){
    
        //    output error description
        std::cerr << ex.what() << endl;
        result = 10;
    }


    if( result == 0 ) {
        cout << "test is PASS " << endl;
    } else {
        cout << "test is FAIL " << endl;
    }

    return result;
}



bool pateInitCheck( std::iostream& fOut , int mod, int slot, int brdOffset, Core::InstrumentInfo const * instInfo, Core::RegisterBus & dmdBus )
    throw (domain_error)
{
        
    bool fstatus = false;
    //int  offset  = 0;
    //csc::UINT32 data = 0x0;
    fstream fPateOut;
    char tempBuff[128];

    sprintf(tempBuff, "D96PateInit_mod%d_slot%d.txt",mod, slot );
    fPateOut.open( tempBuff, ios::out );

    fstatus = fstatus || (!checkPateOffsetValue( fPateOut, mod, slot, brdOffset, instInfo, dmdBus ));
    fstatus = fstatus || (!checkPateGainValue(   fPateOut, mod, slot, brdOffset, instInfo, dmdBus ));
    fstatus = fstatus || (!checkPateZeroVolt(    fPateOut, mod, slot, brdOffset, instInfo, dmdBus ));

    fPateOut.close();

    if( (UT_ServicesUtil::isOnline()) || (UT_ServicesUtil::isSimulation()) ){
        // file comparison

    }
    return true;
}

bool readPateReg(csc::UINT32 pateAddr, csc::UINT32 &pateData, Core::RegisterBus & dmdBus)
{
    // change each caller to use XDB register *.h file as they call the readDPIN96Reg directly
    // pageSel is not need with the new *.h file
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( dmdBus );
    reg.write(BI_PAGE, dpin96::Page_IC_0);
    pateData = reg.read(pateAddr | dpin96::PATE_BaseAddress);
    return true;
}


bool dummyRead(Core::RegisterBus & dmdBus)
{
    // change each caller to use XDB register *.h file as they call the readDPIN96Reg directly
    // pageSel is not need with the new *.h file
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( dmdBus );
    reg.write(BI_PAGE, 0x4);
    reg.read(0x00); // dpin96::IC_SRDS_BSY;
    return true;
}


bool isPeBusy( Core::RegisterBus & dmdBus ) throw (domain_error)
{

    const csc::UINT32 max_time_out   = 0x1000;

    const csc::UINT32 pateBusyAddr   = A_IC_SRDS_BSY;
    const csc::UINT32 PateBusy       = 0x2;

    csc::UINT32 timeOut              = 0x0;
    csc::UINT32 pateTransactionBusy  = 0x0;


    // required for DSim
    if( dummyRead(dmdBus) == false ){
        cout << "dummyRead error " << endl;
        return false;
    }

    if( readPateReg(pateBusyAddr, pateTransactionBusy , dmdBus) == false ){
        cout << "readPateReg error " << endl;
        throw domain_error("PateBusy error");
    }

    pateTransactionBusy = pateTransactionBusy & PateBusy; 
    while( timeOut < max_time_out ){
        if( !pateTransactionBusy )
            break;

        if( readPateReg(pateBusyAddr, pateTransactionBusy , dmdBus) == false ){
           cout << "readPateReg error " << endl;
           throw domain_error("PateBusy error");
       }
        pateTransactionBusy = pateTransactionBusy & PateBusy; 


        timeOut++;
        MicroSecDelay::wait(1);
    }

    if( timeOut == max_time_out ) {
        throw domain_error("PateBusy Time Out ");
    }

    return true;
}



bool checkPateOffsetValue(std::iostream& fOut, int mod, int slot, int brdOffset, Core::InstrumentInfo const * instInfo, Core::RegisterBus & dmdBus )
{
    csc::UINT32 indexPate = 0;
    csc::UINT32 indexNum  = 0;
    csc::UINT32 data      = 0;
    csc::UINT32 addr      = 0;
    bool fstatus          = false;

    const csc::UINT32 userVPMStart =  dpin96::IC_VPM_User_StartGrp;
    CSCDPIN96VPM  vpm(instInfo,mod, slot, brdOffset, userVPMStart);

    fOut << showbase << hex ;
    fOut << "Offset" << endl;

    indexNum = vpm.getIO_DiagMapOffset();

    for( indexPate=0, indexNum = vpm.getIO_DiagMapOffset(); 
         indexPate < dpin96::IC_VPM_IO_CHAN_NUM; 
         indexPate++, indexNum++    ){
    

        fstatus = fstatus || (!setChnReg( dmdBus, indexNum ));
#if 1
        // read channel Reg
        csc::UINT32 ch_reg =0;
        vpm.readDPIN96Reg(dpin96::Page_IC_0, A_IC_CH_REG, ch_reg  );
        fOut<< "IC_CH_REG=\t" << showbase << hex << ch_reg << endl;

        ch_reg = ch_reg * 4;
        addr = A_IC_VP_MAP_RAM | ch_reg;
        vpm.readDPIN96Reg( dpin96::Page_IC_0, addr, data );
        fOut << "VPM_RAM0 addr= " << addr << "\tdata= " << data << endl;

        addr = A_IC_VP_MAP_RAM1 | ch_reg;
        vpm.readDPIN96Reg( dpin96::Page_IC_0, addr, data );
        fOut << "VPM_RAM1 addr= " << addr << "\tdata= " << data << endl;

        addr = A_IC_VP_MAP_RAM2 | ch_reg;
        vpm.readDPIN96Reg( dpin96::Page_IC_0, addr, data );
        fOut << "VPM_RAM2 addr= " << addr << "\tdata= " << data << endl;
        
        addr = A_IC_VP_MAP_RAM3 | ch_reg;
        vpm.readDPIN96Reg( dpin96::Page_IC_0, addr, data );
        fOut << "VPM_RAM3 addr= " << addr << "\tdata= " << data << endl;
#endif
        fstatus = fstatus || (!readPateReg( pate::OffsetDVH_0 , data, dmdBus ));   
        fOut << "channel= " << indexPate <<"\tOffsetDVH_0=      \t" << data << endl;
        fstatus = fstatus || (!readPateReg( pate::OffsetDVL_0 , data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tOffsetDVH_0=      \t" << data << endl;
        fstatus = fstatus || (!readPateReg( pate::OffsetVTT_0, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tOffsetVTT_0=      \t" << data << endl;
        fstatus = fstatus || (!readPateReg( pate::OffsetCVA_0, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tOffsetCVA_0=      \t" << data << endl;
        fstatus = fstatus || (!readPateReg( pate::OffsetCVB_0, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tOffsetCVB_0=      \t" << data << endl;
        fstatus = fstatus || (!readPateReg( pate::OffsetCVA_PPMU_0, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tOffsetCVA_PPMU_0= \t" << data << endl;
        fstatus = fstatus || (!readPateReg( pate::OffsetCVB_PPMU_0, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tOffsetCVB_PPMU_0= \t" << data << endl;
        fstatus = fstatus || (!readPateReg( pate::OffsetV_FV_0, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tOffsetV_FV_0=     \t" << data << endl;
        fstatus = fstatus || (!readPateReg( pate::OffsetV_FI_0, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tOffsetV_FI_0=     \t" << data << endl;
        fstatus = fstatus || (!readPateReg( pate::OffsetV_CL_Hi_0, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tOffsetV_CL_Hi_0=  \t" << data << endl;
        fstatus = fstatus || (!readPateReg( pate::OffsetV_CL_Lo_0, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tOffsetV_CL_Lo_0=  \t" << data << endl;

        if( fstatus == true ){
            return false;
        }
    }

    return true;
}
                                             
bool checkPateGainValue(std::iostream& fOut, int mod, int slot, int brdOffset, Core::InstrumentInfo const * instInfo, Core::RegisterBus & dmdBus )
{

    csc::UINT32 indexPate = 0;
    csc::UINT32 indexNum  = 0;
    csc::UINT32 data      = 0;
    bool        fstatus   = false;

    const csc::UINT32 userVPMStart =  dpin96::IC_VPM_User_StartGrp;
    CSCDPIN96VPM  vpm(instInfo,mod, slot, brdOffset, userVPMStart);

    fOut << endl;
    fOut << showbase << hex;
    fOut << "Gain" << endl;
    indexNum = vpm.getIO_DiagMapOffset();
    

    for( indexPate=0, indexNum = vpm.getIO_DiagMapOffset(); 
         indexPate < dpin96::IC_VPM_IO_CHAN_NUM; 
         indexPate++, indexNum++    ){
    
        fstatus = fstatus || (!setChnReg( dmdBus, indexNum ));
  #if 1
        // read channel Reg
        csc::UINT32 addr   =0;
        csc::UINT32 ch_reg =0;
        vpm.readDPIN96Reg(dpin96::Page_IC_0, A_IC_CH_REG, ch_reg  );
        fOut<< "IC_CH_REG=\t" << showbase << hex << ch_reg << endl;

        ch_reg = ch_reg * 4;
        addr = A_IC_VP_MAP_RAM | ch_reg;
        vpm.readDPIN96Reg( dpin96::Page_IC_0, addr, data );
        fOut << "VPM_RAM0 addr= " << addr << "\tdata= " << data << endl;

        addr = A_IC_VP_MAP_RAM1 | ch_reg;
        vpm.readDPIN96Reg( dpin96::Page_IC_0, addr, data );
        fOut << "VPM_RAM1 addr= " << addr << "\tdata= " << data << endl;

        addr = A_IC_VP_MAP_RAM2 | ch_reg;
        vpm.readDPIN96Reg( dpin96::Page_IC_0, addr, data );
        fOut << "VPM_RAM2 addr= " << addr << "\tdata= " << data << endl;
        
        addr = A_IC_VP_MAP_RAM3 | ch_reg;
        vpm.readDPIN96Reg( dpin96::Page_IC_0, addr, data );
        fOut << "VPM_RAM3 addr= " << addr << "\tdata= " << data << endl;
#endif

        fstatus = fstatus || (!readPateReg( pate::GainDVH_0, data, dmdBus ));   
        fOut  << "channel= " << indexPate <<"\tGainDVH_0=      \t" << data << endl;
        fstatus = fstatus || (!readPateReg( pate::GainDVL_0, data, dmdBus ));  
        fOut <<  "channel= " << indexPate <<"\tGainDVL_0=      \t" << data << endl;
        fstatus = fstatus || (!readPateReg( pate::GainVTT_0, data, dmdBus ));  
        fOut <<  "channel= " << indexPate <<"\tGainVTT_0=      \t" << data << endl;
        fstatus = fstatus || (!readPateReg( pate::GainCVA_0, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tGainCVA_0=       \t" << data << endl;
        fstatus = fstatus || (!readPateReg( pate::GainCVB_0, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tLevelCVB_0=      \t" << data << endl;
        fstatus = fstatus || (!readPateReg( pate::GainCVA_PPMU_0, data, dmdBus )) ;
        fOut << "channel= " << indexPate <<"\tGainCVA_PPMU_0=  \t" << data << endl;
        fstatus = fstatus || (!readPateReg( pate::GainCVB_PPMU_0, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tGainCVB_PPMU_0=  \t" << data << endl;
        fstatus = fstatus || (!readPateReg( pate::GainV_FV_0, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tGainV_FV_0=      \t" << data << endl;
        fstatus = fstatus || (!readPateReg( pate::GainV_FI_0, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tLevelV_FI_0=     \t" << data << endl;
        fstatus = fstatus || (!readPateReg( pate::GainV_CL_Hi_0, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tGainV_CL_Hi_0=   \t" << data << endl;
        fstatus = fstatus || (!readPateReg( pate::GainV_CL_Lo_0, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tGainV_CL_Lo_0=   \t" << data << endl;


    }
    return true;
}


bool checkPateZeroVolt(std::iostream& fOut, int mod, int slot, int brdOffset, Core::InstrumentInfo const * instInfo, Core::RegisterBus & dmdBus )
{
    csc::UINT32 indexPate = 0;
    csc::UINT32 indexNum  = 0;
    csc::UINT32 data      = 0;
    bool        fstatus   = false;

    const csc::UINT32 userVPMStart =  dpin96::IC_VPM_User_StartGrp;
    CSCDPIN96VPM  vpm(instInfo,mod, slot, brdOffset, userVPMStart);

    fOut << endl;
    fOut << showbase << hex;
    fOut << "Level" << endl;
    indexNum = vpm.getIO_DiagMapOffset();
    

    for( indexPate=0, indexNum = vpm.getIO_DiagMapOffset(); 
         indexPate < dpin96::IC_VPM_IO_CHAN_NUM; 
         indexPate++, indexNum++    ){
    

  
#if 1
        // read channel Reg
        csc::UINT32 addr   =0;
        csc::UINT32 ch_reg =0;
        vpm.readDPIN96Reg(dpin96::Page_IC_0, A_IC_CH_REG, ch_reg  );
        fOut<< "IC_CH_REG=\t" << showbase << hex << ch_reg << endl;

        ch_reg = ch_reg * 4;
        addr = A_IC_VP_MAP_RAM | ch_reg;
        vpm.readDPIN96Reg( dpin96::Page_IC_0, addr, data );
        fOut << "VPM_RAM0 addr= " << addr << "\tdata= " << data << endl;

        addr = A_IC_VP_MAP_RAM1 | ch_reg;
        vpm.readDPIN96Reg( dpin96::Page_IC_0, addr, data );
        fOut << "VPM_RAM1 addr= " << addr << "\tdata= " << data << endl;

        addr = A_IC_VP_MAP_RAM2 | ch_reg;
        vpm.readDPIN96Reg( dpin96::Page_IC_0, addr, data );
        fOut << "VPM_RAM2 addr= " << addr << "\tdata= " << data << endl;
        
        addr = A_IC_VP_MAP_RAM3 | ch_reg;
        vpm.readDPIN96Reg( dpin96::Page_IC_0, addr, data );
        fOut << "VPM_RAM3 addr= " << addr << "\tdata= " << data << endl;
#endif

        fstatus = fstatus || (!setChnReg( dmdBus, indexNum ));

        fstatus = fstatus || (!readPateReg( pate::LevelDVH_0, data, dmdBus ));   
        fOut  << "channel= " << indexPate <<"\tVlt DVH_0=      \t" << data << endl;
        fstatus = fstatus || (!readPateReg( pate::LevelDVL_0, data, dmdBus ));  
        fOut <<  "channel= " << indexPate <<"\tVlt DVL_0=      \t" << data << endl;
        fstatus = fstatus || (!readPateReg( pate::LevelVTT_0, data, dmdBus ));  
        fOut <<  "channel= " << indexPate <<"\tVlt VTT_0=      \t" << data << endl;
        fstatus = fstatus || (!readPateReg( pate::LevelCVA_0, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tVlt CVA_0=       \t" << data << endl;
        fstatus = fstatus || (!readPateReg( pate::LevelCVB_0, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tVlt CVB_0=       \t" << data << endl;
        fstatus = fstatus || (!readPateReg( pate::LevelCVA_PPMU_0, data, dmdBus )) ;
        fOut << "channel= " << indexPate <<"\tVlt CVA_PPMU_0=  \t" << data << endl;
        fstatus = fstatus || (!readPateReg( pate::LevelCVB_PPMU_0, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tVlt CVB_PPMU_0=  \t" << data << endl;
        fstatus = fstatus || (!readPateReg( pate::LevelV_FV_0, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tVlt V_FV_0=      \t" << data << endl;
        fstatus = fstatus || (!readPateReg( pate::LevelV_FI_0, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tVlt V_FI_0=      \t" << data << endl;
        fstatus = fstatus || (!readPateReg( pate::LevelV_CL_Hi_0, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tVlt V_CL_Hi_0=   \t" << data << endl;
        fstatus = fstatus || (!readPateReg( pate::LevelV_CL_Lo_0, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tVlt V_CL_Lo_0=   \t" << data << endl;


    }
    return true;
}


bool setChnReg( Core::RegisterBus & dmdBus, csc::UINT32 indexNum )
{
    // change each caller to use XDB register *.h file as they call the writeDPIN96Reg directly
    // pageSel is not need with the new *.h file
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( dmdBus );
    reg.write(BI_PAGE, dpin96::Page_IC_0);
    reg.write(A_IC_CH_REG, indexNum);
    return true;
}

/*
        if( isOnline() ){

            int module, slot, n, brdOffset;
            char filNameBuff[64];
            char tempBuff[128];
            csc::teInstrumentType instType;
            csc::UINT32 data;
            fstream fOut;

            brdOffset =0;
            for( configIter= slotConfigMapVec.begin(); configIter != slotConfigMapVec.end();
                      ++configIter ){
                module  = configIter->get_m_module();
                slot    = configIter->get_m_slot();
                instType= configIter->get_m_instrumentType();
                n       = module * csc::KMAX_SLOT + slot;

                if( instType == csc::keInstrumentType_DPin96 ){
                
                    sprintf( filNameBuff, "D96BrdInitOut_m%d_s%d.txt", module, slot);
                    fOut.open( filNameBuff, fstream::out);

                    #ifdef DIAMOND_LINUX
                    chmod( filNameBuff ,S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH ); 
                    #endif

                    pateInitCheck( fOut, module, slot, brdOffset );     

                    fOut.close();
                    brdOffset++;
                }
            }
        } // isOnline()
*/
