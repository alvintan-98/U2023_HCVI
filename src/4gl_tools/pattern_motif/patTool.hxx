
#ifndef _PATTOOL_HXX_
#define _PATTOOL_HXX_

#ifndef PM_CACHE_HXX
#endif

#include <evm_dashboard.hxx>   //86643 the dashboard/status bar assembly

#include "window.hxx"
#ifndef _SUPPORT_DIALOGS_HXX_
#endif

#include "cap/area/CapCommunicator.h"
#include <vector>
#include <string>
using namespace std;
using namespace LTXC;
using namespace Cosmos;

#ifndef EVM_TAB_MANAGER_HXX
#endif

#define ICON_ALIASMAP 0   // index for aliasmap icon
#define UTLRTNAME utlrt   // 149369

class CapSheet;
class TopMenus;
class PatternEditor;

// struct to manage the SM pin,object finder
struct simp_smfinder
{
  Widget myFinder;        // finder widget
  Expr *PinFinderExpr;    // pin finder expression, for input conversion
  int myEvtype;           // object finder type
  CapSheet *instigator;   // the sheet that started this fiasco
  int cell_row, cell_col; // the cell coordinates
  std::string seedstring; // the string that was in the cell
};


/// Data for new-pattern-creation dialog
typedef struct {
    Widget box; // 117814 2007-12-07 MEM
    Widget nameText;
    Widget typesOptMenu;
    Widget evX2Toggle; // 119401 06-02-2008 AE
    Widget constraintText; // group text or pins text
    Widget pinFinderDlog;
    Expr * PinFinderExpr;
    Widget evoDirText;
    Widget cacheDirText;
    Widget binaryBtn;
    Widget hdrText;
    PatternEditor *editor;
    Widget binDirFinder;
    Widget sourceDirFinder;
} CreateDialog;

typedef struct // 152653 domain handling
{
  std::string Name;  // name of the domain
  int Group;         // group number, to identify coupling
  int Ratio;         // vector per frame ratio
  int ScrollTo;      // locked scroll position, -1 if unlocked
  int Updatews;      // update workspace results for MTD
} DomainInfo;


/** The PatToolApp contains all of the top level menus, the control
    area, the pattern editor area, and the status area. Prior to the
    introduction of the DMSDWindow for DMSD pattern editting, this
    class did not exist and the relevant contents were all in PTWindow
*/
class PatToolApp {
private:
    Widget m_appShell;		    	///< Application shell of window
    Widget m_mainForm;                  ///< main form area
    Widget m_windowForm;                ///< area that gets the pattern editor

    DialogContext m_dialog;

    EV_Comm *m_psetupComm;  	    	///< patternSetup invocation context

    bool m_bLeaveEditDialogs;           ///< 121184 07-30-2008 AE -- don't hide certain dialogs if true

    pUndoData m_undo;	    	    	///< Storage for undo/redo information

    // Top
    TopMenus *m_menus;	    	    	///< Menu-bar and pop-up menu widgets

    // Middle
    PatternControl * m_patternControl;  ///< not the Mark Edel widget, the container at the top of the tool.

    // Bottom
    evm_dashboard * idashboard;         ///< the bottom dashboard

     Cosmos::CapArea::Pointer m_capr;      ///< UDIG cap interface
     Cosmos::CapArea::Pointer m_cap_objf; ///< object finder subcap

     AliasmapEditor *m_ae;      ///< UDIG era dialogs
     PinsEditor *m_pe;
     DspEditor *m_de;
     SyncEditor *m_se;
     DefaultsEditor *m_fe;
     ScanEditor *m_ce;
     MtdEditor *m_mtd; // 152038

     std::vector <UIBlock *> m_uiblock; ///< container of uiblocks, for notification
     int16 m_senderid;                  ///< notification key
     udig_object_finder *m_objfinder;   ///< cap object finder
     udig_object_finder *m_wfTableFinder;
     aliasmap_finder *m_aliasMapFinder;

     //auto-fill vector callback
     static void autofill_callback( XtPointer, XtIntervalId );
     XtIntervalId m_fillid; // id returned from started timer

