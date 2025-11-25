//////////////////////////////////////////////////////////////////////
//             Copyright 1997, LTX Corporation, Westwood, MA
//
// Author: Steve Gorin
// launcher.cxx  --
//
// Note : For inhouse development and use, you can set your $LTX environemnt
//        variable or make a ~/.ltx link, to a directory with an ltx_os link to
//        a valid build. This will cause launcher to defalt to your selected
//        OS, instead of the /opt/ltx/ltx_os build version.
//
//   i.e: typeset -x LTX=/user/pal
//        ln -s /opt/ltx/releases/R10.4.0.WW0831/DNT /user/pal/ltx_os
//        Put all the nessessary links and files into the ltx_os dir.
//        When you start launcher, it will default to software version
//        R10.4.0.WW0831, instead of what /opt/ltx/ltx_os points to.
//
// History:
//  Date       Who   Comments
//  ---------- ----- -----------------------------------------------------------
//  2011-07-20 med   Removed check_environment_variables() for Unison
//  04-15-04   phu   Disabled head 2 related feature.
//  2002-01-29 daj   LTXun19534 - Added check_environment_variables() to check
//                   for TESTER mismatches at launch time.
//  04-03-03 JT   Change from test and etest to c++test and test respectively
//  06-07-01 VG   LTXun17166 Lock testers/sims to specific release.(aka LTXun10186) 
//  05-11-01 ming LTXun15676: -load option enabled for operator users.
//  10-11-00 ming Insured. Problems fixed include:
//                FREE_DANGLING,WRITE_BAD_INDEX,LEAK_SCOPE,RETURN_INCONSISTENT.
//  05-11-00 Pal  Added the Report Crash button to call reportCrashTool.
//  12-14-99 JHJ  LTXun07902: Added check for Synchro releases in
//                 select_as_release_name() to prevent unnecessary timeouts.
//                 Fixed compiler warnings.
//  09-27-99 JHJ  LTXun04604: Added Enhanced Test Tool.
//  08-25-99 alam  Increased timeout to 20sec(default) for the entire session
//  06-18-99 lembo Modified -fast so it displayes one entry in the combo-box
//  06-01-99 alam  Added signal handlers and mtbf logging capabilities
//  03-04-99 JHJ  LTXun02574:
//                 Added a new window for creating personal simulators from
//                 a predefined list of default simulator configurations.
//                 Many routines were added and changed to support this new
//                 feature.
//  02-10-99 JHJ  LTXun02261:
//                 Added Help menu, help_popup(), and help_callback() for
//                 bringing up help on launcher or the selected fusion release.
//  01-25-99 JHJ  LTXun02255:
//                 select_as_release_name (const char*, const char*):
//                   Changed the criteria for an EVX release as having a valid
//                   CADENCE directory under the release directory being
//                   checked.
//  01-21-99 JHJ  LTXun02214:
//                 time_prefix (FILE*):
//                   Corrected printing of year to be 4 digits,
//                   not years since 1900.
//  09-23-98  JT  Add -fast to just open launcher without getting all the
//                software release info.  Also add code to pass all the
//                unrecognize arguments to optool.  User doesn't have to enter
//                -arg in order to pass argument to optool either.
//  10-01-98  JT  Add verification before propagate command line arguments to
//                optool.  Also add print help
//  10-02-98  JT  Add -display and -t for target name
//  11-10-98  JT  Forward -new program_name to optool
//  12-04-98  RT  Add a radio-box for the Auto-Compilation of the Dynamic-Linked
//                Library Files
//  03/18/99  JT  Add debug flag setting for Led
//
//////////////////////////////////////////////////////////////////////
#include <sys/param.h>
#include <sys/time.h>
#include <time.h>
#include <signal.h>
#include <unistd.h>
#include <pwd.h>
#include <stdlib.h>
#include <dirent.h>
#include <ctype.h>
#include <regex>
#include <filesystem>

#include <Xm/Form.h>
#include <Xm/Frame.h>
#include <Xm/LabelG.h>
#include <Xm/PushBG.h>
#include <Xm/SeparatoG.h>
#include <Xm/TextF.h>
#include <Xm/ComboBox.h>

#include <X11/Xmu/Editres.h>

#include "classlib/user_mode.hxx"
#include "classlib/release_path.hxx"
#include "classlib/tester.hxx"
#include "xclasslib/shell.hxx"
#include <sys/types.h>
#include "evxa/TesterConnection.hxx"
#include "include/button_box.hxx"
#include "include/errmgr.hxx"
#include "include/errwout.hxx"
#include "include/error_handler.hxx"
#include "stdlib.h"
#include "string.h"
#include "sys/param.h"
#include "pwd.h"
#include "wait.h"
#include "classlib/hstring.hxx"
#include "include/menus.hxx"
#include "include/str_expand.hxx"
#include "include/string.hxx"
#include "include/tkn.h"
#include "include/util.h"
#include "xclasslib/logo_label.hxx"
#include "xclasslib/radio_box.hxx"
#include "mtplib/mtp_find_file.hxx"
#include "mtplib/mtbf_log.hxx"
#include "include/build_version.h"
#include "mtplib/evx_arch_name.hxx"
#include "tpra/TpraDetails.h"// 151889 MEM 2014-02-17
#include "tpra/tpra.h"
#include "xclasslib/file_select.hxx" // 151889 MEM 2014-02-17
#include <Xm/SelectioB.h>
#include "include/ltx_lib.h"// 151889 MEM 2014-02-17
#include "cfg_profile.hxx"// 152762 201-04-17 
#include "Source_Selection.hxx"// 152762 201-04-17 
#include <iterator>
#include <algorithm>

#include <thread>
#include "uxi/WorkstationHost.h"

// sbadalya 154758 08-21-2014
#include "cosmlib/file/FileUtil.h"


using namespace std;
using namespace LTXC;
namespace fs = std::filesystem;

#include <stdio.h>
extern char **environ;

//
// macros for simplifying code and handling multiple personal simulators
//
#define HAS_DEF_TESTER   (default_tester_name != NULL)
#define HAS_USER_SIM     (user_sim_name       != NULL)
#define HAS_PERS_SIMS    (num_pers_sims > 0)
#define HAS_TESTER_SIMS  (num_testers   > 0)

#define DEF_TESTER_INDEX (HAS_DEF_TESTER  ? 0                             : -1)
#define USER_SIM_INDEX   (HAS_USER_SIM    ? HAS_DEF_TESTER                : -1)
#define PERS_SIM_INDEX   (HAS_PERS_SIMS   ? (HAS_DEF_TESTER+HAS_USER_SIM) : -1)
#define TESTER_SIM_INDEX (HAS_TESTER_SIMS ? \
                              (HAS_DEF_TESTER+HAS_USER_SIM+num_pers_sims) : -1)

#define TESTER_COUNT     (HAS_DEF_TESTER+HAS_USER_SIM+num_pers_sims+num_testers)

namespace {
    std::jthread uxiNativeThread;
    std::vector<std::string> runningUxiSessions;
    std::vector<std::string> runningSessions;
    bool tpraParamArg = false;

    void GetNativeReleases()
    {
        runningUxiSessions = LTXC::Uxi::WorkstationHost::GetNativeSessions();
        runningSessions = LTXC::Uxi::WorkstationHost::GetRunningSessions();
    }
}

typedef enum {
    AnyUserMode,
    Maintenance
} UserMode;

// 151889 MEM 2014-02-17 Needed for the file selection
typedef struct {
    char *load;
} FileFilter;

const int VERTICAL_OFFSET = 10;
const int HORIZONTAL_OFFSET = 10;
const int CLEAR_HORIZONTAL_OFFSET = 50; // 153917 MEM 2014-09-30
const int FIND_HORIZONTAL_OFFSET = 1;   // 153917 MEM 2014-09-30
const int HORIZONTAL_EDGE_OFFSET = 110; // 153917 MEM 2014-09-30
const int FIRST_POSITION = 31;
const int RB_VERTICAL_OFFSET = 7;
const int MAX_SIM_NAME_LEN = 40;                // max user simulator name
const char *DEF_SIM_DIR  = "default_sims";      // default simulator directory
const char *USER_SIM_DIR = "synchro_sim";       // user's simulator directory
const char *PWRUP_DIR = "pwrup";                // tester pwrup directory
const char *SYS_PWR_UP = "sys_pwr_up";          // to get powerup file name (user_config)
const char *SIM_EXT = "_sim";                   // extension for simulators
const char *COPY_SIM = "copy_sim";              // copy simulator script
char USER_CONFIG[MAXPATHLEN] = "";              // tester user_config file
const char *LOCK_FILE = "use_default_os.lock";  // release lock file name
const char *build_arch = (const char *)buildArch();     // architecture this release is built on
const char *build_os   = (const char *)buildOS();       // OS this release is built on

static const char* fallbacks[] =
{
    "*Head.labelString: Head:",
    "*OpToolOptions.labelString: Operator Tool Options:",
    "*Simulator.labelString: Simulator:",
    "*SoftwareRelease.labelString: Software Release:",
    "*Tester.labelString: Tester:",
    "*TesterRelease.labelString: Tester Release:",
    "*title: Unison Launcher",
    "*UserMode.labelString: User Mode:",
    "*XmScrollBar.width: 16",
    "*mwmDecorations:  42",  /* keeps window title, but turns off 'grow handles' and zoom
				box in mwm, keeps minimize box */

    "*background:#D9D6D1", //129372 UTL update tool color scheme
    "*XmText.background:#ffffff",
    "*XmTextField.background:#ffffff",
    "*XmList.background:#ffffff",
    "*XmText.foreground:#000000",
    "*XmTextField.foreground:#000000",
    "*XmList.foreground: #000000",
    "*XmToggleButton.selectColor:#FF3333",
    "*fontList:lucidasans-12",
    "launcher.width: 550",   //153917 MEM 2014-09-30
    "*XmFileSelectionBox.pathMode: XmPATH_MODE_RELATIVE",  // 151889 MEM 2014-02-17
    "*XmFileSelectionBox.resizePolicy: XmRESIZE_GROW", // 151889 MEM 2014-02-17
    "*XmFileSelectionBox*dirTextLabelString: Pathname:",// 151889 MEM 2014-02-17
    "*XmFileSelectionBox*applyLabelString: Update",// 151889 MEM 2014-02-17
    NULL
};

char application_name[32]="launcher";

// Launcher options need to be global because we're also using them in 
// dialog callbacks 158686 RM 2015-07-13
char* g_options[100];
char g_optool[] = "optool";
char g_developer[] = "developer";
char g_start_diags[] = "start_diags";
char g_head[] = "-head";
char g_sim[] = "-sim";
char g_test_p[] = "-t";
char g_kill[] = "-kill"; // 151889 MEM 2014-04-01
char g_tpra[] = "-tpra";

ErrorManager* errMgr = new ErrorManager(application_name);

bool unit_test  = false;

// 158686 RM 2015-07-13 flag to track if the user wants to cancel the program
// load in Engineering mode if incompatible calfactors are discovered
bool exit_from_tpra = False;

// User's selections
int selected_sw_release;        // index into sw_release_names
UserMode selected_user_mode;    // starts out as the logged in user mode, changes with the buttons
int selected_tester;
int selected_head = 0;              // head number - 1
int selected_compile_method;              // compile method number - 1
int selected_enable_profile;
int selected_transfer_profile;
char* selected_optool_args;
string selected_target_name;  // using -t at command line
string selected_test_program_name;  // 151889 MEM 2014-02-17

// This is just a default used if there is no tpra associated with the test program and the user did not specify a -tpra option
//string selected_build_number = LTXC::Cosmos::FileUtil::getBuildNumber(); 
string selected_tpra_file_name;         // using -tpra at command line
string selected_qualified_build_number; // for pre U1909 builds which use toggle button to enable/disable

// User Info
char* username;
char *user_prefix;
Boolean sim_authorized;
UserMode restricted_user_mode;   

// Tester / Simulators
const char* default_tester_name;
char* user_sim_name;
char **pers_sim_list = NULL;            // list of user defined simulators
int num_pers_sims = 0;                  // number of user defined simulators
char** tester_list;
int num_testers;
const char* default_tester_release;
static char launcher_testerName[256] = "";

// Software Releases
char ValueLTXEnvVar[MAXPATHLEN];
char ltx_root_var[MAXPATHLEN+4];
char release_dir[MAXPATHLEN];
char** sw_release_names;
int num_sw_releases;
char **cached_sw_release_names;
int num_cached_releases;
bool errcount = true;   //SPR159963 If release specified is not available, then an error will be shown. 
bool warningcount = true; //If build is grabbed from the tpra file and not from the -t command-line option then a warning will be shown

static char *ltx_path = (char *) ltx_transform_path("/opt/ltx/ltx_os");
static XtResource file_filter_rc[1]; // 151889 MEM 2014-02-17

Widget toplevel;    // Make the top-level widget global, so we can use it as a parent RM 2015-07-13


//
// simulator dialog variables
//
Widget tester_w;                        // tester combo box list
Widget sim_new;                         // "New" button to display popup
Widget sim_dialog;                      // simulator window
Widget sim_box;                         // simulator combo box list
Widget sim_label;                       // simulator label for no simulators
Widget sim_name;                        // simulator personal name
Widget sim_fname;                       // simulator full name
Widget sim_cre;                         // simulator create button
Widget release_w = NULL;                // tester release combo box
Widget tpra_filename_w;                     // tpra combo box list
Widget build_number_w;                  // build number
char user_sim_dir [MAXPATHLEN];         // user's simulator directory
char def_sim_dir [MAXPATHLEN];          // default simulator directory

// test program selection
Widget finder_button;                   // "..." button to display file selection 151889 MEM 2014-02-17
Widget clear_button;                    // "Clear" button to clear the test program selection 153917 MEM 2014-09-30
Widget test_program_finder_w;           // test program file selection box 151889 MEM 2014-02-17
string selected_qualified_release; // 151889 MEM 2014-02-17
string selected_qualified_release_enc; // encrption release name of selected_qualified_release
Widget test_program_w; // 151889 MEM 2014-02-17
Widget vt_toggle_w; //for virtual test button state
Widget qualified_toggle_w;// 151889 MEM 2014-02-17
Boolean qualify_on = False;// 151889 MEM 2014-02-17
Boolean auto_qualify_set = False; // 151889 MEM 2014-02-17

// Miscellaneous
Widget launch_button;
Boolean no_display;
RadioBox* head_rb;
Widget compile_method_w;
RadioBox* compile_method_rb;
Widget optool_options_w;
Boolean fast = False; // without actually get all the software release names 09-23-98
Boolean releaselock = False;  // conditional release names base on lock file  5-8-00
Boolean tester_type_selected = False;

//Used to keep the pointers of locally allocated mem for later release --ming
//Oct 11, 2000
static ButtonBox* button_box_b_box=0;
static ButtonBox* create_sim_dialog_b_box=0;
static RadioBox* display_user_mode_rb=0;

XtAppContext app_context;

// Table of Contents
static Widget button_box(Widget parent);
static void cancel_callback(Widget, XtPointer, XtPointer);
static void help_callback(Widget = NULL, XtPointer = NULL, XtPointer = NULL);
static void help_popup(Widget=NULL, XtPointer client=NULL, XtPointer call=NULL);
static Widget display_optool_options(Widget form, Widget bottom);
static Widget display_releases(Widget parent, Widget bottom);
static Widget display_test_program(Widget parent, Widget bottom);// 151889 MEM 2014-02-17
static Widget display_testers(Widget parent, Widget bottom);
static Widget display_user_mode(Widget parent, Widget bottom);
static void update_testers(void);
static void create_sim_dialog(Widget);
extern "C" { static int select_def_sim (const char*, const char*); }
static void sim_callback(Widget=NULL, XtPointer=NULL, XtPointer=NULL);
static void sim_create_callback(Widget=NULL, XtPointer=NULL, XtPointer=NULL);
static void sim_cancel_callback(Widget=NULL, XtPointer=NULL, XtPointer=NULL);
static void sim_ver_callback(Widget=NULL, XtPointer=NULL, XtPointer=NULL);
static void sim_chg_callback(Widget=NULL, XtPointer=NULL, XtPointer=NULL);
extern "C" { static int select_user_sim (const char*, const char*); }
static void update_tester_list (Boolean);
static void optool_args(char **options, int* argc);
static void launch_callback(Widget=NULL, XtPointer=NULL, XtPointer=NULL);
static void parse_command_line(int argc, char* argv[]);
static void print_help(const char* prog_path);
static void releaseList();
static void release_callback(Widget, XtPointer, XtPointer cbs);
static Widget row_form(Widget parent, Widget bottom);
extern "C" { static int select_as_release_name(const char* dir, const char* entry); }
static void tester_callback(Widget, XtPointer, XtPointer cbs);
static int tester_index(const char* name);
static const char* tester_name(int index);
extern "C" { void launcher_signal_handler(int sig); }
void launcher_add_signal_handlers(void);
static Boolean check_release(XtPointer = NULL);
static void update_release_list(); // 151889 MEM 2014-02-17
static Boolean is_maintenance_mode(int argc, char* argv[]);
static void reconcile_command_line();// 151889 MEM 2014-02-17
static void update_test_program(); //153917 MEM 2014-09-30

static void launch_optool_and_cleanup(); // 158686 RM 2015-07-13

//release some locally allocated mem -- ming Oct 11, 2000
static void release_locally_allocated_memory();

// below are for -debug
static FILE* time_file;
static Boolean doing_time;
static void time_prefix(FILE* fp);
static void time_of_day(time_t *sec, suseconds_t *usec);
static void PrintTimeMessage( const char *format, ... );
static void PrintTimeMessages( const char* filename );

static void update_tpra_files(bool force = false);
namespace {
    struct TpraFileData {
        int                 selected;  // index to filenames
        vector<string>      filenames; // get only file names from files
        vector<string>      files;
        map<string, string> fileBuildNumbers; // build number of read files
        string              prevRelease;
        int                 latestBuild; // index to LatestBuild.tpra

        TpraFileData() : selected(0) {}

        void updateTpraFiles(bool force = false)
        {
            const std::string release = sw_release_names[selected_sw_release];
            if (release.empty() || (!force && prevRelease == release))
                return;
            prevRelease = release;

            selected = 0;
            filenames.clear();
            files.clear();
            latestBuild = 0;

            if (!selected_tpra_file_name.empty()) // -tpra option
            {
                files.push_back(selected_tpra_file_name);

                auto pos = selected_tpra_file_name.rfind('/');
                filenames.push_back(pos == string::npos ? selected_tpra_file_name
                                                        : selected_tpra_file_name.substr(pos + 1));
                return;
            }

            string tpName;
            if (!selected_test_program_name.empty())
            {
                UTL::TPRA::TpraDetails info(selected_test_program_name);
                if (info.Valid() && info.GetVersion() == release)
                    tpName = selected_test_program_name;
            }

            string tpraFile;
            try {
                files = UTL::TPRA::GetTPRAFileList(release, tpName);
                if (files.empty())
                    return;

                files.push_back(""); // Add default selection of empty string

                tpraFile = UTL::TPRA::GetDefaultTPRAFile(release, tpName);
                auto itr = find(files.begin(), files.end(), tpraFile);
                if (itr == files.end())
                {
                    fprintf(stderr, "Error! Failed to find TPRA file %s in the file list of %s\n", tpraFile.c_str(), release.c_str());
                    return;
                }
            }
            catch (runtime_error& e)
            {
                fprintf(stderr, "Error! Failed to get TPRA file list: %s\n", e.what());
            }
            
            // Add buildNumber for the default selection of ""
            UTL::TPRA::TpraDetails tpInfo(tpraFile);
            if (tpInfo.Valid())
                addFileBuildNumber("", tpInfo.GetBuildNumber());

            if (files.empty())
                return;

            // sort by filename
            sortFiles();

            // If Set Qualified OS button is enabled, but not set default to selecting the TPRA
            // file for the latest release. This will cause the -tpra option to be used for invoking
            // optool which will cause the test program TPRA to be ignored.
            if (qualified_toggle_w && XtIsSensitive(qualified_toggle_w) && !qualify_on)
            {
                auto itr = find(files.begin(), files.end(), tpraFile);
                selected = distance(files.begin(), itr);
            }
        }

