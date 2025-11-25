//**************************************************************************
//
//             Copyright (C) LTX Corp. 1998.  All Rights Reserved 
//
//**************************************************************************
//
//  Author:      Eric von Bayer
//  Description: Code for Boards
//  History:     
//    11/25/98 EvB Created
//
//**************************************************************************

#include <tms/TMSBoards.hxx>
#include <reg_arrays.h>

int
evBoard::
IsInstalled(const evTestCh &inst)
{
        const evTestCh *tmp = &inst;   //added to remove compiler warning
	return(0); // Should not be here
}



unsigned long
evBoard::
BoardIDValue(const evTestCh &inst)
{
        const evTestCh *tmp = &inst;   //added to remove compiler warning
	return(0); // Should not be here
}

unsigned long
evBoard::
BoardID(const evTestCh &inst)
{
        const evTestCh *tmp = &inst;   //added to remove compiler warning
	return(0); // Should not be here
}

unsigned long
evBoard::
BoardRev(const evTestCh &inst)
{
        const evTestCh *tmp = &inst;   //added to remove compiler warning
	return(0); // Should not be here
}

unsigned long
evBoard::
BoardSerialNumber(const evTestCh &inst)
{
        const evTestCh *tmp = &inst;   //added to remove compiler warning
	return(0); // Should not be here
}

int
evBoard::
QuickTest(int option)
{
        option = option; //added to remove compiler warning 
	return(0); // Should not be here
}

int
evBoard::
IsUpdated(const evTestCh &inst)
{
        const evTestCh *tmp = &inst;   //added to remove compiler warning
	return(0); // Should not be here
}
