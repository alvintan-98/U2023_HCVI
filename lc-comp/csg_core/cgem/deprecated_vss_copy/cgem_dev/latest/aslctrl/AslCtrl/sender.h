// Machine generated IDispatch wrapper class(es) created with ClassWizard
/////////////////////////////////////////////////////////////////////////////
// IANet wrapper class

class Sender : public COleDispatchDriver
{
public:
	Sender() {}		// Calls COleDispatchDriver default constructor
	Sender(LPDISPATCH pDispatch) : COleDispatchDriver(pDispatch) {}
	Sender(const Sender& dispatchSrc) : COleDispatchDriver(dispatchSrc) {}

// Attributes
public:

// Operations
public:
	BOOL SetOperName(LPCTSTR sName);
	BOOL StartProgram();
	BOOL StopProgram();
	BOOL Connect();
	BOOL Disconnect();
	long LoadProgram(LPCTSTR sProgName, LPCTSTR sLimSet, LPCTSTR sLotID, long nLotSize);
	BOOL GoRemote();
	BOOL GoLocal();
	BOOL PauseProgram();
	BOOL ResumeProgram();
	BOOL CloseLot();
	BOOL EndLotWithOutUpdate();
	BOOL SetNewLot(LPCTSTR sLotID);
	BOOL IsTesterBusy();
	BOOL CloseAsl();	
};