        void sortFiles()
        {
            // build filenames without path or '.trpa'
            transform(files.cbegin(), files.cend(), std::back_inserter(filenames), [](const string& path) {
                auto pos = path.rfind('/');
                std::string filename = (pos == string::npos ? path : path.substr(pos + 1));
                return filename;
            });

            // sort two arrays together
            int num = files.size();
            pair<string, string> pairArr[num];
          
            // store the respective array elements in pairs
            for (int idx = 0; idx < num; idx++)
            {
                pairArr[idx].first  = filenames[idx];
                pairArr[idx].second = files[idx];
            }
          
            // sort the pair array
            sort(pairArr, pairArr + num);
              
            // modify original arrays
            for (int idx = 0; idx < num; idx++)
            {
                filenames[idx] = pairArr[idx].first;
                files[idx]     = pairArr[idx].second;
                if (filenames[idx] == "LatestBuild.tpra")
                    latestBuild = idx;
            }
        }

        void updateTpraFile(int index)
        {
            selected = index;
            if (!files.empty() && index < files.size())
                readFile(files[index]);
        }

        void addFileBuildNumber(const string& file, const string& buildNum)
        {
            fileBuildNumbers[file] = buildNum;
        }

        string getSelectedFileName() const
        {
            return (filenames.empty() ? "" : filenames[selected]);
        }

        string getSelectedFile() const
        {
            return (files.empty() ? "" : files[selected]);
        }

        string getSelectedBuildNumber()
        {
            if (files.empty())
                return "";
            const string& file = files[selected];
            auto          itr  = fileBuildNumbers.find(file);
            if (itr != fileBuildNumbers.end())
                return itr->second;

            return readFile(file);
        }

        string readFile(const string& file)
        {
            if (file.empty())
                return "";
            UTL::TPRA::TpraDetails info(file);
            if (!info.Valid())
            {
                fprintf(stderr, "Error! Invalid TPRA file %s: %s.\n", file.c_str(), info.GetErrorString().c_str());
                return "";
            }

            fileBuildNumbers[file] = info.GetBuildNumber();
            return info.GetBuildNumber();
        }
    } tpraFileData;


    bool hasBuildNumber(const std::string& release = "")
    {
        if (release.empty())
            return (sw_release_names[selected_sw_release] &&
                    UTL::TPRA::ReleaseHasBuildNumber(sw_release_names[selected_sw_release]));
        return UTL::TPRA::ReleaseHasBuildNumber(release);
    }
}

/**
 * return the formatted os type in use(i.e. i686_linux or
 * sun4_solaris)
 * 
 * 
 * @todo move this to a more reasonable location where others
 * can make use of it
 * 
 * @return string  os type
 */
static string get_launcher_os_str()
{
  return evx_arch_name();
}

/** revamped the memory handling to meet the needs of a TPRA
 *  launcher.
 *   */
extern "C"
{
int launcher_scan_dir(char *dir_name,
			 char ***list,
			 int (*select)(const char *dir_name, const char *entry),
			 int (*compare)(const void *, const void *))
{
  DIR *dirp;

  if ((dirp = opendir(dir_name)) == NULL)
	return -1;

  struct dirent *dp;
  int count = 0;
  int total_name_size = 0;

  struct dirent entry_;

  errno = 0;
  while (true)
  {
    dp = readdir(dirp);
	if (dp == NULL || errno != 0)
	  break;
	++count;
	//total_name_size += strlen(dp->d_name) + 1;
  }

  // allocate an array of pointers.
  int total_size = count * (sizeof(char *));
  char **local_list = (char **)new char *[count];
  //init to '0'
  memset(local_list, '\0', total_size);

  int num = 0;
  rewinddir(dirp);

  errno = 0;
  for (dp = readdir(dirp); dp != NULL; dp = readdir(dirp))
  {
	if (!strcmp(dp->d_name, ".") || !strcmp(dp->d_name, ".."))
	  continue;
	if (select && (!(*select)(dir_name, dp->d_name)))
	  continue;

	local_list[num] = new char[strlen(dp->d_name) + 1];
	strcpy(local_list[num], dp->d_name); // Copy the tester name into the new memory
	++num;
  }

  closedir(dirp);

  if (num)
  {
	if (compare)
	  qsort(local_list, num, sizeof(char *), compare);
  }
  else
  {
	if (local_list) 
	{
	  delete [] local_list;
	}
	local_list = NULL;
  }

  *list = local_list;
  return num;
}
} //extern C


static const string launcher_os_str = get_launcher_os_str() ; // do this only once

static void PrintTimeMessages( const char* filename )
{
   if( !filename || !*filename || ( *filename == '-' ))
   {
      filename = "stdout";
      time_file = stdout;
   }
   else
   {
      time_file = fopen( filename, "w" );
      if( !time_file )
      {
         char szError[1024];
         printf( "%s: Could not open '%s' to write: %s\n", application_name,
                 filename, strerror_r(errno, szError, 1024));
         return;
      }
   }
   doing_time = True;
   PrintTimeMessage( "%s: Printing time messages to %s\n", application_name,
                     filename );
}

static void PrintTimeMessage( const char *format, ... )
{
   static int first = 1;

   if( !doing_time ) return;

   if( first && ( time_file == stdout ))
   {
      fprintf( time_file, "\n" );
      first = 0;
   }

   va_list args;
   va_start( args, format );

   if( !(( format[0] == '\n' ) && ( format[1] == '\0' )))
      time_prefix( time_file );

   vfprintf( time_file, format, args );
   fflush( time_file );
   fsync( fileno( time_file ));
}
static void time_of_day( time_t *sec, suseconds_t *usec )
{
   struct timeval tp;
   struct timezone tzp;
   gettimeofday( &tp, &tzp );
   *sec = tp.tv_sec;
   *usec = tp.tv_usec;
}
static void time_prefix( FILE* fp )
{
   char str[30];
   time_t sec;
   suseconds_t usec;

   time_of_day( &sec, &usec );
   tm t;
   strftime (str, sizeof(str), "%m/%d/%Y %T", localtime_r(&sec, &t));
   fprintf (fp, "%s.%03ld ", str, usec/1000);
}

static void validateTpraFileOption()
{
    if (selected_tpra_file_name.empty())
        return;

    UTL::TPRA::TpraDetails info(selected_tpra_file_name);
    if (!info.Valid())
    {
        fprintf(stderr, "Warning! Invalid TPRA file %s: %s. Ignoring -tpra option.\n",
                selected_tpra_file_name.c_str(), info.GetErrorString().c_str());
        selected_tpra_file_name.clear();
        return;
    }

    if (!selected_target_name.empty() && selected_target_name != info.GetVersion())
        fprintf(stderr, "Warning! Using Unison release from TPRA file %s. Ignoring -t option.\n",
                selected_tpra_file_name.c_str());

    if (!selected_test_program_name.empty())
    {
        UTL::TPRA::TpraDetails tpInfo(selected_test_program_name);
        if (tpInfo.Valid() && (tpInfo.GetVersion() != info.GetVersion() ||
                               tpInfo.GetBuildNumber() != info.GetBuildNumber()))
            fprintf(stderr, "Warning! Using Unison release from TPRA file %s. Ignoring %s.\n",
                    selected_tpra_file_name.c_str(), UTL::TPRA::ReplaceUnaWithTpra(selected_test_program_name).c_str());
    }

    // reuse selected_target_name for -tpra option
    selected_target_name  = info.GetVersion();

    tpraFileData.addFileBuildNumber(selected_tpra_file_name, info.GetBuildNumber());
}


//-h- static Widget button_box(Widget parent)
//
//       parent - parent widget
// Creates a button box and a separator widget.
static Widget button_box(Widget parent)
{
    ButtonBox* b_box = new ButtonBox(parent);

    //Keep the pointer for later release
    button_box_b_box = b_box;
    
    MenuItem items[] = {
        MenuItemBrief (const_cast<char*>("On Current Launcher"), &xmPushButtonGadgetClass,
                       help_callback, (XtPointer)0, 0),
        MenuItemBrief (const_cast<char*>("On Selected Release"), &xmPushButtonGadgetClass,
                       help_callback, (XtPointer)1, 0),
        MenuItemBrief (NULL, &xmSeparatorGadgetClass,
                       (XtCallbackProc)0, (XtPointer)1, 0),
        MenuItemBrief (const_cast<char*>("Dismiss"), &xmPushButtonGadgetClass,
                       (XtCallbackProc)0, (XtPointer)1, 0),
        MenuItemListEnd
    };
    Widget menu;

    Widget sep = XtVaCreateManagedWidget("separator",
                                         xmSeparatorGadgetClass, parent,
                                         XmNleftAttachment, XmATTACH_FORM,
                                         XmNrightAttachment, XmATTACH_FORM,
                                         XmNbottomAttachment, XmATTACH_WIDGET,
                                         XmNbottomWidget, b_box->wBox,
                                         XmNbottomOffset, VERTICAL_OFFSET/2,
                                         NULL);
    launch_button = b_box->addButton("Launch", 0, launch_callback, (XtPointer) 0, true);
    b_box->addButton("Cancel", 0, cancel_callback, (XtPointer) 0);
    menu = BuildMenu (b_box->wBox, XmMENU_POPUP, NULL, '\0', items, NULL);
    b_box->addButton("Help...", 0, help_popup, (XtPointer)menu);

    XtVaSetValues(parent, XmNdefaultButton, b_box->defaultButton, NULL);

    return sep;
}

//-h- static void applyQualifiedTarget(string& qualified_release)
//
// Get the test_program's qualified target and set that all up.
static void applyQualifiedTarget(string& qualified_release)
{
  releaseList();

  if (hasBuildNumber())
      update_tpra_files(true);
}


//-h- static void cancel_callback(Widget, XtPointer, XtPointer)
//
// Activate callback for the Cancel button exits the program.
static void cancel_callback(Widget, XtPointer, XtPointer)
{
    if( selected_optool_args ) delete[] selected_optool_args; // JT 09-23-98

    PrintTimeMessage( "%s: Exit %s\n\n", application_name, application_name );

    UTL::TPRA::ClearTpraEnvironmentFile();
    release_locally_allocated_memory();
 
    XtAppSetExitFlag(app_context);
}

//-h- static void help_popup(Widget=NULL, XtPointer=NULL, XtPointer=NULL)
//
// Popup the help menu.
static void help_popup(Widget, XtPointer client, XtPointer call)
{
    Widget menu = (Widget)client;
    XmAnyCallbackStruct *reason = (XmAnyCallbackStruct *)call;

    XmMenuPosition (menu, &reason->event->xbutton);
    XtManageChild (menu);
    XtPopup (XtParent(menu), XtGrabExclusive);
}

#include "Xm/Text.h"
#include "Xm/ToggleB.h"
#include "stgcore_browser_support/browser_support.h"

//-h- static void help_callback(Widget=NULL, XtPointer=NULL, XtPointer=NULL)
//
// Activate help for launcher or the selected fusion release.
// fixed for doth modes 140279
static void help_callback(Widget, XtPointer release, XtPointer)
{
    int argc = 0;
    char* argv[5];
    char viewer[]     = "acroread";
    char main_pdf[]   = "doc/fusion_doc.pdf";
    char launch_pdf[] = "doc/Tools/Launcher.pdf";
    char doc[MAXPATHLEN];
    bool acrobatic = false;

    // Note: have to call setLtxhome to initialize LTXHOME, LTXPATH and other envision environments
    EVXA::setLtxhome(sw_release_names[selected_sw_release],
                     EVXA::getTesterType(tester_name(selected_tester)), tpraFileData.getSelectedBuildNumber().c_str());

    struct stat buffer;
    int unision_status1=-1, envision_status2=-1; // 0 = success, -1 means bad, check errno for reason
    char path1[2048], path2[2048];
    sprintf ( path1, "/opt/ltx/releases/%s/common/unison_doc/index.html", sw_release_names[selected_sw_release] );
    sprintf ( path2, "/opt/ltx/releases/%s/common/doc/Tools/Launcher.pdf", sw_release_names[selected_sw_release] );
    unision_status1 = stat(path1, &buffer); 
    // PrintTimeMessage ("%s: HELP stat of %s = %s\n", application_name,path1,unision_status1==0?"GOOD":"BAD" );
    envision_status2 = stat(path2, &buffer); 
    // PrintTimeMessage ("%s: HELP stat of %s = %s\n", application_name,path2,envision_status2==0?"GOOD":"BAD" );

    Display *tmp_dpy = XOpenDisplay(NULL);
    if (release) // "On selected release"
      {
	if ( unision_status1 == 0 ) // we detect this build is unison
	  {
              stgcore::Browser::OpenHelp();
	  }
	else if ( envision_status2 == 0 ) // we detect this build is enVision 
 	  {
	    sprintf (doc, "/opt/ltx/releases/%s/common/%s", sw_release_names[selected_sw_release], main_pdf);
	    PrintTimeMessage ("%s: pdf help = %s\n", application_name, doc  );
	    acrobatic = true;
	  }
	//else fail, no help installed.
      }
    else // "On Current Launcher"
      {
	if ( unision_status1 == 0 ) // we detect this build is unison
	  {
              stgcore::Browser::OpenHelp("Programming_Tools", "section_Launcher");
	  }
	else if ( envision_status2 == 0 ) // we detect this build is enVision 
	  {
	    sprintf (doc, "/opt/ltx/releases/%s/common/%s",sw_release_names[selected_sw_release], launch_pdf );
	    PrintTimeMessage ("%s: pdf help = %s\n", application_name, doc );
	    acrobatic = true;
 	  }
	//else fail, no help installed.
      }
    
    if (acrobatic) // for envision, we spawn with acroread...
      {
	argv[argc++] = viewer; // relies on PATH
	argv[argc++] = doc;
	argv[argc]   = NULL;
	PrintTimeMessage ("%s: Starting %s\n"
			  "                        PDF = %s\n",
			  application_name, viewer, doc);
	if (EVXA::startTool(argv) != EVXA::OK)
	  {
	    fprintf(stderr, "Error: launcher failed to start %s: %s.\n", viewer, EVXA::getStatusBuffer());
	    fprintf(stderr, "Hint: is your $PATH set properly?\n");
	  }
      }
}


//-h- static Widget display_compile_method(Widget parent, Widget bottom)
//
//       parent - parent widget
// Creates the compile method label and radio box within a frame widget. Sets
// the toggle to "NO".
static Widget display_compile_method( Widget parent, Widget bottom )
{

   Widget form = row_form( parent, bottom );

   XmString xmstr = XmStringCreateLtoR( (char *) "Auto Compilation of\nDynamic-Linked Method:",
                                        XmSTRING_DEFAULT_CHARSET );
   compile_method_w = XtVaCreateManagedWidget( "DLLTitle", xmLabelGadgetClass, form,
                            XmNalignment, XmALIGNMENT_END,
                            XmNleftAttachment, XmATTACH_FORM,
                            XmNrightAttachment, XmATTACH_POSITION,
                            XmNrightPosition, FIRST_POSITION,
                            XmNtopAttachment, XmATTACH_FORM,
                            XmNbottomAttachment, XmATTACH_FORM,
                            XmNlabelString, xmstr, NULL );
   XmStringFree( xmstr );

   static char *compile_method_labels[] = { const_cast<char*>("Off"), const_cast<char*>("On") };
   compile_method_rb = new RadioBox( form,
                                     XtNumber( compile_method_labels ),
                                     compile_method_labels,
                                     &selected_compile_method );

   XtVaSetValues( compile_method_rb->wRadio, XmNmarginHeight, 0,
                  XmNleftAttachment, XmATTACH_POSITION,
                  XmNleftPosition, FIRST_POSITION,
                  XmNleftOffset, HORIZONTAL_OFFSET,
                  //XmNrightAttachment, XmATTACH_FORM,
                  XmNtopAttachment, XmATTACH_FORM,
                  XmNbottomAttachment, XmATTACH_FORM,
                  NULL );

   return form;
}

//-h- static Widget display_optool_options(Widget parent, Widget bottom)
//
//       parent - parent widget
//       bottom - bottom attachment widget
// Creates the Operator Tool Options label and text field widgets
static Widget display_optool_options(Widget parent, Widget bottom)
{
    Widget form = row_form(parent, bottom);

    XtVaCreateManagedWidget("OpToolOptions",
                            xmLabelGadgetClass,
                            form,
                            XmNalignment, XmALIGNMENT_END,
                            XmNleftAttachment, XmATTACH_FORM,
                            XmNrightAttachment, XmATTACH_POSITION,
                            XmNrightPosition, FIRST_POSITION,
                            XmNtopAttachment, XmATTACH_FORM,
                            XmNbottomAttachment, XmATTACH_FORM,
                            NULL);

    optool_options_w = XtVaCreateManagedWidget(
        "OpToolOptions_text",
        xmTextFieldWidgetClass,
        form,
        XmNvalue, selected_optool_args,
        XmNleftAttachment, XmATTACH_POSITION,
        XmNleftPosition, FIRST_POSITION,
        XmNleftOffset, HORIZONTAL_OFFSET,
        XmNrightAttachment, XmATTACH_FORM,
        XmNtopAttachment, XmATTACH_FORM,
        XmNbottomAttachment, XmATTACH_FORM,
        NULL);

    return form;
}

//-h- static Widget display_releases(Widget parent, Widget bottom)
//
//       parent - parent widget
//       bottom - bottom attachment widget
// Creates the releases label. In production mode or when there is only one
// release, creates a label with the default software release.
// Otherwise, creates a drop-down list combo box that includes the items in the
// sw_release_names array. The default software release is selected and
// scrolled to the top position.
static Widget display_releases(Widget parent, Widget bottom)
{
    Widget form = row_form(parent, bottom);

    XtVaCreateManagedWidget("SoftwareRelease",
                            xmLabelGadgetClass,
                            form,
                            XmNalignment, XmALIGNMENT_END,
                            XmNmarginHeight, 10,
                            XmNleftAttachment, XmATTACH_FORM,
                            XmNrightAttachment, XmATTACH_POSITION,
                            XmNrightPosition, FIRST_POSITION,
                            XmNtopAttachment, XmATTACH_FORM,
                            XmNbottomAttachment, XmATTACH_FORM,
                            NULL);

    if (num_sw_releases == 1)
    {
        release_w = XtVaCreateManagedWidget(DefaultSWReleaseName,
            xmLabelGadgetClass,
            form,
            XmNalignment, XmALIGNMENT_BEGINNING,
            XmNleftAttachment, XmATTACH_POSITION,
            XmNleftPosition, FIRST_POSITION,
            XmNleftOffset, HORIZONTAL_OFFSET,
            XmNtopAttachment, XmATTACH_FORM,
            XmNbottomAttachment, XmATTACH_FORM,
            NULL);
    }
    else
    {
        int i;

        if (fast || releaselock)
            num_sw_releases--;

        XmStringTable strings = new XmString [num_sw_releases];
        for (i = 0; i < num_sw_releases; ++i) {
            strings[i] = XmStringCreateLocalized(sw_release_names[i]);
        }

        release_w = XtVaCreateManagedWidget(
            "release_list",
            xmComboBoxWidgetClass,
            form,
            XmNcomboBoxType, XmDROP_DOWN_LIST,
            XmNitems, strings,
            XmNitemCount, num_sw_releases,
            XmNleftAttachment, XmATTACH_POSITION,
            XmNleftPosition, FIRST_POSITION,
            XmNleftOffset, HORIZONTAL_OFFSET,
            XmNtopAttachment, XmATTACH_FORM,
            XmNbottomAttachment, XmATTACH_FORM,  
            XmNrightAttachment,  XmATTACH_FORM,
            XmNrightOffset,      HORIZONTAL_OFFSET,
            NULL);

        XtAddCallback(release_w, XmNselectionCallback, release_callback, NULL);
        XmComboBoxSetItem(release_w, strings[selected_sw_release]);

        if (fast || releaselock)
        {
            Widget list_w = XtNameToWidget(release_w, "*List");
            if (list_w)
                XtVaSetValues(list_w, XmNvisibleItemCount, num_sw_releases, NULL);
        }

        for (i = 0; i < num_sw_releases; ++i)
            XmStringFree(strings[i]);
        delete [] strings;
    }

    if (!default_tester_release)
        return form;

    Widget trel = XtVaCreateManagedWidget("TesterRelease",
                            xmLabelGadgetClass,
                            form,
                            XmNalignment, XmALIGNMENT_BEGINNING,
                            XmNleftAttachment, XmATTACH_WIDGET,
                            XmNleftWidget, release_w,
                            XmNleftOffset, HORIZONTAL_OFFSET*2,
                            XmNtopAttachment, XmATTACH_FORM,
                            XmNbottomAttachment, XmATTACH_FORM,
                            NULL);
    XtVaCreateManagedWidget(default_tester_release,
                                          xmLabelGadgetClass,
                                          form,
                                          XmNalignment, XmALIGNMENT_BEGINNING,
                                          XmNleftAttachment, XmATTACH_WIDGET,
                                          XmNleftWidget, trel,
                                          XmNleftOffset, HORIZONTAL_OFFSET,
                                          XmNrightAttachment, XmATTACH_FORM,
                                          XmNtopAttachment, XmATTACH_FORM,
                                          XmNbottomAttachment, XmATTACH_FORM,
                                          NULL);

    return form;
}

