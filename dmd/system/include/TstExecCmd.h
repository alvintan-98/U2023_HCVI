//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 7 $
//   $Date: 05/15/03 3:25p $
//   $Author: Hsun $
//
//****************************************************************************
//
//   $Workfile: TstExecCmd.h $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2003
//
//   Version:        1.0
//
//   Date:           05/19/03
//
//   Author:         Hong Sun
//
//   Description: Test executive command base class. All commands are sub class.
//
//-----------------------------------------------------------------------------
#ifndef TESTEXECUTIVE_INCLUDE_TSTEXECCMD_H_HEADER_INCLUDED_C158DAD3
#define TESTEXECUTIVE_INCLUDE_TSTEXECCMD_H_HEADER_INCLUDED_C158DAD3

#include <string>
#include <vector>
#include <map>

namespace CSC {
namespace DMD {

// For exec command execute status
enum CSCCommandStatus {
    EVENT_OK,
    EVENT_OK_NO_PROMPT,
    EVENT_FAIL,
    EVENT_EOT,
    EVENT_EXIT,
    EVENT_FINISH,
	EVENT_EOF,
};

enum CSCHelp_type {
    GENERAL,
    TIMING,
    LEVEL,
    BINNING,
    FUNCTIONAL,
    USER_COMMAND,
    PINPMUHELP,
    SEQHELP,
    SIGNALMAP,
    DPSHELP,
    ADCHELP,
    VISHELP,
    HDVIHELP,
    PMHELP,
    PRODUCTION,
    SUMMARY,
    INTERNAL,
    DATALOG,
    ROBOT,
    TESTOBJECT,
    TESTFLOW,
    DIBUHELP,
    DMSIHELP, 
    DIGHELP, 
    AWGHELP,
    SPEC_HELP,
    TMSHELP,
    APG_HELP,
    LDIHELP,
    PROFILE,
    DCM_HELP,
    DSM_HELP,
	MULTIWAVEHELP
};

// for test executive command execution level.
// load command has to run first, then run, pause commands.
// one command may be able to run at multiple levels, 
// so the command levels can be or (|) together.
// at mid of run, only STOP command will be accept.
enum CSCCommandLevels {
    CMD_LOAD_LEVEL  = 0x00001,
    CMD_RUN_LEVEL   = 0x00002,
    CMD_PAUSE_LEVEL = 0x00004,
    CMD_STOP_LEVEL  = 0x00008,
    CMD_ALL = CMD_LOAD_LEVEL|CMD_RUN_LEVEL|CMD_PAUSE_LEVEL
};

} // namespace DMD
} // namespace CSC

//##Documentation
//## CLASS:  
//##      CSCTstExecCmd
//## DESCRIPTION:
//##
//##     This is the base class for all commands. Each command class is a 
//##     sub class. It defines the abstract methods need filled in by each 
//##     command class. And each command can have sub commands. The sub 
//##     command means the second keyword for the command. If one command 
//##     need multiple keywords, it will need create multiple layer sub 
//##     commands. For example, SITE ON 1. SITE is the command keyword, 
//##     ON is the sub command keyword, 1 is the argument site to turn on. 

class CSCTstExecCmd
{
 public:
   CSCTstExecCmd();

   virtual ~CSCTstExecCmd();

   //this is for display on screen for double value.
   // since the value limits to [+/-]*.***[n/u/m][s/v/a].
   static const int VALUE_LEN = 10; 
   
   //## Documentation
   //## ------------------------------------------------------------------------
   //## NAME
   //##
   //##    addSubCmd
   //##
   //## SYNOPSIS
   //##
   //##    void addSubCmd(CSCTstExecCmd *cmd)
   //##
   //## RETURN VALUE
   //##
   //##    None.
   //## 
   //## ARGUMENTS
   //##
   //##    IN:
   //##        CSCTstExecCmd *cmd -- command need added.
   //## 
   //## DESCRIPTIONS
   //## 
   //##  Add sub command. Each command can have multiple sub commands.
   //## 
   //## ------------------------------------------------------------------------
   
   void addSubCmd(CSCTstExecCmd* cmd);

   //##Documentation
   //## ------------------------------------------------------------------------
   //## NAME
   //##
   //##    execute
   //## 
   //## SYNOPSIS
   //##
   //##    CSCCommandStatus execute(vector <string> &argv, CSCCmdResult **result)
   //##
   //## RETURN VALUE
   //##
   //##    EVENT_OK -- the command execute ok and ready for next command.
   //##    EVENT_FINISH -- need do eot and go to next device.
   //##
   //## ARGUMENTS
   //##
   //##    IN:
   //##        vector <string> argv - argument list.
   //##    OUT:
   //##        CSCCmdResult **result - result object.
   //##
   //## DESCRIPTIONS
   //##
   //##  This is abstract class.  
   //##  It is the command implementation func. In this func, it  can call 
   //##  APIs and/or calling the debugger command API to run a debug command.
   //##  The caller(parser) will call the checkValid() first, call execute().
   //##  so in this func, assume all the arguments are legal.
   //##
   //## ------------------------------------------------------------------------
   
