// Dpin96Pate.cpp: implementation of the CSCDpin96Pate class.
//
//////////////////////////////////////////////////////////////////////

#include "Dpin96Pate.h"
#include "InstDpin96.h"
#include "InteractDoc.h"

#ifndef EMULATOR
#include "DPIN96CardImp.h"
#include <set>
#include <vector>
#include <map>
#include <string>
#endif

//===============================================================================
//              CSCDpin96Pate 
//===============================================================================


#if !defined(EMULATOR)
int
    CSCDpin96Pate::sm_arrDacRegs[] = {
    A_PE_LVL_DVH,
    A_PE_LVL_DVL,
    A_PE_LVL_VTT,
    A_PE_LVL_CVA,
    A_PE_LVL_CVB,
    A_PE_LVL_CVA_PPMU,
    A_PE_LVL_CVB_PPMU,
    A_PE_LVL_V_FV,
    A_PE_LVL_V_FI,
    A_PE_LVL_V_CL_HI,
    A_PE_LVL_V_CL_LO,
    A_PE_LVL_DAC_CFG0,
    A_PE_LVL_DAC_CFG1,

    A_PE_OFS_DVH,
    A_PE_OFS_DVL,
    A_PE_OFS_VTT,
    A_PE_OFS_CVA,
    A_PE_OFS_CVB,
    A_PE_OFS_CVA_PPMU,
    A_PE_OFS_CVB_PPMU,
    A_PE_OFS_V_FV,
    A_PE_OFS_V_FI,
    A_PE_OFS_V_CL_HI,
    A_PE_OFS_V_CL_LO,
    A_PE_OFS_DAC_CFG0,
    A_PE_OFS_DAC_CFG1,

    A_PE_GN_DVH,
    A_PE_GN_DVL,
    A_PE_GN_VTT,
    A_PE_GN_CVA,
    A_PE_GN_CVB,
    A_PE_GN_CVA_PPMU,
    A_PE_GN_CVB_PPMU,
    A_PE_GN_V_FV,
    A_PE_GN_V_FI,
    A_PE_GN_V_CL_HI,
    A_PE_GN_V_CL_LO,
    A_PE_GN_DAC_CFG0,
    A_PE_GN_DAC_CFG1,
    0
};

int
    CSCDpin96Pate::sm_arrRegWeBis[][2] = {
    //Driver
    {A_PE_DRV_DIN_T, 0x02A4},   // 64
    {A_PE_DRV_CFG, 0x8AA8},     // 65
    {A_PE_DRV_CNTL, 0xA8AA},    // 66
    {A_PE_D_DSK, 0xA090},       // 67
    {A_PE_D_FEAD, 0x9090},      // 68
    {A_PE_EN_DSK, 0xA090},      // 69
    {A_PE_EN_FEAD, 0x9090},     // 70
    {A_PE_DRV_DOUT_T, 0x4210},  // 71

    //Comparator                     
    {A_PE_COMP_CFG, 0x14A4},    // 80
    {A_PE_COMP_A_DSK, 0xA090},  // 81
    {A_PE_COMP_A_FEAD, 0x0120}, // 82
    {A_PE_COMP_B_DSK, 0xA090},  // 83
    {A_PE_COMP_B_FEAD, 0x0120}, // 84
    {A_PE_COMP_DIAG, 0x0040},   // 85

    //PPMU
    {A_PE_PPMU_CFG, 0x2AAA},    // 96
    {A_PE_PPMU_IR, 0x0100},     // 97
    {A_PE_PPMU_EXT_F_S, 0x00AA},        // 98
    {A_PE_PPMU_DIAG, 0x0090},   // 99
    {A_PE_PPMU_VR, 0x0924},     // 100

    //Central
    {A_PE_CENT_MNTR, 0x000A},   // 112
    {A_PE_CPU_FORCE, 0x152A},   // 113
    {A_PE_PLL, 0x0524},         // 114

    {0, 0}
};

#endif


CSCDpin96Pate::CSCDpin96Pate(CSCInstDpin96 * pInstDpin96, int iPin):
m_pInstDpin96(pInstDpin96),
m_uiPin(iPin)
#if defined(DEVICE_DRIVER)
,
m_pDpin96Pate(pInstDpin96->Dpin96CardImpPtr()->getpPate())
#endif
{
}


