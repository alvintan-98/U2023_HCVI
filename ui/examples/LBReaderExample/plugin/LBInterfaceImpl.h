/************************************************************************************************************************************/
/*  (c) Copyright 2014, LTX-Credence Corporation.                                                                                              */
/*  This computer program includes Confidential, Proprietary Information and is a trade secret of LTX-Credence.          */
/*  You are free to use this example code in your own programs however you wish.  This code must not be disclosed  */
/*  outside your company unless with other LTX-Credence customers for legitimate business or educational purposes. */  
/*  All Rights Reserved.                                                                                                                                    */
/************************************************************************************************************************************/

#include "LBReaderInterface.h"
#include "ToolInterface.h"
#include <vector>


#pragma once

namespace LTXC
{
	  // this class implements the interface to the plugin
	  class LBServerImpl: public Demo::LBReaderInterfaceServant
	  {
	  public:
	        /**
			Constructor for the server implementation
		**/
		LBServerImpl() : LBReaderInterfaceServant() {}
		virtual Demo::Loadboard 	ReadLoadboard();
		virtual Demo::TesterDetails ReadTesterDetails();
		virtual std::string 		ReadProgramFileName();

		/// Subscribe tesll the plugin to add the object reference to the tool callback
		virtual void Subscribe(const LTXC::Uipc::Object &tool);
		
		/// Unsubscribe tells the plugin to remove the object reference from the tool callback
		virtual void Unsubscribe(const LTXC::Uipc::Object &tool);
		
		/// this function is used internally to send the event string to the tool
		/// using the registered object reference. 
		void SendEventString(std::string &eventString);

	  private:
	  
	  	/// Removes the tool callback object references from our stored references
		void remove(size_t which);
		
		/// a place to store the object references passed into the plugin
		std::vector<Demo::ToolCallback *> tools;
   };
}




