//
// REVISION HISTORY
//
// YY-MM-DD  NAME      DESCRIPTION
// --------  --------  -----------
// 99-09-15  JHJ       LTXun04604: Added Enhanced Test Tool.
//

#ifndef EV_USER_MODE_CXX

#ifndef EV_USER_MODE_HXX
#define EV_USER_MODE_HXX

#ifndef WIN32 //added for porting to ASLX
#ifndef VXWORKS
#include <pwd.h>
#endif
#endif // WIN32 //added for porting to ASLX

#include <stdio.h>

typedef enum {				/* Indicates the "privilege" level of the present operator. */
  evu_NormalMode        = 0x00,		/* Default - No special privileges. */
  evu_Operator          = 0x01,		/* Production Operator. */
  evu_DeviceEngr        = 0x02,		/* A customer Device Engineer (uses tools - but doesn't write C++). */
  evu_TestEngr          = 0x04,		/* A customer Test Engineer (uses tools and writes C++). */
  evu_Maintenance       = 0x08,		/* A customer Maintenance Engineer (runs Cal & Diags - replaces boards). */
  evu_FieldEngr         = 0x10,		/* A field service engineer (e.g. LTX employee). */
  evu_AppsEngr          = 0x20,		/* An enVision applications engineer (e.g. LTX employee). */
  evu_EnvisionDeveloper = 0x40		/* An enVision developer (e.g. LTX employee). */
} evu_UserMode;

enum evu_AccessControl {
    evu_ExtIntDeleteButton,
    evu_ExtIntExamineButton,
    evu_ExtIntSaveButton,
    evu_OptionsPulldownMenu,
    evu_HelpPulldownMenu,
    evu_PowerButton,
    evu_ReCalButton,
    evu_SystemResetButton,
    evu_SummaryMenuButton,
    evu_CommentMenuButton,
    evu_LotMenuButton,
    evu_CounterMenuButton,
    evu_PerformanceMenuButton,
    evu_SPRMenuButton,
    evu_FunctionKeyMenuButton,
    evu_AdaptorMenuButton,
    evu_DatalogMenuButton,
    evu_ExtIntMenuButton,
    evu_FlowMenuButton,
    evu_OutputMenuButton,
    evu_TestIdMenuButton,
    evu_TestOptionMenuButton,
    evu_TesterInitMenuButton,
    evu_TriggerMenuButton,
    evu_BinMapMenuButton,
    evu_WaferMapButton,
    evu_FindMenuButton,
    evu_LoadMenuButton,
    evu_PrintMenuButton,
    evu_SaveButton,
    evu_SaveAsMenuButton,
    evu_ReleaseButton,
    evu_OverlayMenuButton,
    evu_OverrideOption,
    evu_TestProgDir,
    evu_TestProgName,
    evu_TestProgTitle,
    evu_AxisTool,
    evu_BinTool,
    evu_ConfigTool,
    evu_BreakPointOption,
    evu_BreakPointPopupControl,
    evu_ClearTestOptions,
    evu_CommentOKButton,
    evu_CommentState,
    evu_DeviceTool,
    evu_DiagButton,
    evu_DlogFailFuncPatternButton,
    evu_DlogFailFuncWaveformbutton,
    evu_DatalogOption,
    evu_ExprTool,
    evu_FlowTool,
    evu_HardwareTool,
    evu_LevelsTool,
    evu_LogTool,
    evu_MethodTool,
    evu_MicroFlowTool,
    evu_ObjectManagerTool,
    evu_PatternSequenceTool,
    evu_PatternTool,
    evu_PhotoTool,
    evu_PlotDataTool,
    evu_PlotViewTool,
    evu_SpecTool,
    evu_TestTool,
    evu_ETestTool,
    evu_WaveformTool,
    evu_TraceOption,
    evu_TriggerTool,
    evu_WaveformCaptureTool,
    evu_MarginTool,
    evu_PinStateTool,
    evu_ExprContextTool,
    evu_MemoryTool,
    evu_WaveformCellTool,
    evu_WaferMapTool,
    evu_ConnectConnect,   /* added 6-11-96 VG */
    evu_ConnectDisconnect,
    evu_ConnectHelp,
    evu_ConnectInfo,
    evu_BinSpreadsheet,
    evu_BinLoadedSites,
    evu_BinSelectedSites,
    evu_BinSelectBinMap,
    evu_MaxAccessControl
};

enum evU_AccessStatus {
    evu_ACDirty = 0x0,
    evu_ACUpToDate = 0x1,
    evu_ACAccountFound = 0x2,
    evu_ACFileFound = 0x4
};

