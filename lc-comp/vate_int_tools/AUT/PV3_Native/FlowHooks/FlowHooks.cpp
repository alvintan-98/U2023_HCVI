/*
01/19/2009 sboyajya	FREmn12781   int  FlowFunctions::GetSubtestLimitType(int iFunctIndxInFlow, int 
								 iSubtestIndx, int iSite): Last parameter(iSite) is superfluous.
01/20/2009 sboyajya	FREmn12779	 All functions, which return string(e.g. GetFunctionName, 
								 GetParameterName and etc), should requre lenght of returned string as a parameter.
01/20/2009 sboyajya	FREmn12786	 Spelling error in GetSubtsetLimitMinMaxFloat, SetSubtsetLimitMinMaxFloat, GetSubtsetLimitMinMaxHex and 
								 GetSubtsetLimitMinMaxHex functions name (should be Subtest)
01/22/2009 sboyajya FREmn12791:  Function parameter type for HEX should be changed from short to unsigned short.
01/26/2009 sboyajya	FREmn12795:  GetSiteState and SetSiteState functions works wrong.
01/27/2009 sboyajya FREmn12800:  SetSubtestLimitScale and GetSubtestDeltaLimit functions don't work.See Flow Functions class.
01/27/2009 sboyajya FREmn12802:  FlowHook. In/out param problems in Datalog function.
12/08/2011 rmkrtchy ERT 138910:  syncGroupStart/syncGroupEnd callbacks adding.
*/

// FlowHooks.cpp : Defines the entry point for the DLL application.
//
///////////////////////////////////
//Flow hooks 

#include "stdafx.h"
#include "FlowHooks.h"
#include <stdio.h>

FLOWHOOKS_API void HOOK_LoadProgram(char *ProgramName, char *FlowName)
{
// FH.FlowManagement.RestoreFlowData(TRUE);// jp	
}

FLOWHOOKS_API void HOOK_CloseProgram(char *ProgramName, char *FlowName)
{
	
}

FLOWHOOKS_API void HOOK_SOT()
{

	int iCount;
	FH.Site.GetSiteCount(iCount);

	char sz [30] = "";
	FH.FlowManagement.GetCurrentFlowName(sz,30);
	char F1_F14_S3_S4[30] = "F1_F14_S3_S4_HI_CURRENT";
	char F1_F11_S1_S4[30] = "F1_F11_S1_S4";

		if (strcmp(sz, F1_F14_S3_S4)== 0)
		{
			if(FH.Site.IsSiteActive(1)) 	
				FH.Site.DisableSite(1); // disable site 1

			if(FH.Site.IsSiteActive(2))		
				FH.Site.DisableSite(2); // disable site 2

			if(FH.Site.IsSiteActive(3))		
				FH.Site.EnableSite(3); // enable site 3

			if(FH.Site.IsSiteActive(4))		
				FH.Site.EnableSite(4); // enable site 4
		}
		else
			if (strcmp(sz, F1_F11_S1_S4)== 0)
			{
			if(FH.Site.IsSiteActive(1)) 	
				FH.Site.EnableSite(1); // enable site 1

			if(FH.Site.IsSiteActive(2))		
				FH.Site.EnableSite(2); // enable site 2

			if(FH.Site.IsSiteActive(3))		
				FH.Site.EnableSite(3); // enable site 3

			if(FH.Site.IsSiteActive(4))		
				FH.Site.EnableSite(4); // enable site 4
			}

}

FLOWHOOKS_API void HOOK_EOT()
{

}

FLOWHOOKS_API void HOOK_LotStart(char* strSubLotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime, LotStartState state)
{
	
}

FLOWHOOKS_API void HOOK_SublotStart(char* strSubLotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	 
}

FLOWHOOKS_API void HOOK_MapStart(char* strMapID, const long numMap, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	
}

FLOWHOOKS_API void HOOK_LotEnd(const char* strSubLotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	 
}

FLOWHOOKS_API void HOOK_SublotEnd(const char* strSubLotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{

}

FLOWHOOKS_API void HOOK_MapEnd(const char* strMapID, const long numMap, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	
}

FLOWHOOKS_API void HOOK_InterruptLot()
{

}

FLOWHOOKS_API void HOOK_RestoreLot(const char* LotID, long X, long Y, long Z, long one_based_site)
{

}

FLOWHOOKS_API void HOOK_TestFunctionBegin(int indxInPrg, int indxInTfl)
{
	
}

FLOWHOOKS_API void HOOK_TestFunctionEnd(int indxInPrg, int indxInTfl)
{
	
}

FLOWHOOKS_API void HOOK_BeforeDatalog()
{

}

FLOWHOOKS_API void HOOK_BeforeBinning()
{

}

FLOWHOOKS_API void HOOK_InternalLoop()
{

}

FLOWHOOKS_API void HOOK_Alarm(bool isSystemGenerated, bool isAlarm, const char* AlarmRef, const char* AlarmStr, long ID, char* AlarmReply, const _TIMEVAL_ &alarmTime)
{

}

FLOWHOOKS_API void HOOK_ClearAlarm(const char* alarmStr)
{

}

FLOWHOOKS_API void HOOK_EquipmentStatusChange(const char* eqiupmentID, bool IsLoading, bool isWafer, bool RobotSetLotId,  const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{

}

FLOWHOOKS_API void HOOK_OnRobotCondition(const char* strRobotCondition)
{

}

FLOWHOOKS_API void HOOK_NextDevice(void)
{

}

FLOWHOOKS_API void HOOK_F12(void)
{

}

FLOWHOOKS_API void HOOK_DutPowerOn(void)
{

}

FLOWHOOKS_API void HOOK_DutPowerOff(void)
{

}

FLOWHOOKS_API void HOOK_SyncGroupStart(const int n_Sites, const int * SyncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime)
{

}

FLOWHOOKS_API void HOOK_SyncGroupEnd(const int n_Sites, const int * SyncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime)
{

}