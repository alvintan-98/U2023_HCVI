#include "CardImpBase.h"
#include "CException.h"
#include <iostream>
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"


using namespace std;
using namespace csc;
using namespace LTXC;

CSCCardImpBase::CSCCardImpBase(
    Core::InstrumentInfo const * instInfo,
    UINT32 slot,
    teInstrumentType instrumentType,
    string &resName) :
    m_uiSlot(slot),
    m_uiInstrumentType(instrumentType),
    m_strResourceName(resName),
    m_instInfo(instInfo?*instInfo:Core::InstrumentInfo::getNullInfo()),
    m_dmdBus(instInfo?instInfo->getInstr().getBus().getRegisterBus("DmdBus"):Core::RegisterBus::getNullBus())
{
}

//##ModelId=40FD916B003C
CSCCardImpBase::CSCCardImpBase ():
   m_uiSlot(0),
   m_uiInstrumentType(csc::keInstrumentType_empty),
   m_strResourceName(""),   
   m_instInfo(Core::InstrumentInfo::getNullInfo()),
   m_dmdBus(Core::RegisterBus::getNullBus())
{
}
//##ModelId=40FD916B005B
CSCCardImpBase::~CSCCardImpBase()
{

}

//##ModelId=40FD916B004E
CSCCardImpBase::CSCCardImpBase(CSCCardImpBase &cardImp) :
    m_instInfo(cardImp.m_instInfo),
	m_dmdBus(cardImp.m_dmdBus)
{
    m_uiSlot           = cardImp.m_uiSlot;
    m_uiInstrumentType = cardImp.m_uiInstrumentType;
    m_strResourceName  = cardImp.m_strResourceName;
}


//##ModelId=40FD916B006E
csc::UINT32 CSCCardImpBase::getSlot()
{
    return m_uiSlot;
}
csc::VecMemAddr CSCCardImpBase::getVMemDepth()
{
    return ((csc::VecMemAddr)0);
}
//##ModelId=40FD916B006B
bool CSCCardImpBase::startSequencer()
{
    cout << "Error:: !!" << endl;
    return false;
}


//##ModelId=40FD916B005C
void CSCCardImpBase::enableTrigIn()
{

                      
}

//##ModelId=40FD916B005E
void CSCCardImpBase::enableTrigOut()
{

}

//##ModelId=40FD916B0060
void CSCCardImpBase::disableTrigOut()
{

}
	    
//##ModelId=411BF255019F
void CSCCardImpBase::setStopOnFail(bool bStop)

{
}

//##ModelId=411BF25501DB
bool CSCCardImpBase::isStopOnFail()

{
	return false;
}



bool CSCCardImpBase::loadJobWideSignalMap(char *&arrJobSigMap, csc::UINT32 uiWidth, csc::UINT32 uiDepth)
{
  return false;
}

csc::UINT32 CSCCardImpBase::getCaptureCycleCount()
{
  return 0;
}

bool CSCCardImpBase::getSeqRunStatus(bool &status)
{
  status = false;
  return true;
}
