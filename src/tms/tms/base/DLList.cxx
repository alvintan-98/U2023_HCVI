//**************************************************************************
//
//             Copyright (C) LTX Corp. 2002.  All Rights Reserved 
//
//**************************************************************************
//
//  Author:      Alex Kok
//  Description: DLList implementation.
//  History:     
//    09/12/02   alexk Created
//
//**************************************************************************

#include <tms/DLList.hxx>

DLListCore::DLListCore ()
{
	next = (DLListCore *) NULL;
	prev = (DLListCore *) NULL;
}