#if defined (__cplusplus)
class AccessControl {
private:
    evu_UserMode UModes[evu_MaxAccessControl + 1];
    evU_AccessStatus Stat;

    void ParseStr (char *str);
    void ParseFile ();
    void SetStatus (int bit) const;
public:
    AccessControl ();
    ~AccessControl ();

    evu_UserMode GetUserMode (evu_AccessControl) const;
    evU_AccessStatus GetStatus () const;

    static evu_UserMode GetDefault (evu_AccessControl);
};

#endif		/* #if defined (__cplusplus) */
evu_UserMode evu_GetUserMode ();

#endif 		/* #ifndef EV_USER_MODE_HXX */

#else		/* #ifndef EV_USER_MODE_CXX */

	/* This is source code that gets compiled in as an include to the consumers of the code. This
	   was required to make this available to ConnectTool which is not connected to enVision directly,
	   just used to start it up. To include this code into a Tool (ConnectTool, binTool, and OperatorTool),
	   just add the following lines at the end of ONE of your source files (NOT include file!!!):

#include <ev_UserMode.hxx>
#define EV_USER_MODE_CXX 1
				*/
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <limits.h>
#include <sys/param.h>
#include <unistd.h>
#include <grp.h>

struct ev_access_token_t {
    const char *Token;
    evu_AccessControl EnumVal;
    evu_UserMode Default;
};

