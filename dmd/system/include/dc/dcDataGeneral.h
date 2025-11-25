#ifndef __GENERAL_DATA_DEFINITIONS__H__
#define __GENERAL_DATA_DEFINITIONS__H__

class  CComponent;
class  CComponentNode;
class  CTask;
class  CTaskNode;
class  CDynamicTaskNode;
class  CParameter;
class  CParameterNode;
struct ITaskLib;
class  CParameter;
class  CRunResult;
class  CTaskAttributeDef;
class  CTaskAttribute;
class  CTaskAttributeFilter;
class  CDlgCallInfo;

WX_DEFINE_ARRAY(CTaskAttributeFilter*, ArrayOfTaskAttrFilters);
WX_DEFINE_ARRAY(CTaskAttributeDef*, ArrayOfTaskAttrDef);
WX_DEFINE_ARRAY(CTaskAttribute*, ArrayOfTaskAttr);
WX_DEFINE_ARRAY(CTask*, ArrayOfTasks);
WX_DEFINE_ARRAY(CComponent*, ArrayOfComponents);
WX_DEFINE_ARRAY(ITaskLib*, ArrayOfTaskModules);

WX_DEFINE_ARRAY(CComponentNode*, ArrayOfComponentNodes);
WX_DEFINE_ARRAY(CTaskNode*, ArrayOfTaskNodes);
WX_DEFINE_ARRAY(CDynamicTaskNode*, ArrayOfDynTskNodes);
WX_DEFINE_ARRAY(CParameter*, ArrayOfParameters);
WX_DEFINE_ARRAY(CParameterNode*, ArrayOfParameterNodes);
WX_DEFINE_ARRAY(CRunResult*, ArrayOfRunResults);
WX_DEFINE_ARRAY(CDlgCallInfo*, ArrayOfDiagCallInfo);

extern const char* g_cszCfgROOT;

extern const char* g_cszCfgTASK_HIER_FILE_OLD;
extern const char* g_cszCfgPARAM_SPEC_FILE_OLD;
extern const char* g_cszCfgTASK_LIBS_DIR_OLD;

extern const char* g_cszCfgOPTIONS;
extern const char* g_cszCfgTASK_HIER_FILE;
extern const char* g_cszCfgPARAM_SPEC_FILE;
extern const char* g_cszCfgTASK_LIBS_DIR;
extern const char* g_cszCfgLOG_FILTER;
extern const char* g_cszCfgTRACE_FILTER;
extern const char* g_cszCfgLOG_TO_FILE;
extern const char* g_cszCfgLOG_USESTDNAMING;
extern const char* g_cszCfgLOG_FILES_DIR;
extern const char* g_cszCfgLOG_FILE_NAME;
extern const char* g_cszCfgLOG_FILE_APPEND;
extern const char* g_cszCfgLOG_ADD_ABORTED_LIST;

extern const char* g_cszCfgRUN_MAX_FAIL_COUNT;
extern const char* g_cszCfgRUN_LOOP_NMB;
extern const char* g_cszCfgRUN_REPEAT_NMB;
extern const char* g_cszCfgRUN_PAUSE_ON;
extern const char* g_cszCfgRUN_LOOP_ON;
extern const char* g_cszCfgRUN_GRDBND_LOW;
extern const char* g_cszCfgRUN_GRDBND_HIGH;
extern const char* g_cszCfgRUN_PERSWP_SECTION;
extern const char* g_cszCfgRUN_PERSWP_ENABLED;
extern const char* g_cszCfgRUN_PERSWP_START;
extern const char* g_cszCfgRUN_PERSWP_END;
extern const char* g_cszCfgRUN_PERSWP_STEP;

extern const char* g_cszCfgLAYOUT_ROOT;

extern const char* g_cszCfgHW_TREE_ROOT;
extern const char* g_cszCfgTASK_TREE_ROOT;
extern const char* g_cszCfgTASK_WND_ROOT;

extern const char* g_cszCfgCOLUMNS;

#endif   //  __GENERAL_DATA_DEFINITIONS__H__

