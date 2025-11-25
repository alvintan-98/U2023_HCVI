/* ***************************************************************************** 
**                                                                               **
**  Confidential and Proprietary.  Copyright (C) 1993 by LTX, San Jose, CA.      **
**  Unpublished - All Rights Reserved Under Copyright Laws Of The United States. **
**                         All Rights Reserved.                                  **
**                                                                               **
**  LTX reserves all rights, title and interest with respect to copying,         **
**  modification or the distribution of such software programs and associated    **
**  documentation.                                                               **
**                                                                               **
   *****************************************************************************
**                                                                               **
**  Module: WFUtility.cxx                                                        ** 
**                                                                               **
**  Created:  Mark Deome - 6/20/93                                               **
**                                                                               **
**  Purpose:                                                                     ** 
**                                                                               **
**  History:  Rev   Date       Intls    Comments                                 **
**            ---   ------     -----  ------------------------------------------ **
**            1.0                                                                ** 
**                                                                               **
**                  01/04/00   TSM    LTXsj22422: added a test for a NULL value  **
**                                    of argument pins in method AddAlias().     **
**                  02/14/00   RST    LTXun09213 -- when adding alias, needs to
**                                    check if pin is valid.
**                                                                               **

   ***************************************************************************** */
#include <PatternGroup.hxx>

extern int ev_i_am_object_mgr;


/* ***************************************************************************** */
/* ***************************************************************************** */
/* EVW_ResizeableByte class */
/* ***************************************************************************** */
/* ***************************************************************************** */

EVW_ResizeableByte::
EVW_ResizeableByte (unsigned8 def_data) : DefData (def_data), NumAlloc (EVW_TR_GO_TO_MALLOC)
{
    memset (bytes, DefData, EVW_TR_GO_TO_MALLOC);
}

/* ***************************************************************************** */

EVW_ResizeableByte::
EVW_ResizeableByte (const EVW_ResizeableByte &other,
		    const ev_ShmDebugInfo &debugInfo)
  : DefData (other.DefData), NumAlloc (other.NumAlloc)
{
    Assign(other, debugInfo);
}

/* ***************************************************************************** */

EVW_ResizeableByte::
~EVW_ResizeableByte ()
{
    if (IsMalloc ()) {
	mbytes.free ();
	mbytes.Zap ();
    }
    NumAlloc = 0;
}

/* ***************************************************************************** */

unsigned8 *EVW_ResizeableByte::
GetArray () const
{ 
  return (NumAlloc <= EVW_TR_GO_TO_MALLOC) ? (unsigned8 *) bytes : (unsigned8 *) mbytes.dref (); 
}

/* ***************************************************************************** */

const EVW_ResizeableByte &EVW_ResizeableByte::
Assign(const EVW_ResizeableByte &other, const ev_ShmDebugInfo &debugInfo)
{
    DefData = other.DefData;
    if (other.NumAlloc > 0) {
    	PreSize (other.NumAlloc - 1, debugInfo);
	unsigned8 *my_arr = GetArray ();
	tr_assert (my_arr != NULL);
	unsigned8 *other_arr = other.GetArray (); 
	tr_assert (other_arr != NULL);
    	memcpy (my_arr, other_arr, NumAlloc);
    }

    return *this;
}

/* ***************************************************************************** */

void EVW_ResizeableByte::
PreSize (int where, const ev_ShmDebugInfo &debugInfo)
{
    if (where >= NumAlloc) {
	int AllocNum = (where + EVW_TR_GO_TO_MALLOC) - (where % EVW_TR_GO_TO_MALLOC);
	Unsigned8Ptr temp;
	temp.malloc (AllocNum, debugInfo);
	unsigned8 *New = temp.dref ();
	unsigned8 *Old = GetArray ();
	memcpy (New, Old, NumAlloc);
	memset (&New[NumAlloc], DefData, AllocNum - NumAlloc);
	if (IsMalloc ()) {
	    this -> mbytes.free ();
	    this -> mbytes.Zap ();
	}
	this -> NumAlloc = AllocNum;
	this -> mbytes = temp;
	temp.Zap ();
    }
}

/* ***************************************************************************** */

EVW_ResizeableShort::
EVW_ResizeableShort (unsigned8 def_data) : DefData (def_data), NumAlloc (EVW_TR_GO_TO_MALLOC)
{
    memset (bytes, DefData, EVW_TR_GO_TO_MALLOC * sizeof (unsigned16));
}

/* ***************************************************************************** */

EVW_ResizeableShort::
~EVW_ResizeableShort ()
{
    if (IsMalloc ()) {
	mbytes.free ();
	mbytes.Zap ();
    }
    NumAlloc = 0;
}

/* ***************************************************************************** */

void EVW_ResizeableShort::
PreSize (int where, const ev_ShmDebugInfo &debugInfo)
{
    if (where >= NumAlloc) {
	int AllocNum = (where + EVW_TR_GO_TO_MALLOC) - (where % EVW_TR_GO_TO_MALLOC);
	Unsigned16Ptr temp;
	temp.malloc (AllocNum * sizeof (unsigned16), debugInfo);
	unsigned16 *New = temp.dref ();
	unsigned16 *Old = GetArray ();
	memcpy (New, Old, NumAlloc * sizeof (unsigned16));
	memset (&New[NumAlloc], DefData, (AllocNum - NumAlloc) * sizeof (unsigned16));
	if (IsMalloc ()) {
	    this -> mbytes.free ();
	    this -> mbytes.Zap ();
	}
	this -> NumAlloc = AllocNum;
	this -> mbytes = temp;
	temp.Zap ();
    }
}

/* ***************************************************************************** */

unsigned16 *EVW_ResizeableShort::
GetArray () const	
{ 
  return (NumAlloc <= EVW_TR_GO_TO_MALLOC) ? (unsigned16 *) bytes : (unsigned16 *) mbytes.dref (); 
}

/* ***************************************************************************** */