struct ev_access_token_t UISelects[] = {
    { "ExtIntDeleteButton",		evu_ExtIntDeleteButton,		evu_DeviceEngr },
    { "ExtIntExamineButton",		evu_ExtIntExamineButton,	evu_DeviceEngr },
    { "ExtIntSaveButton",		evu_ExtIntSaveButton,		evu_DeviceEngr },
    { "OptionsPulldownMenu",		evu_OptionsPulldownMenu,	evu_DeviceEngr },
    { "HelpPulldownMenu",		evu_HelpPulldownMenu,		evu_DeviceEngr },
    { "PowerButton",			evu_PowerButton,		evu_Operator },
    { "ReCalButton",			evu_ReCalButton,		evu_Operator },
    { "SystemResetButton",		evu_SystemResetButton,		evu_Operator },
    { "SummaryMenuButton",		evu_SummaryMenuButton,		evu_Operator },
    { "CommentMenuButton",		evu_CommentMenuButton,		evu_DeviceEngr },
    { "LotInfoMenuButton",		evu_LotMenuButton,		evu_Operator },
    { "CounterMenuButton",		evu_CounterMenuButton,		evu_DeviceEngr },
    { "PerformanceMenuButton",		evu_PerformanceMenuButton,	evu_DeviceEngr },
    { "SPRMenuButton",			evu_SPRMenuButton,		evu_DeviceEngr },
    { "FunctionKeyMenuButton",		evu_FunctionKeyMenuButton,	evu_DeviceEngr },
    { "AdaptorMenuButton",		evu_AdaptorMenuButton,		evu_DeviceEngr },
    { "DatalogMenuButton",		evu_DatalogMenuButton,		evu_DeviceEngr },
    { "ExtIntMenuButton",		evu_ExtIntMenuButton,		evu_DeviceEngr },
    { "FlowMenuButton",			evu_FlowMenuButton,		evu_DeviceEngr },
    { "OutputMenuButton",		evu_OutputMenuButton,		evu_DeviceEngr },
    { "TestIdMenuButton",		evu_TestIdMenuButton,		evu_DeviceEngr },
    { "TestOptionMenuButton",		evu_TestOptionMenuButton,	evu_DeviceEngr },
    { "TesterInitMenuButton",		evu_TesterInitMenuButton,	evu_Operator },
    { "TriggerMenuButton",		evu_TriggerMenuButton,		evu_DeviceEngr },
    { "BinMapMenuButton",		evu_BinMapMenuButton,		evu_DeviceEngr },
    { "WaferMapButton",			evu_WaferMapButton,		evu_DeviceEngr },
    { "FindMenuButton",			evu_FindMenuButton,		evu_DeviceEngr },
    { "LoadMenuButton",			evu_LoadMenuButton,		evu_DeviceEngr },
    { "PrintMenuButton",		evu_PrintMenuButton,		evu_DeviceEngr },
    { "SaveButton",			evu_SaveButton,			evu_DeviceEngr },
    { "SaveAsMenuButton",		evu_SaveAsMenuButton,		evu_DeviceEngr },
    { "ReleaseButton",			evu_ReleaseButton,		evu_DeviceEngr },
    { "OverlayMenuButton",		evu_OverlayMenuButton,		evu_DeviceEngr },
    { "OverrideOption",			evu_OverrideOption,		evu_DeviceEngr },
    { "TestProgDir",			evu_TestProgDir,		evu_DeviceEngr },
    { "TestProgName",			evu_TestProgName,		evu_DeviceEngr },
    { "TestProgTitle",			evu_TestProgTitle,		evu_DeviceEngr },
    { "AxisTool",			evu_AxisTool,			evu_DeviceEngr },
    { "BinTool",			evu_BinTool,			evu_Operator },
    { "ConfigTool",			evu_ConfigTool,			evu_Operator },
    { "BreakPointOption",		evu_BreakPointOption,		evu_DeviceEngr },
    { "BreakPointPopupControl",		evu_BreakPointPopupControl,	evu_DeviceEngr },
    { "ClearTestOptions",		evu_ClearTestOptions,		evu_DeviceEngr },
    { "CommentOKButton",		evu_CommentOKButton,		evu_DeviceEngr },
    { "CommentState",			evu_CommentState,		evu_DeviceEngr },
    { "DeviceTool",			evu_DeviceTool,			evu_DeviceEngr },
    { "DiagButton",			evu_DiagButton,			evu_Operator },
    { "DlogFailFuncPatternButton",	evu_DlogFailFuncPatternButton,	evu_DeviceEngr },
    { "DlogFailFuncWaveformbutton",	evu_DlogFailFuncWaveformbutton,	evu_DeviceEngr },
    { "DatalogOption",			evu_DatalogOption,		evu_DeviceEngr },
    { "ExprTool",			evu_ExprTool,			evu_DeviceEngr },
    { "FlowTool",			evu_FlowTool,			evu_DeviceEngr },
    { "HardwareTool",			evu_HardwareTool,		evu_DeviceEngr },
    { "LevelsTool",			evu_LevelsTool,			evu_DeviceEngr },
    { "LogTool",			evu_LogTool,			evu_Operator },
    { "MethodTool",			evu_MethodTool,			evu_DeviceEngr },
    { "MicroFlowTool",			evu_MicroFlowTool,		evu_DeviceEngr },
    { "ObjectManagerTool",		evu_ObjectManagerTool,		evu_DeviceEngr },
    { "PatternSequenceTool",		evu_PatternSequenceTool,	evu_DeviceEngr },
    { "PatternTool",			evu_PatternTool,		evu_DeviceEngr },
    { "PhotoTool",			evu_PhotoTool,			evu_DeviceEngr },
    { "PlotDataTool",			evu_PlotDataTool,		evu_DeviceEngr },
    { "PlotViewTool",			evu_PlotViewTool,		evu_DeviceEngr },
    { "SpecTool",			evu_SpecTool,			evu_DeviceEngr },
    { "C++TestTool",			evu_TestTool,			evu_DeviceEngr },
    { "TestTool",			evu_ETestTool,			evu_DeviceEngr },
    { "WaveformTool",			evu_WaveformTool,		evu_DeviceEngr },
    { "TraceOption",			evu_TraceOption,		evu_DeviceEngr },
    { "TriggerTool",			evu_TriggerTool,		evu_DeviceEngr },
    { "WaveformCaptureTool",		evu_WaveformCaptureTool,	evu_DeviceEngr },
    { "WaveformCellTool",		evu_WaveformCellTool,		evu_DeviceEngr },
    { "WaferMapTool",			evu_WaferMapTool,		evu_Operator },
    { "MarginTool",			evu_MarginTool,			evu_DeviceEngr },
    { "PinStateTool",			evu_PinStateTool,		evu_DeviceEngr },
    { "ExprContextTool",		evu_ExprContextTool,		evu_DeviceEngr },
    { "MemoryTool",			evu_MemoryTool,			evu_DeviceEngr },
    { "ConnectButton",			evu_ConnectConnect,    		evu_DeviceEngr },
    { "DisconnectButton",		evu_ConnectDisconnect,		evu_Operator },
    { "HelpButton",			evu_ConnectHelp,		evu_Operator },
    { "InfoButton",			evu_ConnectInfo,	  	evu_Operator },
    { "BinSpreadsheet",			evu_BinSpreadsheet,	  	evu_DeviceEngr },
    { "BinLoadedSites",			evu_BinLoadedSites,	  	evu_DeviceEngr },
    { "BinSelectedSites",		evu_BinSelectedSites,	  	evu_DeviceEngr },
    { "BinSelectBinMap",		evu_BinSelectBinMap,	  	evu_DeviceEngr },
};