CSCDpin96Pate::CSCDpin96Pate(CSCInstDpin96 * pInstDpin96, int iPin, CSCDpin96PinElectronics* pPE, CSCInteractDocBase* pDoc):
m_pInstDpin96(pInstDpin96),
m_uiPin(iPin),
#if defined(DEVICE_DRIVER)
m_pDpin96Pate(pInstDpin96->Dpin96CardImpPtr()->getpPate()),
#endif
m_pPE(pPE),
m_pDoc(pDoc)
{
}

CSCDpin96Pate::~CSCDpin96Pate()
{

}

int
CSCDpin96Pate::FirstDac()
{
    assert(false);
    return -1;
};


void
CSCDpin96Pate::ClonePateChannel(unsigned int uiDest)
{
    assert(m_uiPin != uiDest);

#if defined(DEVICE_DRIVER)
    DMD_TRY int i;

    csc::UINT16 pateData = 0;

    for (i = 0; sm_arrDacRegs[i]; i++) {

        if (!m_pDpin96Pate->
            getPateDataFromHWByPin(m_uiPin, sm_arrDacRegs[i], pateData)) {
            printf("ClonePateChannel -> CSCDPIN96PlanetATE read error!");
            return;
        }

        if (!m_pDpin96Pate->
            loadPateDataByPin(uiDest, sm_arrDacRegs[i], pateData)) {
            printf("ClonePateChannel -> CSCDPIN96PlanetATE write error!");
            return;
        }
    }

    for (i = 0; sm_arrRegWeBis[i][0]; i++) {
        if (!m_pDpin96Pate->
            getPateDataFromHWByPin(m_uiPin, sm_arrRegWeBis[i][0], pateData)) {
            printf("ClonePateChannel -> CSCDPIN96PlanetATE read error!");
            return;
        }

        if (!m_pDpin96Pate->
            loadPateDataByPin(uiDest, sm_arrRegWeBis[i][0],
                              pateData | sm_arrRegWeBis[i][1])) {
            printf("ClonePateChannel -> CSCDPIN96PlanetATE write error!");
            return;
        }
    }

    DMD_CATCH
#endif
}

//===============================================================================
//              CSCDpin96PinElectronics 
//===============================================================================
const
    CSCDpin96PinElectronics::EDacLevelGroup
    CSCDpin96PinElectronics::sm_DacLevelGroup[DACs] = {
    LG_Drive,                   // DAC_DVH 
    LG_Drive,                   // DAC_DVL 
    LG_Drive,                   // DAC_VTT 
    LG_Comp,                    // DAC_CVA 
    LG_Comp,                    // DAC_CVB 
    LG_PPMU,                    // DAC_CVA_PPMU 
    LG_PPMU,                    // DAC_CVB_PPMU
    LG_FV,                      // DAC_V_CL_HI 
    LG_FV,                      // DAC_V_CL_LO
    LG_FV,                      // DAC_V_FV 
    LG_FI,                      // DAC_V_FI
};

const
    CSCDpin96PinElectronics::EDac
    CSCDpin96PinElectronics::sm_LevelGroupDacs[LG_Groups][3] = {
    {DAC_DVH, DAC_DVL, DAC_VTT},        // LG_Drive
    {DAC_CVA, DAC_CVB, DAC_NULL},       // LG_Comp
    {DAC_CVA_PPMU, DAC_CVB_PPMU, DAC_NULL},     // LG_PPMU
    {DAC_V_CL_HI, DAC_V_CL_LO, DAC_V_FV},       // LG_FV
    {DAC_V_FI, DAC_NULL, DAC_NULL}      // LG_FI
};


#if defined(DEVICE_DRIVER)

const double
    CSCDpin96PinElectronics::sm_arrVoltageRange[VRs] = {
    VR_RANGE_VR0,
    VR_RANGE_VR1,
    VR_RANGE_VR2,
    VR_RANGE_IR
};
#else

const double
    CSCDpin96PinElectronics::sm_arrVoltageRange[VRs] = {
    4.0,
    8.0,
    16.0,
    2.0
};

#endif

#if defined(DEVICE_DRIVER)

