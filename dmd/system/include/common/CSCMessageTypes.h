#ifndef  _CSC_MESSAGE_TYPES_H_

namespace csc {

// do not change the order. This is the output level.
// In some case, only warning/error are display.
enum CSCMsgType {
	Message_T,
	Summary_T,
	Script_T,
	Warning_T,
	Error_T,
	// Execute a command.  No result or status.  NOTE:  For legacy reasons
	// DmdCommand_T echos the command but others explicitly need to request
	// an echo.
	DmdCommand_T,
	DmdCommandNoEcho_T,
	// Execute a command and return any command result.
	DmdCommandResult_T,
	DmdCommandResultEcho_T,
	// Execute a command and ALWAYS return CSCCmdDmdStatus.
	DmdCommandStatus_T,
	DmdCommandStatusEcho_T,
};

enum CSCOutputTypes {
	CSC_DEBUG,
	CSC_SUMMARY,
	CSC_SCRIPT
};

} // namespace csc

#define	 _CSC_MESSAGE_TYPES_H_
#endif //_CSC_MESSAGE_TYPES_H_
