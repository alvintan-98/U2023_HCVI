//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Board Support information.
// This module is used to manage Hvdp board configuration, calibration, and 
// status information.
// 
// Board classes bridge driver supported calibration functions, shadowing and
// hardware status with the test exec.
//---------------------------------------------------------------------------

#ifndef HvdpBoard_H
#define HvdpBoard_H

#include "TestHeadBoard.h"
#include "../Dpc/DpcBoard.h"

#define HVDP_HS_KEY 0x0F0F0F0F
#define HVDP_PINS_PER_BOARD	16
typedef enum
{	
	HVDP_RELAY_OPEN = 0,
	HVDP_RELAY_CLOSE
}   HVDP_RELAY_COMMAND;

typedef enum
{	
	HVDP_PIN_DISABLE = 0,
	HVDP_PIN_ENABLE
}   HVDP_PIN_REG_OUTPUT;

typedef enum
{	
	HVDP_STATUS_OK = 0,
	HVDP_STATUS_WARNING,
	HVDP_STATUS_ERROR
}   HVDP_STATUS;

typedef enum
{
	HVDP_ABUS1_CONNECT = 0,
	HVDP_ABUS2_CONNECT,
	HVDP_ABUS3_CONNECT,
	HVDP_ABUS4_CONNECT,
	HVDP_CAL_HI_CONNECT,
	HVDP_CAL_LO_CONNECT,
	HVDP_DUT_LD_CONNECT,
	HVDP_BUS_NO_CONNECT,
	HVDP_BUS_HIZ,
	HVDP_BUS_INVALD_CONNECT
}   HVDP_CTRL_REG_MODE;

typedef enum
{
	HVDP_ABUS1_RELAY = 0,
	HVDP_ABUS2_RELAY,
	HVDP_ABUS3_RELAY,
	HVDP_ABUS4_RELAY,
	HVDP_CAL_HI_RELAY,
	HVDP_CAL_LO_RELAY,
	HVDP_DUT_LD_RELAY
}   HVDP_BUS_RELAY;

typedef enum
{
	HVDP_PIN_BUSCON_RELAY = 0,
	HVDP_PIN_LVMODE_RELAY,	
	HVDP_PIN_HVBUFF_RELAY,
	HVDP_PIN_HVCMP_RELAY,
	HVDP_PIN_DUTCON_RELAY,
	HVDP_PIN_HVDRV_RELAY
}   HVDP_PIN_RELAY;

typedef enum
{	
	HVDP_LVDP = 0,
	HVDP_HVIO,
	HVDP_HVCMP,
	HVDP_HVDRV,
	HVDP_PIN_OPEN,	
	HVDP_PIN_HIZ,
	HVDP_PIN_MODE_INAVLID
}   HVDP_PIN_CTRL_MODE;

typedef enum {
    HVDP_DEFAULT_DELAYS,
    HVDP_THVD_DELAY,
    HVDP_THVBD_DELAY,
    HVDP_THVBA_DELAY,
	HVDP_THVA_DELAY
} HVDP_DELAY;

struct HvdpHardwareStatus
{
    int m_key;
    // Hardware Status data goes here.
	HVDP_PIN_REG_OUTPUT     pinRegOutput;
	HVDP_RELAY_COMMAND      pinRelayState[HVDP_PINS_PER_BOARD][HVDP_PIN_HVDRV_RELAY + 1];
	HVDP_RELAY_COMMAND      busRelayState[HVDP_DUT_LD_RELAY + 1];
	HVDP_MODE               connectMode  [HVDP_PINS_PER_BOARD];
	UINT                    DPCSlot;
};

#ifdef __cplusplus // Required for compatibility with Solaris

class INVENTORY_API StiHvdpShadow : public CObject
{
    public:										
    //-------------------- 'get' or 'set' functions--------------
    StiHvdpShadow ();
    StiHvdpShadow (const StiHvdpShadow&);
    StiHvdpShadow& operator = (const StiHvdpShadow&);
    virtual ~StiHvdpShadow ();
    // Hardware status structure accessors go here.
    
    void SetupHardwareStatus (char* ptr, BOOL initialize);
	void SetPinRelay(UINT pin, HVDP_PIN_RELAY relay, HVDP_RELAY_COMMAND rlycmd);
	void SetBusRelay (HVDP_BUS_RELAY relay, HVDP_RELAY_COMMAND rlycmd);
	void SetDpcSlot (UINT slotDPC);
    HvdpHardwareStatus* GetHs (void);

private:
    HvdpHardwareStatus* m_hs;        // Shared memory.
    HvdpHardwareStatus m_altHs;
};

class INVENTORY_API StiHvdpCalibration : public CObject
{
public:										
    //-------------------- 'get' or 'set' functions--------------
    double GetForceGain (void) const    {return m_forceGain;}
    void SetForceGain   (double value)  {m_forceGain = value;}
    double GetForceOffset (void) const  {return m_forceOffset;}
    void SetForceOffset (double value)  {m_forceOffset = value;}

    StiHvdpCalibration ();
    StiHvdpCalibration (const StiHvdpCalibration&);
    StiHvdpCalibration& operator = (const StiHvdpCalibration&);
    virtual ~StiHvdpCalibration ();

	// Serialization support items
	void Serialize(CArchive& ar);
	void SerializeTextOut(CStdioFile& outFile);
	int SerializeTextIn(CStdioFile& inFile);
private:
    double m_forceGain;
    double m_forceOffset;
};

class INVENTORY_API StiHvdpBoard : public StiTestHeadBoard
{
public:										
    //-------------------- 'get' or 'set' functions--------------
    const StiHvdpShadow& GetShadow (void) const {return m_shadow;}
    StiHvdpBoard ();
    StiHvdpBoard (const StiHvdpBoard&);
    StiHvdpBoard& operator = (const StiHvdpBoard&);
    virtual ~StiHvdpBoard ();

    void ResetRegisterShadow    (void);  
    BOOL IsRegisterIllegal      (UINT address);
    BOOL IsRegisterNoShadow     (UINT address);
    BOOL IsRegisterMustShadow   (UINT address);

	// Shadow Functions
	void ShadowPinRelay (UINT pin, HVDP_PIN_RELAY relay, HVDP_RELAY_COMMAND rlycmd)
		{m_shadow.SetPinRelay(pin, relay, rlycmd);}
	void ShadowBusRelay (HVDP_BUS_RELAY busrly, HVDP_RELAY_COMMAND rlycmd)
		{m_shadow.SetBusRelay (busrly, rlycmd);}
	void ShadowDpcSlot (UINT slotDPC)
		{m_shadow.SetDpcSlot(slotDPC);}
	// Serialization support items
	void Serialize      (CArchive& ar);
    void SerializeCal   (CArchive& ar);     // Calibration factors.
    void SerializeCalTextOut(CStdioFile& outFile);
    int  SerializeCalTextIn (CStdioFile& inFile);
    void CopyCalFactors (StiTestHeadBoard* testHeadBoard);
    StiHvdpCalibration* GetCalibration (void) {return &m_calibration;}
    HvdpHardwareStatus* GetHs (void) {return m_shadow.GetHs();}
    void SetHardwareStatusAddress (char* in, BOOL initialize);
    UINT GetNumberOfPins (void) const {return m_numberOfPins;}

private:
	UINT m_numberOfPins;
    StiHvdpShadow m_shadow;
    StiHvdpCalibration m_calibration;
};

#endif // __cplusplus

#endif

