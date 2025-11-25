/************************************************************************************************************************************/
/*  (c) Copyright 2014, LTX-Credence Corporation.                                                                                              */
/*  This computer program includes Confidential, Proprietary Information and is a trade secret of LTX-Credence.          */
/*  You are free to use this example code in your own programs however you wish.  This code must not be disclosed  */
/*  outside your company unless with other LTX-Credence customers for legitimate business or educational purposes. */  
/*  All Rights Reserved.                                                                                                                                    */
/************************************************************************************************************************************/

#include "LBInterfaceImpl.h"
#include "dev/PluginManager.h"
#include "dev/Plugin.h"


#pragma once

namespace LTXC
{
	class LoadboardPlugin : public RunTime::Plugin
	{
	  /// pointer to the server
	  Uipc::LocalServer * uipc_server;  
	  
	   /// pointer to the load board reader's implementation	  
	  LBServerImpl * my_server;  

	  
	public:
	/**
	     Constructor for the plugin. It holds the server that does the actual communication.
	 **/
	  LoadboardPlugin();
	  
	  /// Receives system messages and sends them to all of the referenced tool connections
	  void ProcessEvent(RunTime::PluginEvent event);
	};
}