CSCDpin96PinElectronics::FuncIntDblDblType CSCDpin96PinElectronics::m_arrSetDacValFuncs[DACs] = {
(FuncIntDblDblType) (&BuDPIN96CardImp::setVIH),
        (FuncIntDblDblType) (&BuDPIN96CardImp::setVIL),
        (FuncIntDblDblType) (&BuDPIN96CardImp::setVIHH),
        (FuncIntDblDblType) (&BuDPIN96CardImp::setVOH),
        (FuncIntDblDblType) (&BuDPIN96CardImp::setVOL),
        (FuncIntDblDblType) (&BuDPIN96CardImp::setPPmuVHighLimit),
        (FuncIntDblDblType) (&BuDPIN96CardImp::setPPmuVLowLimit),
        (FuncIntDblDblType) (&BuDPIN96CardImp::setVClampHi),
        (FuncIntDblDblType) (&BuDPIN96CardImp::setVClampLo),
        (FuncIntDblDblType) (&BuDPIN96CardImp::setVForce),
        (FuncIntDblDblType) (&BuDPIN96CardImp::setVFI),};

CSCDpin96PinElectronics::FuncIntDblType CSCDpin96PinElectronics::m_arrGetDacValFuncs[DACs] = {
(FuncIntDblType) (&BuDPIN96CardImp::getVIH),
        (FuncIntDblType) (&BuDPIN96CardImp::getVIL),
        (FuncIntDblType) (&BuDPIN96CardImp::getVIHH),
        (FuncIntDblType) (&BuDPIN96CardImp::getVOH),
        (FuncIntDblType) (&BuDPIN96CardImp::getVOL),
        (FuncIntDblType) (&BuDPIN96CardImp::getPPmuVHighLimit),
        (FuncIntDblType) (&BuDPIN96CardImp::getPPmuVLowLimit),
        (FuncIntDblType) (&BuDPIN96CardImp::getVClampHi),
        (FuncIntDblType) (&BuDPIN96CardImp::getVClampLo),
        (FuncIntDblType) (&BuDPIN96CardImp::getVForce),
        (FuncIntDblType) (&BuDPIN96CardImp::getVFI),};

CSCDpin96PinElectronics::FuncSetRegDataType CSCDpin96PinElectronics::m_arrSetBitStateFuncs[CPU_REGISTERS] = {
    (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setDriverDZ),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setDriverEZ),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setDriverSelDBp),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setDriverSelEnBp),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setDriverSelD),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setDriverSelEn),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setDriverSelDOr),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setDriverSelSvEn),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setDriverFastHiZEn),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setDriverHiZOverride),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setDriverSelEnOR),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setDriverDXor),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setDriverCpuXor),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setDriverSelRtD),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setDriverSelRtEn),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setDriverSelRtSv),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setDriverDrMode),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setDriverHoldD),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setDriverHoldEn),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setDriverHoldSv),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setDriverDFd),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setDriverSelDFd),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setDriverDCd),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setDriverSelDCd),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setDriverDFfea),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setDriverSelDFfea),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setDriverDCfea),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setDriverSelDCfea),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setDriverEnFd),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setDriverSelEnFd),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setDriverEnCd),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setDriverSelEnCd),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setDriverEnFfea),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setDriverSelEnFfea),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setDriverEnCfea),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setDriverSelEnCfea),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setComparatorSelMuA),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setComparatorSelMuB),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setComparatorSelChMux),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setComparatorSelCpuC),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setComparatorCpuCA),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setComparatorCpuCB),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setComparatorSelCBp),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setComparatorCaFd),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setComparatorSelCaFd),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setComparatorCaCd),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setComparatorSelCaCd),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setComparatorCaFfea),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setComparatorSelCaFfea),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setComparatorCbFd),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setComparatorSelCbFd),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setComparatorCbCd),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setComparatorSelCbCd),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setComparatorCbFfea),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setComparatorSelCbFfea),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setComparatorRingEn),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setComparatorSelCDiag),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setComparatorEnSv),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setComparatorEdgePar),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setComparatorEnDiag),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setComparatorDDiag),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setComparatorCpuPulse),
        NULL, NULL, NULL, NULL,
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setPpmuFiFv),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setPpmuMiMv),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setPpmuLoop),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setPpmuSelMu),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setPpmuSelMv),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setPpmuClEn),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setPpmuPpmuEn),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setPpmuIR),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setPpmuEnExtForce),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setPpmuEnExtSense),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setPpmuSelExtSense),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setPpmuSelExtDac),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setPpmuMuDiag),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setPpmuSelMuDiag),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setCentralMonOE),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setCentralSelMon),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setCentralCpuD),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setCentralCpuEn),
        (FuncSetRegDataType) (&CSCDPIN96PlanetATE::setCentralCpuSv)
};

