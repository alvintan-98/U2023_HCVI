#ifndef EXEUTIL_INCLUDE_EXECCMDINTERFACE_H_HEADER_INCLUDED_C10DD46D
#define EXEUTIL_INCLUDE_EXECCMDINTERFACE_H_HEADER_INCLUDED_C10DD46D

#include <string>
#include "TstExecCmd.h"

/**
   Description:
   \n This is the interface class that enables users to customize commands and
   execute commands from the test program. The command executed can be a custom 
   command or command built into the system.
   \n
   \n Note: Templates exist for writing the code required to implement a user
   command. They are:
   \n $DMD/template/Standard_userCmd.h
   \n $DMD/template/Standard_userCmd.cpp
   \n
   \n Once the Commands are defined, use the create() and createSub() API's as defined below.
*/
class CSCCmdInterface
{
 public:
   virtual ~CSCCmdInterface() {}

    /**
       Adds a user's customized command. 
       \n The user creates a command and passes the command pointer to this API.
       The command will be added to the command buffer. It can be called either 
       from test executive dmd_exe> prompt or from the test program. This API 
       must be called in the user_command() User Callback function and be
       compiled and linked with the user test program shared library.
       \par synopsis cscExec->Cmd()->create(CSCTstExecCmd* myCmd)
       \param[in] myCmd user command to be added
       \return void
    */
   virtual void create(
      CSCTstExecCmd* myCmd) = 0;

   /**
      Removes a user command. The API searches for the specified keyword to find a
      command and assure that it is a user command. Only user commands can be
      removed. To redefine a command, the user must delete the existing
      command, change it, and create() it again
      \par synopsis cscExec->Cmd()->remove(const std::string & myCmdKeyword)
      \param[in] myCmdKeyword keyword for command to be removed
      \return void
   */
   virtual void remove(
      const std::string & myCmdKeyword) = 0;

    /**
       Executes a user command from the user test program. 
       The user must pass in the command keywords and arguments in one string.
       The command will be executed and the test will proceed to the next statement
       in the user test program.
       \par synopsis cscExec->Cmd()->execute(const std::string &cmdStr)
       \param cmdStr command to run
       \return void
       \par Example
       \code
       // Execute the user command mySpecialRun
       cscExec->Cmd()->execute("mySpecialRun measure 1");

       // Execute the built-in Datalog command to enable all datalogs
       cscExec->Cmd()->execute("log all");
       \endcode
   */
   virtual void execute(
      const std::string &cmdStr) = 0;

   /**
      Adds a user sub command. The user creates a sub command and passes the command 
      pointer to this API. The user must also pass the parent command keyword or 
      pointer to addSub(). The command will be added in the parent command's subcommand buffer.
      It can be called either from the test executive prompt or from the test program.
      \par synopsis cscExec->Cmd()->createSub(CSCTstExecCmd *pCmd, CSCTstExecCmd *subCmd)
      \param[in] pCmd parent command.
      \param[in] subCmd subcommand to be added.
      \return void
      \par Example
      \code
      #include "UserTimingSetupCmd.h" // user command header

      user_main() {
        CSCTstExecCmd  *myCmd;
	CSCTstExecCmd  *mySubCmd;

	myCmd = new UserTimingSetupCmd;
	mySubCmd = new UserTimingSetupSubCmd;
	cscExec->Cmd()->createSub(myCmd, mySubCmd);
      }
      \endcode
   */
   virtual void createSub(CSCTstExecCmd *pCmd, CSCTstExecCmd *subCmd) = 0;

    /**
      Adds a user sub command. The user creates a sub command and passes the command 
      pointer to this API. The user must also pass the parent command keyword or 
      pointer to addSub(). The command will be added in the parent command's subcommand buffer.
      It can be called either from the test executive prompt or from the test program.
      \par synopsis cscExec->Cmd()->createSub(const std::string &pCmd, CSCTstExecCmd *subCmd)
      \return void
      \param[in] pCmd The command keyword of the parent command. The new sub command will be added for this command.
      \param[in] subCmd The sub command to be added
      \par Example
      \code
      #include "UserTimingSetupCmd.h"
      user_main() {
          CSCTstExecCmd *myCmd; 
	  CSCTstExecCmd *mySubCmd; 

	  myCmd = new UserTimingSetupCmd; 
	  mySubCmd = new UserTimingSetupSubCmd;
	  cscExec->Cmd()->createSub("mySpecialRun", mySubCmd);
      } 
      \endcode
    */
   virtual void createSub(
      const std::string &pCmd, 
      CSCTstExecCmd *subCmd) = 0;

#ifndef DOXYGEN_SHOULD_SKIP_THIS
   /**
    Returns the instance.
    */
   static CSCCmdInterface* getInstance();

   /*
     Sets the instance for the class. This is set by test executive at init
     time to pass the implementation object.
     \param[in] obj the object instance to set.
   */
   static void setInstance(
      CSCCmdInterface* obj);

 protected:

   /**
    * constructor
    */
   CSCCmdInterface();
   /**
   copy constructor.
   \param[in] right 
   */
   CSCCmdInterface(
      // Description:
      // Direction:
      // Unit:
      const CSCCmdInterface & right);

 private:
   // singleton instance. It will be set at init time.
   static CSCCmdInterface *m_instance;
#endif /* DOXYGEN_SHOULD_SKIP_THIS */
};



#endif /* EXEUTIL_INCLUDE_EXECCMDINTERFACE_H_HEADER_INCLUDED_C10DD46D */

