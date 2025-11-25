#ifndef EV_COMM_HXX
#define EV_COMM_HXX

/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.
	Module: EV_Comm.hxx  - trillium's answer to IPC
	Created: 10-22-90 Jim Ward 
	Purpose: 
	~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
	EV_Comm objects are used for Inter-Tool Communication. The EV_Comm object uses a
	parent <-> child model for comunication where the parent tool will usually create
	the EV_Comm object and the child tool will usually be passed the shmptr of the
	EV_Comm object on its command line via ARGV.  The data to be passed to the child
	is placed into the EV_Comm object by the Parent tool and the child tool accesses
	this data via methods to the EV_Comm object. Notification of new data is done via
	WindowNotify objects (one for parent and one for child) that reside inside the
	EV_Comm object.
	~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
	Example: 
	Performance: ... mildy interesting
	Bugs:	probably...
	Limitations & Side effects: Yes!
	Coding and Maintenance Information: See bugs
	History:
	~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
		10-23-90 jrw Initial version
		2/4/91 jrw changes for ETI Pattern Tool integration
                09-15-99 jhj LTXun04604: Added Enhanced Test Tool.
	~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

 ***************************************************************************/
#include <tr_typedefs.h>
#include <shmem_struct.h>
#include <primitives.h>
#include <sm_chrptr.hxx>
#include <window_notify.hxx>
#include <BaseSharedObject.hxx>
#include <array_typedefs.hxx>

class PatternLV;

/****************************************************************************
	ev_comm_dtype is special data type descriptor that describes the data type
	present in the custom_data shmptr. The parent tool would set this value via
	the set_custom_dtype method call prior to notifying the child tool.  The child
	tool would read this data type via the get_custom_dtype method to determine the
	type of data to be found in custom_data shmptr.

NOTE : if you change any of this array, there are other files that are effected.

  /vobs/ltx_mtp/evxa/EVX_Types.hxx  (has a mirrored array of tool enums, must be in sync )
  /vobs/ltx_ui/evxa/ProgramControl.cxx  ( has an array of tool names for tool enums ) 
  /vobs/ltx_mtp/mtplib/eal_client_test.cxx  ( test specific tool enums )
  /vobs/swtest/tsuites/coe/UC_COE_evxa/sqatest_program.cxx ( test specific tool enums )
  /vobs/ltx_ui/optool/optool.uic ( spawn tool with tool enum number )
  /vobs/src/include/EV_Comm.hxx    ( this file, these enums )
  /vobs/src/envif/EAL/enVaccessLib_Tool.cxx ( transport tool number to enVision )
  /vobs/src/4gl/class/comm/EV_Comm.cxx ( enVision handling from enum to spawn tool ) 

******************************************************************************/

enum EV_Comm_tool_ref // added 5-11-92 VG
{
	EVC_axis = 0,
	EVC_bin,
	EVC_config,
        EVC_dataviewer,
	EVC_device,
	EVC_error,
	EVC_expr,
	EVC_flow,
	EVC_hardware,
	EVC_levels,
	EVC_log,
	EVC_method,
	EVC_microflow,
        EVC_objectmanager,
	EVC_operator,
	EVC_pattern,
	EVC_pattern_edit,
	EVC_photo_edit,
	EVC_plot_data,
	EVC_plot_view2d,
	EVC_pseq,
	EVC_spec,
	EVC_test,
	EVC_trigger,
	EVC_vary,
	EVC_wf_capture,
        EVC_wafer,
	EVC_waveform,
	EVC_wfcell,
        EVC_pinstate,
        EVC_margin,
        EVC_expr_context,
	EVC_break,    // LTXsj22102, 7-17-98 VG
	EVC_memory,
	EVC_bitmap, // LTXsj22493 9-9-98 VG
        EVC_etest,
        EVC_reserved, // used to spawn xterm... 
        EVC_pattern_debug, //74288 add pattern debug tool enum 5-28-03 VG 
        EVC_gdt, // 107227 6-17-06 VG
	EVC_psetup, //  111292 11-20-2006 MEM
	EVC_ide, // 116002 2007-09-07 MEM
        EVC_spare_09,
        EVC_spare_10,
	EVC_null,
	EVC_awt,  //128415
	EVC_smcplus,
        EVC_last_tool
};

#define EV_MAX_TOOLNAMES EVC_last_tool + 1

enum  ev_comm_dtype {
	EV_COMM_DTYPE_START = -1,
	EV_PIN_GROUP_EXPR,      // custom_data is pin expression shmptr.
	EV_LOG_DATA,            //   "     "   is log object shmptr.
	EV_PLOT_DATA,           //   "     "   is plot object shmptr. (this may change in future)
	EV_EXPR,                //   "     "   is expression object shmptr.
	EV_SUPERPAT,            //   "     "   is super pattern object shmptr.
	EV_FLOW_NODE_DATA,      //   "     "   is flow node object shmptr.
	EV_COMM_DTYPE_END
};


