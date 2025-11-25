#pragma once
// Instrument.h: interface for the CSCInstrument class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_INSTRUMENT_H__D0018E88_45D2_498B_A236_8FA480245319__INCLUDED_)
#define AFX_INSTRUMENT_H__D0018E88_45D2_498B_A236_8FA480245319__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifdef _MSC_VER
#pragma warning ( disable : 4786)
#endif

#include <string>
#include <list>
#ifdef BU_WXWIN_2_8
#include <iostream>
#endif

#include <wx/object.h>

#include "BuCommon.h"
#include "wx/string.h"

#if defined(DEVICE_DRIVER)

#include "idTranslations.h"
#include "CSCTHConfigMap.h"
#include "testerbus/manager/TesterBusIf.h"

class CSCBoardStatusServer;

#endif //DEVICE_DRIVER

#ifdef EMULATOR

#define  DMD_TRY
#define  DMD_CATCH

#else

#define  DMD_TRY                          \
      try                                    \
      {

#define  DMD_CATCH                           \
      }                                      \
      catch (CSCErrorException  &e)          \
      {                                      \
         std::cerr << e.getMessage().c_str();           \
         std::cerr << e.getInternalMessage().c_str();      \
         exit(0);                            \
      }                                      \
      catch (std::exception  &e)             \
      {                                      \
         std::cerr << e.what() << std::endl; \
         exit(0);                            \
      }
#endif

class CSCDpin96Write;
class CSCBuTester;
class CSCRegCommand;
class CSCInstMessage;

class CSCInstrument:public wxObject
{
    DECLARE_DYNAMIC_CLASS(CSCInstrument)

  public:
    static int InstrumentCount()
    {
        return m_iInstruments;
    }

  private:
    static int m_iInstruments;

  public:
    CSCInstrument();
    CSCInstrument(unsigned int uiBoaedIndex);

    virtual ~ CSCInstrument();
  
  //csc::teInstrumentType InstrumentType();
	virtual CSCBuCommon::EInstrumentType InstrumentType(){return CSCBuCommon::IT_Unknown;}; 
	
	virtual const char* InstrumentTypeName(); 

  public:
    class Register {
      public:

        Register(unsigned int uiAddr, unsigned int uiData)
        : m_uiAddr(uiAddr), m_uiData(uiData)
        {
        };

      public:
        unsigned int m_uiAddr;
        unsigned int m_uiData;
    };
    typedef std::list < Register > RegList;

    enum EBitfieldWrMode
    {
        READ_MODIFY_WRITE,
        USE_LOCAL_CACHE,
        //USE_GLOBAL_CACHE,
    };


    virtual bool RegBitfield(int iRegInd){return false;};

    virtual unsigned int BitfieldData(unsigned int uiRegData, int riRegInd){return uiRegData;};

    virtual bool RegAddrByName(int iSecInd, char *psRegName, int &riRegInd,
                               unsigned int &ruiRegAddr);

    virtual bool RegRdOnly(int iRegInd){assert(0); return false;};;

    virtual unsigned int GetRegSize(int iRegInd);

	virtual int RegIndex(const char *pchName){assert(0); return -1;};
	
    virtual unsigned int GetRegMaxValue(int iRegInd){assert(0); return 0;};
	
	virtual wxString SectionName(int iSectInd){assert(0); return "";};
   
	virtual int  FindSectInd(const char *chSectionName){assert(0); return -1;};

    virtual void MemRead( unsigned int& uiRdData, int iSectInd, 
							int iRegInd, unsigned int uiOffset=0) {assert(0);};

    virtual unsigned int MemWrite( unsigned int uiWrData, int iSectInd,
							int iRegInd, unsigned int uiOffset=0) {assert(0);return 0;};


    virtual unsigned int WriteChnlMem(	unsigned int uiWrData, int iSectInd, 
										int iRegInd, unsigned int uiOffset,
										unsigned char ucVpin) {assert(0);return 0;};
	
    virtual unsigned int ReadChnlMem( int iSectInd, int iRegInd, unsigned int uiOffset,
                                       unsigned char ucVpin) {assert(0);return 0;};

    virtual unsigned int WriteChnlReg( unsigned int uiWrData, int iSectInd,
										int iRegInd, unsigned char ucVpin) {assert(0);return 0;};

    virtual unsigned int ReadChnlReg(int iSectInd, int iRegInd, 
										unsigned char ucVpin) {assert(0);return 0;};


    virtual unsigned int ChnlRegRd(int iSectInd){return ~0U;};

    virtual void ChnlRegWr(unsigned int uiData, int iSectInd){};


#ifdef EMULATOR
    virtual bool GetAddressData(unsigned int uiAddr, unsigned int *&puiData,
                                unsigned char ucVpin = ((unsigned char) -1));
#endif //EMULATOR

    virtual bool ReadL(unsigned int uiAddr, unsigned int &uiRdData,
                       unsigned int &uiPrevData);

    virtual bool ScriptRL(CSCRegCommand * pCmd);
    virtual bool CmdWriteL(unsigned int uiAddr, unsigned int uiOffset,
                           unsigned int uiData);

    virtual bool ScriptRdPlx(CSCRegCommand * pCmd);

  public:
    static void SetTester(CSCBuTester * pTester)
    {
        m_pTester = pTester;
    };
    static CSCBuTester *GetTester()
    {
        return m_pTester;
    };

    static const unsigned int m_uiPrev;

  public:
    virtual bool InstSendMessage(CSCInstMessage * pInstMsg) {
        return false;
    };

#ifdef STATUS_MAILBOX

