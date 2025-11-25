#pragma once
//****************************************************************************
//
//
//****************************************************************************
//
//   $Workfile: CDeviceException.h $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2003
//
//   Version:       1.0
//
//   Date:          Sep, 12, 2003
//
//   Author:        Ben White
//
//   Description:   CDeviceException class contains the definition of all types of
//                  exception that are used (thrown) in the Device layer
//
//-----------------------------------------------------------------------------
//
//   Change log:
//
//   Date     Rev ID.      Author  Description
//   -------- ----------   ------  --------------------------------------------
//  09/12/2003	1.0	Ben White  Created
//
//=============================================================================

#ifndef __CDEVICEEXCEPTION_H__
#define __CDEVICEEXCEPTION_H__

#include "CErrorException.h"
#include "CWarningException.h"
#include "CFatalException.h"

//##****************************************************************************
//## class
//##        CSCErrorIllegalOfflineModeException
//##Description
//##        The user has requested an illegal value of offline mode via
//##        the DMD_OFFLINE environment variable.
//##        
//##Example:
//##        void someNotImplementedAPI(){
//##            CSCErrorIllegalOfflineModeException e();
//##            e.setFormattedMessage(e.getFormat(), APIName);
//##            THROW_FORMAT(e);
//##        }
//##
//##        main(){
//##            try{
//##                cscTester->someNotImplementedAPI();
//##            }
//##            catch (CSCErrorIllegalOfflineModeException& e){
//##                CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                msg->output(e.getMessage());
//##            }
//##        }
//##
//##****************************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorIllegalOfflineModeException, CSCErrorException)

//##****************************************************************************
//## class
//##        CSCErrorOnlineUnavailableException
//##Description
//##        The user has requested online mode, but no hardware was detected.
//##        
//##Example:
//##        void someNotImplementedAPI(){
//##            CSCErrorOnlineUnavailableException e();
//##            e.setFormattedMessage(e.getFormat(), APIName);
//##            THROW_FORMAT(e);
//##        }
//##
//##        main(){
//##            try{
//##                cscTester->someNotImplementedAPI();
//##            }
//##            catch (CSCErrorOnlineUnavailableException& e){
//##                CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                msg->output(e.getMessage());
//##            }
//##        }
//##
//##****************************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorOnlineUnavailableException, CSCErrorException)

//##****************************************************************************
//## class
//##        CSCErrorPalladiumUnavailableException
//##Description
//##        The user has requested Palladium simulation mode,
//##        but no Palladium hardware was detected.
//##        
//##Example:
//##        void someNotImplementedAPI(){
//##            CSCErrorPalladiumUnavailableException e();
//##            e.setFormattedMessage(e.getFormat(), APIName);
//##            THROW_FORMAT(e);
//##        }
//##
//##        main(){
//##            try{
//##                cscTester->someNotImplementedAPI();
//##            }
//##            catch (CSCErrorPalladiumUnavailableException& e){
//##                CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##                msg->output(e.getMessage());
//##            }
//##        }
//##
//##****************************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorPalladiumUnavailableException, CSCErrorException)

#endif