class EV_Comm_Container : public BaseSharedObject
{                
protected:
  EV_CommArray CommArray; // array of comm objects
  time_t last_save_time;  // last time the program was saved, saved as
  time_t last_load_time;  // last time a load/overlay occured
  time_t last_comm_time;  // last time a comm object was created
  
public:
  EV_Comm_Container();
  ~EV_Comm_Container();
  
  // number of comm objects in the container   
  int num_comm();
  
  // get access to elements in the internal array
  EV_Comm* get_comm( int );   
  EV_Comm* lookup_comm ( signed int ); // find by child window id

  // create a comm object for use in enVision tools.
  EV_Comm* alloc_comm( EV_Comm *paren, long ResourceId, EV_Comm_tool_ref usetool, BaseSymbol *bs = NULL );  
  
  // get and add parent to an EV_Comm object
  EV_Comm* reparent_comm( EV_Comm *newparen, long ResourceId, EV_Comm_tool_ref usetool );  
  
  // done with comm object 
  void dealloc_comm(EV_Comm*);
  
  // sent client message to all EV_Comm objects that have tools spawned.
  void broadcast ( int16,int16,int16,int16);
  
  void set_load_time (); 
  void set_save_time (); 
  void set_comm_time (); 

  void DumpDebug();

};


class EV_Comm : public BaseSharedObject
{                
  protected:
	int child_pid;          // process id of child tool (NOT USED CURRENTLY)
	ev_comm_dtype dtype;    // data type of custom_data shmptr. (see above)
	BaseSharedObjectPtr custom_data;   // shmptr to custom data
	long parent_wid;        // parent tool X window ID (created during contruction)
	long child_wid;	        // child tool  X window ID (entered via register_child method)
	long child_top_wid;	// child tool top X window ID ( used for iconing and raising ) 6-11-92 VG
	long parent_top_wid;	// parent tool top X window ID ( used reverse-popping ) 6-25-92 VG
	sm_chrptr tool_name;    // name of child tool (used for spawning via Unix system call)
	sm_chrptr object_name;  // name of enVision object (used for SUB PATTERN NAME for pattern tool)
	BaseSharedObjectPtr object_ptr; // enVision object - usually either an Expr or BaseSymbol
	ev_type object_type;    // type of enVision object
	WindowNotify parent_wn; // used to notify parent to initiate cursor change back from Watch.
	WindowNotify child_wn;  // used to notify child for object change or death of parent (Quit).
	boolean pending_child;  // used to indicate a child has been spawned and if TRUE will prevent
                                //  another child from being spawned. When the child registers	
				//  with the parent, this flag will be reset.
       int uif_arg1;            // uif accessable integer arguments added 6-21-93 VG 
       int uif_arg2;            // To begin work on the "super comm" philisophy...
       int uif_arg3;            // the use of these three is undefined, should be app specific.
       sm_chrptr uif_optarg1;   // next string after toolname such as adapterboard(pkgtool), waveform(patseq), threads(patseq)...
       sm_chrptr uif_optarg2;   // such as sermapname, timeref, tag, syncname...
       sm_chrptr uif_optarg3;   // extra
       char do_unicon;          // 10-22-93 VG for xdefault control of uniconning child tools
       int usage_count;         // how many tool register with this comm object.
       int view_site;           // what site the tool is viewing, 8-12-94 VG
       EV_CommPtr iparent_comm; // to establish the relationship between EV_Comm objects 
  
  public:


       EV_Comm(long wid);      // CONTRUCTOR (pass in X window ID of parent tool)
       EV_Comm(long wid, BaseSymbol *bs);      // CONTRUCTOR (pass in X window ID of parent tool and pointer to obj)

       ~EV_Comm();	            // DESTRUCTOR

	void 	set_child_pid 	(int pid);  // sets Unix process ID of child

	int 	get_child_pid 	();         // gets Unix process ID of child

	void 	set_child_wid 	(long wid); // sets X Window ID of child

	long 	get_child_wid 	();         // gets X Window ID of child

	void	set_parent_wid	(long wid); // sets X Window ID of parent (called during construction)

	long	get_parent_wid	();         // gets X Window ID of parent

	void	set_custom_dtype(ev_comm_dtype type_data); // sets custom data type for custom_data

	ev_comm_dtype get_custom_dtype();   // gets custom data type for custom_data

	void	set_custom_data	(const BaseSharedObject *cdata); // sets the shmptr for custom_data

	BaseSharedObject* get_custom_data();  // gets shmptr for custom_data

	void	set_tool_name (const char *toolname); // sets child tool name (used in spawning child tool)

