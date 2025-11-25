// Dpin96CntrRes.h: interface for the CSCDpin96CntrRes class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_DPIN96CNTRRES_H__DA4F529C_51DD_4902_997F_D8106660438E__INCLUDED_)
#define AFX_DPIN96CNTRRES_H__DA4F529C_51DD_4902_997F_D8106660438E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CSCInstDpin96;

class CSCDpin96CntrRes
{
  public:
    CSCDpin96CntrRes(CSCInstDpin96 * pInstDpin96);
    virtual ~ CSCDpin96CntrRes();

    enum EPeGroup
    {
        PE_GROUP_0 = 0x1,
        PE_GROUP_1 = 0x2,
        PE_GROUP_2 = 0x4,
        PE_GROUP_3 = 0x8,
    };

    enum EAdcCalRlyRes
    {
        OHMS_NULL = 0,

        S_OHMS_1_MEG = 0x1,
        F_OHMS_1_MEG = 0x2,
        S_OHMS_249_K = 0x4,
        F_OHMS_249_K = 0x8,
        S_OHMS_62_K = 0x10,
        F_OHMS_62_K = 0x20,
        S_OHMS_16_K = 0x40,
        F_OHMS_16_K = 0x80,
        S_OHMS_3_9_K = 0x100,
        F_OHMS_3_9_K = 0x200,
        S_OHMS_1_K = 0x400,
        F_OHMS_1_K = 0x800,
        S_OHMS_255 = 0x1000,
        F_OHMS_255 = 0x2000,
        S_OHMS_64 = 0x4000,
        F_OHMS_64 = 0x8000,
    };

    enum EAdcRelay
    {
        Supply_13_2V = 0x1,
        Supply_9V = 0x2,
        Supply_7V = 0x4,
        Supply_3_3V = 0x8,
        Supply_2_5V = 0x10,
        Supply_2V = 0x20,
        Supply_1_8V_Om0 = 0x40,
        Supply_1_8V_Om1 = 0x80,

        Supply_1_5V = 0x100,
        Supply__3_3V = 0x200,
        Supply__12V = 0x400,
        Supply_3_3V_BP = 0x800,
        Supply_2_5V_BP = 0x1000,
        Supply_1_8V_BP = 0x2000,
        Logical_Zero = 0x4000,
        Analog_GND = 0x8000,

        CAL_FH = 0x10000,
        CAL_SH = 0x20000,
        CAL_FL = 0x40000,
        CAL_SL = 0x80000,
        MON = 0x100000,
        OM_DIODE0 = 0x200000,
        OM_DIODE1 = 0x400000,
        CAL_DAC = 0x800000,
    };

    void setPPmuBankRelay(const bool state, EPeGroup iRelay);

    void setADCRelay(const bool state, int iRelay);


    void setCalResRelays(const bool state, EAdcCalRlyRes relayForce,
                         EAdcCalRlyRes relaySense);

    void setBPCalBusRelay(const bool state);
    bool getBPCalBusRelay();

    void setVRefVolt(unsigned int uiCalDac);
    bool getVRefVolt(unsigned int &uiCalDac);

    bool getADCMeasResult(unsigned int &uiMeasResult);

    void FormHW(int &iIC_PE_GRP_SEL,
                int &iANS_ADC_IN_RLY_CNTL,
                int &iANS_ADC_CAL_RLY_CNTL,
                bool & bBI_CAL_BUS_RLY,
                unsigned int &uiANS_DAC, unsigned int &uiANS_ADC_DAT);

    void ToHW(int iIC_PE_GRP_SEL,
              int iANS_ADC_IN_RLY_CNTL,
              int iANS_ADC_CAL_RLY_CNTL, bool bBI_CAL_BUS_RLY, int iANS_DAC);


  private:
    void setPPmuBankRelays(unsigned int state);
    unsigned int getPPmuBankRelays();

    void setADCRelays(unsigned int state);
    unsigned int getADCRelays();

    void setCalResRelays(unsigned int state);
    unsigned int getCalResRelays();

    void startADCConversion();

  private:
      CSCInstDpin96 * m_pInstDpin96;

#ifdef EMULATOR
    int m_IC_PE_GRP_SEL;
    int m_ANS_ADC_IN_RLY_CNTL;
    int m_ANS_ADC_CAL_RLY_CNTL;
    bool m_BI_CAL_BUS_RLY;
    int m_ANS_DAC;
    int m_ANS_ADC_DAT;
#endif                          // EMULATOR
};


#endif // !defined(AFX_DPIN96CNTRRES_H__DA4F529C_51DD_4902_997F_D8106660438E__INCLUDED_)
