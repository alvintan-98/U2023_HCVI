////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation   2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Denise Nguyen (dnguyen)
// Module:      TestDescTest.cpp
// Created:     Tuesday Feb 2, 2010
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              02/02/10       Initial implementation, dnguyen_UTL_127887
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <unit_test/LtxSutMacros.h>
#include <UTL_UDSTaskDescription.h>
#include <UTL_UDSParser.h>
#include <TestProg.hxx>

#ifndef UDIAGS_CONTROLLAYER_H
#endif

using namespace UDS;
static FILE *the_file = stdout;

const char taskGroupName[4][40] = {"Check", "Check_Digital", "Check_Digital_FX2", "Check_Digital_FX2_Func"};
const char taskGroupExtName[4][40] = {"Checkers", "Digital", "FX2", "Functional"};
const char taskGroupParent[4][40] = {"Root", "Check", "Check_Digital", "Check_Digital_FX2"};
const char taskGroupDescription[4][128] = {"pre_Calibration Checkers", "", "FX2 Digital Checkers", "Pattern Burst Checkers for FX2"};
const char taskGroupLib[4][128] = {"MyChecker.so", "", "FX2_DigitalCheckTasks.so", ""};
const char taskGroupClass[4][40] = {"MyCheck", "", "", "FX2_BurstTest"};
const char taskGroupSTDF[4][40] = {"", "", "FX2_Datalog", ""};

const char taskName[2][40] = {"Check_Digital_FX2_Func_2MHzBurst", "Check_Digital_FX2_Func_25MHzBurst"};
const char taskExtName[2][40] = {"2MHzBurst", "25MHzBurst"};
const char taskParent[2][40] = {"Check_Digital_FX2_Func", "Check_Digital_FX2_Func"};
const char taskDescription[2][128] = {"Pattern Burst at 2MHz", "Pattern Burst at 25MHz"};


