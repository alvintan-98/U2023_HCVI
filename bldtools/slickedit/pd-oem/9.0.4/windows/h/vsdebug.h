#ifndef VS_DEBUG_H
#define VS_DEBUG_H

#include "vsdecl.h"


///////////////////////////////////////////////////////////////////////////
// Constants and flags
///////////////////////////////////////////////////////////////////////////

// event handling flags
#define VSDEBUG_EVENT_SUSPEND_ALL       0x0001
#define VSDEBUG_EVENT_SUSPEND_THREAD    0x0002
#define VSDEBUG_EVENT_GOTOPC            0x0004
#define VSDEBUG_EVENT_STOP              0x0008

// constants for debugging support options
// by default these are ALL on.
#define VSDEBUG_OPTION_SUPPORT_HOTSWAP        0x1
#define VSDEBUG_OPTION_CONFIRM_DIRECTORY      0x2


///////////////////////////////////////////////////////////////////////////
// "C" API entry points
///////////////////////////////////////////////////////////////////////////

/**
 * Initialize the debugger library and prepare to connect to
 * one or more debugging sessions.
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI vsDebugInitialize();

/**
 * Close all existing debugging sessions, and free all memory
 * and files associated with the debugging session.
 */
EXTERN_C void VSAPI vsDebugFinalize();


///////////////////////////////////////////////////////////////////////////
// Slick-C entry points
///////////////////////////////////////////////////////////////////////////

/**
 * Display the version of the vsdebug.dll
 */
EXTERN_C void VSAPI vsdebug_version();
/**
 * Initialize the debugger library and prepare to connect to
 * one or more debugging sessions.
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_initialize();
/**
 * Close all existing debugging sessions, and free all memory
 * and files associated with the debugging session.
 */
EXTERN_C void VSAPI dbg_finalize();

/**
 * Run java application from within the editor, using the
 * JNI interface to invoke the application.
 * <P>
 * Note that this function causes the application to be
 * executed in the same process space in a virtual machine
 * linked with the vsdebug.dll.  If the virtual machine
 * crashes, throws an unhandled exception, hangs, or is
 * terminated abnormally, it takes the editor down with it.
 * <P>
 * This function will most likely be removed before we ship.
 *
 * @param class_path      Class file or Jar file path for VM
 * @param server_name     Name of server
 * @param port            Port to connect at
 * @param class_name      Name of class application
 * @param entry_point     entry point within class (usually "main")
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_start_java_session(VSPSZ class_path,VSPSZ server_name,
                                          VSPSZ port,VSPSZ class_name,
                                          VSPSZ entry_point);

/**
 * Update the debugger class browser tree with the
 * information retrieved by the debugger system.
 * The list has three columns:
 * <UL>
 * <LI>Class name
 * <LI>Outer class name (or package name)
 * <LI>Class status (loaded, prepred, unloaded)
 * </UL>
 *
 * @param tree_wid        window ID of tree control
 * @param tree_index      Index of tree control to update under
 * @param class_path      Path to members under class to expand
 * @param hide_system     Hide system classes
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_update_class_tree(int tree_wid,int tree_index,VSPSZ class_path,int hide_system);
/**
 * Update the list of classes with the information retrieved by
 * the debugger system.  The classes are inserted with their names only.
 *
 * @param list_wid        window ID of tree control
 * @param parent_class    (optional) last classes that derive from a this class
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_update_class_list(int list_wid, VSPSZ parent_class);
/**
 * Update the thread groups tree with the information
 * retrieved by the debugger system.
 *
 * @param tree_wid        window ID of tree control
 * @param tree_index      tree index to insert under (TREE_ROOT_INDEX)
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_update_group_tree(int tree_wid,int tree_index);
/**
 * Update the list of threads in the system.
 * The thread tree has four columns:
 * <UL>
 * <LI>Thread name
 * <LI>Group name
 * <LI>Thread status
 * <LI>Thread State
 * </UL>
 *
 * @param tree_wid        window ID of the tree control
 * @param tree_index      tree index to insert under (TREE_ROOT_INDEX)
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_update_thread_tree(int tree_wid,int tree_index);
/**
 * Update a list of suspended threads
 *
 * @param list_wid        List control window ID
 * @param only_suspended  Only included suspended threads?
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_update_thread_list(int list_wid, int only_suspended);
/**
 * Update the list of functions on the current stack frame.
 * Each entry has two columns:
 * <UL>
 * <LI>The method name with parameter list
 * <LI>The class name
 * </UL>
 *
 * @param tree_wid        window ID of tree control
 * @param tree_index      tree index to insert under (TREE_ROO_INDEX)
 * @param thread_id       thread ID to get stack dump for
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_update_stack_tree(int tree_wid,int tree_index,
                                         int thread_id);
/**
 * Update the list of functions in the stack dump.
 *
 * @param list_wid        List control to insert functions into
 * @param thread_id       thread ID to show stack dump for
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_update_stack_list(int list_wid,int thread_id);
/**
 * Update the list of local variables for the specified
 * stack frame within the given thread.
 * Each local has three columns:
 * <UL>
 * <LI>variable bitmap (variable or parameter)
 * <LI>local variable name
 * <LI>value of variable
 * </UL>
 *
 * @param tree_wid        window ID of tree control
 * @param tree_index      Index to insert under (TREE_ROOT_INDEX)
 * @param thread_id       Thread ID to look at stack for
 * @param frame_id        ID of Stack frame to inspect
 * @param local_path      (optional) position to start updating tree at
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_update_locals_tree(int tree_wid,int tree_index,
                                          int thread_id,int frame_id,VSPSZ local_path);
/**
 * Update the list of members of the current class for
 * the specified stack frame within the given thread.
 * Each entry has three columns:
 * <UL>
 * <LI>bitmap (variable or group)
 * <LI>name of variable
 * <LI>class name
 * <LI>value of variable (editable)
 * </UL>
 *
 * @param tree_wid        window ID of tree control
 * @param tree_index      index to insert under (TREE_ROOT_INDEX)
 * @param thread_id       thread ID to inspect
 * @param frame_id        stack frame ID to get members in
 * @param member_path     (optional) position to start updating tree at
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_update_members_tree(int tree_wid,int tree_index,
                                           int thread_id,int frame_id,VSPSZ member_path);
/**
 * Update the display of auto-watched variables.
 * Each variable has two columns:
 * <UL>
 * <LI>Name
 * <LI>Value
 * </UL>
 *
 * @param tree_wid        window ID of tree control
 * @param tree_index      Index to insert variables at (TREE_ROOT_INDEX)
 * @param thread_id   index of thread
 * @param frame_id    index of stack frame
 * @parma autovar_path    (optional) position to start updating tree at
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_update_autos_tree(int tree_wid,int tree_index,
                                         int thread_id,int frame_id,
                                         VSPSZ autovar_path);
/**
 * Update the display of manually-watched variables.
 * Each variable watch has two columns:
 * <UL>
 * <LI>Name
 * <LI>Value
 * </UL>
 *
 * @param tree_wid        window ID of tree control
 * @param tree_index      Index to insert variables at (TREE_ROOT_INDEX)
 * @param thread_id       index of thread
 * @param frame_id        index of stack frame
 * @param tab_number      which tree tab the watch belongs to
 * @parma watch_path      (optional) position to start updating tree at
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_update_watches_tree(int tree_wid,int tree_index,
                                           int thread_id, int frame_id,
                                           int tab_number, VSPSZ watch_path);

/**
 * Update the display of currently set breakpoints.
 * Each breakpoint has four columns:
 * <UL>
 * <LI>Class
 * <LI>Method
 * <LI>File
 * <LI>Line
 * </UL>
 *
 * @param tree_wid        window ID of tree control
 * @param tree_index      Index to insert variables at (TREE_ROOT_INDEX)
 * @param rel_dir         Show breakpoint file names relative to this directory
 * @param pic_enabled     bitmap to display for an enabled breakpoint
 * @param pic_disabled    bitmap to display for a disabled breakpoint
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_update_breakpoints_tree(int tree_wid,int tree_index, VSPSZ rel_dir,
                                               int pic_enabled, int pic_disabled);

/**
 * Update the display of currently set exception breakpoints.
 * Each exception breakpoint has two columns:
 * <UL>
 * <LI>Class name
 * <LI>Thrown, Caught, or Uncaught
 * </UL>
 *
 * @param tree_wid        window ID of tree control
 * @param tree_index      Index to insert variables at (TREE_ROOT_INDEX)
 * @param pic_enabled     bitmap to display for an enabled breakpoint
 * @param pic_disabled    bitmap to display for a disabled breakpoint
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_update_exceptions_tree(int tree_wid,int tree_index,
                                              int pic_enabled, int pic_disabled);

/**
 * Update the list of registers and register values
 *
 * @param tree_wid        window ID of tree control
 * @param tree_index      tree index to insert under (TREE_ROOT_INDEX)
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_update_registers_tree(int tree_wid,int tree_index);

/**
 * Update the memory region being monitored.
 *
 * @param tree_wid        window ID of tree control
 * @param tree_index      tree index to insert under (TREE_ROOT_INDEX)
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_update_memory_tree(int tree_wid,int tree_index);

/**
 * Update the editor controls with the stack information
 *
 * @param thread_id       Thread ID to look at stack for
 * @param frame_id        ID of Stack frame to inspect
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_update_editor_stack(int thread_id, int frame_id);
/**
 * Update the editor controls with the breakpoints
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_update_editor_breakpoints();
/**
 * Indicate that all the views need to be refreshed.
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_invalidate_views();
/**
 * Turn off debugging mode everywhere
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_clear_editor();

/**
 * Initialize the JDWP connection to the virtual machine
 *
 * @param host_name       Name of host to connect to.  If the host name is the empty
 *                        string, assume 'localhost'.  In the future, it may also attempt
 *                        to get a shared memory connection when appropriate instead of
 *                        using the standard sockets to connect.
 * @param port_number     socket port number to connect to.  Default is 8000.
 * @param arguments       arguments for program, not used here
 * @param timeout         Connection timeout in milliseconds
 * @param unused_path     Unused JRE path variable
 * @param unused_args     Unused JRE arguments variable
 *
 * @return 0 on success, <0 on error.
 *
 * @example To connect to the local host on port 8000 with a 10 second timeout.
 * <PRE>
 *    int status=dbg_jdwp_initialize('',8000,10,0,0);
 *    if (status) {
 *       return(status);
 *    }
 * </PRE>
 */
