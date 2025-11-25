//*****************************************************************************
//            Copyright(C) 2000 StepTech Inc.                                 *
//            All Rights Reserved                                             *
//*****************************************************************************

#ifndef DSQ_BASE_H
#define DSQ_BASE_H

#include "CBoard.h"
#include "DsqBrd.h"
#include "DdpCommon.h"
#include "../../Dsq/DsqIDriver.h"

class DDPDLL_API DSQBase : public CBoard
{
public:

	DSQBase ( );
	DSQBase ( unsigned short slot );
	virtual const register_t GetReg ( int reg, BOOL doPreRead = true);
	virtual void SetReg ( int reg, register_t val);
	virtual void SetMaskedReg ( int reg, register_t val, register_t mask);
	int	GetSlotNum (void);

protected:
	
	virtual const PBoardRegDef RegisterTable ( void );	
	virtual const unsigned short PageShift ( void );
	virtual const unsigned short PageOffset ( void );

};

#endif // DSQ_BASE_H