CSCDpin96PinElectronics::FuncGetRegDataType CSCDpin96PinElectronics::m_arrGetBitStateFuncs[CPU_REGISTERS] = {
(FuncGetRegDataType) (&CSCDPIN96PlanetATE::getDriverDZ),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getDriverEZ),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getDriverSelDBp),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getDriverSelEnBp),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getDriverSelD),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getDriverSelEn),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getDriverSelDOr),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getDriverSelSvEn),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getDriverFastHiZEn),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getDriverHiZOverride),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getDriverSelEnOR),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getDriverDXor),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getDriverCpuXor),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getDriverSelRtD),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getDriverSelRtEn),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getDriverSelRtSv),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getDriverDrMode),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getDriverHoldD),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getDriverHoldEn),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getDriverHoldSv),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getDriverDFd),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getDriverSelDFd),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getDriverDCd),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getDriverSelDCd),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getDriverDFfea),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getDriverSelDFfea),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getDriverDCfea),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getDriverSelDCfea),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getDriverEnFd),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getDriverSelEnFd),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getDriverEnCd),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getDriverSelEnCd),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getDriverEnFfea),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getDriverSelEnFfea),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getDriverEnCfea),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getDriverSelEnCfea),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getComparatorSelMuA),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getComparatorSelMuB),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getComparatorSelChMux),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getComparatorSelCpuC),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getComparatorCpuCA),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getComparatorCpuCB),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getComparatorSelCBp),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getComparatorCaFd),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getComparatorSelCaFd),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getComparatorCaCd),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getComparatorSelCaCd),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getComparatorCaFfea),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::
                                  getComparatorSelCaFfea),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getComparatorCbFd),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getComparatorSelCbFd),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getComparatorCbCd),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getComparatorSelCbCd),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getComparatorCbFfea),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::
                                  getComparatorSelCbFfea),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getComparatorRingEn),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getComparatorSelCDiag),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getComparatorEnSv),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getComparatorEdgePar),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getComparatorEnDiag),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getComparatorDDiag),
        NULL,
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getComparatorRtCa),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getComparatorRtCb),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getComparatorPpmuCa),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getComparatorPpmuCb),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getPpmuFiFv),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getPpmuMiMv),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getPpmuLoop),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getPpmuSelMu),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getPpmuSelMv),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getPpmuClEn),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getPpmuPpmuEn),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getPpmuIR),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getPpmuEnExtForce),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getPpmuEnExtSense),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getPpmuSelExtSense),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getPpmuSelExtDac),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getPpmuMuDiag),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getPpmuSelMuDiag),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getCentralMonOE),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getCentralSelMon),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getCentralCpuD),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getCentralCpuEn),
        (FuncGetRegDataType) (&CSCDPIN96PlanetATE::getCentralCpuSv),};

#endif //EMULATOR

const int
CSCDpin96PinElectronics::sm_RangeIndex[4] = { 3, 0, 1, 2 };

const unsigned int
    CSCDpin96PinElectronics::sm_uiDacRawDataMax = 0xFFFF;




CSCDpin96PinElectronics::CSCDpin96PinElectronics(CSCInstDpin96 * pInstDpin96, unsigned int uiPin, CSCInteractDocBase* pDoc):
#if defined(DEVICE_DRIVER)
m_pDpin96Pate(pInstDpin96->Dpin96CardImpPtr()->getpPate()),
#endif
	m_pInstDpin96(pInstDpin96),
	m_uiPin(uiPin)
{
	AddDoc(pDoc);
	memset(m_uiDacValue, 0,  sizeof(m_uiDacValue));
	memset(m_iVRangeGrp, 0,  sizeof(m_iVRangeGrp));
	memset(m_uiCpuRegValues, 0,  sizeof(m_uiCpuRegValues));
}

CSCDpin96PinElectronics::~CSCDpin96PinElectronics()
{
}

void 
CSCDpin96PinElectronics::AddDoc(CSCInteractDocBase* pDoc)
{ 
	InteractDocBaseArr::iterator i;
    for (i = m_Docs.begin(); i != m_Docs.end(); ++i) 
	{
		if ((*i)==pDoc)
			return;
	}
	m_Docs.push_back(pDoc);
}