EXTERN_C int VSAPI dbg_jdwp_initialize(VSPSZ host_name,VSPSZ port_number,VSPSZ arguments,int timeout,VSPSZ unused_path,VSPSZ unused_args);
/**
 * Close the JDWP connection and shut down the virtual machine.
 *
 * @return 0 on success, <0 on error.
 *
 * @example To shut down the connection to the virtual machine:
 * <PRE>
 *    dbg_jdwp_finalize();
 * </PRE>
 */
EXTERN_C int VSAPI dbg_jdwp_finalize();
/**
 * Get the version information for the debugger.
 *
 * @param description     Description of debugger implementation and version
 * @param major_version   Major version number
 * @param minor_version   Minor version number
 * @param runtime_version Version of Java Runtime Environment
 * @param debugger_name   Name of debugger
 *
 * @return 0 on success, <0 on error.
 *
 * @example To get the version information for the debugger:
 * <PRE>
 *    _str description;
 *    _str major_version;
 *    _str minor_version;
 *    _str runtime_version;
 *    _str debugger_name;
 *    dbg_jdwp_version(description,major_version,minor_version,runtime_version,debugger_name);
 * </PRE>
 */
EXTERN_C int VSAPI dbg_jdwp_version(VSHREFSTR description,
                                    VSHREFSTR major_version,
                                    VSHREFSTR minor_version,
                                    VSHREFSTR runtime_version,
                                    VSHREFSTR debugger_name);
/**
 * Update the list of classes loaded by the virtual machine.
 *
 * @return 0 on success, <0 on error
 *
 * @example
 * <PRE>
 * status=dbg_jdwp_update_classes()
 * if (status) {
 *    return(status)
 * }
 */
EXTERN_C int VSAPI dbg_jdwp_update_classes();
/**
 * Update the items under a class recursively.  This includes
 * methods, static members, fields, and parent classes.
 *
 * @param class_path    List of class ID's and field ID's to expand
 *
 * @return 0 on success, <0 on failure
 */
EXTERN_C int VSAPI dbg_jdwp_expand_class(VSPSZ class_path);
/**
 * Update the methods under a class.
 *
 * @param class_id      index of class in class table
 *
 * @return 0 on success, <0 on failure
 */
EXTERN_C int VSAPI dbg_jdwp_expand_methods(int class_id);
/**
 * Update the fields under a class.
 *
 * @param class_id      index of class to get fields of
 *
 * @return 0 on success, <0 on failure
 */
EXTERN_C int VSAPI dbg_jdwp_expand_fields(int class_id);
/**
 * Modify the value of the specified field of the specified class.
 *
 * @param field_path      path to field to modify
 * @param new_value       value to set variable to
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_jdwp_modify_field(VSPSZ field_path, VSPSZ new_value);
/**
 * Update the nested classes under a class.
 *
 * @param class_id      index of class to get fields of
 *
 * @return 0 on success, <0 on failure
 */
EXTERN_C int VSAPI dbg_jdwp_expand_nested(int class_id);
/**
 * Update the parent classes under a class.
 *
 * @param class_id      index of class to get fields of
 *
 * @return 0 on success, <0 on failure
 */
EXTERN_C int VSAPI dbg_jdwp_expand_parents(int class_id);

/**
 * Stop the virtual machine and terminate execution.
 *
 * @param exit_code       exit code for halted executable
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_jdwp_terminate(int exit_code);
/**
 * Detach from the virtual machine and leave the application running.
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_jdwp_detach();
/**
 * Reload the given module into the interpreter and continue debugging.
 *
 * @param file_names      Modules (class files) to reload
 * @param options         System-specific options
 */
EXTERN_C int VSAPI dbg_jdwp_reload(VSPSZ file_names, int options);
/**
 * Get the user and system class paths for this debugging session.
 *
 * @param cwd             Set to the base directory or working directory
 * @param user            Set to user class path, delimited by newlines
 * @param sys             Set to boot class path, delimited by newlines
 *
 * @return 0 on success, <0 on error
 */
EXTERN_C int VSAPI dbg_jdwp_get_paths(VSHREFSTR cwd, VSHREFSTR user, VSHREFSTR sys);
/**
 * Suspend the virtual machine, or a specific thread
 * within the virtual machine.
 *
 * @param thread_id       (optional) "0" to suspend all threads, otherwise, a
 *                        specific thread to suspend.
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_jdwp_suspend(int thread_id=0);
/**
 * Continue execution of the virtual machine, or a specific thread
 * within the virtual machine.
 *
 * @param thread_id       (optional) "0" to continue all threads, otherwise, a
 *                        specific thread to continue.
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_jdwp_continue(int thread_id=0);
/**
 * Interrupt the execution of a specific thread.
 *
 * @param thread_id       specific thread to interrupt
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_jdwp_interrupt(int thread_id);
/**
 * Update the stack trace for the indicated thread
 *
 * @param thread_index  Thread ID to update stack for
 *
 * @return 0 on success, <0 on error.
 *
 * @example
 * <PRE>
 * int thread_id=dbg_get_cur_thread();
 * status=dbg_jdwp_update_stack(thread_id);
 * if (status) {
 *    return(status);
 * }
 * </PRE>
 */
EXTERN_C int VSAPI dbg_jdwp_update_stack(int thread_id);
/**
 * Update the list of threads running in the virtual machine
 *
 * @return 0 on success, <0 on error.
 *
 * @example
 * <PRE>
 * status=dbg_jdwp_update_threads();
 * if (status) {
 *    return(status);
 * }
 * </PRE>
 */
EXTERN_C int VSAPI dbg_jdwp_update_threads();
/**
 * Update the three of thread groups in the virtual machine
 *
 * @return 0 on success, <0 on error.
 *
 * @example
 * <PRE>
 * status = dbg_jdwp_update_threadgroups()
 * if (status) {
 *    return(status);
 * }
 * </PRE>
 */
EXTERN_C int VSAPI dbg_jdwp_update_threadgroups();
/**
 * Update the names of threads and thread groups in the virtual machine.
 * You must update the threads and thread groups first.
 *
 * @return 0 on success, <0 on error.
 *
 * @example
 * <PRE>
 * status = dbg_jdwp_update_threadnames()
 * if (status) {
 *    return(status);
 * }
 * </PRE>
 *
 * @see dbg_jdwp_update_threads
 * @see dbg_jdwp_update_threadgroups
 */
EXTERN_C int VSAPI dbg_jdwp_update_threadnames();
/**
 * Update the status flags of all threads in the virtual machine.
 * You must update the threads first.
 *
 * @return 0 on success, <0 on error.
 *
 * @example
 * <PRE>
 * status = dbg_jdwp_update_threads()
 * if (status) {
 *    return(status);
 * }
 * status = dbg_jdwp_update_threadstates()
 * if (status) {
 *    return(status);
 * }
 * </PRE>
 *
 * @see dbg_jdwp_update_threads
 */