    virtual bool HasStatusMailbox()
    {
        return false;
    };

    virtual bool getBusMasteringState()
    {
        return false;
    };
    virtual void setBusMasteringState(bool bEnable)
    {
    };

    virtual void FaultNamesArr(const char **&pchFaultNames, int &iFaults)
    {
    };

    virtual void GenFault(int iFault)
    {
    };

#if defined(DEVICE_DRIVER)
    CSCBoardStatusServer *getBoardStatusServer()
    {
        return m_pBoardStatusServer;
    };
    void setBoardStatusServer(CSCBoardStatusServer * pBoardStatusServer)
    {
        m_pBoardStatusServer = pBoardStatusServer;
    };

  private:
    CSCBoardStatusServer * m_pBoardStatusServer;
#endif 

#endif	//STATUS_MAILBOX
////////////////////////////////////////////////////////////////////////////


  protected:
    void WriteL(unsigned int uiAddr, unsigned int ulWrData);

    void ReadDevice(unsigned int uiAddr, unsigned int &uiRdData,
                    unsigned int uiPrevData);

  protected:
    static EBitfieldWrMode m_eBitfieldWrMode;
    static CSCBuTester *m_pTester;

  private:
    RegList m_RegList;

#if defined(DEVICE_DRIVER)

  public:
    CSCInstrument(unsigned int uiBoaedIndex,
                  const CSCTHConfigMap::SlotConfigMap & slotConfigMap);


    int getModule()
    {
        LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
        int module;
        translator.systemSlot2physicalCageSlot(m_SlotConfigMap.get_m_slot(), module);
        return module;
    }
    int getSlot()
    {
        return m_SlotConfigMap.get_m_slot();
    }

    const LTXC::Core::InstrumentInfo * GetInstrumentInfo() {
        return m_instInfo;
    };

	const CSCTHConfigMap::SlotConfigMap& GetSlotConfigMap(){
		return m_SlotConfigMap;
	}

  protected:
    CSCTHConfigMap::SlotConfigMap m_SlotConfigMap;

  protected:
    virtual void DeviceReadL(unsigned int uiAddr, unsigned int &uiRdData);
    virtual void DeviceWriteL(unsigned int uiAddr, unsigned int uiWrData);

    void PciConfigRegRead(unsigned int uiAddr, unsigned int &uiRdData,
                          unsigned int uiBytes);
    void PciConfigRegWrite(unsigned int uiAddr, unsigned int uiWrData,
                           unsigned int uiBytes);

#else
  public:
    CSCInstrument(unsigned int uiBoardIndex, int iSlot);

    int getModule()
    {
        return m_iSlot / 10;
    }
    int getSlot()
    {
        return m_iSlot;
    }

  private:
    int m_iSlot;

#endif //DEVICE_DRIVER

  public:

	bool readPlxReg(unsigned int address, unsigned int& data);

	bool writePlxReg(unsigned int address, unsigned int data);

  public:
    unsigned int BoardOrdinalIndex()
    {
        return m_uiBoardOrdinalIndex;
    };

  private:
    unsigned int m_uiBoardOrdinalIndex;

  public:
    virtual int FindInstSrciptFunc(const char *strFuncName){return -1;};
	virtual int SrciptFuncType(int iFuncInd){assert(0); return -1;};
	virtual bool ScriptFuncCall(int iFuncInd, UArgType * parrFuncArgs){assert(0); return false;};

  protected:
    LTXC::Core::InstrumentInfo const * m_instInfo;
    LTXC::Core::RegisterBus & m_dmdBus;
    LTXC::Core::RegisterBus & m_pciBus;
    LTXC::Core::RegisterBus & m_plxBus;
};

//-------------------------------------------------------------------------------
//              CSCInstMessage
//-------------------------------------------------------------------------------


class CSCInstMessage
{
  public:
    CSCInstMessage();
    virtual ~ CSCInstMessage();

  public:
    void setModifiers(unsigned char ucModifiers)
    {
        m_Modifiers = ucModifiers;
    };
    unsigned char getModifiers()
    {
        return m_Modifiers;
    };

    void setOpcode(unsigned char ucOpcode)
    {
        m_Opcode = ucOpcode;
    };
    unsigned char getOpcode()
    {
        return m_Opcode;
    };

    void setInstType(unsigned char ucInstType)
    {
        m_InstType = ucInstType;
    };
    unsigned char getInstType()
    {
        return m_InstType;
    };

    void setInstRev(unsigned char ucInstRev)
    {
        m_InstRev = ucInstRev;
    };
    unsigned char getInstRev()
    {
        return m_InstRev;
    };

    void setGroupNum(unsigned int ucGroupNum)
    {
        m_GroupNum = ucGroupNum;
    };
    unsigned int getGroupNum()
    {
        return m_GroupNum;
    };

    void setOperands(std::list < unsigned int >&smOperands);
    void getOperands(unsigned int *&pOperands, unsigned int &nOperands)
    {
        pOperands = m_pOperands;
        nOperands = m_nOperands;
    };


  private:
    unsigned char m_Modifiers;  // 8 bits
    unsigned char m_Opcode;     // 8 bits
    unsigned char m_InstType;   // 8 bits
    unsigned char m_InstRev;    // 8 bits
    unsigned int m_GroupNum;    // 16 bits
    unsigned int *m_pOperands;
    unsigned int m_nOperands;

  private:
    CSCInstMessage(const CSCInstMessage &);
    CSCInstMessage & operator=(const CSCInstMessage &);
};



#endif // !defined(AFX_INSTRUMENT_H__D0018E88_45D2_498B_A236_8FA480245319__INCLUDED_)