     HeaderDomainArray *m_global_headers; ///< header datas for loaded pattern, shared by all widgets
     simp_smfinder *m_smpinfinder;  ///< acesss to shard memory pinfinder
     simp_smfinder *m_smobjfinder;  ///< acesss to shard memory object finder
     simp_smfinder *m_smpinbfinder;  ///< acesss to shard memory pinfinder for buttons
     pm_cache *m_icons;  // icons to be used in the entire interface

    std::string m_pattern_name;  ///< central pattern name
    int m_reload_vector_pos;     ///< when reloading a pattern what vector should be displayed

    std::vector <DomainInfo> m_domaininfo; // 152653 domain handling
    int m_target_domain;   // 152038 for MTD single domain implementation

    bool isAccessible;

    // initialization routines
    void initTool();
    Widget m_comment_widget; // 151325
    static void cap_comment_map ( Widget comment_dialog, XtPointer client_data, XmAnyCallbackStruct * ); // 151325
    static void cap_comment_ok ( Widget comment_dialog, XtPointer client_data, XmAnyCallbackStruct * );  // 151325

    public:

        PatToolApp();               ///< make the whole thing
	~PatToolApp();  ///< novel concept, add a destructor!
        Widget GetShell() const { return m_appShell; }
        pUndoData * GetUndo() { return &m_undo;}
        void ClearUndoList();  // 152653 clears the global undo,redo
        EV_Comm *GetEvComm();
        PatternControl * GetPatternControl() { return m_patternControl;}
        Widget GetDash() { if (idashboard) return idashboard->GetWidget(EMV_D_CONTAINER); return NULL; }

        Cosmos::CapArea::Pointer GetCap() const { return m_capr; } ///< udig cap access
        Cosmos::CapArea::Pointer CapObjf() const { return m_cap_objf; }
        HeaderDomainArray *GetHeaderDomainArray();
        HeaderDataArray *GetHeaderDataArray(int domain);

        /// returns a pattern editor for a the active domain
	PatternEditor * GetPatternEditor(); // 152653 change API for MTD project
        /// returns a pattern editor for a specific domain
	PatternEditor * GetDomainPatternEditor( int domain_number ); // 152653 change API for MTD project

        /// get the pattern name displayed in the window's pattern: text field
        /// caller must XtFree returned string
        const char *GetPatName();

        /// Set the pattern name displayed in the window's pattern: text field
        void SetPatName(const char *name);
        void setPatMode ( const char* execmode_name);

        /// wrapper for the top menus
        void SetDirection(int moveVertical);
        void ClearConstrainToHeader();
        void CheckMenuDimming();

        /// wrapper for the pattern editor
        void ClearWindow(int badPattern = False);
        int AttachExistingPattern(const char *patName ); //152653 removed segmentNumber

        /// calls both editor trees regardless as to which (if any) are active
        void SetPatDispResource(const char *resource, XtArgVal value);
        DialogContext *GetDialog() { return &m_dialog; }

        void givePatDispFocus();

        EV_Comm * GetPsetupComm() { return m_psetupComm;}
        // dialogs
        void AbortDialogs(int leaveLogDialog);
        void FindPattern();
        void CapOpenPattern(const char * patName, int target_domain, bool force = false );
        int CapClonePattern(const char *cloneName); // sbadalya 151312 03-20-2015
        void CapRevertPattern(); // sbadalya 151322 03-20-2015
        void CapUnloadPattern(); // udig
        void CapDeletePattern(); // udig
        bool LeaveEditDialogs();            // 121184 07-30-2008 AE

        void ExamineAliasMap( const char * );

        // access to the top level menus
        void SetVerticalMotionToggle(int state);

        // generic global function
        void WatchCursor();
        void ResetCursor();
        void ResetWindowTitle();
        void PrintWindow();
        void Exit();

        /// access to the tool's dashboard
        void UpdateStatus (const  char* string );
        void AlertStatus (const  char* string );
        void ShowStatusBar( int ); // 86643