static void set_tpra_file_tooltip()
{
    // set tooltip with fullpath file
    Widget text_w = XtNameToWidget(tpra_filename_w, "*Text");
    if (!text_w)
        return;

    std::string file    = tpraFileData.getSelectedFile();
    XmString    tooltip = XmStringCreateLocalized((char*)(file.empty() ? "" : file.c_str()));
    XtVaSetValues(text_w, XmNtoolTipString, tooltip, NULL);
    XmStringFree(tooltip);
}

static void update_build_number()
{
    if (!build_number_w) 
        return;

    XmString xmstr = XmStringCreateLocalized((char*)tpraFileData.getSelectedBuildNumber().c_str());
    XtVaSetValues(build_number_w, XmNlabelString, xmstr, NULL);
    XmStringFree(xmstr);
}

static void update_tpra_files(bool force)
{
    // update the list of tpra files and selected tpra file
    tpraFileData.updateTpraFiles(force);

    if (tpra_filename_w)
    {
        // build the list of XmStrings
        int  num     = tpraFileData.filenames.size();
        bool nofiles = (num == 0);
        if (nofiles)
            ++num;

        XmString xmstrs[num];
        if (nofiles)
            xmstrs[0] = XmStringCreateLocalized((char*)"");
        else
        {
            int idx = 0;
            for (auto& file: tpraFileData.filenames)
                xmstrs[idx++] = XmStringCreateLocalized((char*)file.c_str());
        }

        // update the tpra file list
        // XtUnmanageChild(tpra_filename_w);
        XtVaSetValues(tpra_filename_w,
                    XmNitems, xmstrs,
                    XmNitemCount, num,
                    XmNvisibleItemCount, std::min(num, 10),
                    NULL);
        XmComboBoxSetItem(tpra_filename_w, xmstrs[0]);
        XtSetSensitive(tpra_filename_w, !nofiles);
        set_tpra_file_tooltip(); // update tooltip
        // XtManageChild(tpra_filename_w);

        // delete XmStrings
        for (int idx = 0; idx < num; ++idx)
            XmStringFree(xmstrs[idx]);

        XtVaSetValues(tpra_filename_w, XmNselectedPosition, tpraFileData.selected, NULL);
    }
    update_build_number();
}

static void tpra_file_callback(Widget w, XtPointer, XtPointer cbs)
{
    tpraFileData.updateTpraFile(((XmComboBoxCallbackStruct*)cbs)->item_position);
    set_tpra_file_tooltip();
    XmComboBoxUpdate(w);
    update_build_number();
}

static Widget display_build_number(Widget parent, Widget bottom)
{
    Widget form = row_form(parent, bottom);

    XtVaCreateManagedWidget("Build Number:",
                            xmLabelGadgetClass,
                            form,
                            XmNalignment, XmALIGNMENT_END,
                            //XmNmarginHeight, 10,
                            XmNleftAttachment, XmATTACH_FORM,
                            XmNrightAttachment, XmATTACH_POSITION,
                            XmNrightPosition, FIRST_POSITION,
                            XmNtopAttachment, XmATTACH_FORM,
                            XmNbottomAttachment, XmATTACH_FORM,
                            NULL);

    build_number_w = XtVaCreateManagedWidget("",
                                                xmLabelGadgetClass,
                                                form,
                                                XmNalignment, XmALIGNMENT_BEGINNING,
                                                XmNleftAttachment, XmATTACH_POSITION,
                                                XmNleftPosition, FIRST_POSITION,
                                                XmNleftOffset, HORIZONTAL_OFFSET,
                                                XmNtopAttachment, XmATTACH_FORM,
                                                XmNbottomAttachment, XmATTACH_FORM,
                                                NULL); 
    update_build_number();
    return form;
}

static Widget display_tpra_files(Widget parent, Widget bottom)
{
    if (selected_tpra_file_name.empty()) 
    {
        Widget form = row_form(parent, bottom);

        XtVaCreateManagedWidget("TPRA File:",
                                xmLabelGadgetClass,
                                form,
                                XmNalignment, XmALIGNMENT_END,
                                //XmNmarginHeight, 10,
                                XmNleftAttachment, XmATTACH_FORM,
                                XmNrightAttachment, XmATTACH_POSITION,
                                XmNrightPosition, FIRST_POSITION,
                                XmNtopAttachment, XmATTACH_FORM,
                                XmNbottomAttachment, XmATTACH_FORM,
                                NULL);                    
        {
            tpra_filename_w = XtVaCreateManagedWidget("tpra_list",
                                                    xmComboBoxWidgetClass, form,
                                                    XmNcomboBoxType,     XmDROP_DOWN_LIST,
                                                    XmNleftAttachment,   XmATTACH_POSITION,
                                                    XmNleftPosition,     FIRST_POSITION,
                                                    XmNleftOffset,       HORIZONTAL_OFFSET,
                                                    XmNtopAttachment,    XmATTACH_FORM,
                                                    XmNbottomAttachment, XmATTACH_FORM,
                                                    XmNrightAttachment,  XmATTACH_FORM,
                                                    XmNrightOffset,      HORIZONTAL_OFFSET,
                                                    NULL);
            XtAddCallback(tpra_filename_w, XmNselectionCallback, tpra_file_callback, NULL);
        }

        update_tpra_files();

        return form;
    }
    else
        return bottom;
}

//-h- static Widget display_testers(Widget parent, Widget bottom)
//
//       parent - parent widget
//       bottom - bottom attachment widget
//       RETURNS: the parent form for subsequent attachments
//
// Displays the list of testers or simulators.  When there is only one tester
// and the user does not have permission to create simulators, a label with the
// default tester name is created.  Otherwise, a combo box is created and the
// valid testers are displayed (see update_testers()).  The selected tester or
// simulator is then displayed in the combo box.
static Widget display_testers (Widget parent, Widget bottom)
{
    Widget form;                        // container widget for tester widgets
    Widget tester_l;                    // tester label widget
    XmString xmstr;                     // temporary Motif string

//
//  container widget for the tester widgets
//
    form = row_form (parent, bottom);

//
//  label for the testers or simulators
//
    xmstr = XmStringCreateLocalized ((char *)(HAS_DEF_TESTER ? "Tester:" : "Simulator:"));
    tester_l = XtVaCreateManagedWidget ("tester_l", xmLabelGadgetClass, form,
                                        XmNalignment,        XmALIGNMENT_END,
                                        XmNlabelString,      xmstr,
                                        XmNmarginHeight,     10,
                                        XmNleftAttachment,   XmATTACH_FORM,
                                        XmNrightAttachment,  XmATTACH_POSITION,
                                        XmNrightPosition,    FIRST_POSITION,
                                        XmNtopAttachment,    XmATTACH_FORM,
                                        XmNbottomAttachment, XmATTACH_FORM,
                                        NULL);
    XmStringFree (xmstr);

//
//  if the user has permission to create simulators
//  display the testers/simulators in the combo box
//
    if ((restricted_user_mode == AnyUserMode) || sim_authorized) {

//
//      tester combo box
//
        tester_w = XtVaCreateManagedWidget ("tester_list",
                                         xmComboBoxWidgetClass, form,
                                         XmNcomboBoxType,     XmDROP_DOWN_LIST,
                                         XmNleftAttachment,   XmATTACH_POSITION,
                                         XmNleftPosition,     FIRST_POSITION,
                                         XmNleftOffset,       HORIZONTAL_OFFSET,
                                         XmNtopAttachment,    XmATTACH_FORM,
                                         XmNbottomAttachment, XmATTACH_FORM,
                                         NULL);
        XtAddCallback (tester_w, XmNselectionCallback, tester_callback, NULL);

//
//      update the list of testers and the selected tester
//
        update_testers();
        XtVaSetValues (tester_w, XmNselectedPosition, selected_tester, NULL);

//
//      create the simulator dialog
//
        create_sim_dialog (tester_w);

//
//  if the user does not have permission to create simulators and there is only
//  one tester to display, display it as a label
//
    } else {
        xmstr = XmStringCreateLocalized ((char *)tester_name(0));
        tester_w = XtVaCreateManagedWidget ("tester", xmLabelGadgetClass, form,
                                     XmNalignment,        XmALIGNMENT_BEGINNING,
                                     XmNlabelString,      xmstr,
                                     XmNleftAttachment,   XmATTACH_POSITION,
                                     XmNleftPosition,     FIRST_POSITION,
                                     XmNleftOffset,       HORIZONTAL_OFFSET,
                                     XmNtopAttachment,    XmATTACH_FORM,
                                     XmNbottomAttachment, XmATTACH_FORM,
                                     NULL);
        XmStringFree (xmstr);
    } // end if

    return form;
}


//-h- static void update_testers (void)
//
// Updates the list of valid testers or simulators that the user can start.
// This includes the host tester, if any, the user's personal simulators, if,
// any, and all the tester simulators, if any.  It is called when launcher is
// started and when the simulator popup is dismissed in case new simulators
// were created.
static void update_testers (void)
{
    int count;                          // number of testers/simulators
    XmStringTable xmstrs;               // XmString version of tester list
    int i;                              // loop variable

//
//  build the list of XmStrings
//
    count = TESTER_COUNT;
    if (count < 1) count = 1;  // SPR LTXun09390
    xmstrs = new XmString[count];
    for (i=0; i < count; i++) {
        xmstrs[i] = XmStringCreateLocalized ((char *)tester_name(i));
    } // end for

//
//  update the tester list (need to unmanage/remanage in case width changes)
//
    XtUnmanageChild (tester_w);
    XtVaSetValues (tester_w,
                   XmNitems,            xmstrs,
                   XmNitemCount,        count,
                   XmNvisibleItemCount, LTX_MIN(count, 10),
                   NULL);
    XtManageChild (tester_w);

//
//  delete XmStrings
//
    for (i=0; i < count; i++) {
        XmStringFree (xmstrs[i]);
    } // end for
    delete[] xmstrs;
}


//-h- static void create_sim_dialog (Widget w)
//
//       w - tester list widget for attachments
//
// Creates the dialog for creating new personal simulators from a list of
// generic simulators.
static void create_sim_dialog (Widget w)
{
    XmString xmstr;                     // temporary Motif string
    Widget sim_box_l;                   // label for simulator list
    Widget sim_name_l;                  // personal name for simulator
    Widget sim_fname_l;                 // full simulator name
    Widget sep;                         // separator
    ButtonBox *b_box;                   // simulator popup button bar
    Pixel bg;                           // background color for simulator popup

//
//  "New..." button for displaying simulator dialog
//
    xmstr = XmStringCreateLocalized (const_cast<char*>("New..."));
    sim_new = XtVaCreateManagedWidget ("sim_new",
                                  xmPushButtonGadgetClass, XtParent(w),
                                  XmNlabelString,      xmstr,
                                  XmNleftAttachment,   XmATTACH_WIDGET,
                                  XmNleftWidget,       w,
                                  XmNleftOffset,       HORIZONTAL_OFFSET,
                                  XmNtopAttachment,    XmATTACH_OPPOSITE_WIDGET,
                                  XmNtopWidget,        w,
                                  XmNtopOffset,        2,
                                  XmNbottomAttachment, XmATTACH_OPPOSITE_WIDGET,
                                  XmNbottomWidget,     w,
                                  XmNbottomOffset,     2,
                                  NULL);
    XmStringFree (xmstr);
    XtAddCallback (sim_new, XmNactivateCallback, sim_callback, (XtPointer)0);

//
//  dialog window for creating new simulators
//
    sim_dialog = XmCreateFormDialog (XtParent(w), const_cast<char*>("sim_dialog"), NULL, 0);
    XtVaSetValues (sim_dialog,
                   XmNdialogStyle,  XmDIALOG_FULL_APPLICATION_MODAL,
                   XmNresizePolicy, XmRESIZE_GROW,
                   NULL);

//
//  default simulators label
//
    xmstr = XmStringCreateLocalized (const_cast<char*>("Default Simulator:"));
    sim_box_l = XtVaCreateManagedWidget ("sim_box_l",
                                         xmLabelGadgetClass, sim_dialog,
                                         XmNalignment,      XmALIGNMENT_END,
                                         XmNlabelString,    xmstr,
                                         XmNmarginHeight,   12,
                                         XmNleftAttachment, XmATTACH_FORM,
                                         XmNleftOffset,     HORIZONTAL_OFFSET,
                                         XmNtopAttachment,  XmATTACH_FORM,
                                         XmNtopOffset,      VERTICAL_OFFSET,
                                         NULL);
    XmStringFree (xmstr);

//
//  name label
//
    xmstr = XmStringCreateLocalized (const_cast<char*>("Name:"));
    sim_name_l = XtVaCreateManagedWidget ("sim_name_l",
                                   xmLabelGadgetClass, sim_dialog,
                                   XmNalignment,       XmALIGNMENT_END,
                                   XmNlabelString,     xmstr,
                                   XmNmarginHeight,    5,
                                   XmNleftAttachment,  XmATTACH_OPPOSITE_WIDGET,
                                   XmNleftWidget,      sim_box_l,
                                   XmNleftOffset,      0,
                                   XmNrightAttachment, XmATTACH_OPPOSITE_WIDGET,
                                   XmNrightWidget,     sim_box_l,
                                   XmNrightOffset,     0,
                                   XmNtopAttachment,   XmATTACH_WIDGET,
                                   XmNtopWidget,       sim_box_l,
                                   XmNtopOffset,       VERTICAL_OFFSET/2,
                                   NULL);
    XmStringFree (xmstr);

//
//  full name label
//
    xmstr = XmStringCreateLocalized (const_cast<char*>("Simulator:"));
    sim_fname_l = XtVaCreateManagedWidget ("sim_fname_l",
                                   xmLabelGadgetClass, sim_dialog,
                                   XmNalignment,       XmALIGNMENT_END,
                                   XmNlabelString,     xmstr,
                                   XmNmarginHeight,    5,
                                   XmNleftAttachment,  XmATTACH_OPPOSITE_WIDGET,
                                   XmNleftWidget,      sim_name_l,
                                   XmNleftOffset,      0,
                                   XmNrightAttachment, XmATTACH_OPPOSITE_WIDGET,
                                   XmNrightWidget,     sim_name_l,
                                   XmNrightOffset,     0,
                                   XmNtopAttachment,   XmATTACH_WIDGET,
                                   XmNtopWidget,       sim_name_l,
                                   XmNtopOffset,       VERTICAL_OFFSET,
                                   NULL);
    XmStringFree (xmstr);

//
//  default simulators combo box and empty label
//
    xmstr = XmStringCreateLocalized (const_cast<char*>("<NONE DEFINED>"));
    sim_label = XtVaCreateWidget ("sim_label", xmLabelGadgetClass, sim_dialog,
                                  XmNlabelString,      xmstr,
                                  XmNleftAttachment,   XmATTACH_WIDGET,
                                  XmNleftWidget,       sim_box_l,
                                  XmNleftOffset,       0,
                                  XmNtopAttachment,    XmATTACH_OPPOSITE_WIDGET,
                                  XmNtopWidget,        sim_box_l,
                                  XmNtopOffset,        0,
                                  XmNbottomAttachment, XmATTACH_OPPOSITE_WIDGET,
                                  XmNbottomWidget,     sim_box_l,
                                  XmNbottomOffset,     0,
                                  NULL);
    XmStringFree (xmstr);

    sim_box = XtVaCreateWidget ("sim_box", xmComboBoxWidgetClass, sim_dialog,
                                XmNcomboBoxType,     XmDROP_DOWN_LIST,
                                XmNleftAttachment,   XmATTACH_WIDGET,
                                XmNleftWidget,       sim_box_l,
                                XmNleftOffset,       0,
                                XmNtopAttachment,    XmATTACH_OPPOSITE_WIDGET,
                                XmNtopWidget,        sim_box_l,
                                XmNtopOffset,        1,
                                XmNbottomAttachment, XmATTACH_OPPOSITE_WIDGET,
                                XmNbottomWidget,     sim_box_l,
                                XmNbottomOffset,     1,
                                NULL);
    XtAddCallback (sim_box, XmNselectionCallback, sim_chg_callback, NULL);

//
//  name text field
//
    sim_name = XtVaCreateManagedWidget ("sim_name",
                                   xmTextFieldWidgetClass, sim_dialog,
                                   XmNcolumns,         30,
                                   XmNmaxLength,       MAX_SIM_NAME_LEN,
                                   XmNleftAttachment,  XmATTACH_WIDGET,
                                   XmNleftWidget,      sim_name_l,
                                   XmNleftOffset,      0,
                                   XmNrightAttachment, XmATTACH_FORM,
                                   XmNrightOffset,     HORIZONTAL_OFFSET,
                                   XmNtopAttachment,   XmATTACH_OPPOSITE_WIDGET,
                                   XmNtopWidget,       sim_name_l,
                                   XmNtopOffset,       0,
                                   NULL);
    XtAddCallback (sim_name, XmNmodifyVerifyCallback, sim_ver_callback, NULL);
    XtAddCallback (sim_name, XmNvalueChangedCallback, sim_chg_callback, NULL);

//
//  full name text field
//
    XtVaGetValues (sim_dialog, XmNbackground, &bg, NULL);
    sim_fname = XtVaCreateManagedWidget ("sim_fname",
                             xmTextFieldWidgetClass, sim_dialog,
                             XmNbackground,            bg,
                             XmNcolumns,               30,
                             XmNcursorPositionVisible, False,
                             XmNeditable,              False,
                             XmNleftAttachment,        XmATTACH_WIDGET,
                             XmNleftWidget,            sim_fname_l,
                             XmNleftOffset,            0,
                             XmNrightAttachment,       XmATTACH_FORM,
                             XmNrightOffset,           HORIZONTAL_OFFSET,
                             XmNtopAttachment,         XmATTACH_OPPOSITE_WIDGET,
                             XmNtopWidget,             sim_fname_l,
                             XmNtopOffset,             0,
                             NULL);

//
//  button bar
//
    b_box = new ButtonBox(sim_dialog);
    
    //Keep the pointer for later release
    create_sim_dialog_b_box = b_box;

    b_box->addButton ("Create",  0, sim_create_callback, (XtPointer)0, true);
    b_box->addButton ("Dismiss", 0, sim_cancel_callback, (XtPointer)0);
    b_box->setDefaultButton (1);
    sim_cre = b_box->defaultButton;
    XtVaSetValues (sim_dialog, XmNdefaultButton, sim_cre, NULL);

//
//  separator
//
    sep = XtVaCreateManagedWidget ("sim_sep", xmSeparatorGadgetClass,sim_dialog,
                                   XmNleftAttachment,   XmATTACH_FORM,
                                   XmNleftOffset,       0,
                                   XmNrightAttachment,  XmATTACH_FORM,
                                   XmNrightOffset,      0,
                                   XmNtopAttachment,    XmATTACH_WIDGET,
                                   XmNtopWidget,        sim_fname,
                                   XmNtopOffset,        VERTICAL_OFFSET/2,
                                   XmNbottomAttachment, XmATTACH_WIDGET,
                                   XmNbottomWidget,     b_box->wBox,
                                   XmNbottomOffset,     0,
                                   NULL);
}


//-h- static int select_def_sim (const char* dir, const char* entry)
//
//       dir    - directory being searched
//       entry  - entry within the directory
//       RETURNS: boolean indicating match or no match
//
// Match procedure for the scan_dir() function.  It determines if the specified
// file within the directory is a default (generic) simulator definition.
static int select_def_sim (const char* dir, const char* entry)
{
    char pathname[MAXPATHLEN];          // full pathname of default simulator

//
//  skip entry if it does not end in valid extension
//
    const char* ptr = strrchr (entry, SIM_EXT[0]);
    if ((ptr == NULL) || (strcmp(ptr, SIM_EXT) != 0)) return 0;

//
//  an entry is a valid default simulator if it is a directory
//
    sprintf (pathname, "%s/%s/.", dir, entry);
    return (access(pathname, X_OK) == 0);
}

// 151889 MEM 2014-02-17
//-h- static void finder_callback (Widget=NULL, XtPointer=NULL, XtPointer=NULL)
//
//       arguments ignored
//
// Displays the file finder dialog.  Called when the "..." button is pressed.
static void finder_callback (Widget, XtPointer, XtPointer)
{
  XtManageChild(test_program_finder_w);
}

