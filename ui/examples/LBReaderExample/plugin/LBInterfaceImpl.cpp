/************************************************************************************************************************************/
/*  (c) Copyright 2014, LTX-Credence Corporation.                                                                                              */
/*  This computer program includes Confidential, Proprietary Information and is a trade secret of LTX-Credence.          */
/*  You are free to use this example code in your own programs however you wish.  This code must not be disclosed  */
/*  outside your company unless with other LTX-Credence customers for legitimate business or educational purposes. */  
/*  All Rights Reserved.                                                                                                                                    */
/************************************************************************************************************************************/

#include "LBInterfaceImpl.h"
#include "Unison.h"

using namespace std;
using namespace LTXC;
using namespace Demo;
using namespace UTL;

/// Returns the prefix, partnumber, and revision string of the loadboard if found. Otherwise, zeros and empty string.
Loadboard LBServerImpl::ReadLoadboard()
{
  BoardInfoStruct info = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);
  return Loadboard {
    info.Prefix,
    info.PartNumber,
    static_cast<const char*>(info.Revision)
  };
}

/// Sends the message to all object references in the storage
void LBServerImpl::SendEventString(std::string& message)
{
   for (size_t ii = 0; ii < tools.size(); ++ii)
   {
	 if (tools[ii])
	 {
	   try
	   {	
		 tools[ii]->sendEvent(message);
	   }
	   catch (std::exception& exceptionEvent)
	   {
		 std::cout << "sending event to " << ii << "throws exception: " << exceptionEvent.what() << std::endl;		
	   }
	 }
   }
}

/// Adds the object reference to the storage.
void LBServerImpl::Subscribe(const Uipc::Object &tool)
{                                                             
  tools.push_back(new Demo::ToolCallback(tool));   	
}                            
      
/// Removes the object reference from the storage if found
void LBServerImpl::Unsubscribe(const Uipc::Object &tool)
{         
        // cycle through the stored objects to find the one that matches
	for (size_t ii = 0; ii < tools.size(); ii++)
	{
		if (tool == *tools[ii])
		{		
			// remove it from the list
			remove(ii);
			break;
		}
	}
}      

/// Removes the indexed item from the storage and deletes the plugin's copy of the object.
void LBServerImpl::remove(size_t which)
{
  if (which < tools.size())
  {
	delete tools[which];
	tools[which] = NULL;
	
	tools[which] = tools.back();
	tools.pop_back();
  }
}

/// Returns the tester name and OS
TesterDetails LBServerImpl::ReadTesterDetails()
{
  return TesterDetails {
    static_cast<const char *>(SYS.GetTesterName()),
    static_cast<const char *>(SYS.GetTesterOS())
  };
}

/// Returns the program file name
std::string LBServerImpl::ReadProgramFileName()
{
  return static_cast<const char *>(SYS.GetProgramFileName());
}