  void RegisterUiblock ( UIBlock *);
  int NumUiblock() const;
  UIBlock *GetUiblock( int );
  UIBlock *GetUiblock( const std::string &, int view=-1, int domain=-1 );
  void RemoveUiblock( Widget );
  void UiblockAction ( const std::string & ); // 149542 perform actions after an update
  void UiblockToDomain ( int domain_number ); // switch dialog blocks to a specific domain.

  void UiRegister ( int16 );

  AliasmapEditor *GetAliasmapEditor();  ///< udig
  PinsEditor *GetPinsEditor();
  DspEditor *GetDspEditor();
  SyncEditor *GetSyncEditor();
  DefaultsEditor *GetDefaultsEditor();
  ScanEditor *GetScanEditor();
  MtdEditor *GetMtdEditor();

  udig_object_finder *ObtainObjectFinder ( Widget parent );
  udig_object_finder *ObtainWfTableFinder ( Widget parent );
  aliasmap_finder *ObtainAliasMapFinder ( Widget parent );

  simp_smfinder *ButtonSMPinfinder ( UDigDialog *parent,  const char *seed, XtCallbackProc );
  simp_smfinder *ObtainSMPinfinder ( CapSheet *cash, int row, int col, const char *seed );
  simp_smfinder *ObtainSMObjfinder ( CapSheet *cash, int row, int col, int objtype, const char *seed );

  static void got_pattern(Widget widget, XtPointer client_data, XtPointer calldata );
  static void got_pins(Widget widget, XtPointer client_data, XtPointer calldata );  // for SMPinfinder
  static void got_object(Widget widget, XtPointer client_data, XtPointer calldata );  // for SMObjfinder

  // tasatrya, SPR155654, 02 June 2015, iNowVector
  bool FillCheck(int iNowVector=-1);  // check the servants to see it they need more data
  void StartFillTimer();   // start the timer to check for more servant data
  void PositionMediator ( Widget widget, int newposition ); // declares a view is looking at a new position

  pm_cache *GetIconsCache() const;  // return the object filled with icons.

  bool ReloadPattern( bool force=false, int target_domain = 0 ); // reload the currently viewed pattern from the pattern object.
  void ReloadWindow ( bool hrds, bool defs, bool scan, bool ukn );  // clear window for reload

  void SetReloadPosition ( int topvector ); ///< set position to scroll to onreload
  int GetReloadPosition () const; ///< get position to scroll to onreload

  void cap_comment_dialog( Widget parent );  // 151325 main api for object comment

  int NumDomains() const; //152038 number of domain names
  void ClearDomainNames();  //152038 clears domain names
  void AddDomainName( int domain_number, const std::string &name, int group_number, int domain_ratio ); //152038 push in domain names.
  void GetDomainName( int index, std::string &name ); //152038 return a domain name
  int GetDomainGroup( int index  ); //152038 return a domain group number
  int GetDomainRatio( int index  ); //152038 return a domain ratio number
  void SetDomainScrollTo ( int domain, int value );  // for locked scrolling
  int GetDomainScrollTo ( int domain );  // for locked scrolling
  void SetTargetDomain ( int target=0 );  //152038 set target domain index
  int GetTargetDomain() const;  //152038 get target domain index
  void StartUpdateWS ();   // 152653 start collecting votes for whether UpdateWorkspace is done.
  void SetUpdateWS ( int domain, int result );  // set results
  int GetUpdateWS ( int domain ) const;   //  domains updatews result, 0 = pass, >0 is the number of fails in the domain.
  int GetUpdateWSDone () const;  // has update workspace for all doamins completed?

  PatternEditor *SwitchToUndoDomain ( bool undo_or_redo ); // 152653

  void synchroscrollme ( int vector, int domain );  // 152653 mock close coupled scroll
  bool isMTDMode() const; // 152653  draw clear some lines

  void setDisplayAccessAllowed(bool show) { isAccessible = show; }; // sets if pattern is set to Private or not
  bool getDisplayAccessAllowed() { return isAccessible; }; // gets if pattern is set to private or no  
  void updateAccessDisplay(); // updates display based on if pattern object privacy is set to private or not
};



#endif // _PATTOOL_HXX_