TEST(TaskDescTesting)
{
    int ii = 0;
    UTL_UDSGlobalTaskList* taskList = new(BASE_SHMINFO) UTL_UDSGlobalTaskList();
    CHECK(taskList != NULL);
    if (taskList == NULL);
    
    for (ii = 0; ii < 4; ii++) {
        taskList->AddTaskDesc(true, taskGroupName[ii], taskGroupParent[ii], taskGroupLib[ii], taskGroupClass[ii]);
        UTL_UDSTaskDesc *taskDesc = taskList->GetTaskDesc(taskGroupName[ii]);
        CHECK(taskDesc != NULL);
        if (taskDesc) {
            taskDesc->SetExternalName(taskGroupExtName[ii]);
            if (*taskGroupDescription[ii] != '\0') {
                taskDesc->SetDescription(taskGroupDescription[ii]);
            }
            if (ii == 0) {
                taskDesc->SetOrder(1);
                CHECK_EQUAL(taskDesc->GetOrder(), 1);
                const char *sValue = "MyValueStr";
                taskDesc->AddTaskParameter("MinStr", sValue);
                taskDesc->AddTaskParameter("MaxStr", sValue);
            } else if (ii == 2) {
                taskDesc->SetOrder(4);
                CHECK_EQUAL(taskDesc->GetOrder(), 4);
            } else if (ii == 3) {
                double  value = 200;
                const char *patname = "RzRoCheckPat";
                taskDesc->AddTaskParameter("MinFrequency", value);
                taskDesc->AddTaskParameter("MaxFrequency", value);
                taskDesc->AddTaskParameter("PatternFile", patname);
                const char *patName = NULL;
                const char *comment = NULL;
                if (taskDesc->GetTaskParameter("PatternFile", patName) == true) {
                    CHECK(patName != 0);
                    CHECK_EQUAL(patName, "RzRoCheckPat");
                }
            }
            taskDesc->SetStdfName(taskGroupSTDF[ii]);
        }              
    }                      
                           
    for (ii = 0; ii < 2; ii++) {        
        taskList->AddTaskDesc(false, taskName[ii], taskParent[ii]);
        UTL_UDSTaskDesc *taskDesc = taskList->GetTaskDesc(taskName[ii]);
        const char *comment = NULL;
        CHECK(taskDesc != NULL);
        if (taskDesc) {
            taskDesc->SetExternalName(taskExtName[ii]);
            if (*taskDescription[ii] != '\0') {
                taskDesc->SetDescription(taskDescription[ii]);
            }
            if (ii == 0) {
                taskDesc->SetOrder(1);
                CHECK_EQUAL(taskDesc->GetOrder(), 1);
                double  value = 2.0;
                taskDesc->AddTaskParameter("Frequency", value, "This is the task parameter frequency");
                value = 0;
                if (taskDesc->GetTaskParameter("Frequency", value) == true) {
                    CHECK_EQUAL(value, 2.0);
                    comment = taskDesc->GetTaskParameterComment("Frequency"); 
                    CHECK_EQUAL(comment, "This is the task parameter frequency");
                }
            } else {
                taskDesc->SetOrder(100);
                CHECK_EQUAL(taskDesc->GetOrder(), 100);
                double  value = 100.0;
                const char* patname = "NRZCheckPat";
                taskDesc->AddTaskParameter("Frequency", value);
                taskDesc->AddTaskParameter("PatternFile", patname);
                value = 0;
                const char *patName = NULL;
                if (taskDesc->GetTaskParameter("PatternFile", patName) == true) {
                    CHECK(patName != 0);
                    CHECK_EQUAL(patName, "NRZCheckPat");
                }
            }
        }
    }
    if (getenv("DUMP_TASKDESC")) {
        for (ii = 0; ii < taskList->GetNumberOfTaskDescs(); ii++) {
            UTL_UDSTaskDesc *taskDesc = taskList->GetTaskDesc(ii);
            CHECK(taskDesc != NULL);
            if (taskDesc) {
                printf("=========== TaskDescription %d ==============\n", ii+1);
                taskDesc->DumpAll(the_file);
           }
        }
    }
    delete taskList;
}


/* Remove this test since it was use originally to check the readback of the file it was create
   However; we don't want to include this test from now forward since these bogus data
   might cause failure for real tasklist file because when we load data form the file, it will
   add to globalTaskList ptr from EV_CURTP object, 

TEST(XMLTaskDescTesting)
{
    printf("\n\n\n=========== Test from Loading XML File ===============\n");
    int ii = 0;
    UTL_UDSGlobalTaskList* taskList = EV_CURTP->GetUDSGlobalTaskList();
    CHECK(taskList != NULL);
    if (taskList) 
    {
       UDIAGS_ControlLayer *controlLayer = UDIAGS_ControlLayer::GetUDIAGS_ControlLayer();
       const char *xmlFile =  "/vobs/objects/diag_support/unit_test/UDSTest.xml";
       bool status = UTLLoadUDSTaskDescFile(xmlFile);
       CHECK(status == true);
       if (status == true) 
       {
           for (ii = 0; ii < taskList->GetNumberOfTaskDescs(); ii++) {
               UTL_UDSTaskDesc *taskDesc = taskList->GetTaskDesc(ii);
               CHECK(taskDesc != NULL);
               if (taskDesc) {
                   printf("=========== TaskDescription %d ==============\n", ii+1);
                   taskDesc->DumpAll(the_file);
               }
               if (taskDesc->GetHardwareTypeStr() != NULL)
               {
		   // example of how to parse the hardware or attributes 
		   // string with ',' delimiter
                   std::string delimiters = ",";
                   std::string hwtypeStr = taskDesc->GetHardwareTypeStr();
                   std::string::size_type lastPos = hwtypeStr.find_first_not_of(delimiters, 0); // skip delimiters at beginning.
                   std::string::size_type pos = hwtypeStr.find_first_of(delimiters, lastPos); // find first "non-delimiter".

                   while (std::string::npos != pos || std::string::npos != lastPos)
                   {
                       std::string hwtypeToken = hwtypeStr.substr(lastPos, pos - lastPos);
                       printf("HardwareType = %s\n", hwtypeToken.c_str()); 
                       lastPos = hwtypeStr.find_first_not_of(delimiters, pos);// skip delimiters.  Note the "not_of"   
                       pos = hwtypeStr.find_first_of(delimiters, lastPos);// find next "non-delimiter"
                   }
               }
           }
       }
    }
}
*/