EXTERN_C int VSAPI dbg_jdwp_update_threadstates();
/**
 * Update the local variables for the specified stack
 * frame in the specified thread.
 *
 * @param thread_id       index of thread in table
 * @param frame_id        index of frame in thread's stack
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_jdwp_update_locals(int thread_id,int frame_id);
/**
 * Expand the local variable at the given local variable path
 * for the specified stack frame in the specified thread.
 *
 * @param thread_id       index of thread in table
 * @param frame_id        index of frame in thread's stack
 * @param local_path      path to local variable to expand
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_jdwp_expand_local(int thread_id,int frame_id,VSPSZ local_path);
/**
 * Modify the value of the specified local variable
 * in the specified stack frame in the specified thread.
 *
 * @param thread_id       index of thread in table
 * @param frame_id        index of frame in thread's stack
 * @param local_path      path to local variable to expand
 * @param new_value       value to set variable to
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_jdwp_modify_local(int thread_id,int frame_id,
                                         VSPSZ local_path, VSPSZ new_value);

/**
 * Update the list of fields in the current class
 * for the specified stack frame in the specified thread.
 *
 * @param thread_id       index of thread in table
 * @param frame_id        index of frame in thread's stack
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_jdwp_update_members(int thread_id,int frame_id);
/**
 * Expand the member variable at the given member variable path
 * for the specified stack frame in the specified thread.
 *
 * @param thread_id       index of thread in table
 * @param frame_id        index of frame in thread's stack
 * @param member_path     path to member variable to expand
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_jdwp_expand_member(int thread_id,int frame_id,VSPSZ member_path);
/**
 * Modify the value of the specified member variable
 * in the specified stack frame in the specified thread.
 *
 * @param thread_id       index of thread in table
 * @param frame_id        index of frame in thread's stack
 * @param local_path      path to local variable to expand
 * @param new_value       value to set variable to
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_jdwp_modify_member(int thread_id,int frame_id,
                                          VSPSZ member_path, VSPSZ new_value);

/**
 * Update the watched variables for the specified stack
 * frame in the specified thread.
 *
 * @param thread_id       index of thread in table
 * @param frame_id        index of frame in thread's stack
 * @param tab_number      which set of watches to update [1-4]
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_jdwp_update_watches(int thread_id,int frame_id,int tab_number);
/**
 * Expand the watched variable at the given variable path
 * for the specified stack frame in the specified thread.
 *
 * @param thread_id       index of thread in table
 * @param frame_id        index of frame in thread's stack
 * @param watch_path      path to watched variable to expand
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_jdwp_expand_watch(int thread_id,int frame_id,VSPSZ watch_path);
/**
 * Modify the value of the specified watch expression
 * in the specified stack frame in the specified thread.
 *
 * @param thread_id       index of thread in table
 * @param frame_id        index of frame in thread's stack
 * @param watch_path      path to local variable to expand
 * @param new_value       value to set variable to
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_jdwp_modify_watch(int thread_id,int frame_id,
                                         VSPSZ watch_path, VSPSZ new_value);
/**
 * Update the watched variables for the specified stack
 * frame in the specified thread.
 *
 * @param thread_id       index of thread in table
 * @param frame_id        index of frame in thread's stack
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_jdwp_update_autos(int thread_id,int frame_id);
/**
 * Expand the watched variable at the given variable path
 * for the specified stack frame in the specified thread.
 *
 * @param thread_id       index of thread in table
 * @param frame_id        index of frame in thread's stack
 * @param autovar_path    path to watched variable to expand
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_jdwp_expand_autovar(int thread_id,int frame_id,VSPSZ autovar_path);
/**
 * Modify the value of the specified auto watch expression
 * in the specified stack frame in the specified thread.
 *
 * @param thread_id       index of thread in table
 * @param frame_id        index of frame in thread's stack
 * @param watch_path      path to local variable to expand
 * @param new_value       value to set variable to
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_jdwp_modify_autovar(int thread_id,int frame_id,
                                          VSPSZ autovar_path, VSPSZ new_value);

/**
 * Step out of the current function and back into the
 * calling function.
 *
 * @param thread_id       Thread ID to step
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_jdwp_step_out(int thread_id);
/**
 * Step over the current statement or function call.
 *
 * @param thread_id       Thread ID to step
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_jdwp_step_over(int thread_id);
/**
 * If the next statement is a function call, step into the function,
 * otherwise, step to the next simple statement.
 *
 * @param thread_id       Thread ID to step
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_jdwp_step_into(int thread_id);
/**
 * Step by the minimal amount possible, for C++, this means step
 * into the assembly code for a statement.
 *
 * @param thread_id       Thread ID to step
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_jdwp_step_instr(int thread_id);
/**
 * If the next statement is a function call, step into the function,
 * even if it is a builtin or runtime function, otherwise, step to
 * the next simple statement.
 *
 * @param thread_id       Thread ID to step
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_jdwp_step_deep(int thread_id);

/**
 * Disable the given breakpoint
 *
 * @param breakpoint_id       Breakpoint to disable
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_jdwp_disable_breakpoint(int breakpoint_id);
/**
 * Enable the given breakpoint
 *
 * @param breakpoint_id       Breakpoint to enable
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_jdwp_enable_breakpoint(int breakpoint_id);
/**
 * Probe if a breakpoint can be set on the given line and return the
 * corrected line, file, class, and method that the breakpoint would
 * be placed at.
 *
 * @param class_name    name of class breakpoint is in
 * @param method_name   name of function breakpoint is in
 * @param file_name     name of file breakpoint is in
 * @param line_number   line number in file breakpoint is in
 *
 * @return "fixed" line number >0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_jdwp_probe_breakpoint(VSPSZ class_name,VSPSZ method_name,
                                             VSPSZ file_name, int line_number);

/**
 * Disable the given exception
 *
 * @param exception_id       Exception to disable
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_jdwp_disable_exception(int exception_id);
/**
 * Enable the given exception
 *
 * @param exception_id       Exception to enable
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_jdwp_enable_exception(int exception_id);

/**
 * Handle the next event from the virtual machine's event queue.
 * This function returns '0' if the event was handled and disposed of.
 * Otherwise, it will return '1', indicating that you need to
 * handle the event yourself.
 *
 * @param event_kind      (reference) kind of event, including:
 *                        <UL>
 *                        <LI>"step"
 *                        <LI>"breakpoint"
 *                        <LI>"frame_pop"
 *                        <LI>"exception"
 *                        <LI>"user"
 *                        <LI>"thread_start"
 *                        <LI>"thread_stop"
 *                        <LI>"class_prepare"
 *                        <LI>"class_unload"
 *                        <LI>"class_load"
 *                        <LI>"field_access"
 *                        <LI>"field_modify"
 *                        <LI>"catch"
 *                        <LI>"method_entry"
 *                        <LI>"method_exit"
 *                        <LI>"vm_start"
 *                        <LI>"vm_stop"
 *                        </UL>
 * @param event_flags     (reference) Event handling flags, what needs updating?
 *                        <UL>
 *                        <LI>VSDEBUG_EVENT_SUSPEND_ALL
 *                        <LI>VSDEBUG_EVENT_SUSPEND_THREAD
 *                        <LI>VSDEBUG_EVENT_GOTOPC
 *                        <LI>VSDEBUG_EVENT_CHANGE_THREAD
 *                        <LI>VSDEBUG_EVENT_UPDATE_CLASSES
 *                        <LI>VSDEBUG_EVENT_UPDATE_REGS
 *                        <LI>VSDEBUG_EVENT_UPDATE_MEMORY
 *                        <LI>VSDEBUG_EVENT_UPDATE_THREADS
 *                        <LI>VSDEBUG_EVENT_UPDATE_STACK
 *                        <LI>VSDEBUG_EVENT_UPDATE_VARS
 *                        </UL>
 * @param event_thread    (reference) ID of thread event occurred in
 * @param event_class     (reference) Class that event occurred in
 * @param breakpoint_id   (reference) ID of breakpoint for breakpoint events
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_jdwp_handle_event(VSHREFSTR event_kind,
                                         VSHREFINT event_flags,
                                         VSHREFINT event_thread,
                                         VSHREFSTR event_class,
                                         VSHREFINT breakpoint_id);

/**
 * Resolve the path to the given source file.
 * For Java, the searching is done by looking for source
 * files along the class path.  It will also check for
 * source files at directories one below the class path.
 *
 * @param file_name       source file name (with extension)
 * @param full_path       (reference) fully resolved, absolute path name
 *
 * @return 0 on success, <0 on error
 */
EXTERN_C int VSAPI dbg_jdwp_resolve_path(VSPSZ file_name,VSHREFSTR full_path);

/**
 * Parse a conditional expression in the current thread and frame.
 *
 * @param thread_id  current thread
 * @param frame_id   current stack frame
 * @param expr       expression to parse
 *
 * @return 0 if the expression evaluates to false, 1 for true, <0 on error.
 */
EXTERN_C int VSAPI
dbg_jdwp_eval_condition(int thread_id,int frame_id,VSPSZ expr);
/**
 * Parse an expression in the current thread and frame.
 *
 * @param thread_id  current thread
 * @param frame_id   current stack frame
 * @param expr       expression to parse
 * @param value      (reference) set to value of expression
 *
 * @return 0 on success, <0 on error evaluating.
 */
EXTERN_C int VSAPI
dbg_jdwp_eval_expression(int thread_id,int frame_id,VSPSZ expr,VSHREFVAR value);

