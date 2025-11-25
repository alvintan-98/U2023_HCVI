// *********************************************************************************
// *  Confidential and Proprietary.  Copyright (C) 1998 by LTX, San Jose, CA.      *
// *  Unpublished - All Rights Reserved Under Copyright Laws Of The United States. *
// *                        All Rights Reserved.                                   *
// *                                                                               *
// *  LTX reserves all rights, title and interest with respect to copying,         *
// *  modification or the distribution of such software programs and associated    *
// *  documentation.                                                               *
// *                                                                               *
// *  Module:   enVaccessLib_Tester.cxx                                            *
// *                                                                               *
// *  Created:  09/16/98 for enVision++ OS                                         *
// *                                                                               *
// *  Purpose:  This file contains the enVision Access Library Tester API.         *
// *                                                                               *
// *  History:  Rev   Date      Intls  Comments                                    *
// *            ----  --------  -----  ------------------------------------------- *
// *            R10   09/16/98  CEA    LTXun00311 - Created file and added the     *
// *                                   recalibrate API.                            *
// *********************************************************************************

#include <enVaccessLib.hxx>
#include "include/GhostExec.hxx"
#include "include/sts.hxx"
#include <mtplib/enVaccessLib_Client.hxx>

void EAL_recalibrate_tester( STS & )
{
   SharedMemory::lock shmLock;

   EV_Command(EXEC_RECALIBRATION);
}

void EAL_reset_digital_system( unsigned int reset_flags )
{
   ev_RTLS_sys_resources r_flags = (ev_RTLS_sys_resources)reset_flags;
   SharedMemory::lock shmLock;

   EV_Command(EXEC_HW_RESET,BaseSharedObjectPtr::SHMNULL() ,(int16)r_flags );
}
//------------------------------------------------------------------------------
void EAL_SetForcePatternReload( boolean the_new_value,
                                boolean the_flow_level_scope )
{
   SharedMemory::lock shmLock;
   EV_CURTP->SetForcePatternReload( the_new_value, the_flow_level_scope );
}

EVP_OverrideMode EAL_GetForcePatternReload( boolean the_flow_level_scope )
{
   SharedMemory::lock shmLock;
   return EV_CURTP->GetForcePatternReload( the_flow_level_scope );
}

void EAL_SetSkipPatternLoad( boolean the_new_value )
{
   EV_CURTP->SetSkipPatternLoad( the_new_value );
}

boolean EAL_GetSkipPatternLoad( void )
{
   return EV_CURTP->GetSkipPatternLoad();
}