	void	set_tool_name ( EV_Comm_tool_ref toolname_enum ); // sets child tool name (used in spawning child tool)
	void	set_tool_name ( ev_type type ); // sets child tool name (used in spawning child tool)

	char 	*get_tool_name	();         // gets tool name string

	void	set_object_name	(char *objname); // sets enVision object name 

	boolean set_object_ptr(const BaseSharedObject *objectptr);  // set object usually to a BaseSymbol

	BaseSharedObject* get_object_ptr();  // get shmptr tp enVision object

	void	set_object_type (ev_type objecttype); // sets ev_type of enVision object

	void	notify_parent   (   // Notifies parent tool via WindowNotify
	                        int16 p1, // Uses ev_action in arg P1 as notify action (tr_typedefs.h)
                                          // Example: EV_CHANGE_CURSOR
                                int16 p2= -1,  // uncommitted
                                int16 p3 = -1, // uncommitted 
                                int16 p4 = -1  // uncommitted		
                            );

	void	notify_child    (   // Notifies child tool via WindowNotify
                                int16 p1, // Uses ev_action in arg P1 as notify action (tr_typedefs.h)
                                          // Examples: EV_CHANGE, EV_QUIT
                                int16 p2 = -1, // uncommitted
                                int16 p3 = -1, // uncommitted
                                int16 p4 = -1  // uncommitted		
                            );

	void	register_child (long wid);  // register the child tools X window ID.

	void	unregister_child(long wid); // unregister the child tools X window ID.

	pid_t	spawn_child_no_obj();       // spawn the child tool but with no objects present

	pid_t	spawn_child  (   // spawn the child tool
                                char *toolname,    // name of child tool
                                char *objectname,  // name of enVision object
                                ev_type objecttype // type of enVision object
                             );

	pid_t	spawn_child  (   // spawn the child tool
                              const BaseSharedObject *object // assumes toolname present already
                            );

	void	kill_child      (); // notify the child tool to EV_QUIT (die)

	void	change_object   (); // notify the child tool to EV_CHANGE objects 
                                // (assumes new object in EV_Comm already)


	boolean	change_object   (   // notify child tool to EV_CHANGE objects
                                char *objectname // pass in new object name	
                            );
	boolean	change_object   (   // notify child tool to EV_CHANGE objects
                                const BaseSharedObject *objectptr // pass in new object pointer	
                            );

	pid_t examine_object  (   // spawn child tool and pass object  OR If child tool
                                // already exists, THEN just notify child tool to
                                // change object. 
                                char *objectname, // name of new object
                                ev_type obj_type  // type of new object
                            );

	pid_t examine_object  ( );  
				 // spawn child tool OR If child tool already
                                 // exists, THEN just notify child tool to
                                 // change object. 
				 // Note (diana): this use to take a shmptr arg which
				 // was new custom data -- users of this API have to 
				 // make two separate calls now -- one to set the
				 // new custom data and then this one.

    pid_t examine_object    (const BaseSymbol *objectptr);
    pid_t examine_object    (const Expr *objectptr);
    pid_t examine_object    (const PatternLV *objectptr);
				// spawn child tool and pass object
				// pointer, OR if child tool already
				// exists, THEN notify child tool to
				// change object.

        void pop_child ( void *dp );  // brings child tool to top of window stack 5-14-92 VG
        void pop_parent ( void *dp ); // brings parent tool to top of window stack 5-14-92 VG
        void un_icon_child (); // un-icons child, if iconed 6-11-92 VG
        void set_child_top_wid ( long value ); // 6-11-92 VG
        void set_parent_top_wid ( long value ); // 6-25-92 VG
        long get_child_top_wid ( ); // 6-11-92 VG
        long get_parent_top_wid ( ); // 6-25-92 VG
        void set_child_wids ( long client_wid, long top_wid ); // setm both 6-11-92 VG

        void set_uif1 ( int value ); // uif accessable integer arguments 6-21-93 VG 
        void set_uif2 ( int value );
        void set_uif3 ( int value );
        int get_uif1 ();
        int get_uif2 ();
        int get_uif3 ();

        void set_opt_uif1(const char *optStr);
        const char *get_opt_uif1();
        const char *get_opt_uif2();
        const char *get_opt_uif3();

        void inc_usage_count();
        void dec_usage_count();
        int get_usage_count();
        void destruct_object();

        void set_view_site ( int site_number=0 );  // multisite testing, 8-12-94 VG
        int get_view_site ();
	enum PureEnum {
		PURIFY,
		PURECOV,
		QUANTIFY,
		NONE
	};
        void DumpDebug();
        static const char *EV_Comm_tool_refName(EV_Comm_tool_ref toolname_enum );
        void reparent_wid (long wid);  
        void set_parent_comm ( EV_Comm * );
        EV_Comm *get_parent_comm();
    private:
    pid_t examine_object    (const BaseSharedObject *objectptr);
  
};
#endif