// 153917 MEM 2014-09-30
//-h- static void finder_clear_callback (Widget=NULL, XtPointer=NULL, XtPointer=NULL)
//
//       arguments ignored
//
// Clears the test program field and internal data structure.  Called when the "Clear" button is pressed.
static void finder_clear_callback (Widget, XtPointer, XtPointer)
{
    selected_test_program_name = "";  
    selected_qualified_release.clear();
    selected_qualified_build_number.clear();

    update_test_program();
    update_tpra_files(true);
}


// 151889 MEM 2014-02-17
//-h- static void set_pattern ()
//
// sets the pattern filter resource for the file selector
void set_pattern()
{
  static FileFilter file_filter;

  file_filter_rc[0].resource_name = const_cast<char*>("load");
  file_filter_rc[0].resource_class = const_cast<char*>("Load");
  file_filter_rc[0].resource_type = XtRString;
  file_filter_rc[0].resource_size = sizeof(String);
  file_filter_rc[0].resource_offset = XtOffset(FileFilter *, load);
  file_filter_rc[0].default_type = XmRString;
  file_filter_rc[0].default_addr = (void *)"*.({ev,un}[a])"; 


  XtGetApplicationResources(XtParent(test_program_w),&file_filter,file_filter_rc,XtNumber(file_filter_rc),NULL,0);

  char * filter_str = file_filter.load;

  XmString string = XmStringCreateSimple(filter_str);
  XtVaSetValues(test_program_finder_w, XmNpattern, string, NULL);
  XmStringFree(string);

  
}

// 151889 MEM 2014-02-17
//-h- static void stripArgument (const char* target,string& buffer, bool has_argument)
//
//       const char* target - string to be removed
//       string& buffer that needs the target_string stripped
//       bool    has_argument - remove the string that follows the target_string
//
//  Resolves the arguments we may need to strip out incompatible arguments.
static bool stripArgument(const char* target,string& buffer, bool has_argument)
{
  string target_string = target;
  int found = buffer.find(target_string);
  if (found > -1)
  {
	string pre_target;
	string post_target;

	if (found > 0)
	{
	  // we want up to and including the target_string & space
	  pre_target = buffer.substr(0, found);
	}
	// pre_target is empty because target string is first thing

	found += target_string.length();

	// guarantee that postload will start after the target_string
	while (buffer[found] == ' ' && found < buffer.length())
	{
	  found++;
	}

	if (buffer.length()-found > 0)
	{
	  // we want from the target_string & space to the beginning of the next string
	  post_target = buffer.substr( found, buffer.length()-found);

	  // at this point, the target_string has been stripped from the buffer
	  if (has_argument && (post_target.length() > 0))
	  {
		// now to strip out argument if it's in the middle
		found = post_target.find(" ");
		if (found > -1)
		{
		  while (post_target[found] == ' ' && post_target.length() > found)
		  {
			found++;
		  }
		  post_target = post_target.substr(found, post_target.length()-found);
		}
		// if it's the last thing
		else
		{
		  post_target = "";
		}

	  }
	}

	// return the result to the original buffer
	buffer = pre_target;
	buffer += post_target;

	return true; // returning true since we modified the buffer
  }
  return false; // target string wasn't found so, no modification was done - return false
}

// 151889 MEM 2014-02-17
//-h- static void test_program_callback (Widget w, XtPointer,
//                                       XmFileSelectionBoxCallbackStruct* cbs)
//
//
// Call back for the file selector. We update the test program here
static void test_program_callback(Widget w, XtPointer,
                                       XmFileSelectionBoxCallbackStruct* cbs)
{
	XtUnmanageChild(w);

	if (cbs->reason == XmCR_CANCEL)
		return;

	char* path;

	// the full path from the file selector
	if (!XmStringGetLtoR(((XmFileSelectionBoxCallbackStruct*)cbs)->value,
	                     XmSTRING_DEFAULT_CHARSET, &path))
		return;

	// what ever we currently have cached, get rid of it.

	// copy the path into the cache
	if (path && *path)
	{
		selected_test_program_name = path;  // 151889 MEM 2014-02-17
	}
	else {
		selected_test_program_name = "";  // 151889 MEM 2014-02-17
	}

	update_test_program();  //153917 MEM 2014-09-30
	XtFree(path);

}
//  153917 MEM 2014-09-30
//-h- static void update_test_program ()
//
//
// Helper function to update the test program text field and update the rest of the 
// widgets based on the selected_test_program_name global string's current value
static void update_test_program()
{
	// show it in our test program field
	XtVaSetValues(test_program_w, XmNvalue, selected_test_program_name.c_str(), NULL);

	// update the optool options to now show to load this new program
	// start by getting what's there.
	char * optool_args = XmTextFieldGetString(optool_options_w);

	// strip out any current -load test_program_name
	string tmp = optool_args; 
    XtFree(optool_args); // free it up since we put it in a local string
	stripArgument("-load", tmp, true);

	// now put the new -load in
	if (!selected_test_program_name.empty())
	{
	  if (!tmp.empty())
	  {
		tmp += " ";
	  }
	  tmp += "-load";
	  tmp += " ";
	  tmp += selected_test_program_name.c_str();	
	}
	// store this back in the options text field.
	XtVaSetValues(optool_options_w, XmNvalue, tmp.c_str(), NULL);
	
	// if user already had it on or they started with -qual.
	// reconcile_command_line will figure out if this is ok or not. 
	qualify_on = (auto_qualify_set && qualify_on); 

	// did we go from a una to an eva... vice versa, or qualified to unqualified... vice versa
	reconcile_command_line();

	// update our display
	update_release_list();

    update_tpra_files(true);
}

//-h- static void sim_callback (Widget=NULL, XtPointer=NULL, XtPointer=NULL)
//
//       arguments ignored
//
// Displays the simulator dialog for creating simulators.  Called when the
// "New" button is pressed.
static void sim_callback (Widget, XtPointer, XtPointer)
{
    char **sims;                        // list of default simulators
    int num_sims;                       // number of default simulators
    XmString *xmstrs;                   // XmString list of default simulators
    XmString xmstr;                     // temporary Motif string
    char txt [MAXPATHLEN];              // temporary text
    int i;                              // loop variables

//
//  scan default simulator directory for valid simulators
//
    sprintf (def_sim_dir, "/opt/ltx/releases/%s/%s/%s",
             sw_release_names[selected_sw_release],
             launcher_os_str.c_str(),
             DEF_SIM_DIR);

    PrintTimeMessage ("%s: Creating a list of default simulators\n"
                      "                        Directory = %s\n",
                      application_name, def_sim_dir);

    num_sims = scan_dir (def_sim_dir, &sims, select_def_sim, ascii_qsort);

//
//  if simulators exist, display them in the combo box
//
    if (num_sims > 0) {
        xmstrs = new XmString[num_sims];
        for (i=0; i < num_sims; i++) {
            xmstrs[i] = XmStringCreateLocalized (sims[i]);
        } // end for
        free(sims);
		sims = NULL;

        XtVaSetValues (sim_box,
                       XmNitems,            xmstrs,
                       XmNitemCount,        num_sims,
                       XmNvisibleItemCount, LTX_MIN(num_sims, 10),
                       NULL);
	XmComboBoxSetItem(sim_box, xmstrs[0]);

        for (i=0; i < num_sims; i++) {
            XmStringFree (xmstrs[i]);
        } // end for
        delete[] xmstrs;

        XtManageChild (sim_box);

//
//  if no simulators exist, display "none"
//
    } else {
        XtManageChild (sim_label);
    } // end if

//
//  change the dialog title to reflect the release
//
    sprintf (txt, "Create New Simulators for %s ...",
             sw_release_names[selected_sw_release]);
    xmstr = XmStringCreateLocalized (txt);
    XtVaSetValues (sim_dialog, XmNdialogTitle, xmstr, NULL);
    XmStringFree (xmstr);

//
//  display the window
//
    XtCallCallbacks (sim_name, XmNvalueChangedCallback, NULL);
    XtManageChild (sim_dialog);
}


//-h- static void sim_create_callback(Widget=NULL,XtPointer=NULL,XtPointer=NULL)
//
//       arguments ignored
//
// Attempts to create a new personal simulator from the values specified in the
// simulator dialog.  Called when the "Create" button in the simulator dialog
// is pressed.
static void sim_create_callback (Widget, XtPointer, XtPointer)
{
    XmString xmstr;                     // temporary Motif string
    char *sim = 0;                      // default simulator name
    char *fname;                        // full simulator name
    char src_sim_dir [MAXPATHLEN];      // source simulator directory
    char dst_sim_dir [MAXPATHLEN];      // destination simulator directory
    int argc = 0;                       // number of arguments to startTool()
    char* argv[5];                      // list of arguments to startTool()
    pid_t pid = 0;                      // process id of copy command
    char txt [MAXPATHLEN*2];            // message text
    ErrorWidgetOutput msgw (XtParent(sim_dialog));
                                        // message output widget

//
//  get the source simulator directory
//
    XtVaGetValues (sim_box, XmNselectedItem, &xmstr, NULL);
    XmStringGetLtoR (xmstr, XmFONTLIST_DEFAULT_TAG, &sim);
    sprintf (src_sim_dir, "%s/%s", def_sim_dir, sim);
    XtFree(sim);

//
//  get the destination simulator directory
//
    fname = XmTextFieldGetString (sim_fname);
    sprintf (dst_sim_dir, "%s/%s", user_sim_dir, fname);

    
    //    delete[] fname;
    XtFree(fname); // See man page for XmTextFieldGetString -- ming Oct 11, 2000
    
//
//  copy the directory if it does not already exist
//
    if (access(dst_sim_dir, F_OK) != 0) {

        // Note: have to call setLtxhome to initialize LTXHOME, LTXPATH and other envision environments
        EVXA::setLtxhome(sw_release_names[selected_sw_release],
                     EVXA::getTesterType(tester_name(selected_tester)), tpraFileData.getSelectedBuildNumber().c_str());
        
//
//      copy the entire directory using the copy_sim script for the appropriate
//      release (LTXHOME was already set when the simulator window was
//      displayed)
//
        argv[argc++] = (char *)COPY_SIM;
        argv[argc++] = src_sim_dir;
        argv[argc++] = dst_sim_dir;
        argv[argc]   = NULL;

        PrintTimeMessage ("%s: Copying simulator\n"
                          "                        Source = %s\n"
                          "                        Destination = %s\n",
                          application_name, src_sim_dir, dst_sim_dir);

        if (EVXA::startTool(argv, &pid) != EVXA::OK)
            fprintf(stderr, "Error: launcher failed to create a new simulator: %s.\n", EVXA::getStatusBuffer());
        
        if (pid > 0) {
            waitpid (pid, NULL, 0);
        } // end if

//
//      display success or failure of creation
//
        if (access(dst_sim_dir, F_OK) == 0) {
            sprintf (txt, "%s\n\nsuccessfully created.", dst_sim_dir);
            msgw.issueError ("Status", ERR_INFO, txt);
        } else {
            sprintf (txt, "%s\n\ncreation failed!", dst_sim_dir);
            msgw.issueError ("Simulator Creation", ERR_ERROR, txt);
        } // end if

//
//  if the directory does exist, generate an error
//
    } else {
        sprintf (txt, "%s\n\nalready exists!", dst_sim_dir);
        msgw.issueError ("Simulator Creation", ERR_ERROR, txt);
    } // end if
}


//-h- static void sim_cancel_callback(Widget=NULL,XtPointer=NULL,XtPointer=NULL)
//
//       arguments ignored
//
// Removes the simulator dialog and updates the list of simulator available for
// testing.  Called when the "Dismiss" button in the simulator dialog is
// pressed.
static void sim_cancel_callback (Widget, XtPointer, XtPointer)
{
//
//  remove the simulator dialog
//
    XtUnmanageChild (sim_dialog);
    XtUnmanageChild (sim_label);
    XtUnmanageChild (sim_box);

//
//  update the list of simulators and the selected simulator
//  in the launcher window
//
    update_tester_list (FALSE);
    update_testers();
    XtVaGetValues (tester_w, XmNselectedPosition, &selected_tester, NULL);
}


//-h- static void sim_ver_callback(Widget=NULL,XtPointer=NULL,XtPointer cbs=NULL)
//
//       cbs - Motif callback reason
//       remaining arguments ignored
//
// Verifies that the user is entering the acceptable text for the user specific
// portion of the simulator name to be created.  Only alphanumeric characters
// and an underscore are allowed.  Called when attempting to modify the text
// field.
static void sim_ver_callback (Widget, XtPointer, XtPointer cbs)
{
    XmTextVerifyPtr reason = (XmTextVerifyPtr)cbs;      // callback reason
    int i;                                              // loop variable

    for (i=0; (i < reason->text->length) && reason->doit; i++) {
        reason->doit = isalnum(reason->text->ptr[i]) ||
                       (reason->text->ptr[i] == '_');
    } // end for
}


//-h- static void sim_chg_callback (Widget=NULL, XtPointer=NULL, XtPointer=NULL)
//
//       arguments ignored
//
// Updates the complete simulator name to be created and enables the "Create"
// button if the simulator name is valid.  Called when the default simulator
// selection changes or when the user specific portion of the simulator name
// changes.
static void sim_chg_callback (Widget, XtPointer, XtPointer)
{
    XmString xmstr;                     // temporary Motif string
    char *sim = 0;                      // default simulator name
    char *name;                         // personal simulator name
    char fname[MAXNAMELEN] = "";        // full simulator name

//
//  if the combo box is enabled, build the full simulator name
//
    if (XtIsManaged(sim_box)) {

//
//      get the selected simulator and the personal name
//
        XtVaGetValues (sim_box, XmNselectedItem, &xmstr, NULL);
        XmStringGetLtoR (xmstr, XmFONTLIST_DEFAULT_TAG, &sim);
        name = XmTextFieldGetString (sim_name);

//
//      build the full simulator name
//
        if (strlen(name) > 0) {
            sprintf (fname, "%s%s_%s", user_prefix, name, sim);
        } else {
            sprintf (fname, "%s%s", user_prefix, sim);
        } // end if
        XtSetSensitive (sim_cre, True);

        XtFree(sim);
        
        //        delete[] name;
        XtFree(name); // See man page for XmTextFieldGetString -- ming Oct 11, 2000

//
//  if the combo box is disabled, disable the create button
//
    } else {
        XtSetSensitive (sim_cre, False);
    } // end if

//
//  display the full simulator name
//
    XmTextFieldSetString (sim_fname, fname);
}


//-h- static int select_user_sim (const char* dir, const char* entry)
//
//       dir    - directory being searched
//       entry  - entry within the directory
//       RETURNS: boolean indicating match or no match
//
// Match procedure for the scan_dir() function.  It determines if the specified
// file within the directory is a valid personal simulator.
static int select_user_sim (const char* dir, const char* entry)
{
//
//  skip the entry if it is the default simulator name
//  (otherwise it will be listed twice)
//
    if (strcmp(entry, user_sim_name) == 0) return 0;

//
//  skip the entry if it does not start with the proper prefix
//  skip the entry if it is _just_ the extension
//
    if (strstr(entry, user_prefix) != entry) return 0;
    if (strcmp(entry, SIM_EXT) == 0) return 0;

//
//  now use same criteria as default simulators
//  (ends in _sim and is a directory)
//
    return select_def_sim (dir, entry);
}


//-h- static void update_tester_list (Boolean get_testers)
//
// Updates the list of personal simulators in the ~/synchro_sim directory and
// the list of testers.
static void update_tester_list (Boolean get_testers)
{
    char name[MAXNAMELEN];              // simulator name
    char *ptr = NULL;                   // temporary text pointer
    int userlen;                        // user name length
    int i,j;                            // loop variables

//
//  update the simulator list
//
    if (pers_sim_list != NULL) free(pers_sim_list);
    num_pers_sims = scan_dir (user_sim_dir, &pers_sim_list, select_user_sim,
                              ascii_qsort);

//
//  update the tester list
//
    if (get_testers) {
        if (tester_list != NULL) freeTesterList (tester_list);
        num_testers = testerList (1, &tester_list, &ptr);
    } // end if

//
//  strip off instancing simulators
//
    for (i=0; i < num_testers; i++) {
        std::regex instancingSim(".*_sim\\.[0-9]$");
        if (std::regex_match(tester_list[i], instancingSim)) strcpy (tester_list[i], "");
    }

//
//  see if any local simulators for the testers already exist
//
    for (i=0, userlen=strlen(user_prefix); i < num_pers_sims; i++) {

//
//      strip off <USERNAME>_ and _sim
//
        strcpy (name, &pers_sim_list[i][userlen]);
        ptr = strrchr (name, SIM_EXT[0]);
	if (ptr != NULL)
	    *ptr = '\0';

//
//      see if a matching tester exists
//
        for (j=0; j < num_testers; j++) {
            if (strcmp(name, tester_list[j]) == 0) strcpy (tester_list[j], "");
        } // end for

    } // end for

//
//  compress the tester list
//
    for (i=0, j=0; i < num_testers; i++) {
        if (strcmp(tester_list[i], "") != 0) tester_list[j++] = tester_list[i];
    } // end for
    num_testers = j;
}


//#################################################################################

#undef NO_SMC_FOR_X_SERIES

// if defined NO_SMC_FOR_X_SERIES the launcher will start optool and displays 
// the diagnostics panel for X-series testers in maintenance mode
// if NO_SMC_FOR_X_SERIES is undefined the launcher will start SMC+ in maintenance
// mode (SPR 145104)

// if sim - parse sim name
// if tester - look at /dev directory to determine tester type.

#ifdef NO_SMC_FOR_X_SERIES


std::string testerTypeName;

enum ETesterType
{
    TESTER_UNKOWN 	= 0,
    TESTER_PHX,
    TESTER_DMD,
		TESTER_XSERIES,
} eTesterType;


// Determine tester type for simulation
static ETesterType get_sim_type(const char* szTesterName)
{
    // sbadalya 154758 08-21-2014
    // determining tester type from
    // "infrastructure" section of the unison_config file
    std::string type, variation;
    if(EVXGetConfigInfrastructure(szTesterName, type, variation))
    {
        // case insensitively
        std::transform(type.begin(), type.end(), type.begin(), std::ptr_fun<int, int>(std::toupper));

        if(type.compare("XS") == 0) return TESTER_XSERIES;
        if(type.compare("PHX") == 0 || type.compare("DMDX") == 0) return TESTER_PHX;
        if(type.compare("DMD") == 0) return TESTER_DMD;
    }

    return TESTER_UNKOWN;
}

// Determine tester type for real hardware
static ETesterType get_tester_type()
{
	// The map contains driver name (first) and the corresponding tester type
	// (second).
	typedef std::map<std::string, std::string> DeviceMap;
	DeviceMap devmap;
	devmap.insert(std::make_pair("/dev/edt", "Xseries"));
	devmap.insert(std::make_pair("/dev/phoenixItf", "PHX"));
	devmap.insert(std::make_pair("/dev/pci_access", "DMD"));

	struct stat buf;
	for (DeviceMap::iterator itr = devmap.begin(); itr != devmap.end(); ++itr)
	{
		int filestat = stat((*itr).first.c_str(), &buf);
		if ((! filestat) && S_ISCHR(buf.st_mode)) {
			// If the file exists, and is a char type device file, then we have
			// found the kernel driver for tester hardware access.
			testerTypeName = (*itr).second;
		}
	}

	if(!testerTypeName.empty())
	{
		if(testerTypeName == "PHX")
			eTesterType = TESTER_PHX;
		else
		if(testerTypeName == "DMD") 
			eTesterType = TESTER_DMD;
		else
		if(testerTypeName == "Xseries") 
			eTesterType = TESTER_XSERIES;
	}
	return eTesterType;
}
#endif //NO_SMC_FOR_X_SERIES

//#################################################################################
// 151889 MEM 2014-02-17
static void set_dir_mask(Widget fs)
{
    if (selected_test_program_name.empty())
        return;

    XmString xm_pattern;
    XtVaGetValues(fs, XmNpattern, &xm_pattern, NULL);
    char* pattern;
    if (XmStringGetLtoR(xm_pattern, XmSTRING_DEFAULT_CHARSET, &pattern))
    {
        string dirmask = selected_test_program_name.c_str();
		unsigned int found = dirmask.find_last_of("/");
		dirmask = dirmask.substr(0,found);
        dirmask += "/";
        dirmask += pattern;
        XmString xm_dirmask = XmStringCreateSimple((char*)dirmask.c_str());
        XmFileSelectionDoSearch(fs, xm_dirmask);
        XtFree(pattern);
        XmStringFree(xm_dirmask);
        XmStringFree(xm_pattern);
    }
}

