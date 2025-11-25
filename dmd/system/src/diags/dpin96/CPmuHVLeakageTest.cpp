/*************************************************************************\
 * (c) Copyright 2023, Cohu, Inc.                                          *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/

#include <iostream>
#include <iomanip>
#include <string>
#include <cstring>
#include <stdlib.h>
#include <unistd.h>
//#include "cscmndef.h"
#include "CPmuHVLeakageTest.h"
#include "CDP96DiagUtil.h"
#include "UtilImpl.h"

///<SPR_128061> - redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>

using namespace std;
using namespace dpin96;
using namespace pate;

void CSCPmuHVLeakageTest::registerTest()
{
    //setup paramiters here
}

//CONSTRUCTOR
    CSCPmuHVLeakageTest::CSCPmuHVLeakageTest(unsigned int slot, CTaskBase *ptrDCInterface )
: m_diagDisplayUtil ( 0 )
{
    string  str = " ";
    p_slot   = slot;
    m_DCInterface = ptrDCInterface;
    //*
    p_MsgIf = CSCMessageDriverInterface::getInstance();
    m_boardOffset = p_MsgIf->getSlotConfig(p_slot).get_m_sequence();

    //load services level object*  (not used for ADC test
    p_srv = new CSCDPIN96CardImp( p_MsgIf->getInstInfoObj(p_slot), p_slot, str );
    if ( p_srv->getFeature()->getisGoodADC() == 0 ){
        m_DCInterface->m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(),  "\n Invalid Part Number or FPGA Revision\n");
    }
    m_diagDisplayUtil = new CSC::Diag::DiagDisplayUtil ( ptrDCInterface ) ;
}

//DESTRUCTOR
CSCPmuHVLeakageTest::~CSCPmuHVLeakageTest()
{

    if (p_srv){
        delete p_srv;
        p_srv = 0;
    }

    delete m_diagDisplayUtil;

}


int CSCPmuHVLeakageTest::runTest()
{
    int result = CSC::Diag::keCalDiagPass;
    teTaskResult  brdResult = keTR_PASSED; //set for initial PASS
    double measValue = 0;
    const double expectData = 0.0;
    const double limits = 4.0e-6;
    double guardBandHigh = 100.0;
    double guardBandLow  = 100.0;
    int iRange = 2; //32uA
    int forceVoltage = 7;
    int setVih = 0;
    int setVil = 1;
    int setVtt = 2;
    double   vval = 12;
    STI_UNITS iunit = U_A;
    char slot[5];
    int id_gap(0);
    int fVRngArr[2] = { PATE_FV_VR1, PATE_FV_VR2 };
    double pmuVRngArr[2] = { 8.0, 16.0 };

    double   iRngArr[8][2] =
        { { 2.0e-6,   -2.0e-6 },      //IR0 min-max
        {   8.0e-6,   -8.0e-6 },      //IR1 min-max
        {  32.0e-6,  -32.0e-6 },      //IR2 min-max
        { 128.0e-6, -128.0e-6 },      //IR3 min-max
        { 512.0e-6, -512.0e-6 },      //IR4 min-max
        {   2.0e-3,   -2.0e-3 },      //IR5 min-max
        {   8.0e-3,   -8.0e-3 },      //IR6 min-max
        {  32.0e-3,  -32.0e-3 } };    //IR7 min-max


    brdResult = keTR_PASSED; //reset status flag

    //*** reset HARDWARE
    CSCDP96DiagUtil::dp96DiagReset( IC_RST_GLB, p_srv );

    p_srv->init( m_boardOffset );
    p_srv->setDriveModeHiZ( dpin96::SIG_SysAll );

    p_srv->loadPateDataByBrdAll( A_PE_PPMU_CFG,
            PATE_PPMU_FORCE_VOLTAGE |
            PATE_PPMU_MEAS_CURRENT  |
            PATE_PPMU_CLAMP_DISABLE |
            PATE_PPMU_DISABLE       |
            PATE_LOOP_SENSE );

    //0xC000188 - wrt 0x80 select DAC inputs ALL PINS
    p_srv->loadPateDataByBrdAll( A_PE_PPMU_EXT_F_S, PPMU_SEL_EXT_DAC );
    CSCUtilImpl::DMD_wait(10.0E-06);

    for( csc::UINT32 testPin = 0; testPin < DP96_MAX_PINS; testPin++)
    {
        csc::UINT32 pinGroup = testPin + (m_boardOffset * 96);

        //Set Driver level the same as FV (should not be more than +/-8V of difference).
        CSCDP96DiagUtil::dp96SetDAC( setVih, pinGroup, 5.0, pmuVRngArr[1], p_srv );
        CSCDP96DiagUtil::dp96SetDAC( setVil, pinGroup, 5.0, pmuVRngArr[1], p_srv );
        CSCDP96DiagUtil::dp96SetDAC( setVtt, pinGroup, 5.0, pmuVRngArr[1], p_srv );

        //turn driver off--tristate
        p_srv->loadPateDataByPin( testPin, A_PE_CPU_FORCE, PATE_CPU_EN_0_DISABLE );
        CSCUtilImpl::DMD_wait(10.0E-06);

        // close PMU cal bus/monitor relays- each relay connects 16 channels
        CSCDP96DiagUtil::dp96ClosePMUGroupRelay( testPin, p_srv );

        //0xC000108 - 0x1C4 - CLOSE SV relay
        CSCDP96DiagUtil::dp96CloseCpuSvRelay( testPin,  p_srv );

        //set current range (32uA)
        p_srv->loadPateDataByPin( testPin,A_PE_PPMU_IR, 0x104 );

        //connect pin(x) to monitor bus to remove leave for diagnostics
        CSCDP96DiagUtil::connectMeasVtoMonitor( testPin, p_srv );
        CSCUtilImpl::DMD_wait(10.0E-06);


        //set PPMU FV range
        p_srv->loadPateDataByPin( testPin, A_PE_PPMU_VR, fVRngArr[1] );//use upper range

        p_srv->loadPateDataByPin(testPin, A_PE_PPMU_CFG, PATE_PPMU_ENABLE );

        CSCUtilImpl::DMD_wait(10.0E-06);

        //set PMU Force Voltage value
        CSCDP96DiagUtil::dp96SetDAC( forceVoltage,
                pinGroup,
                vval,
                pmuVRngArr[1],//use upper V range
                p_srv );

        // Due to the performance of PC, the time delay is needed for Phoenix system.
        CSCUtilImpl::DMD_wait(400.0E-06);

        // For first channel, it requires longer time delay to let voltage to settle down
        if (testPin == 0)
        {
            CSCUtilImpl::DMD_wait(2000.0E-06);
        }

        // MEASURE CURRENT
        p_srv->loadPateDataByPin( testPin, A_PE_PPMU_CFG,PATE_PPMU_MEAS_CURRENT );

        //connect monitor to ADC
        CSCDP96DiagUtil::dp96SetAdcMuxSelect( DP96_MONITOR, p_srv );

        CSCUtilImpl::DMD_wait(150.0E-6);
        measValue = p_srv->cd_adcMeasVolt(64 /* # samples */);

        //calculate actual current value
        double measIValue =   measValue * iRngArr[iRange][0];//using 32uA range


        result = m_diagDisplayUtil->compareIData2( id_gap,
                DiagSupportLib::GetSlotNumber(),
                testPin,
                "PMU High Voltage Leakage",
                iunit,
                expectData,
                measIValue,
                guardBandHigh,
                guardBandLow,
                limits,
                0.0,//offsetAdj[iRange],
                1 );// zero increases test limits


        bool reset_pushed = DiagSupportLib::DiagUserReset();   // see 5.1.2
        if (reset_pushed)
        {
            string str ( DiagSupportLib::GetExternalName() );   // base class member func
            str += " Interrupted by User\n";
            m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());

            return keTR_ABORTED;
        }
        //update fail info
        if(CSC::Diag::keCalDiagFail == result){
            brdResult = keTR_FAILED;
        }

        // Re-enable the driver
        p_srv->loadPateDataByPin(testPin, A_PE_CPU_FORCE, PATE_CPU_EN_0_ENABLE);

        //Disable PPMU
        p_srv->loadPateDataByPin( testPin, A_PE_PPMU_CFG, PATE_PPMU_DISABLE );

        //DISABLE MONITOR
        p_srv->loadPateDataByPin( testPin, A_PE_CENT_MNTR, PATE_MONITOR_OE_DISABLE );
        CSCDP96DiagUtil::dp96PPmuSetExtForce( testPin, PPMU_EN_EXT_FORCE_DISABLE, p_srv );

    }//testPin

    p_srv->loadPateDataByBrdAll( A_PE_CPU_FORCE,
            PATE_CPU_EN_0_DISABLE  );
    //DISABLE PMU
    p_srv->loadPateDataByBrdAll( A_PE_PPMU_CFG, PATE_PPMU_DISABLE );

    //DISABLE MONITOR
    p_srv->loadPateDataByBrdAll( A_PE_CENT_MNTR, PATE_MONITOR_OE_DISABLE );

    CSCDP96DiagUtil::dp96DiagReset( IC_RST_GLB, p_srv );

    return(brdResult);
}//CPmuHVLeakageTest
