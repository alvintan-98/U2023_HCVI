#include <iostream>                                            

#include <fstream>

#include "rt_common.h"
#include "dmd_addr.h"
#include "dmd_addr_impl.h"
#include "CInstrumentInfo.h"
#include "CException.h"
#include "CSCGenericException.h"
#include "OutputImpl.h"

#include "CDPIN96RegDef.h"
#include "DPIN96CardImp.h"
#include "DPIN96VPM.h"
#include "CInstrumentManager.h"

#include "CSCMessageDriverInterface.h"
#include "CSCTracer.h"

#include "UT_ServicesUtil.h"
#include "UT_DPIN96_FPGA_Version.h"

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
using namespace csc;
using namespace LTXC;
using LTXC::Cosmos::MicroSecDelay;

//<unitTestName>UT_DPIN96BrdInit</unitTestName>
//<unitTestFiles>
//DPIN96CardImp.h
//DPIN96CardImp.cpp
//DPIN96VPM.h
//DPIN96VPM.cpp
//</unitTestFiles>


bool pateInitCheck( iostream& fOut , int mod, int slot, int brdOffset, Core::InstrumentInfo const * instInfo, Core::RegisterBus & dmdBus) 
        throw (domain_error);

bool TG_Init_Check( iostream& fOut , int mod, int slot, int brdOffset, Core::RegisterBus & dmdBus ) 
        throw (domain_error);


bool TG_SF_PF_Check( iostream& fOut , int mod, int slot, int brdOffset, Core::RegisterBus & dmdBus);
bool OMNI_CAL_RAM_Check( iostream &fOut, int mod, int slot, int brdOffset, Core::RegisterBus & dmdBus);  
bool OMNI_Pipe_CAL_Check( iostream &fOut, int mod, int slot, int brdOffset, Core::RegisterBus & dmdBus);
bool OMNI_VRN_CAL_RAM_Check( iostream &fOut, int mod, int slot, int brdOffset, Core::RegisterBus & dmdBus);

bool PG_Init_Check( iostream& fOut , int mod, int slot, int brdOffset, Core::RegisterBus & dmdBus ) 
        throw (domain_error);

bool PG_Init_EMU_Check( iostream& fOut , int mod, int slot, int brdOffset, Core::RegisterBus & dmdBus );
bool PG_Init_Hist_Check( iostream& fOut , int mod, int slot, int brdOffset, Core::RegisterBus & dmdBus );

bool MC_Init_Check(iostream& fOut , int mod, int slot, int brdOffset, Core::RegisterBus & dmdBus );

bool BI_Init_Check(iostream& fOut , int mod, int slot, int brdOffset, Core::RegisterBus & dmdBus );


csc::UINT32 getBrdOffset( int module, int slot, Core::RegisterBus & dmdBus );
bool readPageReg( UINT32 pageSel, UINT32 addr, UINT32 &pateData, Core::RegisterBus & dmdBus);
bool writePageReg(UINT32 page, UINT32 addr, UINT32 data, Core::RegisterBus & dmdBus);
bool dummyRead(Core::RegisterBus & dmdBus);
bool isPeBusy( Core::RegisterBus & dmdBus ) throw (domain_error);
bool setICChnReg( Core::RegisterBus & dmdBus, UINT32 indexNum );


bool checkPateOffsetValue(
    std::iostream& fOut,
    int mod,
    int slot,
    int brdOffset,
    Core::InstrumentInfo const * instInfo,
    Core::RegisterBus & dmdBus );
bool checkPateGainValue(
    std::iostream& fOut,
    int mod,
    int slot,
    int brdOffset,
    Core::InstrumentInfo const * instInfo,
    Core::RegisterBus & dmdBus );
bool checkPateZeroVolt(
    std::iostream& fOut,
    int mod,
    int slot,
    int bordOffset,
    Core::InstrumentInfo const * instInfo,
    Core::RegisterBus & dmdBus );
bool checkADCRelay(
    std::iostream& fOut,
    int mod,
    int slot,
    int brdOffset,
    Core::RegisterBus & dmdBus );

bool checkFPGAVersion(
    std::iostream& fOut,
    int mod,
    int slot,
    int brdOffset,
    Core::InstrumentInfo const * instInfo);


int main()
{
    cout << "UT_DPIN96BRDINIT " << endl;
    int result = 0;
    double benchTime = 0;

    CSCOutputImpl *msg = CSCOutputImpl::getInstance();
    cout << CSCDPIN96CardImp::getSoftwareCompileMode() << endl;
    cout << CSCDPIN96CardImp::getHardwareBoardVersion() << endl;

    try {

        // curacao-lnx
        //double CPU_SPEED = 2395.902;       // MHz
        CSCTRACER_SETCLKRATE( CPU_SPEED ); // MHz

        
        CSCMessageDriverInterface *pMsgDrvIf = CSCMessageDriverInterface::getInstance();
        vector<CSCTHConfigMap::SlotConfigMap> slotConfigMapVec;
        vector<CSCTHConfigMap::SlotConfigMap>::iterator  configIter;

        pMsgDrvIf->getTestHeadConfig( slotConfigMapVec );
            
        CSCInstrumentManager *pIManager = CSCInstrumentManager::getIMInstance();
        pIManager->initIM();
        CSCTRACER_TMRSTART( "IM_INIT_INSTRUMENTS" );
        pIManager->initInstruments();
#ifdef CSC_BENCHMARK_EN
        benchTime =CSCTRACER_TMREND( "IM_INIT_INSTRUMENTS", "" );
#endif
       
        cout << "IM_INIT_INSTRUMENT_TIME: " << benchTime << endl;

        pIManager->initCleanup();
        
        //if( (UT_ServicesUtil::isOnline()) || (UT_ServicesUtil::isSimulation()) ){
        int module    = 0;
        int slot      = 0;
        int n         = 0;
        int brdOffset = 0;
        char filNameBuff[64];
        //char tempBuff[128];
        teInstrumentType instType;
        //UINT32 data;
        fstream fOut;
        for( configIter= slotConfigMapVec.begin(); 
                        configIter != slotConfigMapVec.end();
                             ++configIter ){
                  
            module      = configIter->get_m_module();
            slot        = configIter->get_m_slot();
            instType    = configIter->get_m_instrumentType();
            n           = module * csc::KMAX_SLOT + slot;


            if( instType == csc::keInstrumentType_DPin96 ){

                Core::InstrumentInfo const * instInfo(pMsgDrvIf->getInstInfoObj( module, slot));
                Core::RegisterBus & dmdBus(instInfo->getInstr().getBus().getRegisterBus("DmdBus"));
                brdOffset   = (int) getBrdOffset( module, slot, dmdBus ); 

                if( UT_ServicesUtil::isOnline()== true ){
            
                    // check the FPGA version number
                    //checkFPGAVersion(fOut, module, slot, brdOffset, pMsgDrvIf->getInstInfoObj(module, slot));

                    sprintf( filNameBuff, "DPIN96BrdInitOut_m%d_s%d.txt", module, slot);
             
                    fOut.open( filNameBuff, fstream::out);

                    #ifdef DIAMOND_LINUX
                    chmod( filNameBuff ,S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH ); 
                    #endif
                  

                    if(BI_Init_Check( fOut ,module, slot, brdOffset, dmdBus )== false ){
                        result = 1;
                    }

                
                    if(pateInitCheck( fOut, module, slot, brdOffset, instInfo, dmdBus )== false ){
                        result = 1;
                    }
                    
                    if(TG_Init_Check( fOut, module, slot, brdOffset, dmdBus ) == false ){
                        result = 1;
                    }

                    if(PG_Init_Check( fOut, module, slot, brdOffset, dmdBus ) == false ){
                       result = 1;
                    }

                    if(MC_Init_Check( fOut, module, slot, brdOffset, dmdBus ) == false ){
                        result = 1;
                    }


                    fOut.close();
                }
            }   // isOnline()                    
        }  


    } catch (CSCErrorException &e ) {
        msg->output(csc::Error_T, e.getMessage().c_str());
       result = 10;

    } catch (std::domain_error &ex){
    
      //    output error description
        std::cerr << ex.what() << endl;
        result = 10;
    } catch (std::exception &exp ){
	    std::cerr << exp.what() << endl;
	    result = 10;
    }


    if( result == 0 ) {
        cout << "test is PASS " << endl;
    } else {
        cout << "test is FAIL " << endl;
    }
    return result;


}