// 151889 MEM 2014-02-17
//-h- static Widget display_test_program(Widget parent, Widget bottom)
//
//       parent - parent widget
//       bottom - bottom attachment widget
// Creates the test program label, text field, and file finder button.
static Widget display_test_program(Widget parent, Widget bottom)
{
  XmString xmstr;                     // temporary Motif string

  Widget form = row_form(parent, bottom);
  XtVaCreateManagedWidget("Test Program:",
						  xmLabelGadgetClass,
						  form,
						  XmNalignment, XmALIGNMENT_END,
						  XmNleftAttachment, XmATTACH_FORM,
						  XmNrightAttachment, XmATTACH_POSITION,
						  XmNrightPosition, FIRST_POSITION,
						  XmNtopAttachment, XmATTACH_FORM,
						  XmNbottomAttachment, XmATTACH_FORM,
						  NULL);

    test_program_w = XtVaCreateManagedWidget(
        "TestProgram_text",
        xmTextFieldWidgetClass,
        form,
        XmNvalue, selected_test_program_name.c_str(),
        XmNleftAttachment, XmATTACH_POSITION,
        XmNleftPosition, FIRST_POSITION,
        XmNleftOffset, HORIZONTAL_OFFSET,
        XmNtopAttachment, XmATTACH_FORM,
        XmNbottomAttachment, XmATTACH_FORM,
		XmNrightAttachment,  XmATTACH_FORM,
		XmNrightOffset, HORIZONTAL_EDGE_OFFSET,
		XmNeditable, False,
        NULL);
//
//  "..." button for displaying simulator dialog
//
    xmstr = XmStringCreateLocalized (const_cast<char*>("   ...   "));
    finder_button = XtVaCreateManagedWidget ("finder_button",
                                  xmPushButtonGadgetClass, XtParent(test_program_w),
                                  XmNlabelString,      xmstr,
                                  XmNleftAttachment,   XmATTACH_WIDGET,
								  XmNleftWidget,       test_program_w,
								  XmNleftOffset,       FIND_HORIZONTAL_OFFSET, //// 153917 MEM 2014-09-30
  								  XmNtopAttachment,    XmATTACH_FORM,
								  XmNbottomAttachment, XmATTACH_FORM,
								  XmNrightAttachment,  XmATTACH_NONE,
                                  NULL);
    XmStringFree (xmstr);
    XtAddCallback (finder_button, XmNactivateCallback, finder_callback, (XtPointer)0);

    test_program_finder_w = CreateFileSelectionDialog(
            XtParent(test_program_w),
            "FindTestProgram",
            (XtCallbackProc)test_program_callback,
            0);
//
//  "Clear" button for clearing the test program string  153917 MEM 2014-09-30
//
    xmstr = XmStringCreateLocalized (const_cast<char*>(" Clear "));
    clear_button = XtVaCreateManagedWidget ("clear_button",
                                  xmPushButtonGadgetClass, XtParent(test_program_w),
                                  XmNlabelString,      xmstr,
                                  XmNleftAttachment,   XmATTACH_WIDGET,
								  XmNleftWidget,       test_program_w,
								  XmNleftOffset,       CLEAR_HORIZONTAL_OFFSET,
								  XmNtopAttachment,    XmATTACH_FORM,
                                  XmNbottomAttachment, XmATTACH_FORM,
								  XmNrightAttachment,  XmATTACH_NONE,
                                  NULL);
    XmStringFree (xmstr);
    XtAddCallback (clear_button, XmNactivateCallback, finder_clear_callback, (XtPointer)0);

    test_program_finder_w = CreateFileSelectionDialog(
            XtParent(test_program_w),
            "FindTestProgram",
            (XtCallbackProc)test_program_callback,
            0);

    // Set the file dialog to a reasonable width/height so it
    // doesn't need to be resized by the user.  RM 2015-07-13
    XtVaSetValues( test_program_finder_w, XmNwidth,  500, NULL);
    XtVaSetValues( test_program_finder_w, XmNheight, 600, NULL);

	set_pattern();
    setFileSelectOkSensitive(test_program_finder_w);
    set_dir_mask(test_program_finder_w);
	
	return form;
}

//-h- static void qualified_toggle_changed_cb (Widget w, XtPointer,
//                                       XmToggleButtonCallbackStruct* cbs)
//
//
// Call back for the user mode radio button selector. We only care if the user is
// in maintenance mode or not. If in maintenance mode, then we disable the Qualify mode.
static void qualified_toggle_changed_cb(Widget widget, XtPointer ptr,
                        XmToggleButtonCallbackStruct* state)
{
  if (!selected_qualified_release.empty())
  {
	qualify_on = state->set;
	update_release_list();
	update_tpra_files();
  }
}

// 151889 MEM 2014-02-17
//-h- static Widget display_qualified_toggle(Widget parent, Widget bottom)
//
//       parent - parent widget
//       bottom - bottom attachment widget
// Creates the qualified toggle button.
static Widget display_qualified_toggle(Widget parent, Widget bottom)
{
  XmString xmstr;                     // temporary Motif string

  Widget form = row_form(parent, bottom);

  xmstr = XmStringCreateLocalized(const_cast<char *>("Use Qualified OS"));
  qualified_toggle_w = XtVaCreateManagedWidget("qualified_toggle",
											   xmToggleButtonWidgetClass, form,
											   XmNlabelString,    xmstr,
											   XmNleftAttachment, XmATTACH_POSITION,
											   XmNleftPosition, FIRST_POSITION,
											   XmNleftOffset, HORIZONTAL_OFFSET,
											   XmNtopAttachment, XmATTACH_FORM,
											   XmNbottomAttachment, XmATTACH_FORM,
											   XmNrightAttachment,  XmATTACH_NONE,
											   NULL);

  bool enable = !hasBuildNumber();
  XmToggleButtonSetState(qualified_toggle_w,  
						 (enable && qualify_on && selected_user_mode != Maintenance), False);

  // 153924 10-13-2014 MEM If the user is a production user, then they are not allowed 
  // to directly change the qualified setting. 
  XtSetSensitive(qualified_toggle_w, enable &&  
						 (selected_user_mode != Maintenance));
  XtAddCallback(qualified_toggle_w, XmNvalueChangedCallback,
                      (XtCallbackProc)qualified_toggle_changed_cb, (XtPointer)0);
  XmStringFree(xmstr);
  return form;
}

//#################################################################################
//Creates the Virtual Test toggle button.
static void display_vt_toggle(Widget form)
{
  XmString xmstr;

  xmstr = XmStringCreateLocalized(const_cast<char *>("Virtual Test"));
  vt_toggle_w = XtVaCreateManagedWidget("vt_toggle",
										xmToggleButtonWidgetClass, form,
										XmNlabelString,    xmstr,
										XmNleftAttachment, XmATTACH_NONE,
										XmNrightOffset, HORIZONTAL_OFFSET*10,
										XmNtopAttachment, XmATTACH_FORM,
										XmNbottomAttachment, XmATTACH_FORM,
										XmNrightAttachment,  XmATTACH_FORM,
										NULL);

  XmToggleButtonSetState(vt_toggle_w, False, False);
  XmStringFree(xmstr);

}

//#################################################################################
// 151889 MEM 2014-02-17
//-h- static void user_mode_changed_cb (Widget w, XtPointer,
//                                       XmToggleButtonCallbackStruct* cbs)
//
//
// Call back for the user mode radio button selector. We only care if the user is
// in maintenance mode or not. If in maintenance mode, then we disable the Qualify mode.
static void user_mode_changed_cb(Widget widget, XtPointer ptr,
                        XmToggleButtonCallbackStruct* state)
{
  if (state->set)
  {
        int curUserMode = selected_user_mode;
	radio_box_callback(widget, ptr, state);
	XtSetSensitive(qualified_toggle_w, selected_user_mode != Maintenance);
	if (selected_user_mode == Maintenance)
	{
	  XmToggleButtonSetState(qualified_toggle_w, False, False);
	} 

        // selecte LatestBuild.tpra if maintenance mode
        if (tpra_filename_w)
        {
	    XtSetSensitive(tpra_filename_w, selected_user_mode != Maintenance);
            if (curUserMode != selected_user_mode && selected_user_mode == Maintenance && tpraFileData.latestBuild > 0)
            {
                tpraFileData.updateTpraFile(tpraFileData.latestBuild);
                XtVaSetValues(tpra_filename_w, XmNselectedPosition, tpraFileData.selected, NULL);
                update_build_number();
            }
        }

	reconcile_command_line();
//	 update_release_list();  // per SPR 155324 don't change the OS when the user switches between modes. 
  }
}

//-h- static Widget display_user_mode(Widget parent, Widget bottom)
//
//       parent - parent widget
//       bottom - bottom attachment widget
// Creates the user mode label. 
// Otherwise, creates a radio box with selected user mode set.
static Widget display_user_mode(Widget parent, Widget bottom)
{
    char *mode_labels[] =
    {
        const_cast<char*>("Engineer"),
        const_cast<char*>("Maintenance")
    };

    Widget form = row_form(parent, bottom);

    XtVaCreateManagedWidget("UserMode",
                            xmLabelGadgetClass,
                            form,
                            XmNalignment, XmALIGNMENT_END,
                            XmNleftAttachment, XmATTACH_FORM,
                            XmNrightAttachment, XmATTACH_POSITION,
                            XmNrightPosition, FIRST_POSITION,
                            XmNtopAttachment, XmATTACH_FORM,
                            XmNbottomAttachment, XmATTACH_FORM,
                            NULL);

        RadioBox* rb = new RadioBox(form,
                                    XtNumber(mode_labels),
                                    mode_labels,
                                    (int*)&selected_user_mode,
									False, 
									(XtCallbackProc)user_mode_changed_cb);// 151889 MEM 2014-02-17
        
        //Keep the pointer for later release
        display_user_mode_rb = rb;

        
        XtVaSetValues(rb->wRadio,
                      XmNleftAttachment, XmATTACH_POSITION,
                      XmNleftPosition, FIRST_POSITION,
                      XmNleftOffset, HORIZONTAL_OFFSET,
                      XmNrightAttachment, XmATTACH_FORM,
                      XmNtopAttachment, XmATTACH_FORM,
                      XmNbottomAttachment, XmATTACH_FORM,
                      NULL);
    return form;
}
//#################################################################################
//-h- static void update_release_list()  
//
// this function will refresh the list of releases upon request,
// depending on if the selected sim is locked to the current 
// release or not. LTXun17166, 6-7-01 VG
static void update_release_list()
{
  if (release_w)  // core dump? I think not.
    if ( XtIsRealized(release_w) ) // seg fault? no.
      {
	PrintTimeMessage ("%s: update_release_list() action in effect.\n", application_name );
	
	releaseList(); // collect the new release info
	
	if (fast || releaselock) // stick to the delcared release
	  {
	    num_sw_releases--;
	    if ( selected_sw_release > 0 ) 
	      selected_sw_release = 0;
	  }

	XtUnmanageChild (release_w);

	// SPR 155324 found that the real production user wasn't working properly.
	// if this is a real production user, then we will have a label widget not a combo box.
	if (XtClass(release_w) == xmLabelGadgetClass)
	{
	  if (selected_sw_release >= 0 && selected_sw_release < num_sw_releases)
	  {
		XmString xmstr = XmStringCreateLocalized(sw_release_names[selected_sw_release]);
		XtVaSetValues( release_w, XmNlabelString, xmstr, NULL );
		XmStringFree(xmstr);
	  }
	  XtManageChild (release_w); // bring back the display, resized.
	  return; 
   }
	
	XmStringTable strings = new XmString [num_sw_releases];
	int i;
	for (i = 0; i < num_sw_releases; ++i) // char* to xmstrings
	  strings[i] = XmStringCreateLocalized(sw_release_names[i]);

	// insert/remove the entire widget based on its new contents
	XtVaSetValues( release_w,
		       XmNitems, strings,
		       XmNitemCount, num_sw_releases,
		       XmNselectedPosition, selected_sw_release,
		       NULL);
	
	XmComboBoxSetItem(release_w, strings[selected_sw_release]);
	
	Widget list_w = XtNameToWidget(release_w, "*List");
	if (list_w) // fix the internal list widget too.
	  {
	    if (fast || releaselock)
	      XtVaSetValues(list_w, XmNvisibleItemCount, num_sw_releases, NULL);
	    else
	      XtVaSetValues(list_w, XmNvisibleItemCount, LTX_MIN(num_sw_releases, 10), NULL);
	  }

	XtManageChild (release_w); // bring back the display, resized.
	
	for (i = 0; i < num_sw_releases; ++i) // dump our alloced mem
	  XmStringFree(strings[i]);
	
	delete [] strings;
      }
}


//-h- static Boolean check_release(XtPointer)
//
// Check for the release lock file for the selected tester.
// Update the release list if needed
static Boolean check_release(XtPointer)
{
    Boolean prev_releaselock = releaselock; // save the current release lock info
    char *tester_path         = NULL;

    if (selected_tester == DEF_TESTER_INDEX)
    {
        // Hardware tester
        tester_path = get_tester_path((char *)tester_name(selected_tester), FALSE);
    }
    else if ((selected_tester == USER_SIM_INDEX)
             || ((selected_tester-PERS_SIM_INDEX) < num_pers_sims))
    {
        // Personal simulator
        tester_path = get_tester_path((char *)tester_name(selected_tester), TRUE);
    }
    else
    {
        // System simulator
        tester_path = get_tester_path(tester_list[selected_tester-TESTER_SIM_INDEX],
                                      FALSE);
    } // end if

    if (tester_path != NULL )
    {
      char file[MAXPATHLEN];
      
      // now look to see if the release lock file exists LTXun17166 6-7-01 VG
      sprintf (file, "%s/%s/%s", tester_path, PWRUP_DIR, LOCK_FILE );
      if (access(file, F_OK) != 0) // lock file not found, allow all releases
	{
	  releaselock = False;
	}
      else // lock file present, only show the "default" release.
	{
	  PrintTimeMessage( "%s: Found lock file %s, setting releaselock flag\n",
			    application_name, file );
	  releaselock = True;
	}
    }

    // Update the release list if releaselock info changed
    if (prev_releaselock != releaselock) // do only on changes
        update_release_list();           // update release combo box

    return (prev_releaselock == releaselock);
}

static void cleanupPath()
{
    std::string path = (getenv("PATH") ?: "");
    if (path.empty())
        return;

    // paths to remove from PATH
    std::set<std::string> list = { "/ltx/bin", "/opt/ltx/ltx_os/bin", "/opt/ltx/bin" };

    // tokenize path using the delimiter ':' and remove paths in the list
    std::stringstream strm(path);
    string line;
    vector<string> paths;
    while (getline(strm, line, ':')) {
        if (list.find(line) == list.end())
            paths.push_back(line);
    }

    // combine new paths using the delimiter ':'
    std::ostringstream ostrm;
    std::copy(paths.begin(), paths.end(), std::ostream_iterator<std::string>(ostrm, ":"));
    path = ostrm.str();
    path.erase(path.size() - 1); // erase the last ':'

    setenv("PATH", path.c_str(), 1);
}

//-h- static void launch_callback(Widget=NULL, XtPointer=NULL, XtPointer=NULL)
//
// Activate callack for the Launch pushbutton. Sets the LTX and LTXHOME
// environment variables, invokes the operator tool with the specified options,
// and exits the program
static void launch_callback(Widget, XtPointer, XtPointer)
{
    int argc = 0;
    bool bOIC = false;

    bool runDeveloper = true;
    std::string launchedTpraFile;
    if (uxiNativeThread.joinable())
        uxiNativeThread.join();

    //Determine if the launchers release is the same as selected release if maintenance was selected
    bool hasBldNum = hasBuildNumber();
    if(selected_user_mode == Maintenance)
    {
        if ((hasBldNum && tpraFileData.latestBuild == 0) ||
           (!hasBldNum && sw_release_names[selected_sw_release] != LTXC::Cosmos::FileUtil::getTargetName()))
        {
            const char *ok = "Ok";
            errMgr->question(ERR_ERROR, ok, NULL, NULL, ok,
                (char *) "Diagnostics must be executed with the latest installed Unison release.");
            return;
        }
    }

    std::string releaseName = sw_release_names[selected_sw_release] ?: "";
    if (!hasBldNum)
    {
        if(qualify_on)
        {
            //If file is not being saved because it already exists, then try and load it
            if(!UTL::TPRA::SaveTpraEnvironmentFile())
                UTL::TPRA::LoadTpraEnvironmentFile();
        }
        else
        {
            UTL::TPRA::LoadTpraEnvironmentFile();
            //We wont reopen launcher after tool closes, so try and remove tpra env file
            UTL::TPRA::ClearTpraEnvironmentFile();
        }
    }
    // Note: have to call setLtxhome to initialize LTXHOME, LTXPATH and other envision environments
    EVXA::setLtxhome(releaseName.c_str(),
                     EVXA::getTesterType(tester_name(selected_tester)), tpraFileData.getSelectedBuildNumber().c_str());


    if (vt_toggle_w)
    {
    	if (XmToggleButtonGetState(vt_toggle_w))
    		setenv("LTXC_VIRTUAL_TEST", "", 1);
    }
    if (selected_user_mode == Maintenance)
    {
        runDeveloper = false;
#ifdef NO_SMC_FOR_X_SERIES
        
        bool bSim = (selected_tester != DEF_TESTER_INDEX);
        const char* szTesterName = (char*)tester_name(selected_tester);
    
        ETesterType eType;
        if (bSim)
            eType = get_sim_type(szTesterName);
        else
            eType = get_tester_type();
    
        if (eType == TESTER_XSERIES)
        {
            g_options[argc++] = g_optool;
            if (bSim)
            {
                g_options[argc++] = g_sim;
            
                if ( selected_tester != USER_SIM_INDEX ||// not the default user simulator
                    (selected_tester == USER_SIM_INDEX && bOIC))//the default user simulator and OIC
                    g_options[argc++] = (char*)tester_name(selected_tester);
            }
            g_options[argc++] = (char *)"-diags";
        }
        else
        {
            g_options[argc++] = g_start_diags;
            g_options[argc++] = g_test_p;
            g_options[argc++] = (char*)tester_name(selected_tester);
        }
#else
		qualify_on = false; // there is no qualified version in maintenance mode. 151889 MEM 2014-04-01

        g_options[argc++] = g_start_diags;
        g_options[argc++] = g_test_p;
        g_options[argc++] = const_cast<char*>(tester_name(selected_tester));
#endif //NO_SMC_FOR_X_SERIES
    }
    else
    {
        bool isRunningSession = (std::find(runningSessions.begin(), runningSessions.end(), std::string(tester_name(selected_tester))) != runningSessions.end());
        bool isUxiNativeSession = (std::find(runningUxiSessions.begin(), runningUxiSessions.end(), std::string(tester_name(selected_tester))) != runningUxiSessions.end());

        if (isRunningSession)
        {
            // if the session is already running, ignore all other things as they shouldn't do anything
            runDeveloper = isUxiNativeSession;
        }
        else
        {
            /*
                Now check if the information should spawn developer or optool
                if we are spawning optool, ignore anything else and leave the legacy code later on to manage that for us
                if we are spawning developer, manage the data here where the data param args will be managed later on in this function
            */
            LTXC::Uxi::TpraInfo tpraInfo;
            if (hasBldNum)
            {
                // use release name and build number to decide if we are spawning developer or optool
                const std::string buildTpraFile = LTXC::Uxi::WorkstationHost::GetTpraFile(releaseName, tpraFileData.getSelectedBuildNumber());
                tpraInfo = LTXC::Uxi::WorkstationHost::GetTpraInfo(buildTpraFile);
                if (tpraInfo.Valid)
                {
                    // should never not be valid unless something internal went incredibly wrong
                    runDeveloper = tpraInfo.IsUxiNative;
                }
            }
            else
            {
                // if we don't have a build number, then we for sure know that release is not uxi native
                runDeveloper = false;
            }

            if (runDeveloper)
            {
                if (!tpraFileData.getSelectedFile().empty())
                {
                    // If -tpra was passed in, should never be in here
                    tpraInfo = LTXC::Uxi::WorkstationHost::GetTpraInfo(tpraFileData.getSelectedFile());
                    if (tpraInfo.Valid)
                    {
                        runDeveloper = tpraInfo.IsUxiNative;
                        launchedTpraFile = tpraFileData.getSelectedFile();
                    }
                }
                else if (tpraParamArg)
                {
                    // If -tpra was passed in, should always be in here
                    tpraInfo = LTXC::Uxi::WorkstationHost::GetTpraInfo(selected_tpra_file_name);
                    if (tpraInfo.Valid)
                    {
                        runDeveloper = tpraInfo.IsUxiNative;
                        launchedTpraFile = selected_tpra_file_name;
                    }
                }
            }
        }
        g_options[argc++] = (runDeveloper ? g_developer : g_optool);
    }

    if (selected_user_mode != Maintenance && selected_tester != DEF_TESTER_INDEX)
    {
        // simulator

        if (!bOIC)
        {
            g_options[argc++] = g_sim;
        
            if ( selected_tester != USER_SIM_INDEX ||// not the default user simulator
                (selected_tester == USER_SIM_INDEX && bOIC))//the default user simulator and OIC

            g_options[argc++] = const_cast<char*>(tester_name(selected_tester));
        }
    }
    if(selected_compile_method && !runDeveloper)
    {
       PrintTimeMessage( "%s: Entering Auto Compiling Dynamic-Linked Methods\n",
                         application_name );
       char fileLocation[ PATH_MAX ] = "";
       strcpy( fileLocation, EVXA::searchLtxpath( "AutoCompileMethods" ));
       if((( fileLocation == 0 ) || ( fileLocation[0] == 0 )) && getenv( "PATH" ))
          mtp_find_file( fileLocation, "AutoCompileMethods", getenv( "PATH" ));
       char method_env[ PATH_MAX + 2048 ] = "";
       snprintf( method_env, PATH_MAX + 2048, "echo \'%s %s %s\'|/bin/csh -t -f", fileLocation,
                releaseName.c_str(),
                EVXA::getTesterType( tester_name( selected_tester )));
       system( method_env );

       PrintTimeMessage( "%s: Exiting Auto Compiling Dynamic-Linked Methods\n",
                         application_name );
       g_options[argc++] = const_cast<char*>("-compile");
    }
    
    if (!runDeveloper)
    {
        optool_args(g_options, &argc);

        if (qualify_on && !hasBldNum && (strcmp(g_options[0], g_optool) == 0))
        {
            g_options[argc++] = g_kill; // Dont ask to save changes
            // We dont need to SetTpraFileEnvironmentVariable anymore as we are running the newest optool but keeping it for now
            UTL::TPRA::SetTpraFileEnvironmentVariable(selected_test_program_name);
        }
        else if (hasBldNum && (strcmp(g_options[0], g_optool) == 0))
        {
            std::string selectedFile = tpraFileData.getSelectedFile();
            if (!selectedFile.empty())
            {
                g_options[argc++] = g_tpra;
                g_options[argc++] = strdup(selectedFile.c_str());
            }
        }
        cleanupPath(); 
    }
    else
    {
        // tpra and target arguments should be treated as mutually exclusive
        if (!launchedTpraFile.empty())
        {
            g_options[argc++] = g_tpra;
            g_options[argc++] = const_cast<char*>(launchedTpraFile.c_str());
        }
        else
        {
            // check if we have a program selected, look for test program's tpra file
            bool tpraSet = false;
            if (!selected_test_program_name.empty())
            {
                if (!UTL::TPRA::ReplaceUnaWithTpra(selected_test_program_name, true).empty())
                {
                    // If we don't have an empty string, it means there is a test program tpra file
                    // In that case, let developer manage the tpra information from here
                    tpraSet = true;
                }
            }
            if (!tpraSet)
            {
                // target name
                g_options[argc++] = const_cast<char*>("-target");
                g_options[argc++] = const_cast<char*>(releaseName.c_str());
            }
        }

        if (!selected_test_program_name.empty())
        {
            // program path
            g_options[argc++] = const_cast<char*>("-load");
            g_options[argc++] = const_cast<char*>(selected_test_program_name.c_str());

            try
            {
                // default adapterboard
                LTXC::Uxi::ProgramInstances programInstances = LTXC::Uxi::WorkstationHost::GetProgramInstances(selected_test_program_name);
                g_options[argc++] = const_cast<char*>("-adapterboard");
                g_options[argc++] = strdup(programInstances.DefaultAdapterBoard.c_str());
            }
            catch (std::exception&) { }
        }

        // no display to load directly into developer
        if (no_display)
            g_options[argc++] = const_cast<char*>("-nodisplay");
    }

    g_options[argc++] = NULL;

    std::ostringstream strm;
    for( int ii = 0; ii < (argc - 1); ii++ )
        strm << " " << g_options[ii];

    PrintTimeMessage( "%s: Launch %s"
					  "\n                        Command line =%s"
                      "\n                        Selected software release = %s"
                      "\n                        Selected user mode = %s"
                      "\n                        Selected tester name = %s"
                      "\n                        Selected head = %d"
					  "\n                        Qualified mode = %s\n",// 151889 MEM 2014-04-01
                      application_name, g_options[0], 
                      strm.str().c_str(),
                      releaseName.c_str(),
                      "engineering mode",
                      tester_name(selected_tester),
                      selected_head+1,
					  qualify_on ? "qualify on" : "qualify off" );// 151889 MEM 2014-04-01

    // Launch optool and cleanup temporary memory
    launch_optool_and_cleanup();
    
    PrintTimeMessage( "%s: Exit %s\n\n", application_name, application_name );
    
    exit(0);
}

