#include <assert.h>
#include "LowSpeedModeData.h"
#include "PinList.h"

LowSpeedModeData::LowSpeedModeData()
{
    Init();
	
    m_dspSendPins = new PinList;
    m_regSendPins = new PinList;
}

// copy
LowSpeedModeData::LowSpeedModeData(const LowSpeedModeData &lsmData)
{
    Init();
	
	m_loopCounterMode = lsmData.m_loopCounterMode;
	SetDspSendPins(lsmData.m_dspSendPins);
	SetRegSendPins(lsmData.m_regSendPins);	
}

LowSpeedModeData::LowSpeedModeData(istream *in, MsgList *ml)
{
	Init();
	m_dspSendPins = new PinList(in, ml);
	if (ml->AddedMsgs())
		return;
		
	m_regSendPins = new PinList(in, ml);
	if (ml->AddedMsgs())
		return;			

	uint32_t n;
	if (BinaryFile::Read32BitLong(in, &n)){
		m_loopCounterMode = (LoopCounterMode) n;
	}
	else {
	    NewErrorMsg(msg, "Vector Block - ");
	    AddMsgType(msg);
	    msg += "unable to read loop counter reset mode - aborting";
	    ml->AddMsg(msg);
	    return;
	}
}

void LowSpeedModeData::Init(void)
{
	m_loopCounterMode = LC_MODE_NOT_SET;
	m_dspSendPins   = (PinList*)0;
	m_regSendPins   = (PinList*)0;
}


LowSpeedModeData::~LowSpeedModeData()
{
    if (m_dspSendPins) {
        delete m_dspSendPins;
        m_dspSendPins = (PinList*) 0;
    }

    if (m_regSendPins) {
        delete m_regSendPins;
        m_regSendPins = (PinList*) 0;
    }
}


void LowSpeedModeData::Append(LowSpeedModeData* vbData, MsgList* ml)
{
    const Pin* pin;

	pin = vbData->GetDspSendPins()->FirstPin();
	while (pin) {
		if ( !m_dspSendPins->FindPin(pin->Value()) )
			m_dspSendPins->AddPin(pin->Value());

		pin = (const Pin*) pin->Next();
	}

	pin = vbData->GetRegSendPins()->FirstPin();
	while (pin) {
		if ( !m_regSendPins->FindPin(pin->Value()) )
			m_regSendPins->AddPin(pin->Value());
		
		pin = (const Pin*) pin->Next();
	}

	LoopCounterMode lcMode = vbData->GetLoopCounterMode(); 
	if (m_loopCounterMode == LC_MODE_NOT_SET) {
		m_loopCounterMode = lcMode;
	}
	else if (lcMode != LC_MODE_NOT_SET && m_loopCounterMode != lcMode && ml) {
		NewErrorMsg(msg, "loop counter mode has already been set to '");
		AddMsgType(msg);
		if (m_loopCounterMode == LC_MODE_RESET)
			msg += "RESET' by using LCRn opcode.";
		else
			msg += "NO RESET' by using LCn opcode.";
		msg += "\n\tCombining both LCn and LCRn opcodes in one pattern is not allowed.";
		ml->AddMsg(msg);
	}	
}

void LowSpeedModeData::UpdateFromPatternData(LowSpeedModeData* patternData)
{
	const Pin* pin = patternData->GetDspSendPins()->FirstPin();
	while (pin) {
		if ( !m_dspSendPins->FindPin(pin->Value()) )
			m_dspSendPins->AddPin(pin->Value());

		pin = (const Pin*) pin->Next();
	}
}

LowSpeedModeData& LowSpeedModeData::operator=(const LowSpeedModeData &lsmData)
{
	if(this == &lsmData)
		return *this;
	if (m_dspSendPins)
		delete m_dspSendPins;
	m_dspSendPins = new PinList(*lsmData.m_dspSendPins);

	if (m_regSendPins)
		delete m_regSendPins;
	m_regSendPins = new PinList(*lsmData.m_regSendPins);

	m_loopCounterMode = lsmData.m_loopCounterMode;
	return *this;
}

void LowSpeedModeData::SetDspSendPins(const PinList* dspSendPins)
{
    if (m_dspSendPins) 
        delete m_dspSendPins;

    m_dspSendPins = new PinList(*dspSendPins);
}

void LowSpeedModeData::SetRegSendPins(const PinList* regSendPins)
{
    if (m_regSendPins) 
        delete m_regSendPins;

    m_regSendPins = new PinList(*regSendPins);
}

void LowSpeedModeData::AddRegSendPin(unsigned int pinValue)
{
	if (!m_regSendPins->FindPin(pinValue))
		m_regSendPins->AddPin(pinValue);
}

void LowSpeedModeData::AddDspSendPin(unsigned int pinValue)
{
	if (!m_dspSendPins->FindPin(pinValue))
		m_dspSendPins->AddPin(pinValue);
}

void LowSpeedModeData::Clear()
{
	if (m_dspSendPins)
		delete m_dspSendPins;

	if (m_regSendPins) 
		delete m_regSendPins;

	m_loopCounterMode = LC_MODE_NOT_SET;
	m_dspSendPins = new PinList;
	m_regSendPins = new PinList;	
}