TEST(XMLTaskSetupTesting)
{
    const char *xmlFile = "/vobs/objects/diag_support/unit_test/UDSSetupListTest.xml";
    bool status = UTLLoadUDSSetupListFile(xmlFile);
    CHECK(status == true);
    UTL_UDSGlobalTaskList *taskList = EV_CURTP->GetUDSGlobalTaskList();
    taskList->DumpSetupList(stderr);

}

TEST(LoadTaskTesting)
{
    const char *ltxpath = getenv("LTXC_DIAG_PATH");
    if (!ltxpath)
       setenv ("LTXC_DIAG_PATH", "/vobs/objects/diag_support/unit_test", 1);
    UTL_UDSGlobalTaskList *taskList = EV_CURTP->GetUDSGlobalTaskList();
    // Load all task list files under default directory
    bool status = UTLLoadUDSTasks(false);  // if duplicate task, force error
    CHECK(status == true);
    if (getenv("DUMP_TASKDESC")) 
        taskList->DebugDump(stderr, NULL);
    // Check that something was read in.
    if (!ltxpath)
        CHECK(taskList->GetNumberOfTaskDescs() > 2);
}



namespace {
	// This map has task <Order> number as the key, and task name as the second.
	std::map<int, std::string> taskMap;
}

TEST(OrderTest)
{
	UTL_UDSGlobalTaskList *taskList = EV_CURTP->GetUDSGlobalTaskList();
	// Load all task list files under default directory
	bool status = UTLLoadUDSTasks(false);  // if duplicate task, force error
	CHECK(status == true);

	printf("\n\n\n=========== Test for duplicate <Order> numbers at root level ===============\n");
	CHECK(taskList != NULL);
	if (taskList) {
		for (int ii = 0; ii < taskList->GetNumberOfTaskDescs(); ii++) {
				UTL_UDSTaskDesc *taskDesc = taskList->GetTaskDesc(ii);
				CHECK(taskDesc != NULL);

				if (taskDesc) {
						if (strcasecmp("root", taskDesc->GetParent()) == 0) {
							// print all the top-level task names, for offline review.
							int order = taskDesc->GetOrder();
							cout << " order         " << setw(8)  << order ;
							cout << " internal name " << setw(30) << taskDesc->GetInternalName() ;
							cout << " parent        " << taskDesc->GetParent() << endl;

							if (taskMap.find(taskDesc->GetOrder()) == taskMap.end()) {
								taskMap[order] == taskDesc->GetInternalName();
							}
							else {
								cout << "Error: duplicate top-level task = "
									<< taskDesc->GetInternalName()
									<< " <Order> = " << taskDesc->GetOrder()
									<< " original task = " << taskMap[order] 
									<< endl;
								CHECK(1 == 2);  // notify UT framework of test failure
							}
						}
				}  // if taskDesc
		}  // for ii
	}  // if taskList
}