// Launches optool using the global g_options flags,
// and performs a cleanup of temporary variables
// 158686 RM 2015-07-13
static void launch_optool_and_cleanup() 
{
    if (unit_test)
    {
        // Print args for optool
        for (unsigned idx = 0; idx < 100 && g_options[idx] != NULL; ++idx)
            std::cout << "ARG:"<< g_options[idx] << std::endl;
        //print env
        char **s = environ;
        for (; *s; s++) 
        {
            std::cout << "ENV:" << *s << std::endl;
        }

    }
    else if (EVXA::startTool(g_options) != EVXA::OK)
    {
        char* failed_tool = NULL;
        if (selected_user_mode == Maintenance)
            failed_tool = g_start_diags;
        else
            failed_tool = g_optool;

        fprintf(stderr, "Error: launcher failed to start %s: %s.\n", failed_tool, EVXA::getStatusBuffer());
    }

    if( selected_optool_args ) delete[] selected_optool_args; // JT 09-23-98

    release_locally_allocated_memory();

    if (no_display)
        exit(0);
    XtAppSetExitFlag(app_context);
}

static void optool_args(char **options, int* argc)
{
    char *p;
    if (optool_options_w)
        p = XmTextFieldGetString(optool_options_w);
    else
        p = XtNewString(selected_optool_args);

    if (!p || !*p)
    {
        if (p)  XtFree(p);
        return;
    }
	
    char args[MAX_LINE_SIZE];
    STS sts;
    str_expand_from_env(p, args, sts);
    if (!sts.ok())
        return;

    tkn_set_line(args);
    COUNT tkn_typ = tkn_get();

    while (tkn_typ != TKN_EOL)
    {
        options[(*argc)++] = XtNewString(tkn_cur_tok.str);
        tkn_typ = tkn_get();
    }
    XtFree(p);
}

// check all unknow arguments before propagate to envif to see if it really is
// an optool or an envif command line argument
// args -- command line argument list of optool
// args_index -- index for argument list of optool
// max_args   -- total number of arguments of optool
// envif_args -- arguments to propagate to envif
// envif_args_index -- index of envif arguments
// return 0 if unknow by optool and envif
// return 1 if it is optool or envif command
// return 2 if the argument of command is not good
// return 3 if the command is expected an argument
// return 4 if special case dependency - // 151889 MEM 2014-02-17
static int verify_commandline_for_optool( char* args[], int* args_index,
                                          int max_args, HString* optool_args )
{
   if( strcmp( args[*args_index], "-unit_test" ) == 0 )
   {
       return 1;
   }
   else if( strcmp( args[*args_index], "-debug" ) == 0 )
   {
      if((( *args_index + 1 ) < max_args ) &&
         ( args[*args_index+1][0] != '-' ) && ( args[*args_index+1][0] != '@' ))
      {
         if( !optool_args->empty() ) *optool_args += " ";
         *optool_args += "-debug_c ";
         *args_index += 1;
         *optool_args += args[*args_index];
         PrintTimeMessages( args[*args_index] );
         return 1;
      }
      else
      {
         if( !optool_args->empty() ) *optool_args += " ";
         *optool_args += "-debug";
         PrintTimeMessages( NULL );
      }
      return 1;
   }
   else if( strcmp( args[*args_index], "-xterm" ) == 0 )
   {
       if( !optool_args->empty() ) *optool_args += " ";
       *optool_args += "-xterm";
       return 1;
   }
   else if( strcmp( args[*args_index], "-load" ) == 0 )
   {
      if((( *args_index + 1 ) < max_args ) &&
         ( args[*args_index+1][0] != '-' ) && ( args[*args_index+1][0] != '@' ))
      {
         if( !optool_args->empty() ) *optool_args += " ";
         *optool_args += "-load ";
         *args_index += 1;
         *optool_args += args[*args_index];
         return 1;
      }
      return 3;
   }
   else if ( strcmp( args[*args_index], "-nopattern" ) == 0 )
   {
      if ((!args[*args_index+1]) || 
          (args[*args_index+1][0] == '-' || args[*args_index+1][0] == '@'))
      {
         if (!optool_args->empty() ) *optool_args += " ";
         *optool_args += "-nopattern";
         return 1;
      }
      //this one does not accept argument
      return 2;
   }
   else if( strcmp( args[*args_index], "-timeout" ) == 0 )
   {
      if((( *args_index + 1 ) < max_args ) &&
         ( args[*args_index+1][0] != '-' ) && ( args[*args_index+1][0] != '@' ))
      {
         if( !optool_args->empty() ) *optool_args += " ";
         *optool_args += "-timeout ";
         *args_index += 1;
         *optool_args += args[*args_index];
         return 1;
      }
      return 3;
   }
   else if( strcmp( args[*args_index], "-new" ) == 0 )
   {  
	  // forward -new program_name to optool 
      if( !optool_args->empty() ) *optool_args += " ";
       *optool_args += "-new";
      if((( *args_index + 1 ) < max_args ) &&
         ( args[*args_index+1][0] != '-' ) && ( args[*args_index+1][0] != '@' ))
      {
	*args_index += 1;
	*optool_args += " ";
	*optool_args += args[*args_index];

      }	 
	  return 1;   
   }
   else if(( strcmp( args[*args_index], "-run" ) == 0 ) ||
           ( strcmp( args[*args_index], "@run" ) == 0 ))
   {
      if( !optool_args->empty() ) *optool_args += " ";
      *optool_args += "-run";
      return 1;
   }
   else if(( strcmp( args[*args_index], "-release" ) == 0 ) ||
           ( strcmp( args[*args_index], "@release" ) == 0 ))
   {
      if( !optool_args->empty() ) *optool_args += " ";
      *optool_args += "-release";
      return 1;
   }
   else if(( strcmp( args[*args_index], "-unload" ) == 0 ) ||
           ( strcmp( args[*args_index], "-exit" ) == 0 ))
   {
      if( !optool_args->empty() ) *optool_args += " ";
      *optool_args += args[*args_index];
      return 1;
   }
   else if(( strcmp( args[*args_index], "-datalog" ) == 0 ) ||
           ( strcmp( args[*args_index], "@datalog" ) == 0 ))
   {
      if((( *args_index + 1 ) < max_args ) &&
         ( args[*args_index+1][0] != '-' ) && ( args[*args_index+1][0] != '@' ))
      {
         *args_index += 1;
         if(( strcmp( args[*args_index], "off" ) == 0 ) ||
            ( strcmp( args[*args_index], "on" ) == 0 ) ||
            ( strcmp( args[*args_index], "fail" ) == 0 ) )
         {
            if( !optool_args->empty() ) *optool_args += " ";
            *optool_args += "-datalog ";
            *optool_args += args[*args_index];
            return 1;
         }
         return 2;
      }
      return 3;
   }
   else if(( strcmp( args[*args_index], "-tpaflag" ) == 0 ) ||
           ( strcmp( args[*args_index], "@tpaflag" ) == 0 ))
   {
      if((( *args_index + 1 ) < max_args ) &&
         ( args[*args_index+1][0] != '-' ) && ( args[*args_index+1][0] != '@' ))
      {
         *args_index += 1;
         if(( strcmp( args[*args_index], "load" ) == 0 ) ||
            ( strcmp( args[*args_index], "demand" ) == 0 ))
         {
            if( !optool_args->empty() ) *optool_args += " ";
            *optool_args += "-tpaflag ";
            *optool_args += args[*args_index];
            return 1;
         }
         return 2;
      }
      return 3;
   }
   else if(( strcmp( args[*args_index], "-storedstate" ) == 0 ) ||
           ( strcmp( args[*args_index], "@storedstate" ) == 0 ))
   {
      if((( *args_index + 1 ) < max_args ) &&
         ( args[*args_index+1][0] != '-' ) && ( args[*args_index+1][0] != '@' ))
      {
         *args_index += 1;
         if(( strcmp( args[*args_index], "off" ) == 0 ) ||
            ( strcmp( args[*args_index], "on" ) == 0 ))
         {
            if( !optool_args->empty() ) *optool_args += " ";
            *optool_args += "-storedstate ";
            *optool_args += args[*args_index];
            return 1;
         }
         return 2;
      }
      return 3;
   }
   else if(( strcmp( args[*args_index], "-paramcheck" ) == 0 ) ||
           ( strcmp( args[*args_index], "@paramcheck" ) == 0 ))
   {
      if((( *args_index + 1 ) < max_args ) &&
         ( args[*args_index+1][0] != '-' ) && ( args[*args_index+1][0] != '@' ))
      {
         *args_index += 1;
         if(( strcmp( args[*args_index], "off" ) == 0 ) ||
            ( strcmp( args[*args_index], "on" ) == 0 ))
         {
            if( !optool_args->empty() ) *optool_args += " ";
            *optool_args += "-paramcheck ";
            *optool_args += args[*args_index];
            return 1;
         }
         return 2;
      }
      return 3;
   }
   else if( strcmp( args[*args_index], "-AutoProfiler" ) == 0 )
   {
      if( !optool_args->empty() ) *optool_args += " ";
      *optool_args += args[*args_index];
      if((( *args_index + 1 ) < max_args ) &&
         ( args[*args_index+1][0] != '-' ) && ( args[*args_index+1][0] != '@' ))
      {
         *args_index += 1;
         *optool_args += " ";
         *optool_args += args[*args_index];
      }
      return 1;
   }
   else if(( strcmp( args[*args_index], "-axis" ) == 0 ) ||
           ( strcmp( args[*args_index], "-bin" ) == 0 ) ||
           ( strcmp( args[*args_index], "-capture" ) == 0 ) ||
           ( strcmp( args[*args_index], "-comfiguration" ) == 0 ) ||
           ( strcmp( args[*args_index], "-package" ) == 0 ) ||
           ( strcmp( args[*args_index], "-c++test" ) == 0 ) ||
           ( strcmp( args[*args_index], "-test" ) == 0 ) ||
           ( strcmp( args[*args_index], "-expression" ) == 0 ) ||
           ( strcmp( args[*args_index], "-flow" ) == 0 ) ||
           ( strcmp( args[*args_index], "-hardware" ) == 0 ) ||
           ( strcmp( args[*args_index], "-levels" ) == 0 ) ||
           ( strcmp( args[*args_index], "-log" ) == 0 ) ||
           ( strcmp( args[*args_index], "-method" ) == 0 ) ||
           ( strcmp( args[*args_index], "-microflow" ) == 0 ) ||
           ( strcmp( args[*args_index], "-objectmanager" ) == 0 ) ||
           ( strcmp( args[*args_index], "-pattern" ) == 0 ) ||
           ( strcmp( args[*args_index], "-patternsequence" ) == 0 ) ||
           ( strcmp( args[*args_index], "-photo" ) == 0 ) ||
           ( strcmp( args[*args_index], "-plotdata" ) == 0 ) ||
           ( strcmp( args[*args_index], "-plotview" ) == 0 ) ||
           ( strcmp( args[*args_index], "-spec" ) == 0 ) ||
           ( strcmp( args[*args_index], "-trigger" ) == 0 ) ||
           ( strcmp( args[*args_index], "-wafermap" ) == 0 ) ||
           ( strcmp( args[*args_index], "-waveform" ) == 0 ) ||
           ( strcmp( args[*args_index], "-waveformcell" ) == 0 ) ||
           ( strcmp( args[*args_index], "-diags" ) == 0 ) ||
           ( strcmp( args[*args_index], "@axis" ) == 0 ) ||
           ( strcmp( args[*args_index], "@bin" ) == 0 ) ||
           ( strcmp( args[*args_index], "@capture" ) == 0 ) ||
           ( strcmp( args[*args_index], "@comfiguration" ) == 0 ) ||
           ( strcmp( args[*args_index], "@package" ) == 0 ) ||
           ( strcmp( args[*args_index], "@c++test" ) == 0 ) ||
           ( strcmp( args[*args_index], "@test" ) == 0 ) ||
           ( strcmp( args[*args_index], "@expression" ) == 0 ) ||
           ( strcmp( args[*args_index], "@flow" ) == 0 ) ||
           ( strcmp( args[*args_index], "@hardware" ) == 0 ) ||
           ( strcmp( args[*args_index], "@levels" ) == 0 ) ||
           ( strcmp( args[*args_index], "@log" ) == 0 ) ||
           ( strcmp( args[*args_index], "@method" ) == 0 ) ||
           ( strcmp( args[*args_index], "@microflow" ) == 0 ) ||
           ( strcmp( args[*args_index], "@objectmanager" ) == 0 ) ||
           ( strcmp( args[*args_index], "@pattern" ) == 0 ) ||
           ( strcmp( args[*args_index], "@patternsequence" ) == 0 ) ||
           ( strcmp( args[*args_index], "@photo" ) == 0 ) ||
           ( strcmp( args[*args_index], "@plotdata" ) == 0 ) ||
           ( strcmp( args[*args_index], "@plotview" ) == 0 ) ||
           ( strcmp( args[*args_index], "@spec" ) == 0 ) ||
           ( strcmp( args[*args_index], "@trigger" ) == 0 ) ||
           ( strcmp( args[*args_index], "@wafermap" ) == 0 ) ||
           ( strcmp( args[*args_index], "@waveform" ) == 0 ) ||
           ( strcmp( args[*args_index], "@waveformcell" ) == 0 ) ||
           ( strcmp( args[*args_index], "@diags" ) == 0 ))
   {
      if( !optool_args->empty() ) *optool_args += " ";
      char* temp = strdup( args[*args_index] );
      temp[0] = '-';
      *optool_args += temp;
      free(temp);
      return 1;
   }
   // argument for led
   else if(( strcmp( args[*args_index], "-o" ) == 0 ) ||
           ( strcmp( args[*args_index], "-no" ) == 0 ) ||
           ( strcmp( args[*args_index], "-sp" ) == 0 ) ||
           ( strcmp( args[*args_index], "-nsp" ) == 0 ) ||
           ( strcmp( args[*args_index], "-dm" ) == 0 ) ||
           ( strcmp( args[*args_index], "-ndm" ) == 0 ) ||
           ( strcmp( args[*args_index], "-invisible" ) == 0 ) ||
           ( strcmp( args[*args_index], "-fd" ) == 0 ) ||
           ( strcmp( args[*args_index], "-nfd" ) == 0 ) ||
           ( strcmp( args[*args_index], "-b" ) == 0 ) ||
           ( strcmp( args[*args_index], "-nb" ) == 0 ) ||
           ( strcmp( args[*args_index], "-chku" ) == 0 ) ||
           ( strcmp( args[*args_index], "-nchku" ) == 0 ) ||
           ( strcmp( args[*args_index], "-chkx" ) == 0 ) ||
           ( strcmp( args[*args_index], "-nchkx" ) == 0 ) ||
           ( strcmp( args[*args_index], "-fu" ) == 0 ) ||
           ( strcmp( args[*args_index], "-nfu" ) == 0 ) ||
           ( strcmp( args[*args_index], "-np" ) == 0 ) ||
           ( strcmp( args[*args_index], "-batch" ) == 0 ) ||
           ( strcmp( args[*args_index], "-nbatch" ) == 0 ) ||
           ( strcmp( args[*args_index], "-mm" ) == 0 ) ||
           ( strcmp( args[*args_index], "-cmd" ) == 0 ) ||
           ( strcmp( args[*args_index], "-dr" ) == 0 ) ||
           ( strcmp( args[*args_index], "-ndr" ) == 0 ) ||
           ( strcmp( args[*args_index], "-de" ) == 0 ) ||
           ( strcmp( args[*args_index], "-nde" ) == 0 ) ||
           ( strcmp( args[*args_index], "-di" ) == 0 ) ||
           ( strcmp( args[*args_index], "-ndi" ) == 0 ) ||
           ( strcmp( args[*args_index], "-dp" ) == 0 ) ||
           ( strcmp( args[*args_index], "-ndp" ) == 0 ) ||
           ( strcmp( args[*args_index], "-dcd" ) == 0 ) ||
           ( strcmp( args[*args_index], "-ndcd" ) == 0 ) ||
           ( strcmp( args[*args_index], "-fsp" ) == 0 ) ||
           ( strcmp( args[*args_index], "-dsp" ) == 0 ) ||
           ( strcmp( args[*args_index], "-da" ) == 0 ) ||
           ( strcmp( args[*args_index], "-nda" ) == 0 ) ||
           ( strcmp( args[*args_index], "-dmr" ) == 0 ) ||
           ( strcmp( args[*args_index], "-ndmr" ) == 0 ) ||
           ( strcmp( args[*args_index], "-dmw" ) == 0 ) ||
           ( strcmp( args[*args_index], "-ndmw" ) == 0 ) ||
           ( strcmp( args[*args_index], "-tm" ) == 0 ) ||
           ( strcmp( args[*args_index], "-ntm" ) == 0 ) ||
           ( strcmp( args[*args_index], "-dsq" ) == 0 ) ||
           ( strcmp( args[*args_index], "-dpn" ) == 0 ) ||
           ( strcmp( args[*args_index], "-ndpn" ) == 0 ) ||
           ( strcmp( args[*args_index], "-ddseg" ) == 0 ) ||
           ( strcmp( args[*args_index], "-nddseg" ) == 0 ) ||
           ( strcmp( args[*args_index], "-?" ) == 0 ) ||
           ( strcmp( args[*args_index], "-atl" ) == 0 ) ||
           ( strcmp( args[*args_index], "-atln" ) == 0 ) ||
           ( strcmp( args[*args_index], "-nobj" ) == 0 ) ||
           ( strcmp( args[*args_index], "-nsave" ) == 0 ) ||
           ( strcmp( args[*args_index], "-save" ) == 0 ) ||
           ( strcmp( args[*args_index], "-dwdgt" ) == 0 ) ||
           ( strcmp( args[*args_index], "-ndwdgt" ) == 0 ) ||
           ( strcmp( args[*args_index], "-nwiz" ) == 0 ) ||
           ( strcmp( args[*args_index], "-dtime" ) == 0 ))
   {
      if( !optool_args->empty() ) *optool_args += " ";
      *optool_args += args[*args_index];
      return 1;
   }
   else if(( strcmp( args[*args_index], "-wd" ) == 0 ) ||
           ( strcmp( args[*args_index], "-sm" ) == 0 ) ||
           ( strcmp( args[*args_index], "-ato" ) == 0 ) ||
           ( strcmp( args[*args_index], "-r" ) == 0 ) ||
           ( strcmp( args[*args_index], "-I" ) == 0 ))
   {
      if((( *args_index + 1 ) < max_args ) &&
         ( args[*args_index+1][0] != '-' ) && ( args[*args_index+1][0] != '@' ))
      {
         *args_index += 1;
         if( !optool_args->empty() ) *optool_args += " ";
         *optool_args += args[*args_index-1];
         *optool_args += " ";
         *optool_args += args[*args_index];
         return 1;
      }
      return 3;
   }
   return 0;
}

