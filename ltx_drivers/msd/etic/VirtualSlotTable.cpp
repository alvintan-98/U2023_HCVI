//
// Copyright (c) 2004 Ltx corp.
// All Rights Reserved
//

//Return value is -1 if pecfx does not have virtual slot assigned/ there is no pecfx assigned for this virtual slot.

#include "IDrivers.h"
#include "InitTester.h"

int msd_GetPecfxVirtualSlot(int slot)
{
	 StiPecfx* pecfx = (StiPecfx*)GetIDriverPointer(TH_SLOT_PECFX);
	 if (!pecfx)
		 return -1;
	return pecfx->GetVirtualSlot(slot);
//	return virtSlotTable[slot];
}

int msd_GetPecfxPhysicalSlot(int slot)
{
	 StiPecfx* pecfx = (StiPecfx*)GetIDriverPointer(TH_SLOT_PECFX);
	 if (!pecfx)
		 return -1;

	 int i=OEM_TOTAL_SLOTS;
	 while (pecfx->GetVirtualSlot(i)!=slot && i>=0)
		 i--;
	 return i;
}

int msd_GetPechsVirtualSlot(int slot)
{
	 StiPechs* pechs = (StiPechs*)GetIDriverPointer(TH_SLOT_PECHS);
	 if (!pechs)
		 return -1;
	return pechs->GetVirtualSlot(slot);
}

int msd_GetPechsPhysicalSlot(int slot)
{
	 StiPechs* pechs = (StiPechs*)GetIDriverPointer(TH_SLOT_PECHS);
	 if (!pechs)
		 return -1;

	 int i=OEM_TOTAL_SLOTS;
	 while (pechs->GetVirtualSlot(i)!=slot && i>=0)
		 i--;
	 return i;
}

int msd_GetPechvVirtualSlot(int slot)
{
	 StiPechv* pechv = (StiPechv*)GetIDriverPointer(TH_SLOT_PECHV);
	 if (!pechv)
		 return -1;
	return pechv->GetVirtualSlot(slot);
}

int msd_GetPechvPhysicalSlot(int slot)
{
	 StiPechv* pechv = (StiPechv*)GetIDriverPointer(TH_SLOT_PECHV);
	 if (!pechv)
		 return -1;

	 int i=OEM_TOTAL_SLOTS;
	 while (pechv->GetVirtualSlot(i)!=slot && i>=0)
		 i--;
	 return i;
}
int msd_GetPechdVirtualSlot(int slot)
{
	 StiPechd* pechd = (StiPechd*)GetIDriverPointer(TH_SLOT_PECHD);
	 if (!pechd)
		 return -1;
	return pechd->GetVirtualSlot(slot);
}

int msd_GetPechdPhysicalSlot(int slot)
{
	 StiPechd* pechd = (StiPechd*)GetIDriverPointer(TH_SLOT_PECHD);
	 if (!pechd)
		 return -1;

	 int i=OEM_TOTAL_SLOTS;
	 while (pechd->GetVirtualSlot(i)!=slot && i>=0)
		 i--;
	 return i;
}

int msd_GetPecVirtualSlot(int slot)
{
    int virtual_slot = -1;
    
    // Try firs getting virtual slot for PECFX first and if
    // it is not a valid slot for PECFX i.e. -1, check if it
    // it PECHS or PECHV card or PECHD card.
    virtual_slot = msd_GetPecfxVirtualSlot(slot);
    
    if(virtual_slot == -1)
	virtual_slot = msd_GetPechsVirtualSlot(slot);

    if(virtual_slot == -1)
	virtual_slot = msd_GetPechvVirtualSlot(slot);

    if(virtual_slot == -1)
	virtual_slot = msd_GetPechdVirtualSlot(slot);

    return virtual_slot;

}

int msd_GetPecPhysicalSlot(int slot)
{
    int physical_slot = -1;
    
    // Try firs getting physical slot for PECFX first and if
    // it is not a valid slot for PECFX i.e. -1, check if it
    // it PECHS or PECHV card or PECHD card.
    physical_slot = msd_GetPecfxPhysicalSlot(slot);

    if(physical_slot == -1)
	physical_slot = msd_GetPechsPhysicalSlot(slot);

    if(physical_slot == -1)
	physical_slot = msd_GetPechvPhysicalSlot(slot);

    if(physical_slot == -1)
	physical_slot = msd_GetPechdPhysicalSlot(slot);

    return physical_slot;
}

// Commented out since it is not used anywhere

// MSD_ETIC_API MSD_STATUS EVm_InitFxBoards()
// {
// 	 StiPecfx* pecfx = (StiPecfx*)GetIDriverPointer(TH_SLOT_PECFX);
// 	 StiTmbdfx* tmbdfx = (StiTmbdfx*)GetIDriverPointer(TH_SLOT_TMBDFX);
// 	 if (!pecfx || !tmbdfx)
// 		 return MSD_ERROR;
// 	 pecfx->AllBoardInit();
// 	 tmbdfx->AllBoardInit();
// 	 return MSD_OK;
// }