   virtual CSC::DMD::CSCCommandStatus execute(std::vector <std::string> &argv, void *cmdResult) = 0;

   //##Documentation
   //## ------------------------------------------------------------------------
   //## NAME
   //## 
   //##    checkValid
   //##
   //## SYNOPSIS
   //##
   //##    void checkValid(std::vector <std::string> &argv)
   //##
   //## RETURN VALUE
   //##    NONE
   //##
   //## ARGUMENTS
   //##
   //##    IN:
   //##        vector <string> argv - argument list.
   //##
   //## DESCRIPTIONS
   //##
   //##  This is abstract class.                                  
   //##  It is the command validation check func. In this func, it can check 
   //##  if the arguments are legal. If there is syntax error, return ERROR.
   //##  the command usage will be display in the caller func.
   //##
   //## ------------------------------------------------------------------------

   virtual void checkValid(std::vector <std::string> &argv) = 0;

   //##Documentation
   //## ------------------------------------------------------------------------
   //## NAME
   //##
   //##   getKeyword 
   //##
   //## SYNOPSIS
   //##
   //##    string const &getKeyword()
   //##
   //## RETURN VALUE
   //##
   //##    string const  - the keyword for the command.
   //##
   //## ARGUMENTS
   //##    NONE.
   //##
   //## DESCRIPTIONS
   //##
   //## The function is getting the keyword for the command.
   //##
   //##
   //## ------------------------------------------------------------------------

   virtual std::string  const & getKeyword() const = 0;

   //##Documentation
   //## ------------------------------------------------------------------------
   //## NAME
   //##
   //##   getHelpType
   //##
   //## SYNOPSIS
   //##    
   //##    CSCHelp_type getHelpType() const
   //## 
   //## RETURN VALUE
   //##    
   //##    CSCHelp_type const  - the help category for the command.
   //## 
   //## ARGUMENTS
   //##    NONE.
   //## 
   //## DESCRIPTIONS
   //## 
   //## The function is getting the help category for the command. There are
   //## several category: general, timing, level, bin/prober, user commands.
   //##
   //## 
   //## -----------------------------------------------------------------------

   virtual CSC::DMD::CSCHelp_type getHelpType() const = 0;

   //##Documentation
   //## ------------------------------------------------------------------------
   //## NAME
   //##
   //##   getHelpMsg
   //##
   //## SYNOPSIS
   //##
   //##    string const &getHelpMsg() const
   //##
   //## RETURN VALUE
   //##
   //##    string const  - the help message for the command.
   //##
   //## ARGUMENTS
   //##    NONE.
   //##
   //## DESCRIPTIONS
   //##
   //## The function is getting the help message for the command.  This will be
   //## display in help command.
   //##
   //## 
   //## ------------------------------------------------------------------------

   virtual std::string const & getHelpMsg() const = 0;

   //##Documentation
   //## ------------------------------------------------------------------------
   //## NAME
   //##   
   //##   getUsgae
   //## 
   //## SYNOPSIS
   //##    
   //##    string const & getUsage() const
   //## 
   //## RETURN VALUE
   //##    
   //##    string const  - the usage for the command.
   //## 
   //## ARGUMENTS
   //##    NONE.
   //## 
   //## DESCRIPTIONS
   //##
   //## The function is getting the usage for the command.  This will be
   //## display when type help for the current command and when validate check
   //## fails.
   //##
   //##
   //## ------------------------------------------------------------------------

   virtual std::string  const &getUsage() const = 0;

   //##Documentation
   //## ------------------------------------------------------------------------
   //## NAME
   //##   
   //##   findSubCmd
   //## 
   //## SYNOPSIS
   //##    
   //##    CSCTstExecCmd * findSubCmd(const string &str)
   //## 
   //## RETURN VALUE
   //##    
   //##    CSCTstExecCmd *  - the found command.
   //##    NULL - if not found.
   //## 
   //## ARGUMENTS
   //##    
   //##    IN:
   //##        string - the keyword string for search.
   //## 
   //## DESCRIPTIONS
   //##
   //##    This func will search the sub command list to find match. Return
   //##    the command if found one, otherwise return NULL. 
   //##
   //##
   //## ------------------------------------------------------------------------

   CSCTstExecCmd* findSubCmd(const std::string &str);

   //##Documentation
   //## ------------------------------------------------------------------------
   //## NAME
   //##   
   //##   removeSubCmd
   //##   
   //## SYNOPSIS
   //##
   //##    void removeSubCmd()
   //##  
   //## RETURN VALUE
   //##    
   //##    None 
   //##  
   //## ARGUMENTS
   //##    
   //##    None
   //## 
   //## DESCRIPTIONS
   //##
   //##    This func will clear the sub command list. 
   //##
   //##
   //## ------------------------------------------------------------------------