//-h- static void econcile_command_line()  151889 MEM 2014-04-01
//
// Reconciles the command line arguments
// Until TPRA, there were not the definitive clashes between arguments. 
// There is also slight differences between the -nodisply version and 
// the GUI version because the user can correct their settings with the 
// GUI.
static void reconcile_command_line()
{
  // if -nodisplay and qualify_on, then we need to reconcile all of the selections for no_display
  // otherwise, we continue with the old processing
  
  bool qualify_allowed = true;

  // 1. is qualify allowed?  
  // - not in maintenance mode
  // - not if file is empty 
  // - if the loaded file is an eva.
  if (selected_user_mode == Maintenance || 
	  selected_test_program_name.empty() ||
	  (!selected_test_program_name.empty() && 
	   selected_test_program_name.find(".eva", selected_test_program_name.length()-4) != string::npos))
  {
	qualify_allowed = false;
	
	if (qualified_toggle_w)
	{
	  XmToggleButtonSetState(qualified_toggle_w, False, False);
	  XtSetSensitive(qualified_toggle_w, False);
	}
	qualify_on = false; // doesn't matter what it was. It's not qualfy mode now.
	
	if (selected_user_mode == Maintenance)
	{
	  return; // no fooling around when it's maintenance mode.
	}
  }

  // don't read .tpra if -tpra option is set
  if (qualify_allowed && selected_tpra_file_name.empty())
  {
	// still not check if qualify is allowed. It's just we have more rules
	// -qual wins out in the selection of the release IF AND ONLY IF,

	// 1. the provide file is qualified?
        UTL::TPRA::TpraDetails info(selected_test_program_name);
        std::string encErr;      
        if (info.Valid())
        {
    	    selected_qualified_release      = info.GetVersion();
            selected_qualified_build_number = info.GetBuildNumber();
            tpraFileData.addFileBuildNumber(UTL::TPRA::ReplaceUnaWithTpra(selected_test_program_name), info.GetBuildNumber());
        }
        else
        {
            selected_qualified_release.clear();
            selected_qualified_build_number.clear();
        }
	qualify_allowed = !selected_qualified_release.empty();
	string validation_string = info.GetErrorString();
        if (launch_button)
            XtSetSensitive(launch_button, True);

	if (qualify_allowed || !validation_string.empty()) // so far, so good. Is if valid?
	{
	  // 2. is qualified file valid?  If not && no_display, then this is a fatal error if user selected -qual
	  string validation_string = encErr;
          qualify_allowed = encErr.empty();
          if (qualify_allowed)
          {
	      qualify_allowed = info.Valid();
          }
	  if (!qualify_allowed)
	  {
		 if (no_display) // bails after displaying error
		 {
		   validation_string += "\nCannot load this test program. Press the Enter key to exit. ";
		   const char *ok = "Ok";
		   const char *answer = errMgr->question(ERR_ERROR, ok, NULL, NULL, ok,
			   (char *) validation_string.c_str());
		  exit(2);
		}
        
        
            if ((launch_button && qualified_toggle_w) && (XtIsRealized(qualified_toggle_w) || !info.GetBuildNumber().empty()))
            {
                    selected_tpra_file_name = UTL::TPRA::GetDefaultTPRAFile(sw_release_names[selected_sw_release], "");
                    update_tpra_files(true);
                validation_string += "\nTest program TPRA file will not be used.  Press the Enter key to continue. ";
                const char *ok = "Ok";
                const char *answer = errMgr->question(ERR_WARNING, ok, NULL, NULL, ok,
               (char *) validation_string.c_str());
            }
          }
        }
        // 153924 10-13-2014 MEM If the user is a production user, then they will have to
        // use the qualified release if their test program is qualified regardless if they
        // turn qualify_on (they shouldn't be allowed to do this any more)
        else if (qualify_allowed && (!selected_qualified_build_number.empty() || qualify_on))
        {
            applyQualifiedTarget(selected_qualified_release);
        }
    }

  qualify_on = qualify_allowed && qualify_on;
  if (qualified_toggle_w)
  {
        bool enable = !hasBuildNumber(selected_qualified_release);
	// 153924 10-13-2014 MEM - ok to be sensitive to turning on/off if they aren't doing production mode. 
	XtSetSensitive(qualified_toggle_w, enable && qualify_allowed);
	XmToggleButtonSetState(qualified_toggle_w, enable && (qualify_on || (qualify_allowed && auto_qualify_set)), False);
	qualify_on = XmToggleButtonGetState(qualified_toggle_w);
  }
}

static bool hasUnitTestOption(int argc, char* argv[])
{
    for (int idx = 1; idx < argc; ++idx)
    {
        if (strcmp(argv[idx], "-unit_test") == 0 || strcmp(argv[idx], "-e2e_test") == 0)
            return true;
    }
    return false;
}

//-h- static void parse_command_line(int argc, char* argv[])
//
//       argc   - number of command_line arguments
//       argv[] - list of command line arguments
// Parses the command line arguments
static void parse_command_line(int argc, char* argv[])
{
   Boolean ok = true;

   // because we MIGHT be reentering from Optool calling us, we need to clear
   // the enviornment variable. 151889 MEM 2014-02-17
   UTL::TPRA::SetTpraFileEnvironmentVariable();
   if (is_maintenance_mode(argc, argv) == 1)
       selected_user_mode = Maintenance;

   HString optool_arguments = "";  // JT 09-23-98

   for( int ii = 1; ii < argc; ii++)
   {
      int n = strlen(argv[ii]);
      if(( n == 1 ) && ( *argv[ii] == '-' )) continue; // ignore '-'

      if( ok && strncmp( argv[ii], "-unit_test", n ) == 0 )
      {
          unit_test = true;
          continue;
      }
      if( ok && strncmp( argv[ii], "-e2e_test", n ) == 0 )
          continue;

      if( ok && strncmp( argv[ii], "-production", n ) == 0 ) // prod
		continue; // or error?
	  else if( strncmp( argv[ii], "-maintenance", n ) == 0 ) // maintenance
		continue;
      else if((strcmp(argv[ii], "-t") == 0) || strcmp(argv[ii], "-target") == 0) // New "-target" param that should not be visible to the user
      {
         if((( ii+1 ) < argc ) &&
            ( *argv[ii+1] != '-' ) && ( *argv[ii+1] != '@' ))
             selected_target_name =  argv[++ii];
         else
            fprintf( stderr, "Error! Command : %s expects target name  "
                     "IGNORE!!!\n", argv[ii] );
      }
      else if (strcmp(argv[ii], "-tpra") == 0)
      {
         int next = ii + 1;
         if (next < argc && *argv[next] != '-' && *argv[next] != '@')
         {
            selected_tpra_file_name = argv[++ii];
            tpraParamArg = true;
         }
         else
            fprintf(stderr, "Error! Command : %s expects tpra file name  "
                    "IGNORE!!!\n", argv[ii]);
      }
      else if( strncmp( argv[ii], "-qual", n ) == 0||
              ( strcmp( argv[ii], "-q" ) == 0 ) ) // qualify_on // 151889 MEM 2014-02-17
	  {
		  qualify_on = True;
		  auto_qualify_set = True; 		
	  }
      else if( strncmp( argv[ii], "-nodisplay", n ) == 0 ) // nodisplay
         no_display = True;
      else if(( strcmp( argv[ii], "-D" ) == 0 ) ||
              ( strcmp( argv[ii], "-d" ) == 0 ) ||
              ( strcmp( argv[ii], "-display" ) == 0 ))
      {
         if((( ii+1 ) < argc ) &&
            ( *argv[ii+1] != '-' ) && ( *argv[ii+1] != '@' ))
         {
            static char envDisplay[30]; // JT 10-02-98
            sprintf( envDisplay, "DISPLAY=%s", argv[++ii] );
            if(putenv(envDisplay) != 0)
            {
               fprintf( stderr, "launcher putenv : error %s\n", envDisplay);
            }
         }
         else
            fprintf( stderr, "Error! Command : %s expects displayname  "
                     "IGNORE!!!\n", argv[ii] );
      }
      else if( strncmp( argv[ii], "-args", n ) == 0 ) // args
      {
         if(( ii+1 ) < argc )
         {  // JT 09-23-98
            if( !optool_arguments.empty() ) optool_arguments += " ";
            optool_arguments += argv[++ii];
         }
      }
      /* no longer support multi heads
      else if( strncmp( argv[ii], "-head", n ) == 0 )
      {  // -head <number> (default is 1)
         if(( ii+1 ) < argc )
         {
            int head, nn;
            if(( sscanf( argv[ii+1], "%d%n", &head, &nn ) == 1 ) &&
               ( (int)strlen( argv[ii+1] ) == nn ) && ( head > 0 ) &&
               ( head < 3 ))
            {
               ++ii;
               selected_head = head-1;
            }
         }
      }
      */
      else if( ok && strncmp( argv[ii], "-simulator", n ) == 0 ) // -sim
      {  // default is tester when on a tester else username_sim
         // -simulator [<simulator_name>] default is <username_sim>
         // valid names are: username or any tester or simulator found in
         // $LTX/testers.
         int bump = 0;
         char* name;

         if((( ii+1 ) < argc ) &&
            ( *argv[ii+1] != '-' ) && ( *argv[ii+1] != '@' ))
         {
            bump = 1;
            name = argv[ii+1];
         }
         else
         {
            bump = 0;
            name = username;
         }

         int t_code = tester_index(name);
         if (t_code >= 0)
         {
            selected_tester = t_code;
            ii += bump;
         }
      }
      else if( ok && strncmp( argv[ii], "-fast", n ) == 0 )  // JT 09-23-98
         fast = True;
      else if( ok && strncmp( argv[ii], "-compile", n ) == 0 ) // RT 981124
         selected_compile_method = 1;
      //      else if( ok )  // JT 09-23-98 - other args that can pass to optool
      else if( ok && strncmp( argv[ii], "-T", n ) == 0 ) 
      {
	  char temp_tester_type[25]; 
	  sprintf( temp_tester_type, "TESTER=%s", argv[++ii] );
	  if(putenv(temp_tester_type) !=0)
	      fprintf( stderr, "launcher putenv tester_type : error %s\n",temp_tester_type );
	  else
	     tester_type_selected = True;
      }
      else if ( (selected_user_mode != Maintenance) && (( ok ) || ( strcmp( argv[ii], "-load" ) == 0 ) || (strcmp (argv[ii], "-run") == 0)))
      {
		int good = verify_commandline_for_optool( argv, &ii, argc,
                                                   &optool_arguments );
         if( good == 0 )
            fprintf( stderr, "Error! Unknown command : %s  IGNORE!!!\n",
                     argv[ii] );
         else if( good == 2 )
            fprintf( stderr, "Error! Unknown argument(%s) to the command : %s  "
                     "IGNORE!!!\n", argv[ii], argv[ii-1] );
         else if( good == 3 )
            fprintf( stderr, "Error! Command expects an argument : %s  "
                     "IGNORE!!!\n", argv[ii] );
		 else if (good == 1)
		 {
		   // 151889 MEM 2014-02-17
		   // verify_commandline_for_optool will increment ii if it finds -load
		   if((( ii ) < argc ) && ( strcmp( argv[ii-1], "-load" ) == 0) &&
			  ( *argv[ii] != '-' ) && ( *argv[ii] != '@' ))
		   {
			 //selected_test_program_name = new char[strlen(argv[ii]) + 1];
			 //strcpy( selected_test_program_name, argv[ii] );
			 selected_test_program_name = argv[ii];
		   }
		 }
      }
      else if ( selected_user_mode == Maintenance )
      {
          // pass all args (correct and incorrect) to start_diags
          if( !optool_arguments.empty() ) optool_arguments += " ";
          optool_arguments += argv[ii];
      }
   }

   selected_optool_args = new char[ strlen( optool_arguments.data() ) + 1 ];
   strcpy( selected_optool_args, optool_arguments.data() );

   validateTpraFileOption(); // check -tpra option

   PrintTimeMessage( "%s: Done parsing command line argument\n",
                     application_name );
}

//-h- static void print_help(const char* prog_path)
//
//       prog_path - command line argv[0]
// Called for -help argument. Prints help text to stderr. Needs to be done.
static void print_help(const char* prog_path)
{
   const char* p = strrchr(prog_path, '/');
   if (!p)
      p = prog_path;
   else
      ++p;

   fprintf( stderr, "Usage : launcher [-sim "
            "sim_name] [-nodisplay]\n        [-t target_name] [-fast] [-debug "
            "file_name] [-new program_name][ -T tester_type]\n        [-load program_name] "
            "[-nopattern] [-run] [-unload] [-exit] [-datalog opt]\n        [-display "
            "display_name] [-compile] [-AutoProfiler filename] [-timeout seconds]\n"
			"        -qual \n" );
   //fprintf( stderr, "  -prod      -- start in production mode\n" );
   //fprintf( stderr, "  -head      -- number of heads, default is 1\n" );
   fprintf( stderr, "  -sim       -- simulation mode, default is tester when"
            " on a tester.  If\n                sim_name is given, set it to"
            " <username>_sim_name_sim, \n"
            "                otherwise it is set to <username>_sim.\n"
            "                For example, if the simulator name is jsmith_aaaaa_ac_sim,\n"
            "                sim_name will be aaaaa_ac.\n");
   fprintf( stderr, "  -nodisplay -- start launcher without displaying "
            "the launcher window\n" );
   fprintf( stderr, "  -t         -- run target_name build\n" );
   fprintf( stderr, "  -fast      -- open launcher without getting a list of"
            " software release, use\n                the one that is set in "
            "the environment\n" );
   fprintf( stderr, "  -debug     -- start optool in debug mode, if "
            "file_name is given, print debug\n                messages to "
            "file_name, if not, print them to standard output\n" );
   fprintf( stderr, "  -new       -- load new test program, if program_name is "
            "given, name the\n                program program_name\n" );
   fprintf( stderr, "  -T         -- specify tester type, eg. DNT, VX500, VX4\n");
   fprintf( stderr, "  -load      -- load test program\n" );
   fprintf( stderr, "  -nopattern -- skip loading pattern\n" );
   fprintf( stderr, "  -run       -- run test program after load\n" );
   fprintf( stderr, "  -unload    -- unload test program after one run\n" );
   fprintf( stderr, "  -exit      -- unload and exit after one run\n" );
   fprintf( stderr, "  -datalog   -- set EVX_Dlog when opt is on, off, "
            "or fail\n" );
   fprintf( stderr, "  -display   -- set X.11 display variable\n" );
   fprintf( stderr, "  -compile   -- auto-compile all the Dynamic-Linked "
            "Library Files.\n" );
   fprintf( stderr, "  -AutoProfiler -- to enable the autoprofiler in envif, "
            "EV_ObjectManager, and\n" );
   fprintf( stderr, "                   Ev_exec.  The result will be written "
            "into a file if given.\n" );
   fprintf( stderr, "                   Also, it will be transferred into a "
            "waveform datalog if able.\n" );
   fprintf( stderr, "                   The file will be appended with the "
            "process name.\n" );
   fprintf( stderr, "  -timeout      -- set timeout in optool, default is 20 seconds\n" );
   fprintf( stderr, "  -qual         -- turns on qualification mode and checks -load test program\n"
			"                   for valid qualification. OS is switched to the qualified \n"
			"                   release if valid.\n");
   fprintf( stderr, "  -tpra         -- specify TPRA file to use\n");
   exit(0);
}