struct ev_user_token_t {
    const char *Token;
    evu_UserMode EnumVal;
};

struct ev_user_token_t AccessTypes[] = {
    { "All",		evu_NormalMode },
    { "Operator",	evu_Operator },
    { "DeviceEngr",	evu_DeviceEngr },
    { "TestEngr",	evu_TestEngr },
    { "Maintenance",	evu_Maintenance },
    { "LTXFieldEngr",	evu_FieldEngr },
    { "LTXAppsEngr",	evu_AppsEngr },
    { "enVisionDev",	evu_EnvisionDeveloper }
};


AccessControl::
AccessControl () : Stat (evu_ACDirty)
{
    ParseFile ();
}

AccessControl::
~AccessControl ()
{
}

evu_UserMode AccessControl::
GetUserMode (evu_AccessControl which) const
{
    if ((Stat & evu_ACUpToDate) == 0)
	((AccessControl *) this) -> ParseFile ();
    return UModes[which];
}


void AccessControl::
SetStatus (int bit) const
{
    ((AccessControl *) this) -> Stat = evU_AccessStatus (Stat | bit);
}


#define EVu_AC_DELIMITERS	"\t ,(\n\\"
#define EVu_MAX_LENGTH 1024
#define AccessName "evAccess"
#define AccessFile "enVisionAccess.def"

void AccessControl::
ParseStr (char *str)
{
    int ret = 0;
    char* l;
    char *tok = strtok_r (str, EVu_AC_DELIMITERS, &l);
    if ((tok != NULL) && (tok[0] != '#')) {
	for (int ii = 0; ii < (sizeof (UISelects) / sizeof (UISelects[0])); ii++) {
	    if (strcmp (tok, UISelects[ii].Token) == 0) {
		if ((tok = strtok_r (NULL, EVu_AC_DELIMITERS, &l)) != NULL) {
		    for (int zz = 0; zz < (sizeof (AccessTypes) / sizeof (AccessTypes[0])); zz++) {
			if (strcmp (tok, AccessTypes[zz].Token) == 0) {
			    UModes[UISelects[ii].EnumVal] = AccessTypes[zz].EnumVal;
			    break;
			}
		    }
		}
		break;
	    }
	}
    }
}

void AccessControl::
ParseFile ()
{
    memset (UModes, char (0), sizeof (UModes));
    for (int ii = 0; ii < (sizeof (UISelects) / sizeof (UISelects[0])); ii++)
	UModes[UISelects[ii].EnumVal] = UISelects[ii].Default;
    Stat = evu_ACDirty;

    char evaccess[10];
    strcpy( evaccess, AccessName );
    for( int ii = 0; evaccess[ii]; ++ii )
    {
        if(( 'A' <= evaccess[ii] ) && ( evaccess[ii] <= 'Z' ))
            evaccess[ii] = evaccess[ii] - 'A' + 'a';
    }
    char buf_passw[1024];
    int rc;
    struct passwd password;
    struct passwd *PassWd;

    rc = getpwnam_r(evaccess, &password, buf_passw, 1024, &PassWd);
    if (PassWd == NULL)
    {
        if (rc != 0)
        {
           errno = rc;
        }

        rc = getpwnam_r(AccessName, &password, buf_passw, 1024, &PassWd);
        if (PassWd == NULL)
        {
            if (rc != 0)
            {
               errno = rc;
            }
        }
    }

    if ( PassWd != (struct passwd *) NULL) {
	SetStatus (evu_ACAccountFound);
        char buff[EVu_MAX_LENGTH];
        sprintf (buff, "%s/%s", EV_NS(PassWd -> pw_dir), EV_NS(AccessFile));
        FILE *r_file = fopen (buff, "r");
        if (r_file != NULL) {
	    SetStatus (evu_ACFileFound);
    	    while (fgets (buff, EVu_MAX_LENGTH, r_file) != NULL) {
	    	ParseStr (buff);
	    }
    	    fclose (r_file);
	}
    }
    SetStatus (evu_ACUpToDate);
}

#define evu_UserFile		"enVisionUsers.def"
#define EVu_DEFAULT_NAME	"evDefault"
#define EVu_GROUP_NAME		"evGroup"
#define EVu_USER_NAME		"evUser"

