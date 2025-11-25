/************************************************************************************************************************************/
/*  (c) Copyright 2014, LTX-Credence Corporation.                                                                                              */
/*  This computer program includes Confidential, Proprietary Information and is a trade secret of LTX-Credence.          */
/*  You are free to use this example code in your own programs however you wish.  This code must not be disclosed  */
/*  outside your company unless with other LTX-Credence customers for legitimate business or educational purposes. */  
/*  All Rights Reserved.                                                                                                                                    */
/************************************************************************************************************************************/

#include "LoadboardPlugin.h"
#include "Unison.h"

using namespace LTXC;
using namespace RunTime;
using namespace Demo;

/// Create an instance of the plug in.
LTXC::LoadboardPlugin MyPluginInstance;

/// LoadboardPlugin constructor creates the LocalServer
LoadboardPlugin::LoadboardPlugin() : Plugin("LoadboardPlugin")
{
  uipc_server = new Uipc::LocalServer("LoadboardTool");
  my_server = new LBServerImpl();
  uipc_server->serve(my_server, "top");
}

/// Sends event string to all subscribed tools.
void LoadboardPlugin::ProcessEvent(RunTime::PluginEvent event)
{
  std::string message = "Event not handled";

  switch(event)
  {
  case PLUGIN_EVENT_PROGRAM_PINMAP_UPDATED:
	message = "Processing PLUGIN_EVENT_PROGRAM_PINMAP_UPDATED";
	break;
  case PLUGIN_EVENT_PROGRAM_START:
	message = "Processing PLUGIN_EVENT_PROGRAM_START";
	break;
  case PLUGIN_EVENT_PROGRAM_END_OF_TEST:
	message = "Processing PLUGIN_EVENT_PROGRAM_END_OF_TEST";
	break;
  default:
	message = "Processing Unknown event";
	break;
  }
  my_server->SendEventString(message);

}