//-h- static void releaseList()
//
// Stores an alphabetically sorted list of software releases and the
// number of releases. Sets the selected software release to the index
// that matches the default software release.
static void releaseList()
{
   PrintTimeMessage( "%s: Creating a list of software releases\n",
                     application_name );

    const char releases_subdir[] = "/releases/";
    char* p;

    // The LTX root is the parent of the release directory
    strcpy(ValueLTXEnvVar, DefaultSWReleasePath);
    p = strrchr(ValueLTXEnvVar, '/');
    if (p)
        *p = '\0';
    sprintf(ltx_root_var, "LTX=%s", ValueLTXEnvVar);
    putenv(ltx_root_var);

    int len = readlink(DefaultSWReleasePath, release_dir, MAXPATHLEN);
    if (len <= 0)
        strcpy(release_dir, DefaultSWReleasePath);
    else
        release_dir[len] = '\0';

    p = strstr(release_dir, releases_subdir);
    if (p)
        *(p+strlen(releases_subdir)-1) = '\0';
    else
    	fast = true; // no /opt/ltx/ltx_os link

	// qualify_on must go through the caching of the release names the first time. 
    if (fast || releaselock || !selected_target_name.empty() || (qualify_on && !selected_qualified_release.empty() && cached_sw_release_names != NULL))  //SPR159963 When the user provides the -t option, the list of available testers will no longer be cached. The pop down menu will show only the single build
    {
       sw_release_names = new char* [2];
	   if ((qualify_on || !selected_qualified_build_number.empty()) && !selected_qualified_release.empty())
	   {
          sw_release_names[0] = new char[selected_qualified_release.size() + 1];
          strcpy(sw_release_names[0], selected_qualified_release.c_str());
	   }
       else if (!selected_target_name.empty()) // has -t target_name
       {
          sw_release_names[0] = new char[selected_target_name.size() + 1];
          strcpy(sw_release_names[0], selected_target_name.c_str());
       }
       else
       {
          sw_release_names[0] = new char[strlen( DefaultSWReleaseName) + 1];
          strcpy (sw_release_names[0], DefaultSWReleaseName);
       }

	   //SPR159963 If release specified is not available, then an error will be shown. 
       DIR *dirp;
       struct dirent *dp {NULL}, entry_;
       sw_release_names[1] = NULL;

       if ((dirp = opendir(release_dir)) != NULL)
       {
           errno = 0;
           for (dp = readdir(dirp); dp != NULL; dp = readdir(dirp))
           {
               if (errno != 0)
                   break;
               if (strcmp(dp->d_name, sw_release_names[0]) == 0)
                   break;
           }

           if (dp == NULL) {
               if (errcount) {
                   fprintf( stderr, "Error! Command : Unison release %s cannot be found. Please enter a different release and try again.\n", sw_release_names[0]);
                   errcount = false;
               }
               if (sw_release_names)
               {
                   for (int ii = 0; ii < 2; ii++)
                   {
                       if (sw_release_names[ii])
                       {
                           delete [] sw_release_names[ii];
                           sw_release_names[ii] = NULL;
                       }
                   }
                   delete [] sw_release_names;
               }
               sw_release_names = NULL;
           }
           closedir(dirp);
       }

       num_sw_releases = 2;
       selected_sw_release = 0;
	   if(!errcount) {
		   if (qualified_toggle_w)
		   {
			   XtSetSensitive(qualified_toggle_w, False);
			   XmToggleButtonSetState(qualified_toggle_w, False, False);
		   }
	   }

       if(dp != NULL) {
           if(qualify_on && !selected_qualified_release.empty() && !selected_target_name.empty() && warningcount) {
              fprintf( stderr, "Warning! Using Unison release from Test Program Release Association (TPRA) file. Ignoring -t option.\n");
              warningcount = false;
           }
            return;
       }
    }

	if (cached_sw_release_names == 0)
	{
	  num_sw_releases = launcher_scan_dir(release_dir,
								 &sw_release_names,
								 select_as_release_name,
								 ascii_qsort);

	  num_cached_releases = num_sw_releases;
	  cached_sw_release_names = new char *[num_cached_releases];
	  for (int ii = 0; ii < num_sw_releases; ii++)
	  {
		cached_sw_release_names[ii] = NULL;
		if (sw_release_names[ii])
		{
		  int release_name_len = strlen(sw_release_names[ii]);
		  cached_sw_release_names[ii] = new char[release_name_len+1];
		  strcpy(cached_sw_release_names[ii], sw_release_names[ii]);
		}
	  }
	}
	else if (num_cached_releases)
	{
	  if (sw_release_names)
	  {
		for (int ii = 0; ii < num_sw_releases; ii++)
		{
		  if (sw_release_names[ii])
		  {
			delete [] sw_release_names[ii];
			sw_release_names[ii] = NULL;		  
		  }
		}
		delete [] sw_release_names;
	  }
	  sw_release_names = NULL;

	  char** local_list = new char *[num_cached_releases];
	  for (int ii = 0; ii < num_cached_releases; ii++)
	  {
		if (cached_sw_release_names[ii])
		{
		  int release_name_len = strlen(cached_sw_release_names[ii]);
		  local_list[ii] = new char[release_name_len+ 1];
		  strcpy(local_list[ii], cached_sw_release_names[ii]);
		}
	  }

	  num_sw_releases = num_cached_releases;
	  sw_release_names = local_list;
		
	}
 
	if (!selected_target_name.empty())
	{
	  selected_sw_release = 0;
	   for( int ii = 0; ii < num_sw_releases; ++ii )
		  if( sw_release_names[ii] && strcmp( sw_release_names[ii], selected_target_name.c_str() ) == 0 )
		  {
			 selected_sw_release = ii;
			 return;
		  }
	}
    else if (!selected_qualified_release.empty())
    {
	  selected_sw_release = 0;
	   for( int ii = 0; ii < num_sw_releases; ++ii )
		  if( sw_release_names[ii] && strcmp( sw_release_names[ii], selected_qualified_release.c_str() ) == 0 )
		  {
			 selected_sw_release = ii;
			 return;
		  }
    }
	else
	{
	  selected_sw_release = 0;
	   for (int ii = 0; ii < num_sw_releases; ++ii )
	   {
		  if( sw_release_names[ii] && strcmp( sw_release_names[ii], DefaultSWReleaseName ) == 0 )
		  {
			 selected_sw_release = ii;
			 return;
		  }
	   }
	}

}

//-h- static void release_callback(Widget, XtPointer, XtPointer cbs)
//
//       cbs - XmComboBox callback data
// Selection callback for the software releases combo box. Saves the selected
// release.
static void release_callback(Widget w, XtPointer, XtPointer cbs)
{
   selected_sw_release = ((XmComboBoxCallbackStruct*)cbs)->item_position;
   
   // 168449 07-03-2017 MEM forcing the combo box to update 
   XmComboBoxUpdate(w);
   
   if (qualify_on && 
	   sw_release_names[selected_sw_release] &&
	   (selected_qualified_release.empty() ||
	   selected_qualified_release.compare(sw_release_names[selected_sw_release]) !=0 ))
   {
	 qualify_on = false;
   }

   update_tpra_files();
   
   PrintTimeMessage( "%s: Select software release = %s\n", application_name,
                     sw_release_names[selected_sw_release] );
}

static Widget row_form(Widget parent, Widget bottom)
{
    Widget form = XtVaCreateManagedWidget(
        "row_form",
        xmFormWidgetClass, parent,
        XmNhorizontalSpacing, HORIZONTAL_OFFSET,
        XmNverticalSpacing, VERTICAL_OFFSET/2,
        XmNleftAttachment, XmATTACH_FORM,
        XmNleftOffset, HORIZONTAL_OFFSET/2,
        XmNrightAttachment, XmATTACH_FORM,
        XmNrightOffset, HORIZONTAL_OFFSET/2,
        XmNbottomAttachment, XmATTACH_WIDGET,
        XmNbottomWidget, bottom,
        NULL);

    return form;
}

//-h- static int select_as_release_name(const char* dir, const char* entry)
//
//       dir   - directory
//       entry - entry in directory
// The scan_dir() selection function for software releases. Ignores entries that
// start with ".", entries starting with Synchro prefixes to avoid unnecessary
// timeouts, and entries that are not directories.
static int select_as_release_name(const char* dir, const char* entry)
{
    char pathname[MAXPATHLEN];

    if (entry[0] == '.') // ignore entries begining with '.' (includes . and .. dirs)
        return 0;

    // for the build number directory structure
    if (UTL::TPRA::ReleaseHasBuildNumber(entry, dir))
        return 1;

    // unified builds ;
    snprintf(pathname, sizeof(pathname), "%s/%s/%s/bin/%s", dir, entry, launcher_os_str.c_str(), EVXA::getTesterType(tester_name(selected_tester)));
    if( access(pathname, X_OK) == 0 ) 
      return 1 ;

    // legacy builds ;
    if ( show_legacy_builds() ) {
       snprintf(pathname, sizeof(pathname), "%s/%s/%s/%s", dir, entry, EVXA::getTesterType(tester_name(selected_tester)), build_arch);
       if( access(pathname, X_OK) == 0 ) 
          return 1 ;
    }

    return 0 ;
}

//-h- static void tester_callback(Widget w, XtPointer, XtPointer cbs)
//
//       cbs - XmComboBox callback data
// Selection callback for the tester combo box. Saves the selected tester
// and invokes check_release() as a work proc.
static void tester_callback(Widget w, XtPointer, XtPointer cbs)
{
    int item_pos = ((XmComboBoxCallbackStruct*)cbs)->item_position;

    if (item_pos == selected_tester)
        return;

    // 168449 07-03-2017 MEM forcing the combo box to update 
    XmComboBoxUpdate(w);

    selected_tester = item_pos;
    
    // DtNselectionCallbacks seem to be called while there is a grab on buttons
    // and the keyboard. The grap appears to be removed after this callback
    // returns. Since check_release() can take a while, do it as a work proc.
    XtAppAddWorkProc(XtWidgetToApplicationContext(w), check_release, 0);
    PrintTimeMessage("%s: Select tester = %s\n", application_name, tester_name(selected_tester));
}

//-h- static int tester_index (const char* name)
//
//       name   - simulator name to search for
//       RETURNS: index to the specified simulator in the simulator list
//
// Calculates the index for the specified simulator in the simulator list.  The
// default tester is not checked, since this routine is only called when
// checking for a simulator name from the -simulator command line argument.
static int tester_index (const char* name)
{
    char sim[MAXNAMELEN];               // simulator name
    int i;                              // loop variable

//
//  if it is the generic personal simulator, the name should match the username
//
    if (HAS_USER_SIM) {
        if (strcmp(username, name) == 0) return USER_SIM_INDEX;
    } // end if

//
//  if it is any other personal simulator, the name should match the simulator
//  name with the <USERNAME>_ and the _sim removed
//
    sprintf (sim, "%s%s%s", user_prefix, name, SIM_EXT);
    for (i=0; i < num_pers_sims; i++) {
        if (strcmp(pers_sim_list[i], sim) == 0) return PERS_SIM_INDEX + i;
    } // end for

//
//  if it is a system (tester) simulator, the name should match an actual
//  tester name
//
    for (i=0; i < num_testers; i++) {
        if (strcmp(tester_list[i], name) == 0) return TESTER_SIM_INDEX + i;
    } // end for

//
//  no match
//
    return -1;
}


//-h- static char* tester_name (int index)
//
//       index  - index into tester/simulator list
//       RETURNS: name of the tester/simulator as it will be displayed in the
//                tester/simulator box
//
// Returns the name of the tester/simulator at the specified index in the
// tester/simulator list.  This name will be displayed in the tester/simulator
// box and passed to optool.
static const char* tester_name (int index)
{
    static char tester_name[MAXNAMELEN];        // name of tester/simulator
    static char return_value[MAXNAMELEN] = "";

//
//  the list order is as follows:
//      - default tester (if it exists)
//      - generic personal simulator (if it exists)
//      - defined personal simulators (if they exists)
//      - simulators of testers (if they exist)
//

//
//  handle special cases first
//
    if (index == DEF_TESTER_INDEX) 
	strcpy(return_value, default_tester_name);
    else
	if (index == USER_SIM_INDEX)   
	    strcpy(return_value, user_sim_name);
        else
	    //
	    //  see if the index is a defined personal simulator
	    //
	    if ((index-PERS_SIM_INDEX) < num_pers_sims) {
		strcpy(return_value, pers_sim_list[index-PERS_SIM_INDEX]);
	    } // end if
            else
		//
		//  the index is a simulator of a tester (add the <USERNAME>_ and the _sim)
		//
		if ((index-TESTER_SIM_INDEX) < num_testers) {
		    sprintf (tester_name, "%s%s%s",
			     user_prefix, tester_list[index-TESTER_SIM_INDEX], SIM_EXT);
		    strcpy(return_value, tester_name);
		} // end if

    if (*return_value)
	{
	    sprintf(launcher_testerName, "LTX_TESTER=%s", return_value);
	    if (putenv(launcher_testerName))
		fprintf(stderr, "putenv LTX_TESTER failed in launcher.cxx\n");
	}
    else
	fprintf(stderr, "LTX_TESTER is NULL in launcher.cxx\n");
    return return_value;
}


/*-h- void launcher_signal_handler(int sig)
 *
 *
 *    Handle the signals
 */
void launcher_signal_handler(int sig)
    {
    char *sig_buf = (char *)evx_signal_name(sig);
    char comment[MAX_PNAME]="None";
    STS sts;

    Boolean dont_log = False;

    // Check if we catched a SIGPIPE due to a lost connection to X server
    if (sig == SIGPIPE)
        {
	Display *tmp_dpy = XOpenDisplay(NULL);
	if (tmp_dpy)
	  XCloseDisplay (tmp_dpy);
	else // lost connection to X server
	  dont_log = True;
	}

    if (dont_log != True)
        {
        fprintf(stderr,"\nCaught %s, generating report and exiting.<ltx/launcher>\n",sig_buf);

        log_event((char *)tester_name(selected_tester), "crash", sig_buf, "launcher", ltx_path, &sts);
        if (!sts.ok())
            fprintf(stderr,"%s\n",sts.msg());

        sts.clear();
        sprintf(comment,"launcher received %s signal",sig_buf);
        log_event_detail(tester_name(selected_tester), "launcher",  Cosmos::FileUtil::getTargetName().c_str(), NULL, comment, &sts);
        if (!sts.ok())
            fprintf(stderr,"%s\n",sts.msg());
        }

    exit(sig);
    }


/*-h- void luancher_add_signal_handlers(void)
 *
 *
 *  Add the signal handlers
 */

void launcher_add_signal_handlers(void)
    {
    signal (SIGABRT,    launcher_signal_handler);
    signal (SIGALRM,    launcher_signal_handler);
    signal (SIGBUS,     launcher_signal_handler);
    signal (SIGFPE,     launcher_signal_handler);
    signal (SIGHUP,     launcher_signal_handler);
    signal (SIGILL,     launcher_signal_handler);
    signal (SIGIOT ,    launcher_signal_handler);
    signal (SIGPIPE,    launcher_signal_handler);
    signal (SIGSEGV,    launcher_signal_handler);
    signal (SIGSYS,     launcher_signal_handler);
    }

int main(int argc, char* argv[])
{
    if ((argc == 2) && !strcmp(argv[1], "-help"))
        print_help(argv[0]);


//
//  determine user information
//
    char buf_passw[1024];
    int rc;
    struct passwd password;
    struct passwd *pwd = NULL;

    rc = getpwuid_r(getuid(), &password, buf_passw, 1024, &pwd);

    if (pwd == NULL)
    {
        if (rc != 0)
            errno = rc;
        user_prefix = new char;
        *user_prefix = '\0';
    }
    else
    {
        username = strdup (pwd->pw_name);
        sprintf (user_sim_dir, "%s/%s", pwd->pw_dir, USER_SIM_DIR);
        user_prefix = new char[strlen(username) + 2];
        sprintf (user_prefix, "%s_", username);
    }

        selected_user_mode = AnyUserMode;

    restricted_user_mode = selected_user_mode;

	// 153924 10-13-2014 MEM If the user is a production user, then they will have to
	// use the qualified release if their test program is qualified. 

    // Get default software release name and path
    if (hasUnitTestOption(argc, argv)) // for the case /opt/ltx has invalid links
    {
        strcpy(DefaultSWReleaseName, Cosmos::FileUtil::getTargetName().c_str());
        DefaultSWReleasePath = (char*)"/opt/ltx/releases";
    }
    else
        resolve_release_path();

    if ((default_tester_name = DefaultTesterName()))
    {
       // We are running on a tester
        TesterConnection tester(default_tester_name);
        if (tester.getStatus() == EVXA::OK)
        {
            const char* p = tester.getTesterRevision(1);
            if (tester.getStatus() == EVXA::OK)
                default_tester_release = strdup(p);
            else
                printf("launcher: failed to get the revision for tester %s"
                       " - %s\n",
                       default_tester_name, tester.getStatusBuffer());
        }
    }

    if ((restricted_user_mode == AnyUserMode) || sim_authorized)
    {
        user_sim_name = (char*) default_sim_name();
        update_tester_list (TRUE);
    }

    if (!HAS_USER_SIM && !HAS_DEF_TESTER)
    {
        fprintf(stderr, "User %s is not authorized to run a simulator.\n",
                (username) ? username : "unknown user");
        exit(1);
    }

    parse_command_line(argc, argv);

	// 151889 MEM 2014-03-31 go back and reconcile the command line arguments now that we have ALL the
	// command line arguments.
	reconcile_command_line(); 

    //add signal handlers
    launcher_add_signal_handlers();

    selected_head = 0; // only support 1 head

    // Set the HEAD environment variable
    char headenv[7];
    sprintf(headenv, "HEAD=%d", selected_head+1);
    putenv(headenv);
    
    // Get list of software release names
    releaseList();
    const char *tmp_ptr = tester_name(selected_tester) ;

    tpraFileData.updateTpraFiles();

    PrintTimeMessage( "%s: Finish creating a list of software releases\n",
                      application_name );
    PrintTimeMessage( "%s: Default setting for launching optool"
                      "\n                        Default software release = %s"
                      "\n                        Default user mode = %s"
                      "\n                        Default tester name = %s"
                      "\n                        Default head = %d"
                      "\n                        Propagated optool argument = "
                      "%s\n",
                      application_name,
                      sw_release_names[selected_sw_release],
                      "engineering mode",
                      tmp_ptr,
                      selected_head+1,
                      selected_optool_args );

    {
        // Kick off getting uxi native function thread
        // so that there is no delay when we launch from launcher
        uxiNativeThread = std::jthread(&GetNativeReleases);

        if (no_display)
            launch_callback(); // Launch and exit
    }

    // Build the user interface and wait for the user to push a button 

    toplevel = XtVaAppInitialize(&app_context,
                                        const_cast<char*>("Launcher"),
                                        NULL,           // Options
                                        0,              // Number of options
                                        &argc, argv,
                                        const_cast<char**>(fallbacks),      // fallbacks
                                        XmNtoolTipEnable, True,
                                        XmNtoolTipPostDelay, 500,
                                        //XmNtoolTipPostDuration, 3000,
                                        NULL);

    SetErrorHandler(toplevel, "launcher");
    errMgr->setOutput(new ErrorWidgetOutput(toplevel));
    constrainShellSize(toplevel,
                       ShellMaxWidth | ShellMinWidth | ShellMinHeight | ShellMaxHeight);

    Widget topmgr = XtVaCreateManagedWidget("top_manager",
                                            xmFormWidgetClass, toplevel,
                                            NULL);

    // Button box (Launch and Cancel pushbuttons and Help menu button
    Widget bottom = button_box(topmgr);

    // Operator Tool Options label and text field
    bottom = display_optool_options(topmgr, bottom);
    XtVaSetValues(bottom, XmNbottomOffset, VERTICAL_OFFSET, NULL);

    // AutoCompile radio buttons
    bottom = display_compile_method( topmgr, bottom );

    // Virtual Test Mode
    display_vt_toggle(bottom);

    // Head label and radio buttons
    // No longer support multi heads
    // Don't show this option.  Always make the selected head = 1
    // bottom = display_head(topmgr, bottom);

    // Tester label and combo box
    bottom = display_testers(topmgr, bottom);

    // User Mode label and radio buttons
    bottom = display_user_mode(topmgr, bottom);

	// Qualified toggle  151889 MEM 2014-03-31
	bottom = display_qualified_toggle(topmgr, bottom);

	// Test Program label, text field and dialog 151889 MEM 2014-03-31
	bottom = display_test_program(topmgr, bottom);

    // TPRA Files label and combo box
    bottom = display_tpra_files(topmgr, bottom);

    // Selected build number
    bottom = display_build_number(topmgr, bottom);

    // Release label and combo box
    bottom = display_releases(topmgr, bottom);

    bottom = row_form(topmgr, bottom);
    bottom = logoLabel(bottom);

    XtVaSetValues(bottom,
                  XmNtopAttachment, XmATTACH_FORM,
                  XmNtopOffset, VERTICAL_OFFSET*2,
                  XmNleftAttachment, XmATTACH_FORM,
                  XmNleftOffset, HORIZONTAL_OFFSET,
                  NULL);
    
    XtRealizeWidget(toplevel);

	// 151889 MEM 2014-03-31 go back and reconcile the command line arguments now that we have widgets
	reconcile_command_line();
	// SPR 155324 to update the label if this is a production user
	update_release_list();
    update_tpra_files(true);

    XtAppMainLoop(app_context);
    
    XtDestroyApplicationContext (app_context); 

    return 0;
}

static void release_locally_allocated_memory()
{
  if (button_box_b_box) delete button_box_b_box;
  if (create_sim_dialog_b_box) delete create_sim_dialog_b_box;
  if (display_user_mode_rb) delete display_user_mode_rb;
}

static Boolean is_maintenance_mode(int argc, char* argv[])
{
    for( int i = 1; i < argc; i++)
    {
       int n = strlen(argv[i]);
       if( strncmp( argv[i], "-maintenance", n ) == 0 ) // maintenance mode
          return 1;
    }
    return 0;
}
//
// Local Variables:
// c-file-style: "envision"
// End:
//