/**
 * @return Return the index of current thread being inspected, 0 if not set.
 */
EXTERN_C int VSAPI dbg_get_cur_thread();
/**
 * Sets the current thread index as specified.
 *
 * @param thread_id  New current thread index
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_set_cur_thread(int thread_id);
/**
 * Sets the current thread index to the n'th suspended thread.
 *
 * @param thread_id  New current thread index
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_set_cur_suspended_thread(int thread_id);
/**
 * @param thread_id     index of thread to get current frame of
 *
 * @return Return the index of current stack frame, 0 if not set.
 */
EXTERN_C int VSAPI dbg_get_cur_frame(int thread_id);
/**
 * Sets the current frame index as specified.
 *
 * @param thread_id  Frame to set frame ID for
 * @param frame_id   New current frame index
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_set_cur_frame(int thread_id,int frame_id);
/**
 * @return Return the number of system registers.
 */
EXTERN_C int VSAPI dbg_get_num_registers();
/**
 * @return Return the number of classes in the class table
 */
EXTERN_C int VSAPI dbg_get_num_classes();
/**
 * @return Return the number of threads in the current running process.
 */
EXTERN_C int VSAPI dbg_get_num_threads();
/**
 * @return Return the number of suspended threads in the current process.
 */
EXTERN_C int VSAPI dbg_get_num_suspended();
/**
 * @return Return the number of frames on the stack for the current thread.
 */
EXTERN_C int VSAPI dbg_get_num_frames(int thread_id);
/**
 * @param thread_id   index of thread
 * @param frame_id    index of stack frame
 *
 * @return Return the number of locals on the stack for the current stack frame.
 */
EXTERN_C int VSAPI dbg_get_num_locals(int thread_id,int frame_id);
/**
 * @param thread_id   index of thread
 * @param frame_id    index of stack frame
 *
 * @return Return the number of field in 'this' for the current stack frame.
 */
EXTERN_C int VSAPI dbg_get_num_members(int thread_id,int frame_id);
/**
 * @return Return the number of watched variables.
 */
EXTERN_C int VSAPI dbg_get_num_watches();
/**
 * @return Return the number of auto-variables.
 *
 * @param thread_id   index of thread
 * @param frame_id    index of stack frame
 */
EXTERN_C int VSAPI dbg_get_num_autos(int thread_id, int frame_id);
/**
 * @return Return the number of breakpoints.
 */
EXTERN_C int VSAPI dbg_get_num_breakpoints();
/**
 * @return Return the number of exception breakpoints.
 */
EXTERN_C int VSAPI dbg_get_num_exceptions();
/**
 * @param class_id   index of class to get information for
 *
 * @return Return the number of fields in the specified class.
 */
EXTERN_C int VSAPI dbg_get_num_fields(int class_id);
/**
 * @param class_id   index of class in class table
 *
 * @return Return the number of methods in the specified class
 */
EXTERN_C int VSAPI dbg_get_num_methods(int class_id);

/**
 * Get the details about a register.
 *
 * @param reg_id     index of register in the register table
 * @param name       (reference) name of register
 * @param value      (reference) value stored in register
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_get_register(int reg_id,VSHREFSTR name,VSHREFSTR value);
/**
 * Set the value of a system register.
 *
 * @param reg_id     index of register in register table
 * @param value      new value to set register to
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_set_register(int reg_id, VSPSZ value);
/**
 * Get the basic information about the indicated class
 *
 * @param class_path    index path of class in class table
 * @param name          (reference) name of class
 * @param outer_class   (reference) outer class name
 * @param signature     (reference) signature of class (type)
 * @param file_name     (reference) source file that class is in
 * @param flags         (reference) bitset of DBG_FLAGS_
 * @param class_loader  (reference) class loader (not implemented)
 *
 * @return 0 on success, <0 on error
 */
EXTERN_C int VSAPI dbg_get_class(VSPSZ class_path,VSHREFSTR name,
                                 VSHREFSTR outer_class,VSHREFSTR signature,
                                 VSHREFSTR file_name,VSHREFINT flags,
                                 VSHREFSTR class_loader);
/**
 * Find the class with the given class name.
 *
 * @param class_name     name of class to look for
 * @param name_only      find first match using class name only
 * @param start_id       class ID to start searching at
 *
 * @return class ID > 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_find_class(VSPSZ class_name,int name_only,int start_id);
/**
 * Collapse the information below a specified class or class path
 *
 * @param class_path    class ID path to class to collapse.
 */
EXTERN_C int VSAPI dbg_collapse_class(VSPSZ class_path);
/**
 * Get the information about the field at the given index in the field table
 * of the given class.
 *
 * @param class_id  index of class in class table
 * @param field_id  index of field in field table of class
 * @param name      (reference) name of field
 * @param signature (reference) set to type of field
 * @param value     (reference) set to value of field
 * @param flags     (reference) set to bitset of DEBUG_MODEL_FLAGS_
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_get_field(int class_id,int field_id,VSHREFSTR name,
                                 VSHREFSTR signature,VSHREFSTR value,VSHREFINT flags);
/**
 * Set the value of a field in a class
 *
 * @param class_id   index of class in class table
 * @param field_id   index of field within class
 * @param value      (reference) new value of field
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_set_field(int class_id, int field_id, VSPSZ value);
/**
 * Get the details about a method of a class.
 *
 * @param class_id   index of class in class table
 * @param method_id  index of method in list of classes within specified class
 * @param name       (reference) name of method
 * @param class_name (reference) name of class
 * @param signature  (reference) parameters of method
 * @param return_type (reference) return type of method
 * @param file_name  (reference) source file containing this method
 * @param flags      (reference) bitset of DEBUG_MODEL_FLAG_*
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_get_method(int class_id,int method_id,
                                  VSHREFSTR name,VSHREFSTR class_name,
                                  VSHREFSTR signature,VSHREFSTR return_type,
                                  VSHREFSTR file_name,VSHREFINT flags);
/**
 * Get information about a nested types within a class
 *
 * @param class_id    index of class in class table
 * @param type_id     index of nested type within class
 * @param nested_type (reference) information about nested type
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_get_nested_type(int class_id, int type_id,
                                       VSHREFINT nested_id);
/**
 * Get the name of the specified interface implemented
 * by the given class.
 *
 * @param class_id   index of class in class table
 * @param parent_id  index of interface
 * @param class_name (referene) name of parent class
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_get_parent_interface(int class_id, int parent_id,
                                            VSHREFSTR class_name);
/**
 * Get the name of the specified parent class
 *
 * @param class_id   index of class in class table
 * @param parent_id  index of parent class (usually '1')
 * @param class_name (referene) name of parent class
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_get_parent_class(int class_id, int parent_id,
                                        VSHREFSTR class_name);
/**
 * Get the details about a thread.
 *
 * @param thread_id  index of suspend thread in thread table
 * @param name       (reference) thread name
 * @param group_name (reference) thread group name
 * @param flags      (reference) bitset of DEBUG_MODEL_THREAD_FLAGS_*
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_get_thread(int thread_id,
                                  VSHREFSTR name,VSHREFSTR group_name,VSHREFINT flags);
/**
 * Get the details about a suspended thread.
 * Note that the index of a suspended thread is not technically
 * the same as the index of that same thread on the complete
 * threads table.  It is the n'th thread on the threads table
 * which has the 'suspended' flag set.
 *
 * @param thread_id  index of suspend thread in thread table
 * @param name       (reference) thread name
 * @param group_name (reference) thread group name
 * @param flags      (reference) bitset of DEBUG_MODEL_THREAD_FLAGS_*
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_get_suspended(int thread_id,VSHREFSTR name,
                                     VSHREFSTR group_name,VSHREFINT flags);
/**
 * Get the details about the specified thread group.
 *
 * @param threadgroup_id index of thread group in table
 * @param name           (reference) name of thread group
 * @param group_name     (reference) name of parent thread group
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_get_threadgroup(int threadgroup_id,
                                       VSHREFSTR name,VSHREFSTR group_name);

/**
 * Get the details about the given stack frame
 *
 * @param thread_id       index of thread to get stack frame from
 * @param frame_id        index of frame in stack frame list
 * @param method_name     (reference) name of method on stack frame
 * @param signature       (reference) method signature
 * @param return_type     (reference) return type of method
 * @param class_name      (reference) name of class on stack frame
 * @param file_name       (reference) name of file that stack frame is positioned at
 * @param line_number     (reference) line number that stack frame is positioned at
 *
 * @return 0 on success, <0 on error
 */
EXTERN_C int VSAPI dbg_get_frame(int thread_id,
                                 int frame_id,
                                 VSHREFSTR method_name,
                                 VSHREFSTR signature,
                                 VSHREFSTR return_type,
                                 VSHREFSTR class_name,
                                 VSHREFSTR file_name,
                                 VSHREFINT line_number);