bool pateInitCheck(
    std::iostream& fOut ,
    int mod,
    int slot,
    int brdOffset,
    Core::InstrumentInfo const * instInfo,
    Core::RegisterBus & dmdBus)
      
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
    fstatus = fstatus || (!checkADCRelay(        fPateOut, mod, slot, brdOffset, dmdBus ));


    fPateOut.close();

    if( (UT_ServicesUtil::isOnline()) || (UT_ServicesUtil::isSimulation()) ){
        // file comparison

    }
    return true;
}

bool readPageReg( UINT32 pageSel, UINT32 addr, UINT32 &data, Core::RegisterBus & dmdBus)
{
    // change each caller to use XDB register *.h file as they call the readDPIN96Reg directly
    // pageSel is not need with the new *.h file
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( dmdBus );
    reg.write(BI_PAGE, pageSel);
    data = reg.read(addr);
    return true;
}

bool writePageReg(UINT32 page, UINT32 addr, UINT32 data, Core::RegisterBus & dmdBus)
{
    // change each caller to use XDB register *.h file as they call the writeDPIN96Reg directly
    // pageSel is not need with the new *.h file
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( dmdBus );
    reg.write(BI_PAGE, page);
    reg.write(addr, data);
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
    reg.read(0x00); // dpin96::IC_SRDS_BSY

    return true;
}


