#pragma once
// InstDIBU.h: interface for the CSCInstDIBU class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_INSTDIBU_H__BD1C3C70_9953_4A9A_BF0C_A266F6752E42__INCLUDED_)
#define AFX_INSTDIBU_H__BD1C3C70_9953_4A9A_BF0C_A266F6752E42__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Instrument.h"

#include <vector>

#if defined(DEVICE_DRIVER)
#include "CSCBpmDiagSetGet.h"
#include <string>
#include <map>
#endif

#define DIBU_FUNCS_NUM             32
#define DIBU_EVENTS_NUM            11
#define BPM_TARGET_INSTRUMENTS     10 
#define BPM_TARGET_EVENTS		   10 
#define BPM_TARGET_MODULES			4 


class CSCInstDIBU : public CSCInstrument  
{
    DECLARE_DYNAMIC_CLASS(CSCInstDIBU)

  public:
    static int InstDIBUCount()
    {
        return m_iInstDibus;
    };

    enum EBPM_EVENTS
    {
#ifdef EMULATOR
        eThmbInstrumentNumber = 10,
        eLogicalEventSrcInstrument =eThmbInstrumentNumber + 1,
        eGroundSrcInstrument = eLogicalEventSrcInstrument + 1,
        eNumberOfThmbEvents = 15,
#else
        eThmbInstrumentNumber = CSC::Services::c_thmbInstrumentNumber,
        eLogicalEventSrcInstrument = CSC::Services::c_LogicalEventSrcInstrument,
        eGroundSrcInstrument = CSC::Services::c_GroundSrcInstrument,
        eNumberOfThmbEvents = CSC::Services::c_NumberOfThmbEvents,
#endif
    };

  private:
    static int m_iInstDibus;

  public:
    CSCInstDIBU();
    CSCInstDIBU(unsigned int uiBoardIndex, int iSlot);

	virtual CSCBuCommon::EInstrumentType InstrumentType() {return CSCBuCommon::IT_DIBU;}; 

#if defined(DEVICE_DRIVER)
    CSCInstDIBU(unsigned int uiBoaedIndex,
				const CSCTHConfigMap::SlotConfigMap & slotConfigMap);

	CSC::Services::Dibu::DIBUCardImp* getDibuCardImp (int iModule);//AA.	

#endif //DEVICE_DRIVER

    virtual ~ CSCInstDIBU();

	struct EventRouting
    {
        unsigned int srcInst;
        unsigned int srcEvnt;
		unsigned int DelayCount;
		bool Synch;
    };

#if defined(EMULATOR)
private:
    EventRouting m_TargInstEvents[BPM_TARGET_MODULES][BPM_TARGET_INSTRUMENTS][BPM_TARGET_EVENTS];
	unsigned int m_uiLogicEventData[BPM_TARGET_MODULES][DIBU_FUNCS_NUM][DIBU_EVENTS_NUM];
#endif//EMULATOR

public:
  void SetLogicEventData(unsigned int uiModule, unsigned int uiValue,  int iLogicFunc, int iInpEvent);
  void GetLogicEventData(unsigned int uiModule, unsigned int& uiValue,  int iLogicFunc, int iInpEvent);
  unsigned int SetLogicEventBit(unsigned int uiModule, bool bValue,  int iLogicFunc, int iSlot, int iEvent);

  bool GetStateTHMB(){return m_bTHMB;}
  void SetStateTHMB(bool bActive){ m_bTHMB = bActive;}

  int NumTHMBEvents(){return m_iThmbEvents;};
  

  // check if we have the star backplane or bus backplane. The event routing and logical events 
  // are associated with the star backplane only.				  
  bool IsBackPlaneStarBackPlane(){return m_bStarBP;};

  void setOneEventsRouting(unsigned int   targetEvent,
                           unsigned int   sourceInst,
                           unsigned int   sourceEvent );

  void getOneEventsRouting(unsigned int   targetEvent,
                           unsigned int&  sourceInst,
                           unsigned int&  sourceEvent );

  void setCurrTarg(int iCurrTarg) {m_iCurrTarg = iCurrTarg;};

  int getCurrTarg() {return m_iCurrTarg;};

  void setCurrModule(unsigned int uiCurrModule) {m_uiCurrModule = uiCurrModule;};
  unsigned int  getCurrModule() {return m_uiCurrModule;};

  static void getModules ( std::vector<unsigned int>& modules );

  void setOneEventsDelay( unsigned int uiEvent, unsigned int uiDelayCount );
  void getOneEventsDelay( unsigned int uiEvent, unsigned int& uiDelayCount );

  void setSyncModeOfAnEventGoingToAnInstruemnt( unsigned int uiEvent, bool  bSynch );
  void getSyncModeOfAnEventGoingToAnInstruemnt( unsigned int uiEvent, bool& bSynch );

  bool get10MHzClkPwEnState();
  void set10MHzClkPwEnState(bool bState);
  bool get400MHzClkPwEnState();
  void set400MHzClkPwEnState(bool bState);

public:

 private:

#if !defined(EMULATOR)
   CSC::Diag::Dibu::CSCBpmDiagSetGet* m_pBpmSetGet; 
#endif

#if defined(DEVICE_DRIVER)
	CSC::Services::Dibu::DIBUCardImp* m_pDibuCardImp[4];//AA.
#endif

   bool m_bStarBP;
   bool m_bTHMB;
   int m_iThmbEvents;

   // checks if this is a dual bucket system.
   bool m_bDualBucket;
   int m_iCurrTarg;
   unsigned int m_uiCurrModule;
};

//---------------------------------------------------------------------------
// 	CSCInstOdd
//---------------------------------------------------------------------------

class CSCInstOdd : public CSCInstrument  
{
    DECLARE_DYNAMIC_CLASS(CSCInstOdd)

  public:
    static int InstOddCount()
    {
        return m_iInstOdds;
    };

  private:
    static int m_iInstOdds;

  public:
    CSCInstOdd();
    CSCInstOdd(unsigned int uiBoardIndex, int iSlot);
    ~CSCInstOdd();

	virtual CSCBuCommon::EInstrumentType InstrumentType() {return CSCBuCommon::IT_ODD;}; 

#if defined(DEVICE_DRIVER)
    CSCInstOdd( const CSCTHConfigMap::SlotConfigMap & slotConfigMap, unsigned int unit);

private:
	unsigned int m_unit;

#endif //DEVICE_DRIVER
};

#endif // !defined(AFX_INSTDIBU_H__BD1C3C70_9953_4A9A_BF0C_A266F6752E42__INCLUDED_)