void 
CSCDpin96PinElectronics::RemoveDoc(CSCInteractDocBase* pDoc)
{ 
	InteractDocBaseArr::iterator i;
    for (i = m_Docs.begin(); i != m_Docs.end(); ++i) 
	{
		if ((*i)==pDoc)
		{
			m_Docs.erase(i);
			return;
		}
	}
	wxASSERT(0);
}
	
unsigned int 
CSCDpin96PinElectronics::ReadDacIntValue(CSCInteractDocBase* pSrcDoc, int eDac)
{
#if !defined(EMULATOR)

	double dDacValue = 0;

    DMD_TRY 
   (m_pInstDpin96->BuDpin96CardImpPtr()->*m_arrGetDacValFuncs[eDac]) (m_uiPin, dDacValue);

   m_uiDacValue[eDac] = m_pInstDpin96->Dpin96CardImpPtr()->
					convertVoltToHex((pate::VRangeSelect) m_iVRangeGrp[sm_DacLevelGroup[eDac]], dDacValue);

    DMD_CATCH
#endif

	UpdateDocsDacValue(pSrcDoc, eDac);

	return m_uiDacValue[eDac];
}

void 
CSCDpin96PinElectronics::UpdateDocsDacValue(CSCInteractDocBase* pSrcDoc, int eDac)
{
	InteractDocBaseArr::iterator i;
    for (i = m_Docs.begin(); i != m_Docs.end(); ++i) 
	{
		if((*i) != pSrcDoc)
		{
			((*i)->UpdateDacIntValue(m_uiPin, eDac, m_uiDacValue[eDac]));
		}
	}
}

void 
CSCDpin96PinElectronics::WriteDacLvlGrpRangeIndex(CSCInteractDocBase* pSrcDoc, int eDacLvlGrp, int iRangeIndex)
{
	m_iVRangeGrp[eDacLvlGrp] = iRangeIndex;

	FlashVRange(eDacLvlGrp);

	UpdateDocsDacLvlGrpRangeIndex(pSrcDoc, eDacLvlGrp);
}

int 
CSCDpin96PinElectronics::ReadDacLvlGrpRangeIndex(CSCInteractDocBase* pSrcDoc, int eDacLvlGrp)
{
	double range = 0.0;

#if !defined(EMULATOR)

    DMD_TRY 

	switch(eDacLvlGrp) {
	case LG_Drive:
		m_pInstDpin96->Dpin96CardImpPtr()->getDriveVRange(m_uiPin, range);
		m_iVRangeGrp[eDacLvlGrp] = RangeToIndex(range);
		break;
	case LG_Comp:
		m_pInstDpin96->Dpin96CardImpPtr()->getCompareVRange(m_uiPin, range);
		m_iVRangeGrp[eDacLvlGrp] = RangeToIndex(range);
		break;
	case LG_PPMU:
		m_pInstDpin96->Dpin96CardImpPtr()->getPPmuLimitVRange(m_uiPin, range);
		m_iVRangeGrp[eDacLvlGrp] = RangeToIndex(range);
		break;
	case LG_FV:
		m_pInstDpin96->Dpin96CardImpPtr()->getForceClampVRange(m_uiPin, range);
		m_iVRangeGrp[eDacLvlGrp] = RangeToIndex(range);
		break;
	case LG_FI:
		m_iVRangeGrp[eDacLvlGrp] = 3;
		break;
	default:
		wxASSERT(0);
		break;
	}
    DMD_CATCH
#endif

	UpdateDocsDacLvlGrpRangeIndex(pSrcDoc, eDacLvlGrp);

	return m_iVRangeGrp[eDacLvlGrp];
}

void 
CSCDpin96PinElectronics::UpdateDocsDacLvlGrpRangeIndex(CSCInteractDocBase* pSrcDoc, int eDacLvlGrp)
{
	InteractDocBaseArr::iterator i;
    for (i = m_Docs.begin(); i != m_Docs.end(); ++i) 
	{
		if((*i) != pSrcDoc)
			((*i)->UpdateDacLvlGrpRangeIndex(m_uiPin, eDacLvlGrp, m_iVRangeGrp[eDacLvlGrp]));
	}
}

