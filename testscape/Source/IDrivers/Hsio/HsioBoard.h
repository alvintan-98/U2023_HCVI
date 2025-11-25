
//---------------------------------------------------------------------------
// OEM Tester Flash information.
// Used by boxed and test head boards.
//---------------------------------------------------------------------------

#ifndef HsioBoard_H
#define HsioBoard_H

#include "TestHeadBoard.h"

class INVENTORY_API StiHsioBoard : public StiTestHeadBoard
{
public:										
    StiHsioBoard ();
    StiHsioBoard (const StiHsioBoard&);
    StiHsioBoard& operator = (const StiHsioBoard&);
    virtual ~StiHsioBoard ();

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