/**
 * Get the details about file and line number for the the given stack frame.
 *
 * @param thread_id       index of thread to get stack frame from
 * @param frame_id        index of frame in stack frame list
 * @param file_name       (reference) name of file that stack frame is positioned at
 * @param line_number     (reference) line number that stack frame is positioned at
 *
 * @return 0 on success, <0 on error
 */
EXTERN_C int VSAPI dbg_get_frame_path(int thread_id,
                                      int frame_id,
                                      VSHREFVAR file_name,
                                      VSHREFVAR line_number);

/**
 * Save the resolved (full) file path to the given stack frame.
 *
 * @param thread_id       index of thread to get stack frame from
 * @param frame_id        index of frame in stack frame list
 * @param full_path       path to file that stack frame is positioned at
 *
 * @return 0 on success, <0 on error
 */
EXTERN_C int VSAPI dbg_set_frame_path(int thread_id, int frame_id, VSPSZ full_path);

/**
 * Return the i'th source source file path
 *
 * @param i          index of source directory to get, first index is '1'
 * @param source_dir (reference) set to source directory name
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_get_source_dir(int i, VSHREFSTR source_dir);
/**
 * Add another source directory
 *
 * @param source_dir directory to add to list
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_add_source_dir(VSPSZ source_dir);
/**
 * @return Return the number of source file paths stored, <0 on error.
 */
EXTERN_C int VSAPI dbg_get_num_dirs();
/**
 * Attempt to quickly resolve the path to the given
 * source file.  First it checks the "source file" to
 * "resolved file" cached mapping.  If that fails, it
 * tries to find the file in one of the source dirs.
 *
 * @param file_name       source file name (with extension)
 * @param full_path       (reference) fully resolved, absolute path name
 *
 * @return 0 on success, <0 on error
 */
EXTERN_C int VSAPI dbg_resolve_path(VSPSZ file_name, VSHREFSTR full_path);
/**
 * Save the fact that 'source_file' maps to 'full_path'.
 *
 * @param file_name       source file name (with extension)
 * @param full_path       fully resolved, absolute path name
 *
 * @return 0 on success, <0 on error
 *
 * @deprecated This function is obsolete, as of 7.0.1
 */
EXTERN_C int VSAPI dbg_cache_resolved_path(VSPSZ file_name, VSPSZ full_path);

/**
 * Return the i'th system runtime exclude expression
 *
 * @param i          index of runtime expr to get, first index is '1'
 * @param expr       (reference) set to runtime exclude name
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_get_runtime_expr(int i, VSHREFSTR expr);
/**
 * Add another runtime exclude expression
 *
 * @param expr  String describing system exclude
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_add_runtime_expr(VSPSZ expr);
/**
 * @return Return the number of runtime excludes stored, <0 on error.
 */
EXTERN_C int VSAPI dbg_get_num_runtimes();
/**
 * Check if the given item is in the system runtime exclude list
 *
 * @param name  String to check (usually a package/class name)
 *
 * @return 1 if excluded, 0 otherwise
 */
EXTERN_C int VSAPI dbg_is_runtime_expr(VSPSZ name);


/**
 * Get the details about a local variable.
 *
 * @param thread_id   index of thread
 * @param frame_id    index of stack frame
 * @param local_path  path to local in list of local variables
 * @param name        (reference) name of local
 * @param class_name  (reference) name of class that we are in
 * @param signature   (reference) type of local variable
 * @param flags       (reference) set to bitset of DEBUG_MODEL_FLAGS_
 * @param value       (reference) value of variable
 * @param line_number (reference) line number that it is declared at
 * @param is_in_scope (reference) is the variable in scope?
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_get_local(int thread_id,
                                 int frame_id,
                                 VSPSZ local_path,
                                 VSHREFSTR name,
                                 VSHREFSTR class_name,
                                 VSHREFSTR signature,
                                 VSHREFINT flags,
                                 VSHREFSTR value,
                                 VSHREFINT line_number,
                                 VSHREFINT is_in_scope);
/**
 * Set the value of a local variable in the current stack frame.
 *
 * @param thread_id   index of thread
 * @param frame_id    index of stack frame
 * @param local_path  path to local in list of local variables
 * @param value       new value to set local variable to
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_set_local(int thread_id,int frame_id,
                                 VSPSZ local_path, VSPSZ value);
/**
 * Collapse all the nodes under the given local variable.
 *
 * @param thread_id   index of thread
 * @param frame_id    index of stack frame
 * @param local_path  path to local in list of local variables
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_collapse_local(int thread_id,int frame_id,VSPSZ local_path);

/**
 * Get the details about a member of 'this' object.
 *
 * @param thread_id   index of thread
 * @param frame_id    index of stack frame
 * @param member_path path to member in list of member variables
 * @param name        (reference) name of local
 * @param class_name  (reference) name of class the member is in
 * @param signature   (reference) type of local variable
 * @param value       (reference) value of variable
 * @param flags       (reference) set to bitset of DEBUG_MODEL_FLAGS_*
 * @param is_in_scope (reference) is the variable in scope?
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_get_member(int thread_id,int frame_id,VSPSZ member_path,
                                  VSHREFSTR name,VSHREFSTR class_name,
                                  VSHREFSTR signature,VSHREFINT flags,VSHREFSTR value);
/**
 * Set the value of a member of 'this' object.
 *
 * @param thread_id   index of thread
 * @param frame_id    index of stack frame
 * @param member_path path to member in list of member variables
 * @param value       new value to set member to
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_set_member(int thread_id,int frame_id,
                                  VSPSZ member_path, VSPSZ value);
/**
 * Collapse all the nodes under the given member.
 *
 * @param thread_id   index of thread
 * @param frame_id    index of stack frame
 * @param member_path path to member in list of member variables
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_collapse_member(int thread_id,int frame_id,VSPSZ member_path);

/**
 * Get the details about a watched variable.
 *
 * @param thread_id   (optional, use 0) index of thread
 * @param frame_id    (optional, use 0) index of stack frame
 * @param watch_id    index of variable in list of watches
 * @param tab_number  (reference) [1-4], which watch tree to insert into
 * @param expr        (reference) expression to watch
 * @param context     (reference) the context to evaluate watch in
 * @param value       (reference) value of variable
 * @param expandable  (reference) set to 1 if this node is expandable
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_get_watch(int thread_id,int frame_id,int watch_id,
                                 VSHREFINT tab_number,VSHREFSTR expr,
                                 VSHREFSTR context,VSHREFSTR value,
                                 VSHREFINT expandable);
/**
 * Collapse all the nodes under the given watched variable.
 *
 * @param thread_id   index of thread
 * @param frame_id    index of stack frame
 * @param watch_path  path to member in list of watch variables
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_collapse_watch(int thread_id,int frame_id,VSPSZ watch_path);

/**
 * Are the auto-watch variables up-to-date for the given
 * thread and frame?
 *
 * @param thread_id     index of thread
 * @param frame_id      index of stack frame
 *
 * @return 1 if up-to-date, 0 if not, <0 on error.
 */
EXTERN_C int VSAPI dbg_have_autovars(int thread_id,int frame_id);
/**
 * Get the details about a auto-watch variable.
 *
 * @param thread_id   index of thread
 * @param frame_id    index of stack frame
 * @param watch_id    index of variable in list of auto-watches
 * @param expr        (reference) expression to evaluate
 * @param value       (reference) value of variable
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_get_autovar(int thread_id,int frame_id,int watch_id,
                                   VSHREFVAR expr,VSHREFVAR value);
/**
 * Collapse all the nodes under the given auto-watched variable.
 *
 * @param thread_id   index of thread
 * @param frame_id    index of stack frame
 * @param watch_path  path to member in list of auto-watch variables
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_collapse_auto(int thread_id,int frame_id,VSPSZ watch_path);

/**
 * Get the details about a breakpoint.
 *
 * @param breakpoint_id index of variable in list of breakpoints
 * @param count         (reference) number of times to skip breakpoint
 *                      -1 indicates that it is a one-time breakpoint
 * @param condition     (reference) expression for conditional breakpoint
 * @param thread_name   (reference) name of thread breakpoint is restricted to
 * @param class_name    (reference) name of class breakpoint is restricted to
 * @param method_name   (reference) name of method breakpoint is set in
 * @param file_name     (reference) name of file breakpoint is in
 * @param line_number   (reference) line number breakpoint occurs at
 * @param enabled       (reference) is the breakpoint enabled or disabled
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_get_breakpoint(int breakpoint_id,
                                      VSHREFINT count,
                                      VSHREFSTR condition,
                                      VSHREFSTR thread_name,
                                      VSHREFSTR class_name,
                                      VSHREFSTR method_name,
                                      VSHREFSTR file_name,
                                      VSHREFINT line_number,
                                      VSHREFINT enabled);
/**
 * Find the breakpoint at the given file and line number.
 *
 * @param file_name     name of file breakpoint is in
 * @param line_number   line number breakpoint occurs at
 * @param enabled       (reference) is the breakpoint enabled or disabled
 * @param start_id      (optional) breakpoint ID to start searching at, default 0
 *
 * @return breakpoint ID > 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_find_breakpoint(VSPSZ file_name,int line_number,
                                       VSHREFINT enabled,int start_id);
/**
 * Add a breakpoint.  The breakpoint is initially disabled at the
 * time that it is inserted.  You must call the package-specific
 * callback to enable the breakpoint.
 *
 * @param count         (reference) number of times to skip breakpoint
 *                      -1 indicates that it is a one-time breakpoint
 * @param condition     (reference) expression for conditional breakpoint
 * @param thread_name   (reference) name of thread breakpoint is restricted to
 * @param class_name    (reference) name of class breakpoint is restricted to
 * @param method_name   (reference) name of method breakpoint is set in
 * @param file_name     (reference) name of file breakpoint is in
 * @param line_number   (reference) line number breakpoint occurs at
 *
 * @return breakpoint index >0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_add_breakpoint(int count,
                                      VSPSZ condition,
                                      VSPSZ thread_name,
                                      VSPSZ class_name,
                                      VSPSZ method_name,
                                      VSPSZ file_name,
                                      int line_number);
/**
 * Remove the given breakpoint.  Note that the breakpoint must be
 * disabled first using the package-specific disable routine.
 * Otherwise an error is returned.
 *
 * @param breakpoint_id       Breakpoint to remove
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_remove_breakpoint(int breakpoint_id);

/**
 * Enable or disable the given breakpoint.  Note that this
 * function should be called only when outside of debugging mode.
 * Normally, you would use the packge-specific callback to
 * enable a breakpoint.
 *
 * @param breakpoint_id       Breakpoint to enable
 * @param enabled             True of false
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_set_breakpoint_enabled(int breakpoint_id,int enabled);
/**
 * Return the status (enabled or disabled) for the given breakpoint.
 *
 * @param breakpoint_id       Breakpoint to examine
 *
 * @return 1 for enabled, 0 for disabled, <0 on error.
 */
