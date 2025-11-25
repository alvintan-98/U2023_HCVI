#pragma once

/*******************************************************************************
**
** Copyright (C) LTX Corporation 2007
**               ALL RIGHTS RESERVED
**
********************************************************************************
**
** Author:      Julie Techasaratoole (juliet)
** Module:      LtxAutUtils.h
** Created:     Jun 04, 2007
**
** Description:
**
**
** History:
**   Date           Comments
** --------  ---  --------------------------------------------------------------
** 06/04/07   jt   Initial implementation by juliet
** 07/05/07   jt   Add overlay utso utilities
** 12/16/09        Russ P. SPR127519
**
********************************************************************************
**
** Source: /vobs/sys/unit_test/version1.2/ltx/linux/ltx_util/aut/Utilities.cpp
**
*******************************************************************************/

#include <stdlib.h>
#include "dev/unit_test/UTL_UnitTestUtilities.h"


int UTSetOS();
int UTStartSimulator(const char *);
int UTLoadProgram(const char *);
int UTOverlayUTSO();
int UTRunProgram(const char *);
int UTTestBin();
int UTUnloadProgram(const char *);
int UTKillOptool(const char *);
int UTStopSimulator(const char *);
int UTRemoveSimulator();
int UTCleanupSimulator(const char *tname = NULL);