evu_UserMode evu_GetUserMode ()
{
    evu_UserMode def_priv = evu_TestEngr;

	struct group Grp;
	char grpbuffer[200];
    char evaccess[10];
    strcpy( evaccess, AccessName );
    for( int ii = 0; evaccess[ii]; ++ii )
    {
        if(( 'A' <= evaccess[ii] ) && ( evaccess[ii] <= 'Z' ))
            evaccess[ii] = evaccess[ii] - 'A' + 'a';
    }
    char buf_passw[1024];
    int rc;
    struct passwd password;
    struct passwd *PassWd;

    rc = getpwnam_r(evaccess, &password, buf_passw, 1024, &PassWd);
    if (PassWd == NULL)
    {
        if (rc != 0)
        {
           errno = rc;
        }

        rc = getpwnam_r(AccessName, &password, buf_passw, 1024, &PassWd);
        if (PassWd == NULL)
        {
            if (rc != 0)
            {
               errno = rc;
            }
        }
    }

    if (PassWd != (struct passwd *) NULL) {
	char buff[EVu_MAX_LENGTH];
	sprintf (buff, "%s/%s", EV_NS(PassWd -> pw_dir), EV_NS(evu_UserFile));
	FILE *r_file = fopen (buff, "r");
	if (r_file != NULL) {
	    uid_t Uid = getuid ();
	    gid_t Gid = getgid ();
            rc = getpwuid_r(Uid, &password, buf_passw, 1024, &PassWd);
            if (PassWd == NULL)
            {
                if (rc != 0)
                {
                    errno = rc;
                }
            }

            struct group* grpptr=&Grp;
            struct group* tempGrpPtr;
            int  grplinelen = sizeof(grpbuffer);

            if (0 != getgrgid_r(Gid, grpptr, grpbuffer, grplinelen, &tempGrpPtr))
            {
               // getgrgid_r() error
               fclose (r_file);
               return def_priv;
            }
 	    if ((PassWd != NULL) && (grpptr != NULL)) {
		char *UserName = PassWd -> pw_name;
		char *GroupName = grpptr -> gr_name;
		if ((UserName != NULL) && (GroupName != NULL)) {
		    evu_UserMode group_priv = evu_TestEngr;
		    int GroupFound = 0;
            char* l;
		    while (fgets (buff, EVu_MAX_LENGTH, r_file) != NULL) {
			char *tok = strtok_r (buff, EVu_AC_DELIMITERS, &l);
			if ((tok != NULL) && (tok[0] != '#')) {
			    if (strcmp (tok, EVu_DEFAULT_NAME) == 0) {
				if ((tok = strtok_r (NULL, EVu_AC_DELIMITERS, &l)) != NULL) {
				    for (int ii = 0; ii < (sizeof (AccessTypes) / sizeof (AccessTypes[0])); ii++) {
					if (strcmp (tok, AccessTypes[ii].Token) == 0) {
					    def_priv = AccessTypes[ii].EnumVal;
					    break;
					}
				    }
				}
			    }
			    else if (strcmp (tok, EVu_GROUP_NAME) == 0) {
				if (((tok = strtok_r (NULL, EVu_AC_DELIMITERS, &l)) != NULL) && (strcmp (tok, GroupName) == 0)) {
				    if ((tok = strtok_r (NULL, EVu_AC_DELIMITERS, &l)) != NULL) {
					for (int ii = 0; ii < (sizeof (AccessTypes) / sizeof (AccessTypes[0])); ii++) {
					    if (strcmp (tok, AccessTypes[ii].Token) == 0) {
						group_priv = AccessTypes[ii].EnumVal;
						GroupFound = 1;
						break;
					    }
					}
				    }
				}
			    }
			    else if (strcmp (tok, EVu_USER_NAME) == 0) {
				if (((tok = strtok_r (NULL, EVu_AC_DELIMITERS, &l)) != NULL) && (strcmp (tok, UserName) == 0)) {
				    if ((tok = strtok_r (NULL, EVu_AC_DELIMITERS, &l)) != NULL) {
					for (int ii = 0; ii < (sizeof (AccessTypes) / sizeof (AccessTypes[0])); ii++) {
					    if (strcmp (tok, AccessTypes[ii].Token) == 0) {
						fclose (r_file);
						return AccessTypes[ii].EnumVal;
					    }
					}
				    }
				}
			    }
			}
		    }
		    if (GroupFound) {
			fclose (r_file);
			return group_priv;
		    }
		}
	    }
	    fclose (r_file);
	}
    }
    return def_priv;
}

#endif 		/* #else EV_USER_MODE_CXX */
