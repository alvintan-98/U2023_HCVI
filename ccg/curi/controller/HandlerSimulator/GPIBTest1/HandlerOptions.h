#pragma once

class CHandlerOptions
{
public:
		typedef enum  
	{
		TTL_HANDLER_TYPE_SIMULATION_GENERIC =100,
		GPIB_HANDLER_TYPE_SIMULATION_GENERIC =200,
		GPIB_HANDLER_TYPE_SIMULATION_AETRIUM =201,
		RS232_HANDLER_TYPE_SIMULATION =300,
		UNKNOWN_HANDLER_TYPE_SIMULATION = 900
	}HandlerTypeEnumList;

private:
	HandlerTypeEnumList handlerType;
	bool pauseHandlerComm;
	bool stopHandlerComm;
public:
	CHandlerOptions(void)
	{
		pauseHandlerComm= false;
		stopHandlerComm=false;
	}
	~CHandlerOptions(void);
	void pauseHandler(bool myPause)
	{
		pauseHandlerComm = myPause;
	}
	void stopHandler(bool myStop)
	{
		stopHandlerComm = myStop;
	}
	bool getStopStatus() { return (stopHandlerComm);}
	bool getPauseStatus() {return (pauseHandlerComm);}
};
