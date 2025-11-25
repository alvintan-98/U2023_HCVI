//**************************************************************
//
//  Revision Information:
//
//  $Revision: 19 $
//  $Date:  08/04/03 2:15p $
//  $Author:    sbaghdas $
//
//**************************************************************
//
//  $Workfile:   CSCDPIN96PVB.cpp $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2003
//
//  Version:    1.0
//
//  Date:       06/02/03
//
//  Author:     Suren Baghdasaryan
//
//  Description:    Parallel Vector Block for DPIN96 ver 1
//
//--------------------------------------------------------------

#include "CSCDPIN96PVB.h"
using namespace csc;

UINT32 CSCDPIN96PVB::getSigWords(UINT32 sigCount)
{
    if ((sigCount % 32) == 0)
    {
        return (sigCount / 32);
    }
    else
    {
        return (sigCount / 32) + 1;
    }
}

