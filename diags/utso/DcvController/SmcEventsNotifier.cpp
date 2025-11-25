/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Vasil Sargsyan
// Module: SmcEventsNotifier.h
// Created: May 6, 2011
// Description:
//             Implementation of class for Smc Events Notifier.
//
// History:
//            2011/05/06  -mpb- Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#include "SmcEventsNotifier.h"
#include <boost/assign/list_of.hpp>    // for map_list_of
#include<Unison.h>
#include "diagSummary.hxx"             // for DCV::DiagSummaryReport::
#include "DcvDlogControl.h"            // for DcvDlogControl::
#include "config/rack_hp34401/DMMGlobals.h"            // for SYSTEM_METER_NAME
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "UTL_UDSTaskDescription.h"    // for UTL_UDSTaskDesc

#include "libdiags/phx_DcvUtil/phx_digitalUtils.h"
#include "config/infrastructures/PhxInfrastruc/loadboard/LoadBoard.h" // Loadboard Instrument type.

namespace {

std::map<UDS::DiagRoles, std::string> roleNamesMap = boost::assign::map_list_of
	(UDS::PM_USER,         "PmUser") 
	(UDS::SYS_USER,        "SysUser")
	(UDS::EXT_SYS_USER,    "ExtSysUser")
	(UDS::BOARD_USER,      "BoardUser")
	(UDS::ENG_DEV,         "EngDev")
	(UDS::ROLE_UNDEFINED,  "UndefinedRole");

};

using namespace UTL;
using namespace DCV;
using namespace LTXC;

void SmcEventsNotifier::InitParams()
{
}

void SmcEventsNotifier::TaskSetup()
{
}

