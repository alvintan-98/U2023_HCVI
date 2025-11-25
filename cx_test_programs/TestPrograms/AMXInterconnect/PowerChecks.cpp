/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 

#include "stdafx.h"
#include "TestExecApi.h"
#include "PowerChecks.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

PowerChecks::PowerChecks(void)
{
	// load up the attributes of each power check
	// These may be extended to point the user to a connector position
	// if a voltage value does not work out correctly.
	int next=0;
	pa[next].bitPosition = 0x1<<next;
	pa[next].LowerLimit = 0;
	pa[next].upperLimit = 0;
	sprintf (pa[next].powerString, "+5V A");
	next++;

	pa[next].bitPosition = 0x1<<next;
	pa[next].LowerLimit = 0;
	pa[next].upperLimit = 0;
	sprintf (pa[next].powerString, "+5V B");
	next++;

	pa[next].bitPosition = 0x1<<next;
	pa[next].LowerLimit = 0;
	pa[next].upperLimit = 0;
	sprintf (pa[next].powerString, "+5V C");
	next++;

	pa[next].bitPosition = 0x1<<next;
	pa[next].LowerLimit = 0;
	pa[next].upperLimit = 0;
	sprintf (pa[next].powerString, "+5V D");
	next++;

	/////////////////////////////////

	pa[next].bitPosition = 0x1<<next;
	pa[next].LowerLimit = 0;
	pa[next].upperLimit = 0;
	sprintf (pa[next].powerString, "-5V A");
	next++;

	pa[next].bitPosition = 0x1<<next;
	pa[next].LowerLimit = 0;
	pa[next].upperLimit = 0;
	sprintf (pa[next].powerString, "-5V B");
	next++;

	pa[next].bitPosition = 0x1<<next;
	pa[next].LowerLimit = 0;
	pa[next].upperLimit = 0;
	sprintf (pa[next].powerString, "-5V C");
	next++;

	pa[next].bitPosition = 0x1<<next;
	pa[next].LowerLimit = 0;
	pa[next].upperLimit = 0;
	sprintf (pa[next].powerString, "-5V D");
	next++;

	/////////////////////////////////

	pa[next].bitPosition = 0x1<<next;
	pa[next].LowerLimit = 0;
	pa[next].upperLimit = 0;
	sprintf (pa[next].powerString, "+15V A");
	next++;

	pa[next].bitPosition = 0x1<<next;
	pa[next].LowerLimit = 0;
	pa[next].upperLimit = 0;
	sprintf (pa[next].powerString, "+15V B");
	next++;

	pa[next].bitPosition = 0x1<<next;
	pa[next].LowerLimit = 0;
	pa[next].upperLimit = 0;
	sprintf (pa[next].powerString, "+15V C");
	next++;

	pa[next].bitPosition = 0x1<<next;
	pa[next].LowerLimit = 0;
	pa[next].upperLimit = 0;
	sprintf (pa[next].powerString, "+15V D");
	next++;

	/////////////////////////////////

	pa[next].bitPosition = 0x1<<next;
	pa[next].LowerLimit = 0;
	pa[next].upperLimit = 0;
	sprintf (pa[next].powerString, "-15V A");
	next++;

	pa[next].bitPosition = 0x1<<next;
	pa[next].LowerLimit = 0;
	pa[next].upperLimit = 0;
	sprintf (pa[next].powerString, "-15V B");
	next++;

	pa[next].bitPosition = 0x1<<next;
	pa[next].LowerLimit = 0;
	pa[next].upperLimit = 0;
	sprintf (pa[next].powerString, "+48V A");
	next++;

	pa[next].bitPosition = 0x1<<next;
	pa[next].LowerLimit = 0;
	pa[next].upperLimit = 0;
	sprintf (pa[next].powerString, "+48V B");
	next++;

	/////////////////////////////////

	pa[next].bitPosition = 0x1<<next;
	pa[next].LowerLimit = 0;
	pa[next].upperLimit = 0;
	sprintf (pa[next].powerString, "Done");
	m_maxValidIndex = next;
}

PowerAttributes * PowerChecks::GetPowerAttributes(int index)
{
	if (index > m_maxValidIndex) index = m_maxValidIndex;
	copypa.bitPosition = pa[index].bitPosition;
	copypa.LowerLimit = pa[index].bitPosition;
	copypa.upperLimit = pa[index].bitPosition;
	sprintf (copypa.powerString, "%s", pa[index].powerString);
	return &copypa;
}

int PowerChecks::GetMaxElement(void)
{
 return m_maxValidIndex;
}