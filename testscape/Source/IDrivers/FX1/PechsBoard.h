
//---------------------------------------------------------------------------
// OEM Tester Flash information.
// Used by boxed and test head boards.
//---------------------------------------------------------------------------

#ifndef PechsBoard_H
#define PechsBoard_H

#include "TestHeadBoard.h"

class INVENTORY_API StiPechsBoard : public StiTestHeadBoard
{
public:										
    StiPechsBoard ();
    StiPechsBoard (const StiPechsBoard&);
    StiPechsBoard& operator = (const StiPechsBoard&);
    virtual ~StiPechsBoard ();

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