namespace {

// This parses the <Attribute> string for a single task, and returns all of
// the attributes as a std::set.  Note that attribute strings are
// case-sensitive (SMC+ treats them this way), and the convention is the first
// letter is upper-case, and the remaining letters are lower-case.
static set<std::string>& parseAttributes(UTL_UDSTaskDesc *taskDesc)
{
	static set<std::string> attributes;
	attributes.clear();
	// Parse the attributes string with comma, space, or tab delimiters
	std::string delimiters = ", 	";  // comma, space, tab
	std::string attrStr = taskDesc->GetAttributes();
	// skip delimiters at beginning.
	std::string::size_type lastPos = attrStr.find_first_not_of(delimiters, 0);
	// find first non-delimiter.
	std::string::size_type pos = attrStr.find_first_of(delimiters, lastPos);

	while (std::string::npos != pos || std::string::npos != lastPos) {
		 std::string attrToken = attrStr.substr(lastPos, pos - lastPos);
		 attributes.insert(attrToken);
		 // skip delimiters.  Note the "not_of"   
		 lastPos = attrStr.find_first_not_of(delimiters, pos);
		 // find next "non-delimiter"
		 pos = attrStr.find_first_of(delimiters, lastPos);
	}

	return attributes;
}

}

TEST(NamingConventions)
{
	// This set contains a list of tasks which do not adhere to the naming
	// convetions.  The naming conventions apply to the external (user-visible)
	// names, but this list has internal task names, so the tasks can be
	// uniquely identified.  This is for legacy tasks only; do not add any new
	// tasks to the set without approval from Brian Hunter.
	static std::set<std::string> exceptionTasks = {
		"VIS16.CAL.Cal_Reset_Eeprom",
		"VIS16.CAL.Check_Temperature",
		"HDVI.CAL.Check_DMM",
		"HSIO_cal.Lb_Installed",
		};

	UTL_UDSGlobalTaskList *taskList = EV_CURTP->GetUDSGlobalTaskList();
	// Load all task list files under default directory
	bool status = UTLLoadUDSTasks(false);  // if duplicate task, force error
	CHECK(status == true);

	printf("\n\n\n=========== Test for adherence to naming conventions ===============\n");
	CHECK(taskList != NULL);
	if (taskList) {
		for (int ii = 0; ii < taskList->GetNumberOfTaskDescs(); ii++) {
				UTL_UDSTaskDesc *taskDesc = taskList->GetTaskDesc(ii);
				CHECK(taskDesc != NULL);

				if (taskDesc) {
						// Skip groups, Mandatory tasks, Engineering & Factory tasks,
						// setup, and cleanup.  Note that attribute names ARE
						// case-sensitive.
						if (taskDesc->IsTaskGroup())
							continue;
						set<std::string>& attributes = parseAttributes(taskDesc);
						if ((attributes.find("Mandatory") != attributes.end()) ||
						    (attributes.find("Engineering") != attributes.end()) ||
						    (attributes.find("Factory") != attributes.end()))
							continue;
						// The check for "setup" and "cleanup" is approximate; it is a
						// simple sub-string match, good enough for our purposes.  And for
						// this test, it is not case-sensitive.
						if ((strcasestr(taskDesc->GetInternalName(), "setup")) ||
						    (strcasestr(taskDesc->GetInternalName(), "cleanup")) ||
						    (strcasestr(taskDesc->GetExternalName(),  "setup")) ||
						    (strcasestr(taskDesc->GetExternalName(),  "cleanup")))
							continue;

						// Check for exceptions (tasks that are exempt from the
						// convention).  See above comment about not adding new tasks to
						// this list.
						if (exceptionTasks.find(taskDesc->GetInternalName()) != exceptionTasks.end())
							continue;

						// Now that the exceptions have been skipped, check for naming
						// conventions in check, cal, and verify tasks.  For the time
						// being, compliance with naming conventions is not
						// case-sensitive.  This can be changed once most of the XML files
						// are in better shape.
						const char * extName = taskDesc->GetExternalName();
						const char * chkStr = 0;
						// At this time, do not enforce naming convention for tools and
						// utilities.
						if ((attributes.find("Tool") == attributes.end()) && 
						    (attributes.find("Utility") == attributes.end())) 
						{
							if (attributes.find("Check") != attributes.end()) {
								if ((chkStr=strcasestr(extName, " Chk")) == 0) {
									cout << "Error: Checker task name does not contain 'Chk': "
										<< taskDesc->GetExternalName() << " - "
										<< taskDesc->GetInternalName() << endl;
									CHECK(1 == 0);  // notify UT framework of test failure
								}
							}
							if (attributes.find("Calibration") != attributes.end()) {
								if ((chkStr=strcasestr(extName, " Cal")) == 0) {
									cout << "Error: Calibration task name does not contain 'Cal': "
										<< taskDesc->GetExternalName() << " - "
										<< taskDesc->GetInternalName() << endl;
									CHECK(2 == 0);  // notify UT framework of test failure
								}
							}
							if (attributes.find("Verify") != attributes.end()) {
								if ((chkStr=strcasestr(extName, " Vrf")) == 0) {
									cout << "Error: Verify task name does not contain 'Vrf': "
										<< taskDesc->GetExternalName() << " - "
										<< taskDesc->GetInternalName() << endl;
									CHECK(3 == 0);  // notify UT framework of test failure
								}  // Vrf
							}  // Verify
						}  // !Tool & !Utility
				}  // if taskDesc
		}  // for ii
	}  // if taskList
}