bool
CSCDpin96PinElectronics::CheckRange(double range, double dLvl)
{
#ifdef EMULATOR
    return true;
#else // !EMULATOR

    return  range == VR_RANGE_VR0 && dLvl >= VR_MIN_VR0 && dLvl <= VR_MIN_VR0 + VR_RANGE_VR0 || 
			range == VR_RANGE_VR1 && dLvl >= VR_MIN_VR1 && dLvl <= VR_MIN_VR1 + VR_RANGE_VR1 || 
			range == VR_RANGE_VR2 && dLvl >= VR_MIN_VR2 && dLvl <= VR_MIN_VR2 + VR_RANGE_VR2 || 
			range == VR_RANGE_IR  && dLvl >= VR_MIN_IR  && dLvl <= VR_MIN_IR + VR_RANGE_IR;
#endif
}

int
CSCDpin96PinElectronics::RangeToIndex(double dRange)
{
    int i;
    int iRange = (int) dRange;

    for (i = 0; iRange > 1; i++)
        iRange >>= 1;

    return sm_RangeIndex[i - 1];
}

void 
CSCDpin96PinElectronics::FlashDacLvl(int eDac)
{
#ifndef EMULATOR
    DMD_TRY 

	double dDacValue = convertVHexToValue((EDac)eDac, m_uiDacValue[eDac]);

	(m_pInstDpin96->BuDpin96CardImpPtr()->*m_arrSetDacValFuncs[eDac])(
		m_uiPin, 
		sm_arrVoltageRange[m_iVRangeGrp[sm_DacLevelGroup[eDac]]], 
		dDacValue);
	
    DMD_CATCH
#endif
}

void 
CSCDpin96PinElectronics::FlashVRange(int eDacLvlGrp)
{

	EDac eDac = sm_LevelGroupDacs[eDacLvlGrp][0];

#ifndef EMULATOR
    DMD_TRY 

	double dDacValue = convertVHexToValue(eDac, m_uiDacValue[eDac]);

	(m_pInstDpin96->BuDpin96CardImpPtr()->*m_arrSetDacValFuncs[eDac])(
		m_uiPin, 
		sm_arrVoltageRange[m_iVRangeGrp[eDacLvlGrp]], 
		dDacValue);
	
    DMD_CATCH
#endif

}


void 
CSCDpin96PinElectronics::WriteDacIntValue(CSCInteractDocBase* pSrcDoc, int eDac, unsigned int uiDacValue)
{
    m_uiDacValue[eDac] = uiDacValue;

	FlashDacLvl(eDac);

	UpdateDocsDacValue(pSrcDoc, eDac);
}


bool
CSCDpin96PinElectronics::SetDacLevel(CSCInteractDocBase* pSrcDoc, int eDac, double dLvl, EVoltageRange eVoltageRange)
{
    bool ret = true;
	
#ifdef EMULATOR

    ret = dLvl >= -0.5 && dLvl <= +3.5;

#else // !EMULATOR

    double range = sm_arrVoltageRange[eVoltageRange];

    if (!CheckRange(range, dLvl))
        return false;
	

    DMD_TRY

	ret = (m_pInstDpin96->BuDpin96CardImpPtr()->*m_arrSetDacValFuncs[eDac]) (m_uiPin, range, dLvl);

	m_uiDacValue[eDac] = m_pInstDpin96->Dpin96CardImpPtr()->
					 convertVoltToHex((pate::VRangeSelect) eVoltageRange, dLvl);

    DMD_CATCH
#endif



	UpdateDocsDacValue(pSrcDoc, eDac);
		
    return ret;
}


wxString
CSCDpin96PinElectronics::DacValToStr(CSCDpin96PinElectronics::EDac eDac, unsigned int uiData, CSCBuCommon::EDataRadix radix)
{
    if (radix == CSCBuCommon::DATA_FLOAT) {
        double dVal = convertVHexToValue(eDac, uiData);

        return wxString::Format("%f", dVal);
    } else
        return CSCBuCommon::Uint2Str(uiData, radix);
}

double
CSCDpin96PinElectronics::convertVHexToValue(CSCDpin96PinElectronics::EDac eDac, unsigned int uiData)
{
    double dVal = 0;

#ifdef EMULATOR
    dVal = uiData * (4.0 / CSCDpin96PinElectronics::sm_uiDacRawDataMax) - 0.5;
#else //EMULATOR
    m_pInstDpin96->BuDpin96CardImpPtr()->convertVHexToValue(
		(pate::VRangeSelect) m_iVRangeGrp[sm_DacLevelGroup[eDac]], 
			uiData, dVal);
#endif //EMULATOR
    return dVal;
}

