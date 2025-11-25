//Rev History
//
// 05/06/2002   yux   Added GetTesterDir

#ifndef TESTER_HXX
#define TESTER_HXX

#include "include/ltx_std.h"

#define PERMISSION_FILE_PATH "/opt/ltx/site"
#define PERMISSION_FILE_NAME "RestartTester.Users"
#define ROOT_UID             0


//if the workstation is connected with a real tester, return the tester name
extern const char* DefaultTesterName();
//same as above but if it's not connected with a real tester, return the user's default sim
extern void DefaultSimTesterName(char *tester_name);
//get the full path of the given tester/simulator, if not given, use DefaultSimTesterName
extern const char* GetTesterDir(const char *tester_name = NULL);
//given the current OS, test if t1 and t2 are links to the same tester
extern BOOL is_same_tester(const char *ltx_os, const char *t1, const char *t2);

//given the sim/tester name, return the owner 
extern void GetSimTesterOwner(const char *tester_name, char* sim_owner);

//permission control in kill tester - rudimentary implementation
//check if permission control for kill tester is setup
extern BOOL kill_tester_permission_ctrl_enabled(); 
//check if the caller has permission kill the given tester
//added an optional 'reason' part that returns information about kill tester request is accepted or denied
//the default value is NULL in case the caller does not care for the reason (e.g. from optool)
extern BOOL kill_tester_permission_allowed(const char *tester, char **reason = NULL); 

// if there is not a TestCellIdentity.xml file in the sys directory under the NIC directory,
// then create it by copying the default TestCellIdentity.xml file from the build target (customer/SiteConfig directory)
// and then edit it to add unique numbers for the default identifiers using boost::uuid to get unique numbers. 
extern bool checkTestCellIdentityXml();
extern const char* pathToTestCellIdentityXml();

//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