TEST(XMLCustomActionTesting)
{
    setenv ("LTXC_DIAG_PATH", "/vobs/objects/diag_support/unit_test", 1);
    UTL_UDSGlobalTaskList *taskList = EV_CURTP->GetUDSGlobalTaskList();
    bool status = UTLLoadUDSSetupXML("BoardUser");
    CHECK(status == true);
    CHECK_EQUAL(taskList->GetSetupListFileName(), "SetupList.xml");
    if (getenv("DUMP_TASKDESC")) {
        taskList->DumpCustomActions(stderr);
        taskList->DumpSetupList(stderr);
    }
    UDIAGS_ControlLayer *controlLayer = UDIAGS_ControlLayer::GetUDIAGS_ControlLayer();
    int index = taskList->GetCustomActionIndex("SendAlarm");
    status = controlLayer->ExecuteAction(index);
    CHECK(status == true);
}

TEST(XMLTaskDescTesting_InstrName_Tag)
{
    printf("\n\n\n=========== Test from Loading XML File: Tag:InstrumentName  ===============\n");
    int ii = 0;
    UTL_UDSGlobalTaskList* taskList = EV_CURTP->GetUDSGlobalTaskList();
    CHECK(taskList != NULL);
    if (taskList) 
    {
//        const char *xmlFile =  "/vobs/objects/diag_support/unit_test/UDSTest.xml";
//        bool status = UTLLoadUDSTaskDescFile(xmlFile);
//        CHECK(status == true);
        UTL_UDSTaskDesc *taskDesc;
        for (ii = 0; ii < taskList->GetNumberOfTaskDescs(); ii++) {
            taskDesc = taskList->GetTaskDesc(ii);
            CHECK(taskDesc != NULL);
            if (!strcmp( taskDesc->GetExternalName(), "FX2") ) {
                CHECK_EQUAL(UTL::StringS("TH_TMBDFX_DIR_TMP_REFCLK"), UTL::StringS(taskDesc->GetInstrumentName()) ); 
                ii++; 
                int kk = ii+3; // test following 3 tasks
                // Check that the chdilds group or tasks have a same value <InstrumentName>, intiated from a parent group  
                for (; ii < kk; ii++) {
                    taskDesc = taskList->GetTaskDesc(ii);
                    CHECK(taskDesc != NULL);
                    CHECK_EQUAL(UTL::StringS("TH_TMBDFX_DIR_TMP_REFCLK"), UTL::StringS(taskDesc->GetInstrumentName()) ); 
                }
                break;
             }    
       }
    }
}


SIMPLE_RUN_ALL()
