#ifndef INC_DPCBASE
#define INC_DPCBASE
//*****************************************************************************
//            Copyright(C) 2000 StepTech Inc.                                 *
//            All Rights Reserved                                             *
//*****************************************************************************

#include "CBoard.h"
#include "DpcBrd.h"
#include "DdpCommon.h"
#include "../../Dpc/DpcBoard.h"
#include "../../Dpc/DpcIDriver.h"
#include <ctype.h>

typedef struct _DDP_DPC_PIN_REG_DEF {
	short				id;
	short				page;
	short				offset;
} DDP_DPC_PIN_REG_DEF;

typedef struct _DDP_DPC_PIN_REG_DEF * P_DDP_DPC_PIN_REG_DEF;

#define NUM_CURRENT_RANGES	4
#define NUM_CHANNELS	    16
#define NUM_TIMING_SETS		16

#define START_FALL_STOP_RISE 27.178
#define START_RISE_STOP_FALL 27.305

// DPC Initialization Defaults

#define DDP_VIL_DEFAULT			0.4
#define DDP_VIH_DEFAULT			2.4
#define DDP_VOL_DEFAULT			0.8
#define DDP_VOH_DEFAULT			2.0
#define DDP_IOH_DEFAULT			0*1e-3
#define DDP_IOL_DEFAULT			0*1e-3
#define DDP_VC_DEFAULT			1.4
#define DDP_VS_DEFAULT			4.0
#define DDP_CLL_DEFAULT			-1.6
#define DDP_CLH_DEFAULT			6.6
#define DDP_PPMU_CLL_DEFAULT	-1.7
#define DDP_PPMU_CLH_DEFAULT	8.6
#define DDP_PPMU_TH_MIN_DEFAULT	-1.65
#define DDP_PPMU_TH_MAX_DEFAULT	8.5
#define	DDP_PPMU_VIOS_DEFAULT	4.0


#define DDCLOCKPERIODDEFAULT	10.0			// 100 MHz
#define DDP_HIZ_START_DEFAULT	0*1e-9
#define	DDP_HIZ_STOP_DEFAULT	30*1e-9
#define DDP_HIZ_HVDP_START_DEFAULT	DDP_HVDP_THVD
#define	DDP_HIZ_HVDP_STOP_DEFAULT	DDP_HVDP_THVD
#define	DDP_DRIVE_START_DEFAULT	0*1e-9
#define	DDP_DRIVE_STOP_DEFAULT	30*1e-9
#define	DDP_DRIVE_HVDP_START_DEFAULT	DDP_HVDP_THVD
#define	DDP_DRIVE_HVDP_STOP_DEFAULT		DDP_HVDP_THVD
#define	DDP_COMPARE_START_DEFAULT	0*1e-9
#define	DDP_COMPARE_STOP_DEFAULT	30*1e-9
#define	DDP_COMPARE_HVDP_START_DEFAULT	DDP_HVDP_THVD
#define	DDP_COMPARE_HVDP_STOP_DEFAULT	DDP_HVDP_THVD

#define DDP_HVDP_THVD					25*1e-9
#define DDP_HVDP_THVBD					8.0*1e-9
#define DDP_HVDP_THVBA					11.0*1e-9
#define DDP_HVDP_THVA					16.0*1e-9


#define	VERNIER_MIN			0x0000
#define	VERNIER_MAX			0x004c

class DDPDLL_API DPCBase : public CBoard
{
public:

	DPCBase ( );
	DPCBase ( unsigned short slot );

	// Low Level Register Control: pin register access

    virtual       register_t GetPageNumber (void);
	virtual const register_t GetReg ( int reg, BOOL doPreRead = true);
	virtual void ClearReg (int reg);
	virtual void SetReg ( int reg, register_t val);
	virtual void SetMaskedReg ( int reg, register_t val, register_t mask);

	virtual const register_t GetPinReg ( int pin, int reg);
	virtual void SetPinReg ( int pin, int reg, register_t val);
	void SetMaskedPinReg ( int pin, int reg, register_t val, register_t mask);
	const PBoardRegDef  GetRegAddr (int reg) { return &((RegisterTable())[reg]); };
	
	int	GetSlotNum (void);
	BOOL IsDPC2 (void );

//protected:
	
	virtual const PBoardRegDef RegisterTable ( void );	
	virtual const unsigned short PageShift ( void );
			const unsigned short PinShift  ( void );
	virtual const unsigned short PageOffset ( void );

	const P_DDP_DPC_PIN_REG_DEF PinRegisterTable ( void );
};

#endif // INC_DPCBASE
