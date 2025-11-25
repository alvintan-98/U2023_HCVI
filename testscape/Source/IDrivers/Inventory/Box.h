//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Box Configuration, Calibration, and Emulation information.
// 
//---------------------------------------------------------------------------

#ifndef Box_H
#define Box_H

#include "InventoryEntry.h"
#include "FlashHeader.h"
#include "Source/IDrivers/Inventory/InventoryEntry.h"
#include "Source/IDrivers/Inventory/MSVSDefs.h"
#include "include/memory.h"

#define BOX_SHADOW_SIZE 0x400

#ifdef __cplusplus // Required for Solaris compatibility

class INVENTORY_API StiBox : public CObject
{
public:										
    //-------------------- 'get' or 'set' functions--------------
          StiFlashHeader& ModFlash (void)       {return m_flash;}
    const StiFlashHeader& GetFlash (void) const {return m_flash;}
    void SetFlash (const StiFlashHeader& in) {m_flash = in;}
    CCV_STATE GetChecked (void) const {return m_lastCheckState;}
    void SetChecked (CCV_STATE in) {m_lastCheckState = in;}
//VERIFICATION REQUIRED
	time_t GetLastCheckTime (void) const {return m_lastCheckTime;}
	void SetLastCheckTime (void) {time(&m_lastCheckTime);}

    CCV_STATE GetCalibrated (void) const {return m_lastCalState;}
    void SetCalibrated (CCV_STATE in) {m_lastCalState = in;}

//VERIFICATION REQUIRED
	time_t GetLastCalTime (void) const {return m_lastCalTime;}
	void SetLastCalTime (void) { time (&m_lastCalTime);}

    CCV_STATE GetVerified (void) const {return m_lastVerifyState;}
    void SetVerified (CCV_STATE in) {m_lastVerifyState = in;}

//VERIFICATION REQUIRED
	time_t GetLastVerifyTime (void) const {return m_lastVerifyTime;}
	void SetLastVerifyTime (void) {time (&m_lastVerifyTime);}

    StiBox ();
    StiBox (const StiBox&);
    StiBox& operator = (const StiBox&);
    virtual ~StiBox ();

	// Serialization support items
//	DECLARE_SERIAL(StiBox)
	virtual void Serialize(CArchive& ar);
    virtual void SerializeCal   (CArchive& /*ar*/){}    // Calibration factors.
    virtual void SerializeCalTextOut(CStdioFile& /*outFile*/){}
    virtual int  SerializeCalTextIn (CStdioFile& /*inFile*/) {return 0;}
protected:
    StiFlashHeader m_flash;
    CCV_STATE m_lastCheckState;
    CCV_STATE m_lastCalState;
    CCV_STATE m_lastVerifyState;

//VERIFICATION REQUIRED
	time_t m_lastCheckTime;
	time_t m_lastCalTime;
	time_t m_lastVerifyTime;
};


class INVENTORY_API StiTestHead : public StiBox
{
public:										
    //-------------------- 'get' or 'set' functions--------------
    StiTestHead ();
    StiTestHead (const StiTestHead&);
    StiTestHead& operator = (const StiTestHead&);
    virtual ~StiTestHead ();

	// Serialization support items
//	DECLARE_SERIAL(StiTestHead)
	void Serialize(CArchive& ar);
private:
};



#endif // __cplusplus

#endif
