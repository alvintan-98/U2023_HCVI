//**************************************************************
///
//  Revision Information:
//
//  $Revision: 19 $
//  $Date:  03/03/04 2:15p $
//  $Author:    todnguye $
//
//**************************************************************
//
//  $Workfile:   DPIN96_BI.h $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2004
//
//  Version:    1.0
//
//  Date:       07/02/03
//
//  Author:     Todd Nguyen
//
//  Description:  This is part of the DPIN96 memory map that require 
//                for device driver class. 
//
//--------------------------------------------------------------

#ifndef __DPIN96_BI_H__
#define  __DPIN96_BI_H__

const unsigned int BI_PAGE           = 0x0010;
const unsigned int BI_PAGE_MASK      = 0x001F;
const unsigned int BI_BRST_STRT      = 0x0108;
const unsigned int BI_BRST_CNT_RQST  = 0x0110;
const unsigned int BI_BRST_CNT_CMPLT = 0x0118;
const unsigned int BI_BRST_RD_MOD   = 0x0120;

#endif  // DPIN96_BI_H