void SmcEventsNotifier::DCVTaskExecute()
{
	typedef struct 
	{
		const char* name;
		const char* msg;
	} EventParam;

	static EventParam eventParams[]=
	{
		{"EndTask", 		"#........................End task"},
		{"EndTaskGroup",	"#....................End task group"},
		{"EndLastTask", 	"#................End last task"},
		{"EndLoop", 		"#............End loop"},
		{"EndLastLoop", 	"#........End last loop"},
		{"JobUnload",		"#....Job unload"},
		{"JobLoad", 		"#....Job load"},
		{"StartFirstLoop",	"#........Start first loop"},
		{"StartLoop",		"#............Start Loop"},
		{"StartFirstTask",	"#................Start first task"},
		{"StartTaskGroup",	"#....................Start task group"},
		{"StartTask",		"#........................Start task"},
		{"CloseStdfFiles",	"#...Close Stdf Files"}
	};
	static int iEvents = sizeof(eventParams)/sizeof(EventParam);

    static UDS::UDIAGS_ControlLayer *controlLayer = UDS::UDIAGS_ControlLayer::GetUDIAGS_ControlLayer();
    static UDS::UTL_UDSGlobalTaskList *globalTaskList = controlLayer->GetGlobalTaskList();
    static int calInterval = 0;

	BoolS event=false;
    IntS lastTaskId = -1;
    UDS::UTL_UDSTaskDesc* taskDesc = NULL;

	// Get the "CloseStdfFileOn" parameter value 
	StringS sCloseStdfFilesOn;
	if(!GetTaskParameter ("CloseStdfFilesOn", sCloseStdfFilesOn, "")) {
		GenericDlog::DLogTestMessage( 1,"Error in %s: \"CloseStdfFilesOn\" parameter not found",__FILE__);
		return;
	}

	static bool	sbTimedStdfFileEnable=false;
	BoolS bTimedStdfFileEnable=false;

	// Get the "TimedStdfFileName" parameter value 
	if(!GetTaskParameter ("TimedStdfFileName", bTimedStdfFileEnable, false)) {
		GenericDlog::DLogTestMessage( 1,"Error in %s: \"TimedStdfFileName\" parameter not found",__FILE__);
		return;
	}
	if(bTimedStdfFileEnable != sbTimedStdfFileEnable) {
		sbTimedStdfFileEnable = bTimedStdfFileEnable;

		DcvDlogControl::SetTimestampEnable(sbTimedStdfFileEnable);
	}

	// Event parameters should be examined by
	// the sequeence as they are defined in eventParams
	for(int i=0 ; i < iEvents ;i++) {
		if(!GetTaskParameter (eventParams[i].name, event, false)) {
			GenericDlog::DLogTestTitle("Parameter Check");
			GenericDlog::DLogFailMessage(/*slot*/ -1, /*chan*/ -1, /*ID*/ 0,
				"Error in SmcEventsNotifier: Parameter not found", eventParams[i].name);
			return;
		}
		if(event) {

			if( !strcmp(eventParams[i].name, "EndTask") )
			{
				GenericDlog::sendPdbTaskResults();

                if (calInterval)
                {
                    calInterval = 0;
                    DcvDlogControl::SetTaskCalInterval(calInterval);
                }

			} // "EndTask"

			else
			if( !strcmp(eventParams[i].name, "EndTaskGroup") )
			{
				// SPR 145258
				// For Optool compatibility, the name used in the diag_log_1 file
				// must match the name used when running in Optool, which uses the .una name.
				// 
				// This code derives the .una name from the STDF name of the task group.
				// By convention, the STDF name contains the ".una" name, (minus ".una")
				// e.g. "awghsb_cal", plus an optional add-on to create multiple stdf files.
				//
				// The name could be any of: ovi_cal, freq_std_cal, rf32_cal_part1
				// The diag_log_1_name is the substring up to and including "_cal", "_vrf", or "_ck".
				// This is especially important for calibration,
				// because optool uses the diag_log_1 entry to compute expiration date.

                if (taskDesc)
				{
					std::string log_name = (const char *) taskDesc->GetStdfName();
					size_t end_pos = log_name.find("_vrf");
					if (end_pos != std::string::npos) {
						log_name = log_name.substr(0, end_pos + 4);
					}
					end_pos = log_name.find("_cal");
					if (end_pos != std::string::npos) {
						log_name = log_name.substr(0, end_pos + 4);
					}
					end_pos = log_name.find("_ck");
					if (end_pos != std::string::npos) {
						log_name = log_name.substr(0, end_pos + 3);
					}
					const char *diag_log_1_name = log_name.c_str();

				// Store the history status for the optool diagpanel
                    DiagState rslt = DiagSummaryReport::create()->getProgramState();
					DcvDlogControl::setLogFiles(rslt, diag_log_1_name);
				}

				// Print the EndOfTest summary
				DcvDlogControl::EndOfTest();

				// Clear the Program Name to detect errors in the next task
				DcvDlogControl::SetProgramName("");

			} // "EndTaskGroup"

			else
			if( !strcmp(eventParams[i].name, "EndLastTask") )
			{
				// Closing STDF files at EndOfLastTask does not apply unless timed STDF files are enabled
				if (sbTimedStdfFileEnable && !strcmp((const char*) sCloseStdfFilesOn, eventParams[i].name)) {
					//GenericDlog::DLogTestMessage( 1, "\n ******** Close Timed STDF file on EndLastTask event *********\n");

					// Close the STDF files
					DcvDlogControl::ExecEnd();
				}
			} // "EndLastTask"

			else
			if( !strcmp(eventParams[i].name, "EndLastLoop") )
			{
				if (sbTimedStdfFileEnable && !strcmp((const char*) sCloseStdfFilesOn, eventParams[i].name) ) {
					//GenericDlog::DLogTestMessage( 1, "\n ******** Close Timed STDF file on EndLastLoop event *********\n");

					// Close the STDF files
					DcvDlogControl::ExecEnd();
				}
				// force the loadBoard to power down at the end of last loop. This is on DMDx and DxV
				if(Core::TesterBusIf().getSystemConfiguratorName() == "PHX") {
					//Disconnect the Cbits and power down the loadBoard.
					LTXC::Core::Resource resourceGroup("LoadBoardHandler");
					if (! resourceGroup.isEquivalent(LTXC::Core::Resource("Core::NullResourceGroup"))){
						using namespace LTXC::Core;
						for (RsrcItemIter rItr(resourceGroup); !rItr.atEnd(); ++rItr){
							Instrument&  instr((*rItr).getInstrument());
							Phoenix::LoadBoard *lbrd(dynamic_cast<Phoenix::LoadBoard*>(&instr));
							if (lbrd){
								std::string lbName = lbrd->getName();
								if (lbName.find("MAINSTREET") != std::string::npos){  //look for occurrence of substring "MAINSTREET"	
									int sduSlot = Phx_digitalUtils::getMSSduSlot(instr); // will also initialize the SDU used in this cage
									Phx_digitalUtils::resetCbits (sduSlot); // open all the Cbits on the SDU
									Phx_digitalUtils::pwrDownLoadBoard (sduSlot); // open all the Cbitspower on the SDU

								}
							}
						}
					}
				} //if(testerType == "PHX")
			} // "EndLastLoop"

			else
			if( !strcmp(eventParams[i].name, "JobUnload") )
			{
				// Always close the STDF files at JobUnload (does nothing if no STDF files have been created)
				DcvDlogControl::ExecEnd();

			} // "JobUnload"

			else
			if( !strcmp(eventParams[i].name, "StartFirstTask") )
			{
				// Get the build  name as a parameter to this event
				StringS sBuildName;
				if(!GetTaskParameter ("BuildName", sBuildName, "UNDEFINED")) {
					GenericDlog::DLogTestMessage( 1,
						"Error in %s: \"BuildName\" parameter not found",
						__FILE__);
					return;
				}

				// Print the Build Name
				GenericDlog::DLogTestMessage( 1, "\n########## Build : %s ##########", (const char*) sBuildName);
				
				// Print Tester Rev if not in simulation
				std::string testerType = Core::TesterBusIf().getSystemConfiguratorName();
				std::string testerOutput;
				static bool isSim = LTXC::Core::TesterBusIf().isSimMode();
				if(!isSim)
				{
					FILE *COSName = fopen("/etc/redhat-release", "r");
					char cOSNameOut[1024] {};
					if(COSName != NULL)
					{
						while (fgets(cOSNameOut, sizeof(cOSNameOut)-1, COSName) != NULL) 
						{
							int n = strlen(cOSNameOut);
							cOSNameOut[n-1] = '\0';
							GenericDlog::DLogTestMessage( 1, "%s",cOSNameOut);
						}
						fclose(COSName);
					}
					if(testerType == "PHX") 
					{
						ifstream PHXFile ("/proc/phoenixItf");
						if(PHXFile.is_open())
						{
							while(getline(PHXFile,testerOutput))
							{
								GenericDlog::DLogTestMessage( 1, "%s",testerOutput.c_str());
							}
							PHXFile.close();
						} 
						else 
						{
#if DEBUG
							GenericDlog::DLogTestMessage( 1, "\nPHX: File not found at \'/proc/phoenixItf\'");
#endif
						}
					} // end PHX Tester
					else if(testerType == "DMD")
					{
						ifstream DMDFile ("/proc/pci_access_ver");
						if(DMDFile.is_open())
						{
							while(getline(DMDFile,testerOutput))
							{
								GenericDlog::DLogTestMessage( 1, "%s",testerOutput.c_str());
							}
							DMDFile.close();
						} 
						else 
						{
#if DEBUG
							GenericDlog::DLogTestMessage( 1, "\nDMD: File not found at \'/proc/pci_access_ver\'");
#endif
						}
					} // end DMD Tester
					else if(testerType == "Xseries")
					{

					} // end Xseries Tester
					else 
					{
#if DEBUG
						COSMOS_THROW(Cosmos::RuntimeError,"\nUnknown tester", "");
#endif
					} // Other unknown Tester
				}
				
				// Print Model Name
				FILE *fp = popen("more /proc/cpuinfo | grep \"model name\"", "r");
				char buffer[128];
				if(fp == NULL)
				{
#if DEBUG
					GenericDlog::DLogTestMessage( 1, "\nFailed to read Model Name.");
#endif
				} 
				else 
				{
					fgets(buffer, sizeof(buffer)-1, fp);
					int n = strlen(buffer);
					if(n<1)
					{
						buffer[0] = '\0';
					}
					else
					{
					// remove newline
						buffer[n-1] = '\0';
					}
					GenericDlog::DLogTestMessage( 1, "%s",buffer);
				}
				pclose(fp);

				// Print the names of the installed meter(s).
				LTXC::Core::Resource resourceGroup(LTXC::SYSTEM_METER_NAME);
				if (! resourceGroup.isEquivalent(LTXC::Core::Resource("Core::NullResourceGroup"))) {
					// Iterate through the individual resource items, and log each
					// meter that is found.  Only one system meter is expected.
					using namespace LTXC::Core;
					for (RsrcItemIter rItr(resourceGroup); !rItr.atEnd(); ++rItr) {
						const InstrumentInfo&  iInfo((*rItr).getInstrInfo());
						int slot = iInfo.getSlotId();
						std::string name = iInfo.getName();
						const TesterBus::InstrumentTable& tbl = TesterBus::InstrumentTable::getInstrumentTable();
						std::string labels = tbl.getLabelNames(slot);
						// TODO:  log meter serial number when that information becomes
						// available.
						// std::string serial = iInfo.getUniqueId();
						GenericDlog::DLogTestMessage( 1, "System Meter : slot %d  %s  %s",
							slot, name.c_str(), labels.c_str());
					}
				}
				// Display current SMC+ user role
				GenericDlog::DLogTestMessage( 1, "Role = %s",
					(roleNamesMap[GetUserRole()]).c_str());

				// Slos selected pins
				StringS sSlotsSelPins;
				if(!GetTaskParameter ("SlotsSelectedPins", sSlotsSelPins, "UNDEFINED")) {
					GenericDlog::DLogTestMessage( 1,
						"Error in %s: \"SlotsSelectedPins\" parameter not found",
						__FILE__);
					return;
				}

				// Print the Slos selected pins
				if( *((const char*) sSlotsSelPins) )
					GenericDlog::DLogTestMessage( 1, "\n########## WARNING: Not all pins are selected for the following slots:\n%s\n\n", (const char*) sSlotsSelPins);

			} // "StartFirstTask"

			else
			if( !strcmp(eventParams[i].name, "StartTaskGroup") )
			{
				// Get the loadboard name as a parameter to this event
				StringS sLoadboardName;
				if(!GetTaskParameter ("ParamString1", sLoadboardName, "UNDEFINED")) {
					GenericDlog::DLogTestMessage( 1,
						"Error in %s: \"ParamString1\" parameter not found",
						__FILE__);
					return;
				}

				// Print the loadboard Name
				if( *((const char*) sLoadboardName) )
					GenericDlog::DLogTestMessage( 1, "\n########## LoadBoard : %s ##########", (const char*) sLoadboardName);

				// print in DataViewer the list of Finger/Chicklets boards ID info for installed load board.
				LTXC::Core::Resource resourceGroup("LoadBoardHandler");
				if (! resourceGroup.isEquivalent(LTXC::Core::Resource("Core::NullResourceGroup"))) 
				{
					using namespace LTXC::Core;
					for (RsrcItemIter rItr(resourceGroup); !rItr.atEnd(); ++rItr)
					{
						const InstrumentInfo&  iInfo((*rItr).getInstrInfo());
						int slot = iInfo.getSlotId();
						const std::string name = iInfo.getName();
						// print the loadboard ID info if part number is not empty
						if (!iInfo.getId().partNum().empty())
							GenericDlog::DLogTestMessage( 1, "Slot:%-2d %s FRU %-11s SN# %-8s VRev %-5s",
								slot,
								name.c_str(),
								iInfo.getId().partNum().c_str(),
								iInfo.getId().serialNum().c_str(),
								iInfo.getId().getFullVRev().c_str());

						const Instrument &instr ((*rItr).getInstrument());
						const Instrument::InstrModList &mList (instr.getModules());
						// print ID info for all loadboard's fingerboards and chicklets.
						for (size_t i = 0; i < mList.size(); ++i) {
							GenericDlog::DLogTestMessage( 1, "%-13s FRU %-11s SN# %-8s VRev %-5s %s",
									mList[i]->getName().c_str(),
									mList[i]->getId().partNum().c_str(),
									mList[i]->getId().serialNum().c_str(),
									mList[i]->getId().getFullVRev().c_str(),
									mList[i]->getId().getFullName().c_str());
						}
					}
				}
				else
					std::cout << "\n  LoadBoardHandler Resource group not found." <<  std::endl;

				// Get the task group name as a parameter to this event
				StringS sTaskGroupName;
				if(!GetTaskParameter ("TaskGroupName", sTaskGroupName, "UNDEFINED")) {
					GenericDlog::DLogTestMessage( 1,
						"Error in %s: \"TaskGroupName\" parameter not found",
						__FILE__);
					return;
				}

				const char *taskGroupName = (const char*) sTaskGroupName;

				DcvDlogControl::SetProgramName(taskGroupName);
				DcvDlogControl::SetCallback_GetDiagName(NULL);

				// Print the large "DCV Begin" banner
				DcvDlogControl::StartOfTest(taskGroupName);

			} // "StartTaskGroup"
			else
			if( !strcmp(eventParams[i].name, "StartTask") )
			{
				if(!GetTaskParameter ("UDSTaskIndex", lastTaskId, -1)) {
					GenericDlog::DLogTestMessage( 1,"Error in %s for StartTask event: \"UDSTaskIndex\" parameter not found",__FILE__);
				}
                else
                {
                    taskDesc = globalTaskList->GetTaskDesc(lastTaskId);

                    string taskName = taskDesc->GetInternalName();
                    DcvDlogControl::SetTaskName(taskName);

                    taskDesc->GetTaskParameter("CalInterval", calInterval);
                    if (calInterval)
                        DcvDlogControl::SetTaskCalInterval(calInterval);
                }
            } // StartTask
			else
			if( !strcmp(eventParams[i].name, "CloseStdfFiles") )
			{
				//GenericDlog::DLogTestMessage( 1, "\n ========== Close STDF files event =============\n");

				// Close the STDF files
				DcvDlogControl::ExecEnd();

			} // "CloseStdfFiles"
		}
	}

	// Get the text to be printed
	StringS sText;
	if(!GetTaskParameter ("PrintTxt", sText, "")) {
		GenericDlog::DLogTestMessage( 1,"Error in %s: \"PrintTxt\" parameter not found",__FILE__);
		return;
	}
	if( *((const char*) sText) )
	{
		// Print the text
		GenericDlog::DLogTestMessage( 1, "%s", (const char*) sText);
	}
}


// Hardware teardown
// The parameter is commented out to avoid compiler warnings re: unused args.
void SmcEventsNotifier::TaskCleanup(bool /*is_reset*/)
{
}


void SmcEventsNotifier::UpdateCharParams()
{
}