EXTERN_C int VSAPI dbg_get_breakpoint_enabled(int breakpoint_id);
/**
 * Get the class and method scope of the specified breakpoint.
 *
 * @param breakpoint_id       Breakpoint to examine
 * @param class_name          Name of class that breakpoint is set in
 * @param method_name         Name of method that breakpoint is set in
 *
 * @return 1 for enabled, 0 for disabled, <0 on error.
 */
EXTERN_C int VSAPI dbg_get_breakpoint_scope(int breakpoint_id,
                                            VSHREFSTR class_name,
                                            VSHREFSTR method_name);
/**
 * Get the file and line number for the specified breakpoint.
 *
 * @param breakpoint_id       Breakpoint to examine
 * @param file_name           Name of file breakpoint is in
 * @param line_number         Line that breakpoint is on
 *
 * @return 1 for enabled, 0 for disabled, <0 on error.
 */
EXTERN_C int VSAPI dbg_get_breakpoint_location(int breakpoint_id,
                                               VSHREFSTR file_name,
                                               VSHREFINT line_number);
/**
 * Get the condition constraint for the specified breakpoint.
 *
 * @param breakpoint_id index of variable in list of breakpoints
 * @param condition     (reference) expression for conditional breakpoint
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_get_breakpoint_condition(int breakpoint_id,VSHREFSTR condition);
/**
 * Get the count constraint for the specified breakpoint.
 *
 * @param breakpoint_id index of variable in list of breakpoints
 *
 * @return -1 for temporary breakpoing, <-1 on error, >=0 otherwise
 */
EXTERN_C int VSAPI dbg_get_breakpoint_count(int breakpoint_id);

/**
 * Add a exception.  The exception is initially disabled at the
 * time that it is inserted.  You must call the package-specific
 * callback to enable the exception.
 *
 * @parma stop_when     THROWN, CAUGHT, UNCAUGHT
 * @param count         number of times to skip breakpoint
 *                      -1 indicates that it is a one-time breakpoint
 * @param condition     expression for conditional exception
 * @param class_name    name of exception to catch
 * @param thread_name   name of thread breakpoint is restricted to
 *
 * @return exception index >0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_add_exception(int stop_when,
                                     int count,
                                     VSPSZ condition,
                                     VSPSZ class_name,
                                     VSPSZ thread_name);
/**
 * Remove the given exception.  Note that the exception must be
 * disabled first using the package-specific disable routine.
 * Otherwise an error is returned.
 *
 * @param exception_id       Exception to remove
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_remove_exception(int exception_id);
/**
 * Enable or disable the given exception.  Note that this
 * function should be called only when outside of debugging mode.
 * Normally, you would use the packge-specific callback to
 * enable a exception.
 *
 * @param exception_id       Exception to remove
 * @param enabled             True of false
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_set_exception_enabled(int exception_id,int enabled);
/**
 * Return the status (enabled or disabled) for the given exception.
 *
 * @param exception_id       Exception to remove
 *
 * @return 1 for enabled, 0 for disabled, <0 on error.
 */
EXTERN_C int VSAPI dbg_get_exception_enabled(int exception_id);
/**
 * Get the class and method scope of the specified exception.
 *
 * @param exception_id       Exception to examine
 * @param class_name          Name of class that exception is set in
 * @param method_name         Name of method that exception is set in
 *
 * @return 1 for enabled, 0 for disabled, <0 on error.
 */
EXTERN_C int VSAPI dbg_get_exception_class(int exception_id,VSHREFSTR class_name);
/**
 * Get the details about an exception.
 *
 * @param exception_id  index of variable in list of exceptions
 * @parma stop_when     (reference) THROWN, CAUGHT, UNCAUGHT
 * @param count         (reference) number of times to skip breakpoint
 *                      -1 indicates that it is a one-time breakpoint
 * @param condition     (reference) expression for conditional exception
 * @param class_name    (reference) name of exception to catch
 * @param thread_name   (reference) name of thread breakpoint is restricted to
 * @param enabled       (reference) is the exception enabled or disabled
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_get_exception(int exception_id,
                                     VSHREFINT stop_when,
                                     VSHREFINT count,
                                     VSHREFSTR condition,
                                     VSHREFSTR class_name,
                                     VSHREFSTR thread_name,
                                     VSHREFINT enabled);
/**
 * Get the condition constraint for the specified exception.
 *
 * @param exception_id  index of variable in list of exceptions
 * @param condition     (reference) expression for conditional breakpoint
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_get_exception_condition(int exception_id,VSHREFSTR condition);
/**
 * Get the count constraint for the specified exception.
 *
 * @param exception_id index of variable in list of exceptions
 *
 * @return -1 for temporary breakpoing, <-1 on error, >=0 otherwise
 */
EXTERN_C int VSAPI dbg_get_exception_count(int exception_id);
/**
 * Find the exception with the given class name
 *
 * @param class_name    name class corresponding to exception
 * @param enabled       (reference) is the exception enabled or disabled
 * @param start_id      (optional) exception ID to start searching at, default 0
 *
 * @return exception ID > 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_find_exception(VSPSZ class_name,
                                      VSHREFINT enabled,int start_id);

/**
 * Add a watched variable.
 *
 * @param tab_number    which tab to display this watch on
 * @param expr          expression to evaluate
 * @param context       context to evaluate watch in
 *
 * @return watch ID index >0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_add_watch(int tab_number,VSPSZ expr,VSPSZ context);
/**
 * Modify a watch expression.
 *
 * @param watch_id      watch to modify
 * @param expr          expression to evaluate
 * @param context       context to evaluate expression in
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_set_watch(int watch_id,VSPSZ expr,VSPSZ context);
/**
 * Add a auto-watched variable.
 *
 * @param thread_id   index of thread
 * @param frame_id    index of stack frame
 * @param expr          expression to evaluate
 *
 * @return watch ID index >0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_add_autovar(int thread_id,int frame_id,VSPSZ expr);
/**
 * Remove the given watch variable/expression.
 *
 * @param watch_id       Watch to remove
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_remove_watch(int watch_id);
/**
 * Remove all the watches, both persistent and dynamic data.
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_clear_watches();
/**
 * Remove all the auto watches.
 *
 * @param thread_id   index of thread
 * @param frame_id    index of stack frame
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_clear_autos(int thread_id,int frame_id);
/**
 * Remove all the source paths.
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_clear_sourcedirs();
/**
 * Remove all the runtime exclude exprs.
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_clear_runtimes();
/**
 * Remove all the breakpoints.
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_clear_breakpoints();
/**
 * Remove all the exceptions.
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_clear_exceptions();
/**
 * Indicate that the classes model is out of date.
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_clear_classes();

/**
 * Indicate that the registers model is out of date
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_clear_registers();

/**
 * Indicate that the current memory dump region is out of date
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_clear_memory();

/**
 * Indicate that the list of threads and thread gruops are out of date
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_clear_threads();

/**
 * Indicate that the stack frame is out of date
 *
 * @param thread_id     specific thread ID to invalidate
 *                      if 0, invalidate stack for all threads.
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_clear_stack(int thread_id=0);

/**
 * Indicate that the variables everywhere are out of date
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_clear_variables();

/**
 * Initialize the GDB connection to the virtual machine
 *
 * @param prog_name       Program to debug under GDB, if we are attaching to a port
 *                        this parameter is still useful becuase it is needed for symbols.
 * @param pid_number      Process ID to attach to (0 means no attach)
 * @param arguments       Arguments to pass to program being debugged
 * @param timeout         Connection timeout in milliseconds
 * @param gdb_path        Path to 'gdb' executable
 * @param gdb_args        Supplemental arguments used when starting up GDB
 *
 * @return 0 on success, <0 on error.
 *
 * @example To debug the 'hellow" program and pass it arguments "1 2 3 4"
 *          with a 10 second timeout.
 * <PRE>
 *    int status=dbg_gdb_initialize('hellow',0,"1 2 3 4",10,0,0);
 *    if (status) {
 *       return(status);
 *    }
 * </PRE>
 */
