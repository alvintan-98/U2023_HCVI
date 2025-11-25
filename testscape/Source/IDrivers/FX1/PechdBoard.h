
//---------------------------------------------------------------------------
// OEM Tester Flash information.
// Used by boxed and test head boards.
//---------------------------------------------------------------------------

#ifndef PechdBoard_H
#define PechdBoard_H

#include "TestHeadBoard.h"

class INVENTORY_API StiPechdBoard : public StiTestHeadBoard
{
public:										
    StiPechdBoard ();
    StiPechdBoard (const StiPechdBoard&);
    StiPechdBoard& operator = (const StiPechdBoard&);
    virtual ~StiPechdBoard ();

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