//////////////////////////////////////////////////////////////////////////

unsigned int
CSCDpin96PinElectronics::ReadCpuRegister(CSCInteractDocBase* pSrcDoc, ECpuRegister eCpuRegister)
{
#if defined(DEVICE_DRIVER)

    csc::UINT16 uiValue = 0;

    DMD_TRY
        if (!(m_pDpin96Pate->*m_arrGetBitStateFuncs[eCpuRegister])(m_uiPin, uiValue))
			printf("CSCDPIN96PlanetATE read error!");

    DMD_CATCH
		
	m_uiCpuRegValues[eCpuRegister] = uiValue;
#endif

	UpdateDocsCpuRegValue(pSrcDoc, eCpuRegister);

    return m_uiCpuRegValues[eCpuRegister];
}

void 
CSCDpin96PinElectronics::UpdateDocsCpuRegValue(CSCInteractDocBase* pSrcDoc, int eCpuRegister)
{
	InteractDocBaseArr::iterator i;
    for (i = m_Docs.begin(); i != m_Docs.end(); ++i) 
	{
		if((*i) != pSrcDoc)
		{
			((*i)->UpdateCpuRegValue(this, eCpuRegister, m_uiCpuRegValues[eCpuRegister]));
		}
	}
}

void
CSCDpin96PinElectronics::WriteCpuRegister(CSCInteractDocBase* pSrcDoc, ECpuRegister eCpuRegister, unsigned int uiData)
{
    m_uiCpuRegValues[eCpuRegister] = uiData;

	FlashCpuReg(eCpuRegister);

	UpdateDocsCpuRegValue(pSrcDoc, eCpuRegister);
}

void 
CSCDpin96PinElectronics::FlashCpuReg(int eCpuRegister)
{
#if defined(DEVICE_DRIVER)
    DMD_TRY
        if (!(m_pDpin96Pate->*m_arrSetBitStateFuncs[eCpuRegister])(m_uiPin, m_uiCpuRegValues[eCpuRegister]))
			printf("CSCDPIN96PlanetATE write error!");

    DMD_CATCH
#endif
}

unsigned int
CSCDpin96PinElectronics::getCpuRegister(ECpuRegister eCpuRegister)
{
#if defined(DEVICE_DRIVER)

    csc::UINT16 uiValue = 0;

    DMD_TRY
        if (!(m_pDpin96Pate->*m_arrGetBitStateFuncs[eCpuRegister])
            (m_uiPin, uiValue))
        printf("CSCDPIN96PlanetATE read error!");

    DMD_CATCH return uiValue;
#else
    return 0;
#endif
}

void
CSCDpin96PinElectronics::setCpuRegister(ECpuRegister eCpuRegister, unsigned int uiData)
{
#if defined(DEVICE_DRIVER)
    DMD_TRY
        if (!(m_pDpin96Pate->*m_arrSetBitStateFuncs[eCpuRegister])
            (m_uiPin, uiData))
        printf("CSCDPIN96PlanetATE write error!");

    DMD_CATCH
#endif
}



//===============================================================================
//              CSCDpin96Pins 
//===============================================================================

CSCDpin96Pins::CSCDpin96Pins(CSCInstDpin96 * pInstDpin96):
	m_pInstDpin96(pInstDpin96)
{
		m_pDpin96PEs = new CSCDpin96PinElectronics* [DPIN96_PINS];
		memset(m_pDpin96PEs, 0, DPIN96_PINS *  sizeof(CSCDpin96PinElectronics*));
}

CSCDpin96Pins::~CSCDpin96Pins()
{
	int i;
	for(i=0; i < DPIN96_PINS && m_pDpin96PEs[i]; i++)
		delete m_pDpin96PEs[i];
	
	delete [] m_pDpin96PEs;
}

CSCDpin96PinElectronics* CSCDpin96Pins::GetPinElectronics(unsigned int uiPin, CSCInteractDocBase* pDoc)
{
	wxASSERT(uiPin < DPIN96_PINS);

	if(!m_pDpin96PEs[uiPin])
	{
		m_pDpin96PEs[uiPin] = new CSCDpin96PinElectronics(m_pInstDpin96, uiPin, pDoc);
	}
	else
		m_pDpin96PEs[uiPin]->AddDoc(pDoc);
		
	return m_pDpin96PEs[uiPin];
}