EXTERN_C int VSAPI dbg_gdb_initialize(VSPSZ prog_name,VSPSZ pid_number,VSPSZ arguments,int timeout,VSPSZ gdb_path,VSPSZ gdb_args);
/**
 * Test the given GDB executable for version compability.
 * The SlickEdit GDB integration requires a GDB of at least
 * version 5.1 with the MI command interface available.
 *
 * @return 1 on success, 0 on successful failure,
 *         <0 on serious failure (not executable, file not found)
 *
 * @param gdb_path   Name of application to debug, specifies path to executable.
 * @param version    On success, set to the version number of the GDB program.
 * @param timeout    Connection timeout in milliseconds.
 *
 * @return 0 on success, <0 on error.
 *
 * @example To test the GDB supplied with cygwin, for example
 * <PRE>
 *    int status=dbg_gdb_test_version('C:\cygwin\bin\gdb.exe',"",10000);
 *    if (status==0) {
 *       _message_box("Inadaquate GDB version");
 *    } else if (status<0) {
 *       _message_box("GDB executable failure: ":+get_message(status));
 *    }
 * </PRE>
 */
EXTERN_C int VSAPI
dbg_gdb_test_version(VSPSZ gdb_path, VSHREFVAR version, int timeout);
/**
 * Close the gdb connection and shut down the virtual machine.
 *
 * @return 0 on success, <0 on error.
 *
 * @example To shut down the connection to the virtual machine:
 * <PRE>
 *    dbg_gdb_finalize();
 * </PRE>
 */
EXTERN_C int VSAPI dbg_gdb_finalize();
/**
 * Detach from the running process and leave the application running.
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_gdb_detach();
/**
 * Restart the program running under GDB and step into it.
 * Resets all breakpoints.  Note that this maintains the
 * existing connections to GDB and vsdebugio.
 *
 * @return 0 on success, <0 on error.
 *
 * @example To restart an active debug session.
 * <PRE>
 *    int status=dbg_gdb_restart();
 *    if (status) {
 *       return(status);
 *    }
 * </PRE>
 */
EXTERN_C int VSAPI dbg_gdb_restart();
/**
 * Send the given command to the debugger and get the result
 * including both normal result ouput, and possible error output.
 *
 * @param command          GDB command to send
 * @param reply            command reply data
 * @param errmsg           output skimmed from stderr
 * @param parse_reply      If false, 'reply' is a string,
 *                         otherwise it is a Slick-C array/hash table
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_gdb_do_command(VSPSZ command, VSHREFVAR reply, VSHREFSTR errmsg, int parse_reply);
/**
 * Get the last error message returned by GDB from a failed command.
 * GDB output of the form:  ^error,msg="..."
 *
 * @param errmsg           error message from GDB message
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_gdb_error_message(VSHREFSTR errmsg);
/**
 * Get the version information for the debugger.
 *
 * @param description     Description of debugger implementation and version
 * @param major_version   Major version number
 * @param minor_version   Minor version number
 * @param runtime_version Version of Java Runtime Environment
 * @param debugger_name   Name of debugger
 *
 * @return 0 on success, <0 on error.
 *
 * @example To get the version information for the debugger:
 * <PRE>
 *    _str description;
 *    _str major_version;
 *    _str minor_version;
 *    _str runtime_version;
 *    _str debugger_name;
 *    dbg_gdb_version(description,major_version,minor_version,runtime_version,debugger_name);
 * </PRE>
 */
EXTERN_C int VSAPI dbg_gdb_version(VSHREFSTR description,
                                    VSHREFSTR major_version,
                                    VSHREFSTR minor_version,
                                    VSHREFSTR runtime_version,
                                    VSHREFSTR debugger_name);
/**
 * Stop the virtual machine and terminate execution.
 *
 * @param exit_code       exit code for halted executable
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_gdb_terminate(int exit_code);
/**
 * Suspend the virtual machine, or a specific thread
 * within the virtual machine.
 *
 * @param thread_id       (optional) "0" to suspend all threads, otherwise, a
 *                        specific thread to suspend.
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_gdb_suspend(int thread_id=0);
/**
 * Continue execution of the virtual machine, or a specific thread
 * within the virtual machine.
 *
 * @param thread_id       (optional) "0" to continue all threads, otherwise, a
 *                        specific thread to continue.
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_gdb_continue(int thread_id=0);
/**
 * Interrupt the execution of a specific thread.
 *
 * @param thread_id       specific thread to interrupt
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_gdb_interrupt(int thread_id);
/**
 * Update the stack trace for the indicated thread
 *
 * @param thread_index  Thread ID to update stack for
 *
 * @return 0 on success, <0 on error.
 *
 * @example
 * <PRE>
 * int thread_id=dbg_get_cur_thread();
 * status=dbg_gdb_update_stack(thread_id);
 * if (status) {
 *    return(status);
 * }
 * </PRE>
 */
EXTERN_C int VSAPI dbg_gdb_update_stack(int thread_id);
/**
 * Update the list of threads running in the virtual machine
 *
 * @return 0 on success, <0 on error.
 *
 * @example
 * <PRE>
 * status=dbg_gdb_update_threads();
 * if (status) {
 *    return(status);
 * }
 * </PRE>
 */
EXTERN_C int VSAPI dbg_gdb_update_threads();
/**
 * Update the names of threads and thread groups in the virtual machine.
 * You must update the threads and thread groups first.
 *
 * @return 0 on success, <0 on error.
 *
 * @example
 * <PRE>
 * status = dbg_gdb_update_threadnames()
 * if (status) {
 *    return(status);
 * }
 * </PRE>
 *
 * @see dbg_gdb_update_threads
 * @see dbg_gdb_update_threadgroups
 */
EXTERN_C int VSAPI dbg_gdb_update_threadnames();
/**
 * Update the status flags of all threads in the virtual machine.
 * You must update the threads first.
 *
 * @return 0 on success, <0 on error.
 *
 * @example
 * <PRE>
 * status = dbg_gdb_update_threads()
 * if (status) {
 *    return(status);
 * }
 * status = dbg_gdb_update_threadstates()
 * if (status) {
 *    return(status);
 * }
 * </PRE>
 *
 * @see dbg_gdb_update_threads
 */