   void removeSubCmd();

   //##Documentation
   //## ------------------------------------------------------------------------
   //## NAME
   //##
   //##   isSubCmds
   //##
   //## SYNOPSIS
   //##
   //##    bool isSubCmds()
   //##
   //## RETURN VALUE
   //##
   //##    true - sub command exist.
   //##    false - no sub command.
   //##
   //## ARGUMENTS
   //##
   //##    None
   //##
   //## DESCRIPTIONS
   //##
   //##    This func checks if there is sub command.
   //##
   //##
   //## ------------------------------------------------------------------------

   bool isSubCmds();
   
   //##Documentation
   //## ------------------------------------------------------------------------
   //## NAME
   //##
   //##   displaySubCmds
   //##
   //## SYNOPSIS
   //## 
   //##    void displaySubCmds()
   //##
   //## RETURN VALUE
   //##
   //##    None.
   //##
   //## ARGUMENTS
   //##
   //##    None
   //##
   //## DESCRIPTIONS
   //##
   //##    This func display all sub commands usage for help.
   //##
   //##
   //## ------------------------------------------------------------------------
   void displaySubCmds();

   void displaySubCmdsHelp();

   //##Documentation
   //##Documentation
   //## ------------------------------------------------------------------------
   //## NAME
   //##   
   //##   getCommandLevel
   //##
   //## SYNOPSIS
   //##    
   //##    int getCommandLevel() const
   //## 
   //## RETURN VALUE
   //##
   //##    int level - The command level that can be executed.
   //##              
   //## 
   //## ARGUMENTS
   //##    
   //##    NONE
   //##
   //## DESCRIPTIONS
   //##
   //##    This func will get current command level.
   //##    It is the command execution level. Normally it is 1. 
   //##    It means the commands have to executed after command level 0
   //##    executed. For example, load command is level 0.
   //##    By default, all commands are level 1.
   //##
   //## ------------------------------------------------------------------------

   virtual int getCommandLevel() const { return CSC::DMD::CMD_RUN_LEVEL | CSC::DMD::CMD_PAUSE_LEVEL; }

   //## ------------------------------------------------------------------------
   //## NAME
   //##   
   //##   toLower
   //##
   //## SYNOPSIS
   //##    
   //##   static void toLower(string &str);
   //##
   //## RETURN VALUE
   //##
   //##   NONE.
   //##
   //## ARGUMENTS
   //##
   //##    INOUT:  string &str - it will convert the string to lowercase
   //##            and set back to the string.
   //##
   //## DESCRIPTIONS
   //##
   //##    This func will convert the string to lowercase. It is static, so 
   //##    all other class can call it without defined a object.
   //##
   //##
   //## ------------------------------------------------------------------------
   //## convert to lower case.
   static void toLower(std::string &str);
   //## ------------------------------------------------------------------------
   //## NAME
   //##   
   //##   toLower
   //##
   //## SYNOPSIS
   //##    
   //##   static void toUpper(string &str);
   //##
   //## RETURN VALUE
   //##
   //##   NONE.
   //##
   //## ARGUMENTS
   //##
   //##    INOUT:  string &str - it will convert the string to uppercase
   //##            and set back to the string.
   //##
   //## DESCRIPTIONS
   //##
   //##    This func will convert the string to upper case. It is static, so 
   //##    all other class can call it without defined a object.
   //##
   //##
   //## -----------------------------------------------------------------------
   static void toUpper(std::string &str);

   //## ------------------------------------------------------------------------
   //## NAME
   //##
   //##   checkFileSuffix
   //##
   //## SYNOPSIS
   //##
   //##   void checkFileSuffix(const string &fileName, const string &suffix)
   //##
   //## RETURN VALUE
   //##
   //##   NONE.
   //##
   //## ARGUMENTS
   //##
   //##    IN:  string &fileName - The file name to be checked.
   //##         string &sunffix - the suffix to check.   
   //##
   //## DESCRIPTIONS
   //##
   //##    This func check the file name against the suffix. If it does not match, 
   //##    exception will be thrown. It is static, so
   //##    all other class can call it without defined a object.
   //##
   //##
   //## ------------------------------------------------------------------------
   //## convert to lower case.
   void checkFileSuffix(const std::string &fileName, const std::string &suffix);

   //reset the mode has been set.
   virtual void reset() {}

   //## parent of the command.
   CSCTstExecCmd *parent;

   virtual void * getResultObj() { return 0; }

   // this returns the object of tools updating status.
   virtual void * getUpdateNoticeObj() { return 0; }
 
 private:
   //##Documentation
   //## sub command map list. keyword is the string search key.
   std::map <std::string, CSCTstExecCmd *>  m_subCmdlist;

};



#endif /* TESTEXECUTIVE_INCLUDE_TSTEXECCMD_H_HEADER_INCLUDED_C158DAD3 */
