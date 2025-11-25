// *********************************************************************************
// *  Confidential and Proprietary.  Copyright (C) 1998 by LTX, San Jose, CA.      *
// *  Unpublished - All Rights Reserved Under Copyright Laws Of The United States. *
// *                        All Rights Reserved.                                   *
// *                                                                               *
// *  LTX reserves all rights, title and interest with respect to copying,         *
// *  modification or the distribution of such software programs and associated    *
// *  documentation.                                                               *
// *                                                                               *
// *  Module:   ev_ExprDisplayMode.hxx                                             *
// *                                                                               *
// *  Created:  07/16/98 for enVision OS                                           *
// *                                                                               *
// *  Purpose:  This file contains the ev_ExprDisplayMode enumeration.             *
// *                                                                               *
// *  History:  Rev   Date      Intls  Comments                                    *
// *            ----  --------  -----  ------------------------------------------- *
// *            R10   07/16/98  CEA    LTXsj21787 - Moved ev_ExprDisplayMode enum  *
// *                                   so that eal_client.cxx could see it.        *
// *********************************************************************************

#ifndef EV_EXPRDISPLAYMODE_HXX
#define EV_EXPRDISPLAYMODE_HXX
enum ev_ExprDisplayMode
{
   ev_ShowExpr,
   ev_ShowValue,
   ev_ShowMultiValue,
   ev_ShowMultiRange,
   ev_ShowExprName,
   ev_ShowUnits
};
#endif

