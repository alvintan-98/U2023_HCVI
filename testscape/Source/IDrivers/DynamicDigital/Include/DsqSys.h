//*****************************************************************************
//            Copyright(C) 2000 StepTech Inc.                                 *
//            All Rights Reserved                                             *
//*****************************************************************************

#ifndef DSQ_SYS_H
#define DSQ_SYS_H

#include "../../../Core/DynamicDigital/Include/PatternList.h"
#include "msd/Core/Include/Label.h"
#include "msd/Core/Include/PatternExecMode.h"
#include "msd/Core/Include/DDTypes.h"
#include "msd/Core/Include/PatternDll.h"
#include "msd/Core/Include/ChannelMapList.h"
#include "msd/Core/Include/Dlink.h"
#include "msd/Core/Include/WaveTypeList.h"
#include "msd/Core/Include/ClassUtilsDLL.h"
#include "msd/Core/Include/SourceFile.h"
#include "msd/Core/Include/Version.h"
#include "msd/Core/Include/LowSpeedModeData.h"
#include "msd/Core/Include/port.h"
#include "DynamicDigital.h"
#include "DdpCommon.h"

#include "DsqBase.h"
#include "DsqSVM.h"
#include "DsqLVM.h"
#include "DsqControl.h"
#include "DsqHRAM.h"
#include "DsqTemp.h"
#include "DsqTMU.h"

class DDPDLL_API DsqSys {
public:
	DsqSys();
	DsqSys(int slot);

	const int Init(void);

	DSQSVM     * SVM(void) {return &_SVM; };
	DSQLVM     * LVM(void) {return &_LVM; };
	DSQControl * Control(void) {return &_Control; };
	DSQHRAM    * HRAM(void) {return &_HRAM; };
	DSQTMU     * TMU(void) {return &_TMU;  };

//  general member functions 
	DSQBase * BaseBoard ( void ) { return &baseBrd; };

    void Reset(void);

	//sync control
	PatternList pList;

protected:
	DSQBase		baseBrd;

	DSQSVM		_SVM;

	DSQLVM		_LVM;

	DSQControl	_Control;

    DSQHRAM		_HRAM;

	DSQTMU		_TMU;

	DSQSCAN		SCAN;

	DSQWGDG		WGDG;
};

	extern DsqSys	*dsqInstance;
	extern DDPDLL_API DsqSys	*dsq_cards[MAX_DSQ_BOARDS];
	extern DDPDLL_API DsqSys	*dsqSet[OEM_TOTAL_SLOTS];
	extern DDPDLL_API int dsq_count;

#endif// DSQ_SYS_H