EXTERN_C int VSAPI dbg_gdb_update_threadstates();
/**
 * Update the registers and register values.
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_gdb_update_registers();
/**
 * Update the watched memory region.
 *
 * @param address    Start address to dump
 * @param size       Number of bytes to dump
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_gdb_update_memory(VSPSZ address, int size);
/**
 * Update the local variables for the specified stack
 * frame in the specified thread.
 *
 * @param thread_id       index of thread in table
 * @param frame_id        index of frame in thread's stack
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_gdb_update_locals(int thread_id,int frame_id);
/**
 * Expand the local variable at the given local variable path
 * for the specified stack frame in the specified thread.
 *
 * @param thread_id       index of thread in table
 * @param frame_id        index of frame in thread's stack
 * @param local_path      path to local variable to expand
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_gdb_expand_local(int thread_id,int frame_id,VSPSZ local_path);
/**
 * Modify the value of the specified local variable
 * in the specified stack frame in the specified thread.
 *
 * @param thread_id       index of thread in table
 * @param frame_id        index of frame in thread's stack
 * @param local_path      path to local variable to expand
 * @param new_value       value to set variable to
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_gdb_modify_local(int thread_id,int frame_id,
                                         VSPSZ local_path, VSPSZ new_value);

/**
 * Update the list of fields in the current class
 * for the specified stack frame in the specified thread.
 *
 * @param thread_id       index of thread in table
 * @param frame_id        index of frame in thread's stack
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_gdb_update_members(int thread_id,int frame_id);
/**
 * Expand the member variable at the given member variable path
 * for the specified stack frame in the specified thread.
 *
 * @param thread_id       index of thread in table
 * @param frame_id        index of frame in thread's stack
 * @param member_path     path to member variable to expand
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_gdb_expand_member(int thread_id,int frame_id,VSPSZ member_path);
/**
 * Modify the value of the specified member variable
 * in the specified stack frame in the specified thread.
 *
 * @param thread_id       index of thread in table
 * @param frame_id        index of frame in thread's stack
 * @param local_path      path to local variable to expand
 * @param new_value       value to set variable to
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_gdb_modify_member(int thread_id,int frame_id,
                                          VSPSZ member_path, VSPSZ new_value);

/**
 * Update the watched variables for the specified stack
 * frame in the specified thread.
 *
 * @param thread_id       index of thread in table
 * @param frame_id        index of frame in thread's stack
 * @param tab_number      which set of watches to update [1-4]
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_gdb_update_watches(int thread_id,int frame_id,int tab_number);
/**
 * Expand the watched variable at the given variable path
 * for the specified stack frame in the specified thread.
 *
 * @param thread_id       index of thread in table
 * @param frame_id        index of frame in thread's stack
 * @param watch_path      path to watched variable to expand
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_gdb_expand_watch(int thread_id,int frame_id,VSPSZ watch_path);
/**
 * Modify the value of the specified watch expression
 * in the specified stack frame in the specified thread.
 *
 * @param thread_id       index of thread in table
 * @param frame_id        index of frame in thread's stack
 * @param watch_path      path to watch variable to expand
 * @param new_value       value to set variable to
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_gdb_modify_watch(int thread_id,int frame_id,
                                        VSPSZ watch_path, VSPSZ new_value);

/**
 * Update the watched variables for the specified stack
 * frame in the specified thread.
 *
 * @param thread_id       index of thread in table
 * @param frame_id        index of frame in thread's stack
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_gdb_update_autos(int thread_id,int frame_id);
/**
 * Expand the watched variable at the given variable path
 * for the specified stack frame in the specified thread.
 *
 * @param thread_id       index of thread in table
 * @param frame_id        index of frame in thread's stack
 * @param autovar_path    path to watched variable to expand
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_gdb_expand_autovar(int thread_id,int frame_id,VSPSZ autovar_path);
/**
 * Modify the value of the specified auto watch expression
 * in the specified stack frame in the specified thread.
 *
 * @param thread_id       index of thread in table
 * @param frame_id        index of frame in thread's stack
 * @param auto_path       path to watch variable to expand
 * @param new_value       value to set variable to
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_gdb_modify_autovar(int thread_id,int frame_id,
                                          VSPSZ auto_path, VSPSZ new_value);

/**
 * Step out of the current function and back into the
 * calling function.
 *
 * @param thread_id       Thread ID to step
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_gdb_step_out(int thread_id);
/**
 * Step over the current statement or function call.
 *
 * @param thread_id       Thread ID to step
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_gdb_step_over(int thread_id);
/**
 * If the next statement is a function call, step into the function,
 * otherwise, step to the next simple statement.
 *
 * @param thread_id       Thread ID to step
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_gdb_step_into(int thread_id);
/**
 * Step by the minimal amount possible, for C++, this means step
 * into the assembly code for a statement.
 *
 * @param thread_id       Thread ID to step
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_gdb_step_instr(int thread_id);
/**
 * If the next statement is a function call, step into the function,
 * even if it is a builtin or runtime function, otherwise, step to
 * the next simple statement.
 *
 * @param thread_id       Thread ID to step
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_gdb_step_deep(int thread_id);

/**
 * Disable the given breakpoint
 *
 * @param breakpoint_id       Breakpoint to disable
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_gdb_disable_breakpoint(int breakpoint_id);
/**
 * Enable the given breakpoint
 *
 * @param breakpoint_id       Breakpoint to enable
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_gdb_enable_breakpoint(int breakpoint_id);
/**
 * Probe if a breakpoint can be set on the given line and return the
 * corrected line, file, class, and method that the breakpoint would
 * be placed at.
 *
 * @param class_name    name of class breakpoint is in
 * @param method_name   name of function breakpoint is in
 * @param file_name     name of file breakpoint is in
 * @param line_number   line number in file breakpoint is in
 *
 * @return "fixed" line number >0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_gdb_probe_breakpoint(VSPSZ class_name,VSPSZ method_name,
                                             VSPSZ file_name, int line_number);

/**
 * Disable the given exception
 *
 * @param exception_id       Exception to disable
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_gdb_disable_exception(int exception_id);
/**
 * Enable the given exception
 *
 * @param exception_id       Exception to enable
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_gdb_enable_exception(int exception_id);

/**
 * Handle the next event from the virtual machine's event queue.
 * This function returns '0' if the event was handled and disposed of.
 * Otherwise, it will return '1', indicating that you need to
 * handle the event yourself.
 *
 * @param event_kind      (reference) kind of event, including:
 *                        <UL>
 *                        <LI>"step"
 *                        <LI>"breakpoint"
 *                        <LI>"frame_pop"
 *                        <LI>"exception"
 *                        <LI>"user"
 *                        <LI>"thread_start"
 *                        <LI>"thread_stop"
 *                        <LI>"class_prepare"
 *                        <LI>"class_unload"
 *                        <LI>"class_load"
 *                        <LI>"field_access"
 *                        <LI>"field_modify"
 *                        <LI>"catch"
 *                        <LI>"method_entry"
 *                        <LI>"method_exit"
 *                        <LI>"vm_start"
 *                        <LI>"vm_stop"
 *                        </UL>
 * @param event_flags     (reference) Event handling flags, what needs updating?
 *                        <UL>
 *                        <LI>VSDEBUG_EVENT_SUSPEND_ALL
 *                        <LI>VSDEBUG_EVENT_SUSPEND_THREAD
 *                        <LI>VSDEBUG_EVENT_GOTOPC
 *                        <LI>VSDEBUG_EVENT_CHANGE_THREAD
 *                        <LI>VSDEBUG_EVENT_UPDATE_CLASSES
 *                        <LI>VSDEBUG_EVENT_UPDATE_REGS
 *                        <LI>VSDEBUG_EVENT_UPDATE_MEMORY
 *                        <LI>VSDEBUG_EVENT_UPDATE_THREADS
 *                        <LI>VSDEBUG_EVENT_UPDATE_STACK
 *                        <LI>VSDEBUG_EVENT_UPDATE_VARS
 *                        </UL>
 * @param event_thread    (reference) ID of thread event occurred in
 * @param event_class     (reference) Class that event occurred in
 * @param breakpoint_id   (reference) ID of breakpoint for breakpoint events
 *
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_gdb_handle_event(VSHREFSTR event_kind,
                                         VSHREFINT event_flags,
                                         VSHREFINT event_thread,
                                         VSHREFSTR event_class,
                                         VSHREFINT breakpoint_id);

/**
 * Resolve the path to the given source file.
 * For Java, the searching is done by looking for source
 * files along the class path.  It will also check for
 * source files at directories one below the class path.
 *
 * @param file_name       source file name (with extension)
 * @param full_path       (reference) fully resolved, absolute path name
 *
 * @return 0 on success, <0 on error
 */
EXTERN_C int VSAPI dbg_gdb_resolve_path(VSPSZ file_name,VSHREFSTR full_path);

/**
 * Parse a conditional expression in the current thread and frame.
 *
 * @param thread_id  current thread
 * @param frame_id   current stack frame
 * @param expr       expression to parse
 *
 * @return 0 if the expression evaluates to false, 1 for true, <0 on error.
 */
EXTERN_C int VSAPI
dbg_gdb_eval_condition(int thread_id,int frame_id,VSPSZ expr);
/**
 * Parse an expression in the current thread and frame.
 *
 * @param thread_id  current thread
 * @param frame_id   current stack frame
 * @param expr       expression to parse
 * @param value      (reference) value of new expression
 *
 * @return 0 on success, <0 on error evaluating.
 */
EXTERN_C int VSAPI
dbg_gdb_eval_expression(int thread_id,int frame_id,VSPSZ expr,VSHREFVAR value);

/**
 * Send a output string directly to vsdebugio stdout.
 * 
 * @param str String to send to stdout.
 *
 * @return 0 on success, <0 on error evaluating.
 */
EXTERN_C int VSAPI dbg_gdb_print_output(VSPSZ str);

/**
 * Send an informational message string directly to vsdebugio stdout.
 *
 * @param str String to send to stdout.
 * 
 * @return 0 on success, <0 on error evaluating.
 */
EXTERN_C int VSAPI dbg_gdb_print_info(VSPSZ str);

/**
 * Send an error string directly to vsdebugio stderr.
 *
 * @param str String to send to stderr.
 * 
 * @return 0 on success, <0 on error evaluating.
 */
EXTERN_C int VSAPI dbg_gdb_print_error(VSPSZ str);

/**
 * Send input text directly to gdb tty. This will be interpreted as
 * debugee input by gdb.
 * 
 * @param str String to send to gdb tty.
 * 
 * @return 0 on success, <0 on error.
 */
EXTERN_C int VSAPI dbg_gdb_input_direct(VSPSZ str);

#endif
