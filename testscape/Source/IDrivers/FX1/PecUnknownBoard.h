//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Flash information.
// Used by boxed and test head boards.
//---------------------------------------------------------------------------

#ifndef PecUnknownBoard_H
#define PecUnknownBoard_H

#include "TestHeadBoard.h"

class INVENTORY_API StiPecUnknownBoard : public StiTestHeadBoard
{
public:										
    StiPecUnknownBoard ();
    StiPecUnknownBoard (const StiPecUnknownBoard&);
    StiPecUnknownBoard& operator = (const StiPecUnknownBoard&);
    virtual ~StiPecUnknownBoard ();

	// Serialization support items
//	void Serialize      (CArchive& ar);
	void SetVirtualSlot(int slot) {m_virtualSlot=slot;}
	int GetVirtualSlot() {return m_virtualSlot;}
	BOOL IsHugeBoxEnabled() {return m_enabled;}
	void SetHugeBoxEnabled (BOOL in) {m_enabled = in;}
    

private:
	int m_virtualSlot;
    BOOL m_enabled;
};

#endif
