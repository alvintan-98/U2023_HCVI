/*************************************************************************\    
* (c) Copyright 2002-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * Cosmos::  CapCommands initialization interface.
 *  Header to define standard Cap commands that are part of the basic interface.
*/
/*
Acknowledgments: Derived from the XTOS ITA::AreaCommands implementation.
*/
#pragma once

namespace LTXC
{
	namespace Cosmos {
		namespace CapImpl { // Methods to allow correct DllMain initialization order.
			void CapAreaCmdsInitialize(); 
			void CapConfigCmdsInitialize();
			void CapDebugCmdsInitialize();
			void CapHelpCmdsInitialize();
		}
		// RootNavigator handles itself.
	}
}
