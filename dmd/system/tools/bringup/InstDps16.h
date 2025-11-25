// InstDps16.h: interface for the CSCInstDps16 class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_INSTDPS16_H__31760893_F356_4E54_A549_F1A91925CBD2__INCLUDED_)
#define AFX_INSTDPS16_H__31760893_F356_4E54_A549_F1A91925CBD2__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Instrument.h"

//-------------------------------------------------------------------------------
//              CSCInstDps16
//-------------------------------------------------------------------------------

class CSCInstDps16:public CSCInstrument
{
    DECLARE_DYNAMIC_CLASS(CSCInstDps16)

  public:
    static int InstDps16Count()
    {
        return m_iInstDps16s;
    }

  private:
    static int m_iInstDps16s;

  public:
    CSCInstDps16();

	virtual CSCBuCommon::EInstrumentType InstrumentType() {return CSCBuCommon::IT_DPS16;}; 

#if defined(DEVICE_DRIVER)
    CSCInstDps16(unsigned int uiBoaedIndex,
                 const CSCTHConfigMap::SlotConfigMap & slotConfigMap);
#endif //DEVICE_DRIVER

    virtual ~ CSCInstDps16();


  public:
    virtual bool InstSendMessage(CSCInstMessage * pInstMsg);

};

#endif // !defined(AFX_INSTDPS16_H__31760893_F356_4E54_A549_F1A91925CBD2__INCLUDED_)