bool isPeBusy( Core::RegisterBus & dmdBus ) throw (domain_error)
{

    const csc::UINT32 max_time_out   = 0x1000;

    const csc::UINT32 pateBusyAddr   = A_IC_SRDS_BSY;
    const csc::UINT32 PateBusy       = 0x2;

    UINT32 timeOut              = 0x0;
    UINT32 pateTransactionBusy  = 0x0;
    UINT32 pageSel              = dpin96::Page_IC_0;

    // required for DSim
    if( dummyRead(dmdBus) == false ){
        cout << "dummyRead error " << endl;
        return false;
    }

      
    if( readPageReg( pageSel, pateBusyAddr, pateTransactionBusy , dmdBus) == false ){
        cout << "readPageReg error " << endl;
        throw domain_error("PateBusy error");
    }

    pateTransactionBusy = pateTransactionBusy & PateBusy; 
    while( timeOut < max_time_out ){
        if( !pateTransactionBusy )
            break;

        if( readPageReg( pageSel, pateBusyAddr, pateTransactionBusy , dmdBus) == false ){
           cout << "readPageReg error " << endl;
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


bool checkPateOffsetValue(
    std::iostream& fOut,
    int mod,
    int slot,
    int brdOffset,
    Core::InstrumentInfo const * instInfo,
    Core::RegisterBus & dmdBus )
{
    UINT32 indexPate = 0;
    UINT32 indexNum  = 0;
    UINT32 indexEnd  = 0;
    UINT32 data      = 0;
    UINT32 addr      = 0;
    UINT32 pageSel   = dpin96::Page_IC_0;
    //int    result    = 0;

    bool fstatus          = false;

    const csc::UINT32 userVPMStart =  dpin96::IC_VPM_User_StartGrp;
    CSCDPIN96VPM  vpm(instInfo, mod, slot, brdOffset, userVPMStart);

    fOut << showbase << hex ;
    fOut << "Offset" << endl;

    indexNum = brdOffset * dpin96::IC_VPM_IO_CHAN_NUM;
    indexEnd = brdOffset * dpin96::IC_VPM_IO_CHAN_NUM + dpin96::IC_VPM_IO_CHAN_NUM;

    //UINT32 expectData = 0x7FFF;
    for( indexPate=0, indexNum = brdOffset * dpin96::IC_VPM_IO_CHAN_NUM;
         indexPate < indexEnd; 
         indexPate++, indexNum++    ){
    
        UT_ServicesUtil::waitDPIN96CleanInstFIFO(dmdBus);
        fstatus = fstatus || (!setICChnReg( dmdBus, indexNum ));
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
        fstatus = fstatus || (!readPageReg( pageSel, A_PE_OFS_DVH , data, dmdBus )); 
        data = data & datamap[(int)R_PE_OFS_DVH].mask;
#if 0
        // Offset data will be loaded by using cal data
        if( data != expectData){
            cerr << "Error " << datamap[(int)R_PE_OFS_DVH].name << "\tvalue= " << data << 
                "\tExpect=0x7FFF"<< endl;
            result = 1;
        }
#endif
        fOut << "channel= " << indexPate <<"\t" << datamap[(int)R_PE_OFS_DVH].name <<"\t" << data << endl;

        fstatus = fstatus || (!readPageReg( pageSel, A_PE_OFS_DVL , data, dmdBus ));  
        data = data & datamap[(int)R_PE_OFS_DVL].mask;
#if 0
        // Offset data will be loaded by using cal data
        if( data != expectData){
            cerr << "Error " << datamap[(int)R_PE_OFS_DVL].name << "\tvalue= " << data << 
                "\tExpect=0x7FFF"<< endl;
            result = 1;
        }
#endif
        fOut << "channel= " << indexPate <<"\t" << datamap[(int)R_PE_OFS_DVL].name << "\t" << data << endl;

        fstatus = fstatus || (!readPageReg( pageSel, A_PE_OFS_VTT, data, dmdBus ));
        data = data & datamap[(int)R_PE_OFS_VTT].mask;
#if 0
        // Offset data will be loaded by using cal data
        if( data != expectData){
            cerr << "Error " << datamap[(int)R_PE_OFS_VTT].name << "\tvalue= " << data << 
                "\tExpect=0x7FFF"<< endl;
            result = 1;
        }
#endif       
        fOut << "channel= " << indexPate <<"\t" << datamap[(int)R_PE_OFS_VTT].name << "\t" << data << endl;

        fstatus = fstatus || (!readPageReg( pageSel, A_PE_OFS_CVA, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tOffsetCVA_0=      \t" << data << endl;
        fstatus = fstatus || (!readPageReg( pageSel, A_PE_OFS_CVB, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tOffsetCVB_0=      \t" << data << endl;
        fstatus = fstatus || (!readPageReg( pageSel, A_PE_OFS_CVA_PPMU, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tOffsetCVA_PPMU_0= \t" << data << endl;
        fstatus = fstatus || (!readPageReg( pageSel, A_PE_OFS_CVB_PPMU, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tOffsetCVB_PPMU_0= \t" << data << endl;
        fstatus = fstatus || (!readPageReg( pageSel, A_PE_OFS_V_FV, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tOffsetV_FV_0=     \t" << data << endl;
        fstatus = fstatus || (!readPageReg( pageSel, A_PE_OFS_V_FI, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tOffsetV_FI_0=     \t" << data << endl;
        fstatus = fstatus || (!readPageReg( pageSel, A_PE_OFS_V_CL_HI, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tOffsetV_CL_Hi_0=  \t" << data << endl;
        fstatus = fstatus || (!readPageReg( pageSel, A_PE_OFS_V_CL_LO, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tOffsetV_CL_Lo_0=  \t" << data << endl;

        if( fstatus == true ){
            return false;
        }
    }

    return true;
}
                                             
bool checkPateGainValue(
    std::iostream& fOut,
    int mod,
    int slot,
    int brdOffset,
    Core::InstrumentInfo const * instInfo,
    Core::RegisterBus & dmdBus )
{

    UINT32 indexPate = 0;
    UINT32 indexNum  = 0;
    UINT32 indexEnd  = 0;
    UINT32 data      = 0;
    UINT32 pageSel   = dpin96::Page_IC_0;

    bool        fstatus   = false;

    const csc::UINT32 userVPMStart =  dpin96::IC_VPM_User_StartGrp;
    CSCDPIN96VPM  vpm(instInfo, mod, slot, brdOffset, userVPMStart);

    fOut << endl;
    fOut << showbase << hex;
    fOut << "Gain" << endl;
    indexNum = vpm.getIO_DiagMapOffset();
    indexEnd = vpm.getIO_DiagMapOffset() + dpin96::IC_VPM_IO_CHAN_NUM; 

    for( indexPate=0, indexNum = vpm.getIO_DiagMapOffset(); 
         indexPate < indexEnd; 
         indexPate++, indexNum++    ){
    


        UT_ServicesUtil::waitDPIN96CleanInstFIFO(dmdBus);
        fstatus = fstatus || (!setICChnReg( dmdBus, indexNum ));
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

        fstatus = fstatus || (!readPageReg( pageSel, A_PE_GN_DVH, data, dmdBus ));   
        fOut  << "channel= " << indexPate <<"\tGainDVH_0=      \t" << data << endl;
        fstatus = fstatus || (!readPageReg( pageSel, A_PE_GN_DVL, data, dmdBus ));  
        fOut <<  "channel= " << indexPate <<"\tGainDVL_0=      \t" << data << endl;
        fstatus = fstatus || (!readPageReg( pageSel, A_PE_GN_VTT, data, dmdBus ));  
        fOut <<  "channel= " << indexPate <<"\tGainVTT_0=      \t" << data << endl;
        fstatus = fstatus || (!readPageReg( pageSel, A_PE_GN_CVA, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tGainCVA_0=       \t" << data << endl;
        fstatus = fstatus || (!readPageReg( pageSel, A_PE_GN_CVB, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tLevelCVB_0=      \t" << data << endl;
        fstatus = fstatus || (!readPageReg( pageSel, A_PE_GN_CVA_PPMU, data, dmdBus )) ;
        fOut << "channel= " << indexPate <<"\tGainCVA_PPMU_0=  \t" << data << endl;
        fstatus = fstatus || (!readPageReg( pageSel, A_PE_GN_CVB_PPMU, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tGainCVB_PPMU_0=  \t" << data << endl;
        fstatus = fstatus || (!readPageReg( pageSel, A_PE_GN_V_FV, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tGainV_FV_0=      \t" << data << endl;
        fstatus = fstatus || (!readPageReg( pageSel, A_PE_GN_V_FI, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tLevelV_FI_0=     \t" << data << endl;
        fstatus = fstatus || (!readPageReg( pageSel, A_PE_GN_V_CL_HI, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tGainV_CL_Hi_0=   \t" << data << endl;
        fstatus = fstatus || (!readPageReg( pageSel, A_PE_GN_V_CL_LO, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tGainV_CL_Lo_0=   \t" << data << endl;


    }
    return true;
}


bool checkADCRelay(std::iostream& fOut, int mod, int slot, int brdOffset, Core::RegisterBus & dmdBus )
{

  //UINT32 indexPate = 0;
    //UINT32 indexNum  = 0;
    UINT32 data      = 0;
    UINT32 pageSel   = dpin96::Page_IC_0;
    int    result    = 0;

    bool        fstatus   = false;

    UT_ServicesUtil::waitDPIN96CleanInstFIFO(dmdBus);
    fstatus = fstatus || (!readPageReg( pageSel, A_ANS_ADC_CAL_RLY_CNTL, data, dmdBus )); 
    if( data != 0 ){
        fOut << "Error " << datamap[(int)R_ANS_ADC_CAL_RLY_CNTL].name  << "\tData = " << data << endl;
        cerr << "Error " << datamap[(int)R_ANS_ADC_CAL_RLY_CNTL].name  << "\tData = " << data << endl;
        result = 1;
    }
    fOut << datamap[(int)R_ANS_ADC_CAL_RLY_CNTL].name << "\t" << data << "\tExpect 0" << endl;


    fstatus = fstatus || (!readPageReg( pageSel, A_ANS_ADC_IN_RLY_CNTL, data, dmdBus )); 
    data = data & 0xdfffff;  
    if( data != 0 ){
        fOut << "Error " << datamap[(int)R_ANS_ADC_IN_RLY_CNTL].name  << "\tData = " << data << endl;
        cerr << "Error " << datamap[(int)R_ANS_ADC_IN_RLY_CNTL].name  << "\tData = " << data << endl;
        result = 1;
    }
    fOut << datamap[(int)R_ANS_ADC_IN_RLY_CNTL].name << "\t" << data << "\tExpect 0" << endl;

    //ANS_ADC_CAL_RLY_CNTL


    if( result != 0 ){
        return false;
    }
    return true;
}


bool checkPateZeroVolt(
    std::iostream& fOut,
    int mod,
    int slot,
    int brdOffset,
    Core::InstrumentInfo const * instInfo,
    Core::RegisterBus & dmdBus )
{
    UINT32 indexPate = 0;
    UINT32 indexNum  = 0;
    UINT32 data      = 0;
    UINT32 pageSel   = dpin96::Page_IC_0;

    bool        fstatus   = false;

    const csc::UINT32 userVPMStart =  dpin96::IC_VPM_User_StartGrp;
    CSCDPIN96VPM  vpm(instInfo, mod, slot, brdOffset, userVPMStart);

    fOut << endl;
    fOut << showbase << hex;
    fOut << "Level" << endl;
    indexNum = vpm.getIO_DiagMapOffset();
    

    for( indexPate=0, indexNum = vpm.getIO_DiagMapOffset(); 
         indexPate < dpin96::IC_VPM_IO_CHAN_NUM; 
         indexPate++, indexNum++    ){
    

        UT_ServicesUtil::waitDPIN96CleanInstFIFO(dmdBus);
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

        fstatus = fstatus || (!setICChnReg( dmdBus, indexNum ));

        fstatus = fstatus || (!readPageReg( pageSel, A_PE_LVL_DVH, data, dmdBus ));   
        fOut  << "channel= " << indexPate <<"\tVlt DVH_0=      \t" << data << endl;
        fstatus = fstatus || (!readPageReg( pageSel, A_PE_LVL_DVL, data, dmdBus ));  
        fOut <<  "channel= " << indexPate <<"\tVlt DVL_0=      \t" << data << endl;
        fstatus = fstatus || (!readPageReg( pageSel, A_PE_LVL_VTT, data, dmdBus ));  
        fOut <<  "channel= " << indexPate <<"\tVlt VTT_0=      \t" << data << endl;
        fstatus = fstatus || (!readPageReg( pageSel, A_PE_LVL_CVA, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tVlt CVA_0=       \t" << data << endl;
        fstatus = fstatus || (!readPageReg( pageSel, A_PE_LVL_CVB, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tVlt CVB_0=       \t" << data << endl;
        fstatus = fstatus || (!readPageReg( pageSel, A_PE_LVL_CVA_PPMU, data, dmdBus )) ;
        fOut << "channel= " << indexPate <<"\tVlt CVA_PPMU_0=  \t" << data << endl;
        fstatus = fstatus || (!readPageReg( pageSel, A_PE_LVL_CVB_PPMU, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tVlt CVB_PPMU_0=  \t" << data << endl;
        fstatus = fstatus || (!readPageReg( pageSel, A_PE_LVL_V_FV, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tVlt V_FV_0=      \t" << data << endl;
        fstatus = fstatus || (!readPageReg( pageSel, A_PE_LVL_V_FI, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tVlt V_FI_0=      \t" << data << endl;
        fstatus = fstatus || (!readPageReg( pageSel, A_PE_LVL_V_CL_HI, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tVlt V_CL_Hi_0=   \t" << data << endl;
        fstatus = fstatus || (!readPageReg( pageSel, A_PE_LVL_V_CL_LO, data, dmdBus ));  
        fOut << "channel= " << indexPate <<"\tVlt V_CL_Lo_0=   \t" << data << endl;


    }
    return true;
}


bool setICChnReg( Core::RegisterBus & dmdBus, csc::UINT32 indexNum )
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


bool TG_Init_Check(
    std::iostream& fOut,
    int mod,
    int slot,
    int brdOffset,
    Core::RegisterBus & dmdBus ) throw (domain_error)
{
    UINT32 page = dpin96::Page_Omni_0;
    for( int i=0; i < 2; i++ ){

        switch(i){
        case 0:
            page = dpin96::Page_Omni_0;
            break;
        case 2:
            page = dpin96::Page_Omni_1;
            break;
        }
    }

    if(TG_SF_PF_Check( fOut , mod, slot, brdOffset, dmdBus )== false ){
            cerr << "TG_SF_PF_CHECK error " << endl;
    }


    if( OMNI_CAL_RAM_Check( fOut, mod, slot, brdOffset, dmdBus) == false) {
	    cerr << "OMNI_CAL_RAM_Check error" << endl;  
    }

    if( OMNI_Pipe_CAL_Check( fOut, mod, slot, brdOffset, dmdBus)== false ) {
        cerr << "OMNI_Pipe_CAL error" << endl;
    }

    if( OMNI_VRN_CAL_RAM_Check( fOut, mod, slot, brdOffset, dmdBus)== false ) {
        cerr << "OMNI_VRN_CAL_RAM error" << endl;
    }

    return true;
}

bool TG_SF_PF_Check( iostream& fOut , int mod, int slot, int brdOffset, Core::RegisterBus & dmdBus )
{

    UINT32 data = 0;
    UINT32 page = dpin96::Page_Omni_0;
    bool   fstatus = false;
    int    result = 0;

    fOut << "TG_SF_PF_Check " << endl;
          

    UT_ServicesUtil::waitDPIN96CleanInstFIFO(dmdBus);
    fOut << "\tOmni 0" << endl;
    fstatus = fstatus | (!readPageReg( page, A_PG_SF_DEL_2, data, dmdBus ));
    if( data != 0 ){
        result = 1;
        fOut << "Error " << datamap[(int)R_PG_SF_DEL_2].name << "\tExpect 0" << endl;
        cerr << "Error " << datamap[(int)R_PG_SF_DEL_2].name << "\tExpect 0" << endl;
    }
    fOut << datamap[(int)R_PG_SF_DEL].name << "\t" << data << "\tExpect 0" << endl;

    fstatus = fstatus | (!readPageReg( page, A_PG_SF_BACK_DEL_2, data, dmdBus));
    if( data != 0 ){
        result = 1;
        fOut << "Error " << datamap[(int)R_PG_SF_BACK_DEL_2].name << "\tExpect 0" << endl;
        cerr << "Error " << datamap[(int)R_PG_SF_BACK_DEL_2].name << "\tExpect 0" << endl;
    }
    fOut << datamap[(int)R_PG_SF_BACK_DEL_2].name << "\t" << data << "\tExpect 0" << endl;

    fstatus = fstatus |(!readPageReg( page, A_PG_DEL_MX, data, dmdBus ));
    if (data != 1) {
        result = 1;
        fOut << "Error " << datamap[(int)R_PG_DEL_MX].name << "\tExpect 1" << endl;
        cerr << "Error " << datamap[(int)R_PG_DEL_MX].name << "\tExpect 1" << endl;
    }
    fOut << datamap[(int)R_PG_DEL_MX].name << "\t" << data << "\tExpect 1" << endl;

    fstatus = fstatus |(!readPageReg( page, A_PG_PF_STRT, data, dmdBus ));
    if (data != 1) {
        result = 1;
        fOut << "Error " << datamap[(int)R_PG_PF_STRT].name  << "\tExpect 1" << endl;
        cerr << "Error " << datamap[(int)R_PG_PF_STRT].name  << "\tExpect 1" << endl;
    }
    fOut << datamap[(int)R_PG_PF_STRT].name << "\t" << data << "\tExpect 1" << endl;

    fstatus = fstatus |(!readPageReg( page, A_PG_PF_END, data, dmdBus ));
    if (data != 0) {
        result = 1;
        fOut << "Error " << datamap[(int)R_PG_PF_END].name  << "\tExpect 0" << endl;
        cerr << "Error " << datamap[(int)R_PG_PF_END].name  << "\tExpect 0" << endl;
    }
    fOut << datamap[(int)R_PG_PF_END].name << "\t" << data << "\tExpect 0" << endl;

    fstatus = fstatus |(!readPageReg( page, A_PG_SF_STRT, data, dmdBus ));
    if (data != 1) {
        result = 1;
        fOut << "Error " << datamap[(int)R_PG_SF_STRT].name  << "\tExpect 1" << endl;
        cerr << "Error " << datamap[(int)R_PG_SF_STRT].name  << "\tExpect 1" << endl;
    }
    fOut << datamap[(int)R_PG_SF_STRT].name << "\t" << data << "\tExpect 1" << endl;


    fstatus = fstatus |(!readPageReg( page, A_PG_SF_END, data, dmdBus ));
    if (data != 0) {
        result = 1;
        fOut << "Error " << datamap[(int)R_PG_SF_END].name  << "\tExpect 0" << endl;
        cerr << "Error " << datamap[(int)R_PG_SF_END].name  << "\tExpect 0" << endl;
    }
    fOut << datamap[(int)R_PG_SF_END].name << "\t" << data << "\tExpect 0" << endl;

    fOut << endl << "\tOmni 1" << endl;

    page = dpin96::Page_Omni_1;
    fstatus = fstatus | (!readPageReg( page, A_PG_SF_DEL_2, data, dmdBus ));
    if( data != 0 ){
        result = 1;
        fOut << "Error " << datamap[(int)R_PG_SF_DEL_2].name << "\tExpect 0" << endl;
        cerr << "Error " << datamap[(int)R_PG_SF_DEL_2].name << "\tExpect 0" << endl;
    }
    fOut << datamap[(int)R_PG_SF_DEL_2].name << "\t" << data << "\tExpect 0" << endl;

    fstatus = fstatus | (!readPageReg( page, A_PG_SF_BACK_DEL_2, data, dmdBus));
    if( data != 0 ){
        result = 1;
        fOut << "Error " << datamap[(int)R_PG_SF_BACK_DEL_2].name << "\tExpect 0" << endl;
        cerr << "Error " << datamap[(int)R_PG_SF_BACK_DEL_2].name << "\tExpect 0" << endl;
    }
    fOut << datamap[(int)R_PG_SF_BACK_DEL_2].name << "\t" << data << "\tExpect 0" << endl;

    fstatus = fstatus |(!readPageReg( page, A_PG_DEL_MX, data, dmdBus ));
    if (data != 0) {
        result = 1;
        fOut << "Error " << datamap[(int)R_PG_DEL_MX].name << "\tExpect 0" << endl;
        cerr << "Error " << datamap[(int)R_PG_DEL_MX].name << "\tExpect 0" << endl;
    }
    fOut << datamap[(int)R_PG_DEL_MX].name << "\t" << data << "\tExpect 0" << endl;

    fstatus = fstatus |(!readPageReg( page, A_PG_PF_STRT, data, dmdBus ));
    if (data != 1) {
        result = 1;
        fOut << "Error " << datamap[(int)R_PG_PF_STRT].name  << "\tExpect 1" << endl;
        cerr << "Error " << datamap[(int)R_PG_PF_STRT].name  << "\tExpect 1" << endl;
    }
    fOut << datamap[(int)R_PG_PF_STRT].name << "\t" << data << "\tExpect 1" << endl;

    fstatus = fstatus |(!readPageReg( page, A_PG_PF_END, data, dmdBus ));
    if (data != 0) {
        result = 1;
        fOut << "Error " << datamap[(int)R_PG_PF_END].name  << "\tExpect 0" << endl;
        cerr << "Error " << datamap[(int)R_PG_PF_END].name  << "\tExpect 0" << endl;
    }
    fOut << datamap[(int)R_PG_PF_END].name << "\t" << data << "\tExpect 0" << endl;

    fstatus = fstatus |(!readPageReg( page, A_PG_SF_STRT, data, dmdBus ));
    if (data != 1) {
        result = 1;
        fOut << "Error " << datamap[(int)R_PG_SF_STRT].name  << "\tExpect 1" << endl;
        cerr << "Error " << datamap[(int)R_PG_SF_STRT].name  << "\tExpect 1" << endl;
    }
    fOut << datamap[(int)R_PG_SF_STRT].name << "\t" << data << "\tExpect 1" << endl;

    fstatus = fstatus |(!readPageReg( page, A_PG_SF_END, data, dmdBus ));
    if (data != 0) {
        result = 1;
        fOut << "Error " << datamap[(int)R_PG_SF_END].name  << "\tExpect 0" << endl;
        cerr << "Error " << datamap[(int)R_PG_SF_END].name  << "\tExpect 0" << endl;
    }
    fOut << datamap[(int)R_PG_SF_END].name << "\t" << data << "\tExpect 0" << endl;

    return true;
}



bool PG_Init_Check( iostream& fOut , int mod, int slot, int brdOffset, Core::RegisterBus & dmdBus ) 
        throw (domain_error)
{

    if( PG_Init_EMU_Check( fOut , mod, slot, brdOffset, dmdBus ) == false ){
        cerr << "Fail on PG_Init_EMU_Check " << endl;
        return false;
    }

    if( PG_Init_Hist_Check( fOut , mod, slot, brdOffset, dmdBus ) == false ){
        cerr << "Fail on PG_Init_Hist_Check " << endl;
        return false;
    }
    return true;
}


bool PG_Init_EMU_Check( iostream& fOut , int mod, int slot, int brdOffset, Core::RegisterBus & dmdBus )
{

    UINT32 data = 0;
    //UINT32 addr = 0;
    UINT32 page = dpin96::Page_Omni_0;
    bool   fstatus = false;
    int    result = 0;

    fOut << "PG_Init_EMU_Check " << endl;
    for( int i=0; i < 2; i++ ){

         switch(i){
         case 0:
             fOut << "Omni 0" << endl;
             page = dpin96::Page_Omni_0;
             break;
         case 1:
             fOut << "Omni 1" << endl;
             page = dpin96::Page_Omni_1;
             break;
         }

         fstatus = fstatus |(!readPageReg( page, A_PG_EM_MAIN_ADD_MOD, data, dmdBus ));
         if( data != 0x001) {  // LVM mode = 0x001
             result = 1;
             fOut << "Error " << datamap[(int)R_PG_EM_MAIN_ADD_MOD].name  << "\tExpect 1" << endl;
             cerr << "Error " << datamap[(int)R_PG_EM_MAIN_ADD_MOD].name  << "\tExpect 1" << endl;
         }

         fstatus = fstatus |(!readPageReg( page, A_PG_EM0_MAIN_DAT_MOD, data, dmdBus ));
         if( data != 0x001) {  // LVM mode = 0x001
             result = 1;
             fOut << "Error " << datamap[(int)R_PG_EM0_MAIN_DAT_MOD].name  << "\tExpect 1" << endl;
             cerr << "Error " << datamap[(int)R_PG_EM0_MAIN_DAT_MOD].name  << "\tExpect 1" << endl;
         }

         fstatus = fstatus |(!readPageReg( page, A_PG_EM1_MAIN_DAT_MOD, data, dmdBus ));
         if( data != 0x001) {  // LVM mode = 0x001
             result = 1;
             fOut << "Error " << datamap[(int)R_PG_EM1_MAIN_DAT_MOD].name  << "\tExpect 1" << endl;
             cerr << "Error " << datamap[(int)R_PG_EM1_MAIN_DAT_MOD].name  << "\tExpect 1" << endl;
         }

         //R_PG_EM_ALT_ADD_MOD
         fstatus = fstatus |(!readPageReg( page, A_PG_EM_ALT_ADD_MOD, data, dmdBus ));
         if( data != 0x003) {  // ECR mode = 0x003
             result = 1;
             fOut << "Error " << datamap[(int)R_PG_EM_ALT_ADD_MOD].name  << "\tExpect 3" << endl;
             cerr << "Error " << datamap[(int)R_PG_EM_ALT_ADD_MOD].name  << "\tExpect 3" << endl;
         }

         fstatus = fstatus |(!readPageReg( page, A_PG_EM0_ALT_DAT_MOD, data, dmdBus ));
         if( data != 0x001) {  // LVM mode = 0x001
             result = 1;
             fOut << "Error " << datamap[(int)R_PG_EM0_ALT_DAT_MOD].name  << "\tExpect 1" << endl;
             cerr << "Error " << datamap[(int)R_PG_EM0_ALT_DAT_MOD].name  << "\tExpect 1" << endl;
         }

         fstatus = fstatus |(!readPageReg( page, A_PG_EM1_ALT_DAT_MOD, data, dmdBus ));
         if( data != 0x003) {  // LVM mode = 0x003 with capture mode
             result = 1;
             fOut << "Error " << datamap[(int)R_PG_EM1_ALT_DAT_MOD].name  << "\tExpect 1" << endl;
             cerr << "Error " << datamap[(int)R_PG_EM1_ALT_DAT_MOD].name  << "\tExpect 1" << endl;
         }

         // PG_EM_FF_ES_MX0 to PG_EM_FF_ES_MX3
         fstatus = fstatus |(!readPageReg( page, A_PG_EM_FF_ES_MX0, data, dmdBus ));
         if( data != 0x0) {  // 
             result = 1;
             fOut << "Error " << datamap[(int)R_PG_EM_FF_ES_MX0].name  << "\tExpect 0" << endl;
             cerr << "Error " << datamap[(int)R_PG_EM_FF_ES_MX0].name  << "\tExpect 0" << endl;
         }
         fstatus = fstatus |(!readPageReg( page, A_PG_EM_FF_ES_MX1, data, dmdBus ));
         if( data != 0) {  // 
             result = 1;
             fOut << "Error " << datamap[(int)R_PG_EM_FF_ES_MX1].name  << "\tExpect 0" << endl;
             cerr << "Error " << datamap[(int)R_PG_EM_FF_ES_MX1].name  << "\tExpect 0" << endl;
         }
         fstatus = fstatus |(!readPageReg( page, A_PG_EM_FF_ES_MX2, data, dmdBus ));
         if( data != 0) {  // 
             result = 1;
             fOut << "Error " << datamap[(int)R_PG_EM_FF_ES_MX2].name  << "\tExpect 0" << endl;
             cerr << "Error " << datamap[(int)R_PG_EM_FF_ES_MX2].name  << "\tExpect 0" << endl;
         }
         fstatus = fstatus |(!readPageReg( page, A_PG_EM_FF_ES_MX3, data, dmdBus ));
         if( data != 0) {  // 
             result = 1;
             fOut << "Error " << datamap[(int)R_PG_EM_FF_ES_MX3].name  << "\tExpect 0" << endl;
             cerr << "Error " << datamap[(int)R_PG_EM_FF_ES_MX3].name  << "\tExpect 0" << endl;
         }


         // R_PG_EM_LVM_M_MX0 to R_PG_EM_LVM_P_MX0 
         fstatus = fstatus |(!readPageReg( page, A_PG_EM_FF_DAT_MX0, data, dmdBus ));
         UINT32 tempData =0x0;
         tempData = data & datamap[(int)R_PG_EM_LVM_M_MX0].mask; // 0x0300 mask       
         if( tempData != 0) {  // 
             result = 1;
             fOut << "Error " << datamap[(int)R_PG_EM_LVM_M_MX0].name  << "\tExpect 0" << endl;
             cerr << "Error " << datamap[(int)R_PG_EM_LVM_M_MX0].name  << "\tExpect 0" << endl;
         }
         tempData = data & datamap[(int)R_PG_EM_LVM_N_MX0].mask;  // 0x0C00 mask   
         if( tempData != 0x0400) {  // 0x0400
             result = 1;
             fOut << "Error " << datamap[(int)R_PG_EM_LVM_N_MX0].name  << "\tExpect 0x0400" << endl;
             cerr << "Error " << datamap[(int)R_PG_EM_LVM_N_MX0].name  << "\tExpect 0x0400" << endl;
         }
         tempData = data & datamap[(int)R_PG_EM_LVM_O_MX0].mask;  // 0x3000 mask
         if( tempData != 0x2000) {  // 
             result = 1;
             fOut << "Error " << datamap[(int)R_PG_EM_LVM_O_MX0].name  << "\tExpect 0x2000" << endl;
             cerr << "Error " << datamap[(int)R_PG_EM_LVM_O_MX0].name  << "\tExpect 0x2000" << endl;
         }
         tempData = data & datamap[(int)R_PG_EM_LVM_P_MX0].mask; // 0xc000 mask     
         if( tempData != 0xC000) {  // 
             result = 1;
             fOut << "Error " << datamap[(int)R_PG_EM_LVM_P_MX0].name  << "\tExpect 0xC000" << endl;
             cerr << "Error " << datamap[(int)R_PG_EM_LVM_P_MX0].name  << "\tExpect 0xC000" << endl;
         }
 
         // R_PG_EM_LVM_M_MX1 to R_PG_EM_LVM_P_MX1 
         fstatus = fstatus |(!readPageReg( page, A_PG_EM_FF_DAT_MX1, data, dmdBus ));
         tempData =0x0;
         tempData = data & datamap[(int)R_PG_EM_LVM_M_MX1].mask; // 0x0300 mask       
         if( tempData != 0) {  // 
             result = 1;
             fOut << "Error " << datamap[(int)R_PG_EM_LVM_M_MX1].name  << "\tExpect 0" << endl;
             cerr << "Error " << datamap[(int)R_PG_EM_LVM_M_MX1].name  << "\tExpect 0" << endl;
         }
         tempData = data & datamap[(int)R_PG_EM_LVM_N_MX1].mask;  // 0x0C00 mask   
         if( tempData != 0x0400) {  // 0x0400
             result = 1;
             fOut << "Error " << datamap[(int)R_PG_EM_LVM_N_MX1].name  << "\tExpect 0x0400" << endl;
             cerr << "Error " << datamap[(int)R_PG_EM_LVM_N_MX1].name  << "\tExpect 0x0400" << endl;
         }
         tempData = data & datamap[(int)R_PG_EM_LVM_O_MX1].mask;  // 0x3000 mask
         if( tempData != 0x2000) {  // 
             result = 1;
             fOut << "Error " << datamap[(int)R_PG_EM_LVM_O_MX1].name  << "\tExpect 0x2000" << endl;
             cerr << "Error " << datamap[(int)R_PG_EM_LVM_O_MX1].name  << "\tExpect 0x2000" << endl;
         }
         tempData = data & datamap[(int)R_PG_EM_LVM_P_MX1].mask; // 0xc000 mask     
         if( tempData != 0xC000) {  // 
             result = 1;
             fOut << "Error " << datamap[(int)R_PG_EM_LVM_P_MX1].name  << "\tExpect 0xC000" << endl;
             cerr << "Error " << datamap[(int)R_PG_EM_LVM_P_MX1].name  << "\tExpect 0xC000" << endl;
         }

         // R_PG_EM_LVM_M_MX2 to R_PG_EM_LVM_P_MX2 
         fstatus = fstatus |(!readPageReg( page, A_PG_EM_FF_DAT_MX2, data, dmdBus ));
         tempData =0x0;
         tempData = data & datamap[(int)R_PG_EM_LVM_M_MX2].mask; // 0x0300 mask       
         if( tempData != 0) {  // 
             result = 1;
             fOut << "Error " << datamap[(int)R_PG_EM_LVM_M_MX2].name  << "\tExpect 0" << endl;
             cerr << "Error " << datamap[(int)R_PG_EM_LVM_M_MX2].name  << "\tExpect 0" << endl;
         }
         tempData = data & datamap[(int)R_PG_EM_LVM_N_MX2].mask;  // 0x0C00 mask   
         if( tempData != 0x0400) {  // 0x0400
             result = 1;
             fOut << "Error " << datamap[(int)R_PG_EM_LVM_N_MX2].name  << "\tExpect 0x0400" << endl;
             cerr << "Error " << datamap[(int)R_PG_EM_LVM_N_MX2].name  << "\tExpect 0x0400" << endl;
         }
         tempData = data & datamap[(int)R_PG_EM_LVM_O_MX2].mask;  // 0x3000 mask
         if( tempData != 0x2000) {  // 
             result = 1;
             fOut << "Error " << datamap[(int)R_PG_EM_LVM_O_MX2].name  << "\tExpect 0x2000" << endl;
             cerr << "Error " << datamap[(int)R_PG_EM_LVM_O_MX2].name  << "\tExpect 0x2000" << endl;
         }
         tempData = data & datamap[(int)R_PG_EM_LVM_P_MX2].mask; // 0xc000 mask     
         if( tempData != 0xC000) {  // 
             result = 1;
             fOut << "Error " << datamap[(int)R_PG_EM_LVM_P_MX2].name  << "\tExpect 0xC000" << endl;
             cerr << "Error " << datamap[(int)R_PG_EM_LVM_P_MX2].name  << "\tExpect 0xC000" << endl;
         }


         // R_PG_EM_LVM_M_MX3 to R_PG_EM_LVM_P_MX3 
         fstatus = fstatus |(!readPageReg( page, A_PG_EM_FF_DAT_MX3, data, dmdBus ));
         tempData =0x0;
         tempData = data & datamap[(int)R_PG_EM_LVM_M_MX3].mask; // 0x0300 mask       
         if( tempData != 0) {  // 
             result = 1;
             fOut << "Error " << datamap[(int)R_PG_EM_LVM_M_MX3].name  << "\tExpect 0" << endl;
             cerr << "Error " << datamap[(int)R_PG_EM_LVM_M_MX3].name  << "\tExpect 0" << endl;
         }
         tempData = data & datamap[(int)R_PG_EM_LVM_N_MX3].mask;  // 0x0C00 mask   
         if( tempData != 0x0400) {  // 0x0400
             result = 1;
             fOut << "Error " << datamap[(int)R_PG_EM_LVM_N_MX3].name  << "\tExpect 0x0400" << endl;
             cerr << "Error " << datamap[(int)R_PG_EM_LVM_N_MX3].name  << "\tExpect 0x0400" << endl;
         }
         tempData = data & datamap[(int)R_PG_EM_LVM_O_MX3].mask;  // 0x3000 mask
         if( tempData != 0x2000) {  // 
             result = 1;
             fOut << "Error " << datamap[(int)R_PG_EM_LVM_O_MX3].name  << "\tExpect 0x2000" << endl;
             cerr << "Error " << datamap[(int)R_PG_EM_LVM_O_MX3].name  << "\tExpect 0x2000" << endl;
         }
         tempData = data & datamap[(int)R_PG_EM_LVM_P_MX3].mask; // 0xc000 mask     
         if( tempData != 0xC000) {  // 
             result = 1;
             fOut << "Error " << datamap[(int)R_PG_EM_LVM_P_MX3].name  << "\tExpect 0xC000" << endl;
             cerr << "Error " << datamap[(int)R_PG_EM_LVM_P_MX3].name  << "\tExpect 0xC000" << endl;
         }

         fstatus = fstatus |(!readPageReg( page, A_PG_EM_ACT0, data, dmdBus ));
         tempData = data & M_PG_EM_ACT0;
         if( tempData != 1 ){
             result = 1;
             fOut << "Error " << datamap[(int)R_PG_EM_ACT0].name << "\t Expect 0x1" << endl;
             cerr << "Error " << datamap[(int)R_PG_EM_ACT0].name << "\t Expect 0x1" << endl;
         }

         fstatus = fstatus |(!readPageReg( page, A_PG_EM_ACT1, data, dmdBus ));
         tempData = data & M_PG_EM_ACT1;
         if( tempData != 1 ){
             result = 1;
             fOut << "Error " << datamap[(int)R_PG_EM_ACT1].name << "\t Expect 0x1" << endl;
             cerr << "Error " << datamap[(int)R_PG_EM_ACT1].name << "\t Expect 0x1" << endl;
         }
		

         fstatus = fstatus |(!readPageReg( page, A_PG_EM_ACT2, data, dmdBus ));
         tempData = data & M_PG_EM_ACT2;
         if( tempData != 1 ){
             result = 1;
             fOut << "Error " << datamap[(int)R_PG_EM_ACT2].name << "\t Expect 0x1" << endl;
             cerr << "Error " << datamap[(int)R_PG_EM_ACT2].name << "\t Expect 0x1" << endl;
         }

         fstatus = fstatus |(!readPageReg( page, A_PG_EM_ACT3, data, dmdBus ));
         tempData = data & M_PG_EM_ACT3;
         if( tempData != 1 ){
             result = 1;
             fOut << "Error " << datamap[(int)R_PG_EM_ACT3].name << "\t Expect 0x1" << endl;
             cerr << "Error " << datamap[(int)R_PG_EM_ACT3].name << "\t Expect 0x1" << endl;
         }

         fstatus = fstatus |(!readPageReg( page, A_PG_EM_PRT_PSV0, data, dmdBus ));
         tempData = data & M_PG_EM_PRT_PSV0;
         if( tempData != 0 ){
             result = 1;
             fOut << "Error " << datamap[(int)R_PG_EM_PRT_PSV0].name << "\t Expect 0x0" << endl;
             cerr << "Error " << datamap[(int)R_PG_EM_PRT_PSV0].name << "\t Expect 0x0" << endl;
         }

         fstatus = fstatus |(!readPageReg( page, A_PG_K2_XA, data, dmdBus ));
         tempData = data & M_PG_K2_XA;
         if( tempData != 0 ){
             result = 1;
             fOut << "Error " << datamap[(int)R_PG_K2_XA].name << "\t Expect 0x0" << endl;
             cerr << "Error " << datamap[(int)R_PG_K2_XA].name << "\t Expect 0x0" << endl;
         }
    }
    if( result != 0 ){
        return false;
    }
    return true;
}


bool PG_Init_Hist_Check( iostream& fOut , int mod, int slot, int brdOffset, Core::RegisterBus & dmdBus )
{
    UINT32 data = 0;
    //UINT32 addr = 0;
    UINT32 page = dpin96::Page_Omni_0;
    bool   fstatus = false;
    int    result = 0;

    fOut << "PG_Init_Hist_Check " << endl;


    for( int i=0; i < 2; i++ ){

         switch(i){
         case 0:
             fOut << "Omni 0" << endl;
             page = dpin96::Page_Omni_0;
             break;
         case 1:
             fOut << "Omni 1" << endl;
             page = dpin96::Page_Omni_1;
             break;
         }

         fstatus = fstatus |(!readPageReg( page, A_PG_ARM_MOD, data, dmdBus ));
         data = data & datamap[(int)R_PG_ARM_MOD].mask;
         if( data != 1) {
             result = 1;
             fOut << "Error " << datamap[(int)R_PG_ARM_MOD].name << "\tExpect 1" << endl;
             cerr << "Error " << datamap[(int)R_PG_ARM_MOD].name << "\tExpect 1" << endl;
         }

         fstatus = fstatus |(!readPageReg( page, A_PG_TRIG_MOD, data, dmdBus ));
         data = data & datamap[(int)R_PG_TRIG_MOD].mask;
         if( data != 1) {
             result = 1;
             fOut << "Error " << datamap[(int)R_PG_TRIG_MOD].name << "\tExpect 1" << endl;
             cerr << "Error " << datamap[(int)R_PG_TRIG_MOD].name << "\tExpect 1" << endl;
         }
         //PG_HST_MOD_SOF

         fstatus = fstatus |(!readPageReg( page, A_PG_HST_MOD_SOF, data, dmdBus ));
         data = data & datamap[(int)R_PG_HST_MOD_SOF].mask;
         if( data != 0) {
             result = 1;
             fOut << "Error " << datamap[(int)R_PG_HST_MOD_SOF].name << "\tExpect 0" << endl;
             cerr << "Error " << datamap[(int)R_PG_HST_MOD_SOF].name << "\tExpect 0" << endl;
         }

         fstatus = fstatus |(!readPageReg( page, A_PG_HST_MOD_STV, data, dmdBus ));
         data = data & datamap[(int)R_PG_HST_MOD_STV].mask;
         if( data != 0) {
              result = 1;
              fOut << "Error " << datamap[(int)R_PG_HST_MOD_STV].name << "\tExpect 0" << endl;
              cerr << "Error " << datamap[(int)R_PG_HST_MOD_STV].name << "\tExpect 0" << endl;
          }

    }

    if( result != 0 ) {
        return false;
    }
    return true;

}

bool MC_Init_Check(iostream& fOut , int mod, int slot, int brdOffset, Core::RegisterBus & dmdBus )
{

    UINT32 data     = 0;
    //UINT32 addr     = 0;
    UINT32 page     = dpin96::Page_MemCtrl_0;

    int    result   = 0;
    int    mc_num   = 0;
    bool   fstatus  = false;

    // there are two Mem Controller
    for( mc_num=0; mc_num <2; mc_num++ ){
        switch(mc_num){
        case 0:
            page = dpin96::Page_MemCtrl_0;
            break;
        case 1:
            page = dpin96::Page_MemCtrl_1;
            break;
        default:
            return false;
            break;
        }


       if( UT_ServicesUtil::isOnline() == true ){
            // 2k
	    // no valid register for DPIN96 Rev C
            //fstatus = fstatus |(!readPageReg( page, A_MC_DMA_LNTH, data, dmdBus ));
            //data    = data & M_MC_DMA_LNTH;
            //if( data != 2048 ){
            //    result = 1;
            //    fOut << "Error " << datamap[(int)R_MC_DMA_LNTH].name << "\tExpect 2048" << endl;
            //    cerr << "Error " << datamap[(int)R_MC_DMA_LNTH].name << "\tExpect 2048" << endl;
            //}


        }else if (UT_ServicesUtil::isSimulation()== true) {
            // simulation default is one MC
            if( mc_num == 0 ){
                fstatus = fstatus |(!readPageReg( page, A_MC_DMA_LNTH, data, dmdBus ));
                 data    = data & M_MC_DMA_LNTH;
                 // default value for simulation
                 if( data != 256 ){
                     result = 1;
                     fOut << "Error " << datamap[(int)R_MC_DMA_LNTH].name << "\tExpect 256" << endl;
                     cerr << "Error " << datamap[(int)R_MC_DMA_LNTH].name << "\tExpect 256" << endl;
                 }
            }
        }
    }

    return true;
}

bool BI_Init_Check(iostream& fOut , int mod, int slot, int brdOffset, Core::RegisterBus & dmdBus )
{

    UINT32 data     = 0;
    //UINT32 addr     = 0;
    UINT32 page     = dpin96::Page_MemCtrl_0;

    bool   fstatus  = false;
    int    result   = 0;

    fOut << "BI_Init_Check " << endl;

    fstatus = fstatus |(!readPageReg( page, A_BI_FF_BUF_DPTH, data, dmdBus ));
    data    = data & M_BI_FF_BUF_DPTH;
    if( data != 256) {  
          result = 1;
          fOut << "Error " << datamap[(int)R_BI_FF_BUF_DPTH].name  << "\tExpect 256" << endl;
          cerr << "Error " << datamap[(int)R_BI_FF_BUF_DPTH].name  << "\tExpect 256" << endl;
    }


    return true;
}

bool OMNI_CAL_RAM_Check( iostream &fOut, int mod, int slot, int brdOffset, Core::RegisterBus & dmdBus )
{
	UINT32 data  = 0;
	UINT32 addr  = 0;
	UINT32 page  = dpin96::Page_Omni_0;

	fOut << showbase << endl;
	fOut << "OMNI_CAL_RAM_Check" << endl;
        fOut << hex;	
	bool fstatus = false;
        //int  result  = 0;
	int  i, j;
	for( i=0; i < 2; i++ ) {

		switch(i ) {
		case 0:
			page = dpin96::Page_Omni_0;
			fOut << "\t OMNI 0 " << endl; 
			break;
		case 1:
			page = dpin96::Page_Omni_1;
			fOut << "\t OMNI 1 " << endl;
			break;
		}

		for( j=0; j < S_TG_CAL_RAM; j++ ) {
			
			addr    = A_TG_CAL_RAM + 4 * j;
			fstatus = fstatus | (!readPageReg( page, addr, data, dmdBus ));
			data    = data & M_TG_CAL_RAM;
			fOut << "TG_CAL_RAM[" << j << "]= \t" << data << endl;
			if ( fstatus ) {
				return false;
			}
		}

		fOut << endl;
		for( j=0; j < S_TG_CAL_RAM0; j++ ) {
			addr    = A_TG_CAL_RAM0 + 4 * j;
			fstatus = fstatus | (!readPageReg( page, addr, data, dmdBus ));
			data    = data & M_TG_CAL_RAM0;
			fOut << "TG_CAL_RAM0[" << j << "]= \t" << data << endl;
			if ( fstatus ) {
				return false;
			}
		}

		fOut << endl;
		for( j=0; j < S_TG_CAL_RAM1; j++ ) {
			addr	= A_TG_CAL_RAM1 + 4 * j;
			fstatus = fstatus | (!readPageReg( page, addr, data, dmdBus ));
			data    = data & M_TG_CAL_RAM1;
			fOut << "TG_CAL_RAM1[" << j << "]= \t" << data << endl;
			if( fstatus ) {
				return false;
			}	
		}

		fOut << endl;
		for( j=0; j < S_TG_CAL_RAM2; j++ ) {
			addr    = A_TG_CAL_RAM2 + 4 * j;
			fstatus = fstatus | (!readPageReg( page, addr, data, dmdBus ));
			data    = data & M_TG_CAL_RAM2;
			fOut << "TG_CAL_RAM2[" << j << "]= \t" << data << endl;
			if ( fstatus ) {
				return false;
			}
		}


		fOut << endl;
		for( j=0; j < S_TG_CAL_RAM3; j++ ) {
			addr    = A_TG_CAL_RAM3 + 4 * j;
			fstatus = fstatus | (!readPageReg( page, addr, data, dmdBus ));
			data    = data & M_TG_CAL_RAM3;
			fOut << "TG_CAL_RAM3[" << j << "]= \t" << data << endl;
			if ( fstatus ) {
				return false;
			}
		}
	}
	return true;
}


bool OMNI_Pipe_CAL_Check( iostream &fOut, int mod, int slot, int brdOffset, Core::RegisterBus & dmdBus)
{
	UINT32 data  = 0;
	//UINT32 addr  = 0;
	UINT32 page  = dpin96::Page_Omni_0;

    bool   fstatus = false;

	fOut << showbase << endl;
	fOut << "OMNI_PIPE_CAL_RAM_Check" << endl;
    fOut << hex;	
          
    //int  result  = 0;
	int  i;
	unsigned int j;
	for( i=0; i < 2; i++ ) {

        fstatus = fstatus | (!readPageReg( page, A_BI_DPIN96_ID, data, dmdBus ));
        data    = data & M_BI_DPIN96_ID;
        int diagonalOffset = data * dpin96::IC_VPM_IO_CHAN_NUM;

		switch(i ) {
		case 0:
			page = dpin96::Page_Omni_0;
			fOut << "\t OMNI 0 " << endl; 
			break;
		case 1:
			page = dpin96::Page_Omni_1;
			fOut << "\t OMNI 1 " << endl;
			break;
		}

       
        // each omni has 48 channels
        for( j=diagonalOffset;  j < diagonalOffset+ (dpin96::IC_VPM_IO_CHAN_NUM/ 2); j++ ){
        
            int vpCh= j + i*48; 
            fstatus = fstatus | (!writePageReg(page, A_OM_CH_REG, vpCh, dmdBus));

            fstatus = fstatus | (!readPageReg( page, A_TG_CLK10_2P5_CAL_VAL, data, dmdBus));
            data    = data & M_TG_CLK10_2P5_CAL_VAL;

            fOut << "Channel[" << dec << setw(4) << j-diagonalOffset  << "]= "  << hex << setw(5) << data << endl;

            fstatus = fstatus | (!writePageReg(page, A_OM_CH_REG, dpin96::IC_VPM_SYS_NULL, dmdBus));

         
        } 
    }
    //R_TG_CLK10_2P5_CAL_VAL
    return true;
}

bool OMNI_VRN_CAL_RAM_Check( iostream &fOut, int mod, int slot, int brdOffset, Core::RegisterBus & dmdBus)
{

	UINT32 data  = 0;
	UINT32 addr  = 0;
	UINT32 page  = dpin96::Page_Omni_0;

	fOut << showbase << endl;
	fOut << "OMNI_VRN_CAL_RAM_Check_BEGIN" << endl;
    fOut << hex;	
	bool fstatus = false;
        //int  result  = 0;
	int  i;
	unsigned int j;
	for( i=0; i < 2; i++ ) {

        fstatus = fstatus | (!readPageReg( page, A_BI_DPIN96_ID, data, dmdBus ));
        data    = data & M_BI_DPIN96_ID;
        int diagonalOffset = data * dpin96::IC_VPM_IO_CHAN_NUM;

		switch(i ) {
		case 0:
			page = dpin96::Page_Omni_0;
			fOut << "\t OMNI 0 " << endl; 
			break;
		case 1:
			page = dpin96::Page_Omni_1;
			fOut << "\t OMNI 1 " << endl;
			break;
		}


        for( j=diagonalOffset;  j < diagonalOffset+ (dpin96::IC_VPM_IO_CHAN_NUM/ 2); j++ ){

             int vpCh= j + i*48; 
             fstatus = fstatus | (!writePageReg(page, A_OM_CH_REG, vpCh, dmdBus));

             fstatus = fstatus | (!readPageReg( page, A_TG_CLK10_2P5_CAL_VAL, data, dmdBus));
             data    = data & M_TG_CLK10_2P5_CAL_VAL;

             fOut << "Channel[" << dec << setw(4) << j-diagonalOffset  << "]= " << endl;

             for( int k=0; k <  S_TG_ALL_VRN_CAL_RAM; k++ ) {

                     addr    =  A_TG_ALL_VRN_CAL_RAM + 4 * k;
                     fstatus = fstatus | (!readPageReg( page, addr, data, dmdBus ));
                     data    = data &  M_TG_ALL_VRN_CAL_RAM;
                     fOut << "TG_ALL_VRN_CAL_RAM_OFFSET[" << k << "]= \t" << hex << showbase << setw(4) << data << endl;
             }

             fstatus = fstatus | (!writePageReg(page, A_OM_CH_REG, dpin96::IC_VPM_SYS_NULL, dmdBus));
         } 
         fOut << endl;
    }

    fOut << "OMNI_VRN_CAL_RAM_Check_End" << endl;
    return true;
}


csc::UINT32 getBrdOffset( int module, int slot, Core::RegisterBus & dmdBus ) 
{

	UINT32 data  = 0;
	//UINT32 addr  = 0;
	UINT32 page  = dpin96::Page_IC_0;
    
    readPageReg( page, A_BI_DPIN96_ID, data, dmdBus);
    return data;   
}

bool checkFPGAVersion(std::iostream& fOut, int module, int slot, int brdOffset, Core::InstrumentInfo const * instInfo)
{
                   
    // check the FPGA version number
    char tempBuff                   [128];
    CSCDPIN96CardImp *pDPIN96 = new CSCDPIN96CardImp(instInfo, module, slot, "test_DPIN96" );
    //pDPIN96->init( brdOffset );

    UT_DPIN96_FPGA_Version *pFPGA_Ver = new UT_DPIN96_FPGA_Version();
    pFPGA_Ver->init();
        
    unsigned long value = 0;
    value = pDPIN96->getMCVersion( 0 );
    if ( value != pFPGA_Ver->getMCVer() ) {
        sprintf( tempBuff, "Error:: Wrong MC FPGA0 version 0x%x at mod %d slot %d", 
                 (int)value, (int)module, (int)slot );
        throw domain_error(tempBuff);
    }
    value = pDPIN96->getMCVersion( 1 );
    if ( value != pFPGA_Ver->getMCVer() ) {
        sprintf( tempBuff, "Error:: Wrong MC FPGA1 version 0x%x at mod %d slot %d", 
                 (int)value, (int)module, (int)slot );
        throw domain_error(tempBuff);
    }
        
    value = pDPIN96->getBIFirmwareAllRev();
    if ( value != pFPGA_Ver->getBIVer() ) {
        sprintf( tempBuff, "Error:: Wrong BI FPGA version 0x%x at mod %d slot %d", 
                 (int)value, (int)module, (int)slot );
        throw domain_error(tempBuff);
    }
        
    value = pDPIN96->getICFirmwareAllRev();
    if ( value != pFPGA_Ver->getInstCntrlVer() ) {
        sprintf( tempBuff, "Error:: Wrong IC FPGA version 0x%x at mod %d slot %d", 
                 (int)value, (int)module, (int)slot );
        throw domain_error(tempBuff);
    }
        
    delete pDPIN96;
    delete pFPGA_Ver;

    return true;
}

