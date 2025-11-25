//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Flash information.
// Used by boxed and test head boards.
//---------------------------------------------------------------------------

#ifndef PecfxBoard_H
#define PecfxBoard_H

#include "TestHeadBoard.h"

class INVENTORY_API StiPecfxBoard : public StiTestHeadBoard
{
public:										
    StiPecfxBoard ();
    StiPecfxBoard (const StiPecfxBoard&);
    StiPecfxBoard& operator = (const StiPecfxBoard&);
    virtual ~StiPecfxBoard ();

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
