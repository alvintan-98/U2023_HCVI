//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Flash information.
// Used by boxes and test head boards.
//---------------------------------------------------------------------------

#ifndef TestHeadBoard_H
#define TestHeadBoard_H

#include "InventoryEntry.h"
#include "GOemTester.h"
#include "Source/IDrivers/Inventory/InventoryEntry.h"
#include "FlashHeader.h"

#include "UnitConvert.h"
#include "MSVSDefs.h"
#include "include/memory.h"
#include <time.h>

//VERIFICATION REQUIRED

#define STRINGSIZE  8
#define STAMPSIZE  20
#define VERSIONSIZE 2

#define REGISTER_SIZE 512
#define DPC_REGISTER_SIZE 256*16
#define SLOT_SHADOW_SIZE 0x5000
#define REGISTER_SHADOW_SIZE DPC_REGISTER_SIZE*sizeof(STEPREG)

#define ALL_DIAGS_OFF           0x00000000
#define INITIAL_DIAGS           DIAGS_CHECK_SHADOW
// Every time a register shadow is used, check the value against the actual register.
#define DIAGS_CHECK_SHADOW      0x00000001
// Every time a register is to be written, 
// if the shadow value is the same as the value to be written, 
// then skip the write.
#define DIAGS_REG_WRITE         0x00000002
// Specific to the instrument driver.
#define DIAGS_IDRIVER           0x00000004
// Turn off the shadow, and read from the registers, except write only registers.
#define DIAGS_NO_READ_SHADOW    0x00000008
// Check for illegal register access as defined by the instrument drivers.
#define DIAGS_ILLEGAL_REG       0x00000010
// enable all diags flags
#define ALL_DIAGS_ON (DIAGS_CHECK_SHADOW | DIAGS_REG_WRITE | DIAGS_IDRIVER | DIAGS_NO_READ_SHADOW | DIAGS_ILLEGAL_REG)

struct CalFactor
{
    double gain;
    double offset;
};

#ifdef __cplusplus	// For Solaris compatibility

class INVENTORY_API StiTestHeadBoard : public CObject
{
    public:										
    //-------------------- 'get' or 'set' functions--------------
          StiFlashHeader& ModEEProm (void)       {return m_eeProm;}
    const StiFlashHeader& GetEEProm (void) const {return m_eeProm;}
    void SetEEProm (const StiFlashHeader& in) {m_eeProm = in;}
    UINT GetBoardId (void) const {return m_boardId;}
    void SetBoardId (UINT in) {m_boardId = in;}
    UINT GetInterfaceFPGARev (void) const {return m_interfaceFPGARev;}
    void SetInterfaceFPGARev (UINT in) {m_interfaceFPGARev = in;}
    CCV_STATE GetChecked (void) const {return m_lastCheckState;}
    void SetChecked (CCV_STATE in) {m_lastCheckState = in;}

//VERIFICATION REQUIRED
	time_t GetLastCheckTime (void) const {return m_lastCheckTime;}
	void SetLastCheckTime (void) {time(&m_lastCheckTime);}

    CCV_STATE GetCalibrated (void) const {return m_lastCalState;}
    void SetCalibrated (CCV_STATE in) {m_lastCalState = in;}
    double GetLastCalTemperature (void) const {return m_lastCalTemperature;}
    void SetLastCalTemperature (double in) {m_lastCalTemperature = in;}

//VERIFICATION REQUIRED
	time_t GetLastCalTime (void) const {return m_lastCalTime;}
	void SetLastCalTime (void) { time (&m_lastCalTime);}

    CCV_STATE GetVerified (void) const {return m_lastVerifyState;}
    void SetVerified (CCV_STATE in) {m_lastVerifyState = in;}

//VERIFICATION REQUIRED
	time_t GetLastVerifyTime (void) const {return m_lastVerifyTime;}
	void SetLastVerifyTime (void) {time (&m_lastVerifyTime);}

    StiTestHeadBoard ();
    StiTestHeadBoard (const StiTestHeadBoard&);
    // This operator causes virtual method hiding in its children classes because their declarations
    // do not match this one. Essentially, the virtual keyword was a no-op.
    // If code ever uses this to assign: BaseObj = ChildObj;
    // This needs to be resolved by changing the children to match this declaration and do a dynamic_cast<>
    StiTestHeadBoard& operator = (const StiTestHeadBoard&);
    virtual ~StiTestHeadBoard ();

	// Serialization support items
//	DECLARE_SERIAL(StiTestHeadBoard)
	virtual void Serialize      (CArchive& ar);     // Persistent configuration.
    virtual void SerializeCal   (CArchive& /*ar*/){}    // Calibration factors.
    virtual void SerializeCalTextOut(CStdioFile& outFile);
    virtual int  SerializeCalTextIn (CStdioFile& inFile);

    virtual void CopyCalFactors (StiTestHeadBoard* testHeadBoard);
    virtual void ShadowRegister (UINT address, STEPREG data);
    virtual STEPREG GetShadowedRegister (UINT address);
    virtual BOOL IsRegisterIllegal      (UINT /*address*/) {return FALSE;}
    virtual BOOL IsRegisterNoShadow     (UINT /*address*/) {return FALSE;}
    virtual BOOL IsRegisterMustShadow   (UINT /*address*/) {return FALSE;}
    virtual void ResetRegisterShadow    (void) {}
    STEPREG* GetRegShadowPtr            (void);
    virtual void SetHardwareStatusAddress (char* in, BOOL /*initialize*/) {m_hardwareStatusAddress = in;}
    virtual void SetRegisterShadowAddress (char* in, BOOL initialize);                               
    virtual BOOL SetupSequenceRegisterShadow  (void);
    virtual void RemoveSequenceRegisterShadow (void);
	virtual char* GetSequenceHs(void) {return NULL;}
	virtual void ApplySequenceHs(char* /*hs*/) {}
    virtual BOOL HardwareStatusValid    (void) {return FALSE;}
    virtual BOOL AddMeasureTag          (UINT /*tag*/) {return FALSE;}
    virtual UINT GetPageNumber          (void) {return 0;}
    virtual void ShadowPinNumber        (UINT /*pin*/, int /*pinNumber*/) {}
protected:
    STEPREG*  m_rs;          // Shared memory.
    STEPREG m_registers  [REGISTER_SIZE];
    StiFlashHeader m_eeProm;
    UINT      m_boardId;
    UINT      m_interfaceFPGARev;
    char*     m_hardwareStatusAddress;
    CCV_STATE m_lastCheckState;
    CCV_STATE m_lastCalState;
    CCV_STATE m_lastVerifyState;
    time_t  m_lastCheckTime;
    time_t  m_lastCalTime;
    time_t  m_lastVerifyTime;
    double  m_lastCalTemperature;
    BOOL    m_recordingSequence;
};

extern void MakeFileError (const char *, int, int);

#endif // __cplusplus


#endif
