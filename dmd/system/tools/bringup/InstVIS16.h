#pragma once
// InstVIS16.h: interface for the CSCInstVIS16 class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_INSTVIS16_H__D074BE35_6DBE_4E21_8C1D_AAD2B41B2D22__INCLUDED_)
#define AFX_INSTVIS16_H__D074BE35_6DBE_4E21_8C1D_AAD2B41B2D22__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Instrument.h"
class CSCVIS16Type;

class CSCInstVIS16 : public CSCInstrument  
{
	DECLARE_DYNAMIC_CLASS(CSCInstVIS16)
		
public:
    static int InstVIS16Count()
    {
        return m_iInstVIS16s;
    }
	
private:
    static int m_iInstVIS16s;
	
public:
    CSCInstVIS16();
    CSCInstVIS16(unsigned int uiBoardIndex, int iSlot);
    virtual ~ CSCInstVIS16();
	
	virtual CSCBuCommon::EInstrumentType InstrumentType() {return CSCBuCommon::IT_VIS16;}; 

   enum StMux {StMuxNone, StP3V3, StP2V5, StP1V8, StP1V2, StPCI_GND,
                       StP72V, StP36V, StP24V, StN72V, StN36V, StN24V,
                       StP15V0, StN15V0, StP6V0, StREF2V5, StSPCAL, StDAC_CH0,
                       StN6V0_CH0_3, StN6V0_CH4_7, StN6V0_CH8_11,
                       StN6V0_CH12_15, StREF3V0};

	enum EDMMToCalSBus
	{
		hiFOn		= 0x01, 
		hiSOn		= 0x02, 
		hiGuardOn	= 0x04,
		loFOn		= 0x08, 
		loSOn		= 0x10, 
		loGuardOn	= 0x20
	};

   enum StCalLoad {StLoadNone, St10R, St100R, St1K, St10K, St1M, St10M};

public:
	
#if !defined(EMULATOR)
public:
    CSCInstVIS16(unsigned int uiBoaedIndex,	const CSCTHConfigMap::SlotConfigMap & slotConfigMap, int iBoardInd);

	csc::SignalID channelToSignal(csc::UINT32 channel);
	
	static int getNumberOfVis16Instruments();
	static void loadDiagonalResMap();
	
    static int CreateVIS16Type();
	
	static CSCVIS16Type * VIS16TypePtr() {return m_pVIS16Type;};
				
	
private:
	static CSCVIS16Type *m_pVIS16Type;

    int m_iBoardInd;

#else

private:
	StMux m_StMux;

	bool m_bStMuxToCalBus;

    unsigned int m_uiDMMToCalSBus;
	
#endif //DEVICE_DRIVER

};

//-------------------------------------------------------------------------------
//              CSCVisChnl 
//-------------------------------------------------------------------------------

class CSCVisChnl
{
public:
	CSCVisChnl(CSCInstVIS16 *pInstVIS16, unsigned int uiChnl);


public:
    enum ESupply {S24, S32, S72};

    enum EVRange {V2, V6, V20, V60};

	enum EIRange {I300n, I3u, I300u, I3m, I30m, I100m, I300m};

	enum EGateState {On, Off, External, Timer};

	enum ETiming {VerySlow, Slow, Fast, VeryFast};

	enum EMeasMode  {Voltage, Current, DiffVM, ST_MUX};
	
	enum EDiffVRange {DiffV20m, DiffV200m, DiffV2, DiffV10};

	enum EMeasFilter {F_1Hz, F0Hz, F5kHz, F21kHz};

// Main Panel

	void setPosSupply(ESupply supp);
	ESupply getPosSupply();

	void setNegSupply(ESupply supp);
	ESupply getNegSupply();

	void setVRange(EVRange range);
	EVRange getVRange(); 

	void setVForce(double vForce);
	double getVForce(); 

	void setIClampRange(EIRange eRange);
	EIRange getIClampRange();

	void setIPosClamp(double clamp);
	double getIPosClamp();

	void setINegClamp(double clamp);
	double getINegClamp();


	void setOGateHigh(EGateState state);
	EGateState getOGateHigh();

	void setOGateLow(EGateState state);
	EGateState getOGateLow();


	void setVGate(EGateState state);
	EGateState getVGate();

	void setIGate(EGateState state);
	EGateState getIGate();
	
	void setMGate(EGateState state);
	EGateState getMGate();
	
	void setSlewRate(ETiming rate);
	ETiming getSlewRate();

	void setSettlingTime(ETiming rate);
	ETiming getSettlingTime();

	void setLinkFS(bool bLinkFS);
	bool getLinkFS(); 
	
	void setClampFS(bool bClampFS);
	bool getClampFS();

//  Measurment Panel
	
	void setMeasMode(EMeasMode source);
	EMeasMode getMeasMode();

	void setDiffVMRange(EDiffVRange range);
	EDiffVRange getDiffVMRange();
		
	void setMeasFilter(EMeasFilter eMeasFilter);
	EMeasFilter getMeasFilter();

	void setMultiple(csc::UINT32 sampleCount);
	csc::UINT32 getMultiple();

	void setPeriods(csc::UINT32 periodCount);
	csc::UINT32 getPeriods();

	void setDelay(double delay);
	double getDelay();

	void setSampleFrequency(double frequency);
	double getSampleFrequency();

	double Measure();

// Comparator Panel

   void setVOH(wxString strRange, double voh);
   double getVOH();

   void setVOL(wxString strRange, double vol);
   double getVOL();

   void setIOH(wxString strRange, double ioh);
   double getIOH();

   void setIOL(wxString strRange, double iol);
   double getIOL();

   unsigned int getCompState();

// Selftest Panel




protected:

public:
	static const double sm_dSupplies[];
	static const double sm_dRanges[];
	static const double sm_dDiffVRange[];
	static const double sm_dMeasFilter[];
	static const double sm_dIRanges[];

	static const char* sm_dVRangesStr[4];
	static const char* sm_dIRangesStr[7];

private:
	CSCInstVIS16 *m_pInstVIS16;

#if defined(EMULATOR)
	
	ESupply m_PosSupp;

	ESupply m_NegSupp;

	EVRange m_vRange;

	double m_dVForce;

	EIRange m_eIRange;
	
	double m_dIPosClamp;

	double m_dINegClamp;

	EGateState m_OGateHigh;

	EGateState m_OGateLow;

	EGateState m_VGate;

	EGateState m_IGate;

	EGateState m_MGate;

	ETiming m_SlewRate;

	ETiming m_SettlingTime;

	bool m_bLinkFS;

	bool m_bClampFS;

	EMeasMode m_eMeasMode;
	
	EDiffVRange m_eDiffVRange;

	EMeasFilter m_eMeasFilter;

	csc::UINT32 m_Multiple;
	
	csc::UINT32 m_Periods;
	
	double m_dDelay;
	
	double m_dFequency; 

	double m_dVOH; 

	double m_dVOL; 

	double m_dIOH; 

	double m_dIOL; 

#else
	CSCVIS16Type * VIS16TypePtr();

	csc::SignalID m_sigID;
#endif

};

#endif // !defined(AFX_INSTVIS16_H__D074BE35_6DBE_4E21_8C1D_AAD2B41B2D22__INCLUDED_)
