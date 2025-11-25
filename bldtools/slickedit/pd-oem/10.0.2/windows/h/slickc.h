#ifndef SLICKC_H
#define SLICKC_H

#include "vsdecl.h"

#define HVAR   int
#define VSHVAR  int
#define VSHREFVAR VSHVAR
#define VSHREFINT VSHREFVAR
#define VSHREFSTR VSHREFVAR
//typedef void *VSPVOID;
//typedef char *VSPSZ;

#define VSPVOID void *
#define VSPSZ const char *

EXTERN_C_BEGIN
#define VSHVAR_RC    1
#define VSHVAR_DOT   2

   struct VSBUFARG {
      int BufLen;
      const char *pBuf;
   };
   typedef struct {
      int kind;
 #define VSARGTYPE_INT      0
 #define VSARGTYPE_LONG     1
 #define VSARGTYPE_HREFVAR  2
 #define VSARGTYPE_PSZ      3
 #define VSARGTYPE_PLSTR    4
 #define VSARGTYPE_HVAR     5
 #define VSARGTYPE_BUF      6
      union {
         int i;
         long l;
         VSHVAR hvar;  // This case is easier to remember than hVar
         VSHVAR hVar;
         const char *psz;
         VSLSTR *plstr;
         VSBUFARG *pBufArg;
      }u;
   } VSARGTYPE;

#define VSFUNPTR int
struct VSCALLPTR {
   int isindex;
   union {
      int index;
      VSFUNPTR funptr;
   };
};

/**
 * Note	This function is a DLL API function.  It does not have a vs prefix or 
 * have the VSAPI attribute because it is not a portable function.  It is 
 * compiler dependant.  We expect this function to work with most 
 * (maybe all) UNIX C compilers.  However, under Windows, this 
 * function will likely only work for you if you are using Microsoft 
 * Visual C++.  This function is NOT callable from Slick-C.
 * 
 * This functions parameters are identical to the C run-time printf 
 * function.  Displays a debug message in a scrolling window.  Under 
 * UNIX, this message is sent to standard out.  This function is used to 
 * assist in debugging.
 * 
 * @see xprintf
 * @see mprintf
 * @see dfprintf
 * 
 * @categories Miscellaneous_Functions
 * 
 */ 
void xprintf(char *s, ...);
/**
 * Note	This function is a DLL API function.  It does not have a vs prefix or 
 * have the VSAPI attribute because it is not a portable function.  It is 
 * compiler dependant.  We expect this function to work with most 
 * (maybe all) UNIX C compilers.  However, under Windows, this 
 * function will likely only work for you if you are using Microsoft 
 * Visual C++.  This function is NOT callable from Slick-C.
 * 
 * This functions parameters are identical to the C run-time printf 
 * function.  Displays a debug message in a message box. This function is used to 
 * assist in debugging.
 * 
 * @see xprintf
 * @see mprintf
 * @see dfprintf
 * 
 * @categories Miscellaneous_Functions
 * 
 */ 
void mprintf(char *s, ...);


/** 
 * 
 * Appends a debug message to the file "c:\junk" (UNIX: /tmp/junk.slk).  
 * This function is used for debugging a DLL that is crashing.  For this 
 * reason, the output file is openned and closed on each call to ensure 
 * that the debug information will be there even if the application crashes.
 * <p>
 * <b>Note:</b>	This function is a DLL API function.  It does not have a vs 
 * prefix or have the VSAPI attribute because it is not a portable function.  
 * It is compiler dependant.  We expect this function to work with most 
 * (maybe all) UNIX C compilers.  However, under Windows, this function will 
 * likely only work for you if you are using Microsoft Visual C++.  This 
 * function is NOT callable from Slick-C.
 * <p>
 * This function's parameters are identical to the C run-time printf function.  
 * 
 * @see xprintf
 * @see mprintf
 * @see dfprintf
 * 
 * @categories Miscellaneous_Functions
 * 
 */
void dfprintf(char *s, ...);


/**
 * Outputs a debug data to a scrolling window.  The next debug output 
 * message will be printed on the next line.  This function does is not yet 
 * supported under UNIX.  This function is used for assisting in 
 * debugging.
 * 
 * Use vsSay to implement your own xprintf
 * 
 * @param pBuf	Data to be printed.
 * 
 * @param BufLen	Number of characters in <i>pBuf</i>.  -1 
 * specifies that <i>pBuf</i> is null terminate 
 * and length can be determined from it.
 * 
 * @see vsprint
 * @see vsprintln
 * 
 * @categories Miscellaneous_Functions
 * 
 */ 
void VSAPI vsprintln(const char *pBuf,int BufLen VSDEFAULT(-1));
/**
 * Outputs a debug data to a scrolling window.  This function does is not 
 * yet supported under UNIX.  This function is used for assisting in 
 * debugging.
 * 
 * @param pBuf	Data to be printed.
 * 
 * @param BufLen	Number of characters in <i>pBuf</i>.  -1 
 * specifies that <i>pBuf</i> is null terminate 
 * and length can be determined from it.
 * 
 * @see vsprint
 * @see vsprintln
 * 
 * @categories Miscellaneous_Functions
 * 
 */ 
void VSAPI vsprint(const char *pBuf,int BufLen VSDEFAULT(-1));

#include "vsevents.h"

/**
 * <p>Reads and dispatches all system messages until there are no more
 * messages or the variable <i>*pcancel</i> becomes non-
 * zero.</p>
 * 
 * @param pcancel       Optionally points to a user variable.  When the user variable is non-zero, this function returns.
 * @param ProcessTimerEvents  Determines whether timer events should be processed.  
 * 
 * @see vsEvent2Index
 * @see vsIndex2Event
 * @see vsSetEventTabIndex
 * @see vsEventTabIndex
 * @see vsQDefaultEventTab
 * 
 * @categories Keyboard_Functions
 */
void VSAPI vsProcessEvents(int *pcancel=0,int ProcessTimerEvents=0);
/**
 * Converts a SlickEdit event constant into its corresponding 
 * name.
 * 
 * @return Returns pszName.
 * 
 * @param event	SlickEdit event constant.
 * 
 * @param pszName	Output buffer for name of event.  This can 
 * be 0.
 * 
 * @param MaxNameLen	Number of characters allocated to 
 * <i>pszName</i>.  We recommend 
 * VSMAXEVENTNAME.
 * 
 * @param option	One of the following option letters:
 * 
 * <dl>
 * <dt>'S'</dt><dd>Return Slick-C source code event name.  
 * These will never change so that our Slick-C 
 * source code will be backward compatible.</dd>
 * <dt>'L'</dt><dd>Return long event names intended for 
 * display on a menu. like "Alt+F4" instead for 
 * "A+F4".</dd>
 * <dt>'C'</dt><dd>Return short event names intended for 
 * display on a menu.</dd>
 * </dl>
 * 
 * @param pMaxNameLen	If this is not 0, this is set to the number of 
 * characters you need to allocate.
 * 
 * @see vsEvent2Index
 * @see vsIndex2Event
 * @see vsSetEventTabIndex
 * @see vsEventTabIndex
 * @see vsQDefaultEventTab
 * 
 * @categories Keyboard_Functions
 * 
 */ 
char *VSAPI vsEvent2Name(int event,char *pszName,int MaxNameLen,char option VSDEFAULT('L' /*SLC*/),int *pMaxNameLen VSDEFAULT(0), int version VSDEFAULT(0));
/**
 * This functions no longer has a purpose and is present for backward
 * compatibiliy only.
 * 
 * @categories Keyboard_Functions
 * @param event   Event constant
 * @param version
 * 
 * @return Returns input <i>index</i> unmodified.
 * 
 * @see vsIndex2Event
 * @deprecated It is no longer necessary to call this function.
 */
int VSAPI vsEvent2Index(int event,int version VSDEFAULT(0));
/**
 * @return Returns input <i>index</i> unmodified.
 * 
 * @param index	 Event
 * 
 * @see vsEvent2Index
 * @deprecated It is no longer necessary to call this function.
 * 
 * @categories Keyboard_Functions
 * 
 */ 
int VSAPI vsIndex2Event(int index,int version VSDEFAULT(0));
/**
 * Set event binding.
 * 
 * @examples 
 * <pre>
 *      static int VSAPI MyCommand()
 *      {
 *            vsMessageBox("Got here");
 *      }
 * 
 *      extern "C" int VSAPI vsDllInit()
 *      {
 *          vsLibExport("_command int MyCommand()",
 *                  0,0,
 *                                      MyCommand);
 *           // Bind this command to Shift+F12
 *           vsSetEventTabIndex(
 *                  vsQDefaultEventTab(),
 *                  VSEV_F12|VSEVFLAG_SHIFT,    // Shift+F12
 *                  vsFindIndex("MyCommand", VSTYPE_COMMAND));
 * 
 *      }
 * </pre>
 * @categories Keyboard_Functions
 * @param keytab_index
 *                  Index into names table of event table.  When
 *                  setting key bindings this is usually the event
 *                  table returned by
 *                  <b>vsQDefaultEventTab</b>() or
 *                  VSP_MODEEVENTTAB.
 * @param key_index  An event constant VSEV_??? from vsevents.h
 * @param index      Names table index.  May be 0 to unbind key.
 * @param version    Must be 0.
 * 
 * @return 
 * @see vsEvent2Name
 * @see vsEventTabIndex
 * @see vsQDefaultEventTab
 */
int VSAPI vsSetEventTabIndex(int keytab_index,int key_index,int index,int version VSDEFAULT(0));

/**
 * Sets range of event bindings
 * 
 * @categories Keyboard_Functions
 * @param keytab_index
 *                   Index into names table of event table.  When
 *                   setting key bindings this is usually the event
 *                   table returned by
 *                   <b>vsQDefaultEventTab</b>() or
 *                   VSP_MODEEVENTTAB.
 * @param event1  An event constant VSEV_??? from vsevents.h
 * @param event2  An event constant VSEV_??? from vsevents.h
 * <dl>
 * <dt>VSEV_RANGE_FIRST_CHAR_KEY<dd>First character key.  This is character code 0. No shift flags may be combined with this.
 * <dt>VSEV_RANGE_LAST_CHAR_KEY<dd>Last character key.  This is character code 0x1ffffff.  No shift flags may be combined with this.
 * <dt>VSEV_RANGE_FIRST_NONCHAR_KEY<dd>First non unicode character key. No shift flags may be combined with this.
 * <dt>VSEV_ALL_RANGE_LAST_NONCHAR_KEY<dd>Last non unicode character key with all shift flags.
 * <dt>VSEV_RANGE_FIRST_MOUSE<dd>First mouse event.  Shift flags may be combined with this.
 * <dt>VSEV_RANGE_LAST_MOUSE<dd>Last mouse event. Shift flags may be combined with this.
 * <dt>VSEV_ALL_RANGE_LAST_MOUSE<dd>Last mouse event with all shift flags.
 * <dt>VSEV_RANGE_FIRST_ON<dd>First ON event. No shift flags may be combined with this.
 * <dt>"VSEV_RANGE_LAST_ON<dd>Last ON event. No shift flags may be combined with this.
 * </dl>
 * 
 * @param index      Names table index.  May be 0 to unbind key.
 * @param version    Must be 0.
 * 
 * @return 
 * @example 
 * <pre>
 * static int VSAPI MyCommand()
 * {
 *    vsMessageBox("Got here");
 * }
 * 
 * extern "C" int VSAPI vsDllInit()
 * {
 *    vsLibExport("_command int MyCommand()",
 *            0,0,
 *            MyCommand);
 *    // Bind this command to a range of characters
 *    // ' ' - Last supported Unicode character
 *    vsSetEventTabRangeIndex(
 *           vsQDefaultEventTab(),
 *           VSEV_SPACE,
 *           VSEV_RANGE_LAST_CHAR_KEY,
 *           vsFindIndex("MyCommand", VSTYPE_COMMAND));
 *    
 *    // Unbind all character keys. This effects keys
 *    // like a-z, punctuation, and foreign language characters.  
 *    // Keys like Alt+A which are not unicode characters are not effected.
 *    vsSetEventTabRangeIndex(
 *           vsQDefaultEventTab(),
 *           VSEV_RANGE_FIRST_CHAR_KEY,
 *           VSEV_RANGE_LAST_CHAR_KEY,
 *           0);
 * 
 *    // Unbind all non-character keys including keys like Enter, 
 *    // Backspace, Ctrl+Shift+Alt+Enter, Alt+A
 *    vsSetEventTabRangeIndex(
 *           vsQDefaultEventTab(),
 *           VSEV_RANGE_NONFIRST_CHAR_KEY,
 *           VSEV_ALL_RANGE_NONLAST_CHAR_KEY,
 *           0);
 * 
 *    // Unbind all mouse events in any shift key combination.
 *    vsSetEventTabRangeIndex(
 *           vsQDefaultEventTab(),
 *           VSEV_RANGE_FIRST_MOUSE,
 *           VSEV_ALL_RANGE_LAST_MOUSE,
 *           0);
 * 
 *    // Unbind all Ctrl+mouse events.
 *    vsSetEventTabRangeIndex(
 *           vsQDefaultEventTab(),
 *           VSEV_RANGE_FIRST_MOUSE|VSEVFLAG_CTRL,
 *           VSEV_ALL_RANGE_LAST_MOUSE|VSEVFLAG_CTRL,
 *           0);
 * </pre>
 * 
 * @see vsEvent2Name
 * @see vsEventTabIndex
 * @see vsQDefaultEventTab
 */
int VSAPI vsSetEventTabRangeIndex(int keytab_index,int event1,
                                  int event2,int index,int version VSDEFAULT(0));
/**
 * @return Returns key binding information.
 * 
 * @param root_keytab_index	Index into names table of root event 
 * table.  When checking for key bindings this 
 * is usually the event table returned by 
 * <b>vsQDefaultEventTab</b>().
 * 
 * @param mode_keytab_index	Index into names table of mode 
 * event table.  This is either the same as 
 * <i>root_keytab_index</i> or the value of 
 * the VSP_MODEEVENTTAB property.  
 * Note that the mode event table is defined so 
 * that each language can override keys like 
 * <ENTER>,  <Space Bar>, etc. for smarter 
 * support.
 * 
 * @param key_index	The event index in range 
 * 1..VS_NUMKEYS-1.  Use 
 * <b>vsEvent2Index</b> to convert an event 
 * constant to an index.
 * 
 * @param return_used_keytab	When non-zero, the index of the 
 * event table which has this key binding is 
 * returned (i.e. either root_keytab_index, 
 * mode_keytab_index, or 0 if there is not 
 * binding).
 * 
 * @example
 * <pre>
 * int root_etab;
 * root_etab=vsQDefaultEventTab();
 * int index;
 * // Check key binding for Alt+F4
 * index= vsEventTabIndex(
 *        root_etab, 
 *        root_etab, 
 *        vsEvent2Index(VS_A_FKEYS_OFFSET+ 4));
 * if( vsNameType(index) & VSTYPE_COMMAND) {
 *      // Display the command bound to this key.
 *      vsMessage(vsNameName(index));
 * } else if (vsNameType(index) & VSTYPE_EVENTTAB) {
 *      // This key is a prefix key.  Display name of event table.
 *      vsMessage(vsNameName(index));
 * } else {
 *      // This could be a global function (not a command)
 *      // This could be an event function   "text1.A_F4() {   }" but this 
 * is unlikely for
 *      // the default event table.
 * }
 * </pre>
 * 
 * @see vsEvent2Name
 * @see vsIndex2Event
 * @see vsSetEventTabIndex
 * @see vsEvent2Index
 * @see vsQDefaultEventTab
 * 
 * @categories Keyboard_Functions
 * 
 */ 
int VSAPI vsEventTabIndex(int root_keytab_index,int mode_keytab_index,
                          int key_index,int return_used_keytab VSDEFAULT(0),int version VSDEFAULT(0));

/**
 * Retrieve the list of current event bindings.
 * 
 * @param keytab_index Index into names table of event table to query for bindings.
 * @param Nofbindings  (output). Number of bindings returned.
 * @param reserved     Reserved for future use. Should always be 0.
 * 
 * @return VSEVENT_BINDING array of event bindings. Nofbindings contains the count on return.
 * <p>
 * <b>IMPORTANT</b>: <br>
 * The array returned is managed data and must NOT be freed or altered.
 */
const VSEVENT_BINDING* VSAPI vsListBindings(int keytab_index, int* Nofbindings, int reserved VSDEFAULT(0));

/**
 * This function is used to redirect a key.  For example, in our OEM MDI 
 * sample program, we redirect client window key presses to send the key 
 * press to VSMDI_WID.
 * 
 * @param wid	Window id of editor control.  0 specifies the 
 * current object.
 * 
 * @param event	An event returned by vsLastEvent or a event 
 * constant from "vsevents.h".
 * 
 * @param pszShowKeys	Previous prefix key message.
 * 
 * @appliesTo Edit_Window, Editor_Control
 * 
 * @categories Edit_Window_Methods, Editor_Control_Methods, Keyboard_Functions
 * 
 */ 
void VSAPI vsCallKey(int wid,int event,const char *pszShowKeys VSDEFAULT(0),int Reserved VSDEFAULT(1),int version VSDEFAULT(0));
/**
 * @return Returns reference to next element in array or hash table.  If 
 * <i>index</i> is empty (see <b>vsHvarMakeEmpty</b>()), the first 
 * element is returned.  If there are no more elements, <i>index</i> is set 
 * to empty and 0 is returned.
 * 
 * @param hvar	Handle to hash table or array variable.
 * 
 * @param hvarIndex	Handle to index variable.
 * 
 * @example
 * <pre>
 * VSHVAR  hvar;
 * VSHVAR hvarel;
 * 
 * // Create hash table with ["a"]=1, ["b"]=2, and ["c"]=3
 * hvar=vsHvarAlloc();
 * hvarel=vsHvarHashTabEl(hvar,"a");vsHvarSetI(hvarel,1);
 * hvarel=vsHvarHashTabEl(hvar,"b");vsHvarSetI(hvarel,2);
 * hvarel=vsHvarHashTabEl(hvar,"c");vsHvarSetI(hvarel,3);
 * // Traverse the elements in hash table
 * VSHVAR hvarIndex;
 * for (vsHvarMakeEmpty(hvarIndex);;) {
 *    VSHVAR    hvarel;
 *     hvarel=vsHvarNextEl(hvar,hvarIndex);
 *     if (!hvarel) break;
 *     vsMessageBox ((char *)vsHvarGetLstr (hvarel)->str);
 * }
 * </pre>
 * 
 * @categories Miscellaneous_Functions
 * 
 */ 
VSHVAR VSAPI vsHvarNextEl(VSHVAR hvarArrayOrHashTab,HVAR hvarstart);
/**
 * @return Returns true if the format of the variable specified is VSVF_EMPTY.  
 * This is equivelant to the expression 
 * <b>vsHvarFormat</b>(hvar)==VSVF_EMPTY.
 * 
 * @param hvar	Handle to variable.
 * 
 * @categories Miscellaneous_Functions
 * 
 */ 
int VSAPI vsHvarIsEmpty(VSHVAR hvar);
/**
 * Clears contents of variable and sets its variable format to 
 * VSVF_EMPTY.
 * 
 * @param hvar	Handle to variable.
 * 
 * @example
 * <pre>
 * VSHVAR  hvar;
 * VSHVAR hvarel;
 * 
 * // Create hash table with ["a"]=1, ["b"]=2, and ["c"]=3
 * hvar=vsHvarAlloc();
 * hvarel=vsHvarHashTabEl(hvar,"a");vsHvarSetI(hvarel,1);
 * hvarel=vsHvarHashTabEl(hvar,"b");vsHvarSetI(hvarel,2);
 * hvarel=vsHvarHashTabEl(hvar,"c");vsHvarSetI(hvarel,3);
 * // Traverse the elements in hash table
 * VSHVAR hvarIndex;
 * for (vsHvarMakeEmpty(hvarIndex);;) {
 *    VSHVAR    hvarel;
 *     hvarel=vsHvarNextEl(hvar,hvarIndex);
 *     if (!hvarel) break;
 *     vsMessageBox ((char *)vsHvarGetLstr (hvarel)->str);
 * }
 * </pre>
 * 
 * @categories Miscellaneous_Functions
 * 
 */ 
void VSAPI vsHvarMakeEmpty(VSHVAR hvar);
/**
 * @return Returns a Slick-C variable handle which refers to an element in a 
 * Slick-C array.   If the index specified by <i>i</i> is greater than the 
 * number of items in the array specifed, the array is made larger and a 
 * variable handle to an uninitialized element is returned.  If 
 * <i>hVarHashtab</i> is not currently an array, the current variable 
 * contents are destroyed and an empty array is created.
 * 
 * @example
 * <pre>
 *    // Call a Slick-C function which returns a Slick-C array or struct
 *    int index;
 *    index=vsFindIndex("ProcReturnsArray ",VSTYPE_PROC);
 *    if (!index) {
 *        vsMessage("not found");
 *        return;
 *    }
 *    VSARGTYPE ArgList[1];
 *    ArgList[0].kind=VSARGTYPE_PSZ;ArgList[0].u.psz="some 
 * message";
 *    vsCallIndex(0,index,1,ArgList);
 *    // Get first element of array or struct
 *    VSHVAR hvar;
 *    hvar=vsHvarArrayEl(VSHVAR_RC,0);
 *   VSPLSTR  plstr;
 *    // Interpreter L strings are NULL terminated.
 *    plstr=vsHvarGetLstr(hvar);
 *    vsMessage((char *)plstr->str);
 * </pre>
 * 	
 * @see vsHvarSetI
 * @see vsHvarSetB
 * @see vsHvarSetZ
 * @see vsHvarGetZ
 * @see vsHvarGetLstr
 * @see vsGetVar
 * @see vsArg
 * @see vsHvarHashtabEl
 * @see vsHvarAlloc
 * @see vsHvarFree
 * 
 * @categories Miscellaneous_Functions
 * 
 */ 
VSHVAR VSAPI vsHvarArrayEl(VSHVAR hVarArrayEl,int i);
/**
 * @return Returns number or entries in the array variable specified.
 * 
 * @param hvar     Handle to Slick-C variable.
 * 
 * @categories Miscellaneous_Functions
 * 
 */ 
int VSAPI vsHvarArrayLength(HVAR hvar);
/**
 * @return Returns a Slick-C variable handle which refers to an element in a 
 * Slick-C hash table.  If the string index specified by pBuf does not 
 * exists in the hash table specified, a new uninitialized elemented is 
 * inserted.  If <i>hVarHashtab</i> is not currently a hash table, the 
 * current variable contents are destroyed and an empty hash table is 
 * created.
 * 
 * @example
 * <pre>
 *    // Call a Slick-C function which returns a Slick-C hash table
 *    int index;
 *    index=vsFindIndex("ProcReturnsHashtab ",VSTYPE_PROC);
 *    if (!index) {
 *        vsMessage("not found");
 *        return;
 *    }
 *    VSARGTYPE ArgList[1];
 *    ArgList[0].kind=VSARGTYPE_PSZ;ArgList[0].u.psz="some 
 * message";
 *    vsCallIndex(0,index,1,ArgList);
 *    // Get known index element of a hash table
 *    VSHVAR hvar;
 *    hvar=vsHvarHashtabEl(VSHVAR_RC,"styles");
 *   VSPLSTR  plstr;
 *    // Interpreter L strings are NULL terminated.
 *    plstr=vsHvarGetLstr(hvar);
 *    vsMessage((char *)plstr->str);
 * </pre>
 * 	
 * @see vsHvarSetI
 * @see vsHvarSetB
 * @see vsHvarSetZ
 * @see vsHvarGetZ
 * @see vsHvarGetLstr
 * @see vsGetVar
 * @see vsArg
 * @see vsHvarArrayEl
 * @see vsHvarAlloc
 * @see vsHvarFree
 * 
 * @categories Miscellaneous_Functions
 * 
 */ 
VSHVAR VSAPI vsHvarHashtabEl(VSHVAR hVarHashtab,const char *pBuf,int BufLen VSDEFAULT(-1));
/**
 * @return Returns pointer to Lstring value of interpreter variable corresponding 
 * to <i>hvar</i>.  Currently, this data format is the most efficient for 
 * retrieving interpreter variable data because no format change is 
 * required.
 * 
 * @example
 * <pre>
 * 	      VSHVAR hvar;
 * 	      VSPLSTR plstr;
 * 	      char buffer[100];
 * 
 * 	      // The rc variable is a global variable which always exists.
 * 	      index=vsFindIndex("rc",VSTYPE_VAR);
 * 	      // Get handle to interpreter variable
 * 	      hvar=vsGetVar(index);
 * 	      // Convert contents of typeless variable into ASCIIZ buffer.
 * 	      vsZLstrcpy(buffer,vsHvarGetLstr(hvar),100);
 * </pre>
 * 	
 * @see vsHvarSetI
 * @see vsHvarSetB
 * @see vsHvarSetZ
 * @see vsHvarGetI
 * @see vsGetVar
 * @see vsArg
 * @see vsHvarHashtabEl
 * @see vsHvarArrayEl
 * @see vsHvarAlloc
 * @see vsHvarFree
 * 
 * @categories Miscellaneous_Functions
 * 
 */ 
VSPLSTR VSAPI vsHvarGetLstr(VSHVAR hVar);
/**
 * @return Returns pointer to Lstring value of interpreter variable corresponding 
 * to <i>hvar</i>.  Currently, this data format is the most efficient for 
 * retrieving interpreter variable data because no format change is 
 * required.
 * 
 * @example
 * <pre>
 * 	      VSHVAR hvar;
 * 	      VSPLSTR plstr;
 * 	      char buffer[100];
 * 
 * 	      // The rc variable is a global variable which always exists.
 * 	      index=vsFindIndex("rc",VSTYPE_VAR);
 * 	      // Get handle to interpreter variable
 * 	      hvar=vsGetVar(index);
 * 	      xprintf("result=&lt;%s>",vsHvarGetZ(hvar));
 * </pre>
 * 	
 * @see vsHvarSetI
 * @see vsHvarSetB
 * @see vsHvarSetZ
 * @see vsHvarGetI
 * @see vsGetVar
 * @see vsArg
 * @see vsHvarHashtabEl
 * @see vsHvarArrayEl
 * @see vsHvarAlloc
 * @see vsHvarFree
 * 
 * @categories Miscellaneous_Functions
 * 
 */ 
VSPSZ VSAPI vsHvarGetZ(HVAR hvar);
void VSAPI vsHvarArrayDeleteEl(HVAR hvarArray,int start,int Nofitems VSDEFAULT(1));
void VSAPI vsHvarHashtabDeleteEl(HVAR hvarHashtab,const char *pBuf,int BufLen VSDEFAULT(-1));
VSHVAR VSAPI vsHvarIndexIn(HVAR hvarHashtab,const char *pBuf,int BufLen VSDEFAULT(-1));
/**
 * @return Returns integer value of interpreter variable corresponding to 
 * <i>hvar</i>.  If the value of the variable is not a valid integer, an 
 * unknown value is returned.
 * 
 * @example
 * <pre>
 * 	      VSHVAR hvar;
 * 	      int i;
 * 	      int index;
 *  
 * 	      // The rc variable is a global variable which always exists.
 * 	      index=vsFindIndex("rc",VSTYPE_VAR);
 * 	      // Get handle to interpreter variable
 * 	      hvar=vsGetVar(index);
 * 	      i=vsHvarGetI(hvar);
 * </pre>
 * 	
 * @see vsHvarSetI
 * @see vsHvarSetB
 * @see vsHvarSetZ
 * @see vsHvarGetZ
 * @see vsHvarGetLstr
 * @see vsGetVar
 * @see vsArg
 * @see vsHvarHashtabEl
 * @see vsHvarArrayEl
 * @see vsHvarAlloc
 * @see vsHvarFree
 * 
 * @categories Miscellaneous_Functions
 * 
 */ 
int VSAPI vsHvarGetI(VSHVAR hVar);
/**
 * Sets value of interpreter variable to integer value specified.
 * 
 * @example
 * <pre>
 * 	      VSHVAR hvar;
 * 	      VSPLSTR plstr;
 * 	      char buffer[100];
 * 
 * 	      // The rc variable is a global variable which always exists.
 * 	      index=vsFindIndex("rc",VSTYPE_VAR);
 * 	      // Get handle to interpreter variable
 * 	      hvar=vsGetVar(index);
 * 	     // Specify integer for variable value
 * 	      vsHvarSetI(hvar,100);
 * </pre>
 * 	
 * @see vsHvarSetB
 * @see vsHvarGetZ
 * @see vsHvarGetLstr
 * @see vsHvarSetZ
 * @see vsHvarGetI
 * @see vsGetVar
 * @see vsArg
 * @see vsHvarHashtabEl
 * @see vsHvarArrayEl
 * @see vsHvarAlloc
 * @see vsHvarFree
 * 
 * @categories Miscellaneous_Functions
 * 
 */ 
int VSAPI vsHvarSetI(VSHVAR hVar,int value);
/**
 * Sets value of interpreter variable specified to data pointed to by pBuf. 
 * <i>BufLen</i> specifies the length of the data.
 * 
 * @example
 * <pre>
 * 	      VSHVAR hvar;
 * 	      VSPLSTR plstr;
 * 	      char buffer[100];
 * 
 * 	      // The rc variable is a global variable which always exists.
 * 	      index=vsFindIndex("rc",VSTYPE_VAR);
 * 	      // Get handle to interpreter variable
 * 	      hvar=vsGetVar(index);
 * 	      vsHvarSetB(hvar,"this is a test",14);
 * </pre>
 * 	
 * @see vsHvarSetI
 * @see vsHvarGetZ
 * @see vsHvarGetLstr
 * @see vsHvarSetZ
 * @see vsHvarGetI
 * @see vsGetVar
 * @see vsArg
 * @see vsHvarHashtabEl
 * @see vsHvarArrayEl
 * @see vsHvarAlloc
 * @see vsHvarFree
 * 
 * @categories Miscellaneous_Functions
 * 
 */ 
int VSAPI vsHvarSetB(VSHVAR hVar,void *pBuf,int BufLen);
/**
 * Sets value of interpreter variable specified to ASCIIZ string 
 * <i>pszValue.</i>
 * 
 * @example
 * <pre>
 * 	      VSHVAR hvar;
 * 	      VSPLSTR plstr;
 * 	      char buffer[100];
 * 
 * 	      // The rc variable is a global variable which always exists.
 * 	      index=vsFindIndex("rc",VSTYPE_VAR);
 * 	      // Get handle to interpreter variable
 * 	      hvar=vsGetVar(index);
 * 	      vsHvarSetZ(hvar,"this is a test");
 * </pre>
 * 	
 * @see vsHvarSetI
 * @see vsHvarGetZ
 * @see vsHvarGetLstr
 * @see vsHvarSetB
 * @see vsHvarGetI
 * @see vsGetVar
 * @see vsArg
 * @see vsHvarHashtabEl
 * @see vsHvarArrayEl
 * @see vsHvarAlloc
 * @see vsHvarFree
 * 
 * @categories Miscellaneous_Functions
 * 
 */ 
int VSAPI vsHvarSetZ(VSHVAR hVar,const char *pszValue);
void VSAPI vsDllInit(void);
void VSAPI vsDllExit(void);

int VSAPI vsQNofInternalClipboards(void);
/**
 * <p>Registers a native command or function that can be called from Slick-
 * C.  Commands may be invoked from the command line or bound to a 
 * key.</p>
 * 
 * <p>The syntax for <i>pszFuncProto</i> is:<br>
 * 
 * [_command] [<i>return-type</i>] <i>func-
 * name</i>([<i>type</i> [<i>var-name</i>] [, <i>type</i> [<i>var-
 * name</i>]]...])</p>
 * 
 * <p>If the _command keyword is specified, the DLL function may be 
 * bound to a key or executed from the command line.  Otherwise, the 
 * only way to call the function is to call it from a Slick-C macro.</p>
 * 
 * <p>Performance considerations:  For best performance, use the VSHVAR 
 * or VSREFVAR parameter type when operating on long strings instead 
 * of VSPSZ or VSPLSTR.  Then use the <b>vsHvarGetLstr</b> 
 * function to return a pointer to the interpreter variable. WARNING:  
 * Pointers to interpreter variables returned by the 
 * <b>vsHvarGetLstr</b> function are NOT VALID after any interpreter 
 * variable is set.  Be sure to reset any pointer after setting other 
 * interpreter variables or calling other macros. You may modify the 
 * contents of the VSPLSTR pointer returned by <b>vsHvarGetLstr</b> 
 * so long as you do not make the string any longer.  We suspect that 
 * using the int and long parameter types are no slower than using the 
 * VSHVAR type and converting the parameter yourself.</p>
 * 
 * @return Returns 0 if successful.  Otherwise a non-zero error code is returned.
 * 
 * @param func-name is the name of the DLL function to be registered.  
 * Currently the function names are case insensitive.
 * 
 * @param type may be one of the following:
 * 
 * <dl>
 * <dt>VSPSZ</dt><dd>NULL terminated string</dd>
 * <dt>VSPLSTR</dt><dd>See typedef in "vsapi.h".</dd>
 * <dt>int</dt>
 * <dt>long</dt>
 * <dt>VSHVAR</dt><dd>Handle to interpreter variable</dd>
 * <dt>VSHREFVAR</dt><dd>Call by reference handle to interpreter 
 * variable.  This type can be used as input to 
 * functions which accept VSHVAR parameters.</dd>
 * </dl>
 * 
 * @param pszNameInfo specifies completion for arguments to a 
 * command.  A '*' character may be appended to the end of a completion 
 * constant to indicate that one or more of the arguments may be entered.  
 * One or more of the follow string completion constants separated with 
 * spaces may be specified:
 * 
 * <dl>
 * <dt>VSARG_FILE</dt><dd>One filename</dd>
 * <dt>VSARG_MULTI_FILE</dt><dd>Multiple filenames</dd>
 * <dt>VSARG_BUFFER</dt><dd>Buffer name</dd>
 * <dt>VSARG_COMMAND</dt><dd>Slick-C command 
 * function</dd>
 * <dt>VSARG_PICTURE</dt><dd>Already loaded picture</dd>
 * <dt>VSARG_FORM</dt><dd>Dialog box template</dd>
 * <dt>VSARG_MODULE</dt><dd>Loaded Slick-C module</dd>
 * <dt>VSARG_MACRO</dt><dd>User recorded Slick-C 
 * command function</dd>
 * <dt>VSARG_MACROTAG</dt><dd>Slick-C tag name</dd>
 * <dt>VSARG_VAR</dt><dd>Slick-C global variable</dd>
 * <dt>VSARG_ENV</dt><dd>Environment variable</dd>
 * <dt>VSARG_MENU</dt><dd>Menu name</dd>
 * <dt>VSARG_TAG</dt><dd>Tag name</dd>
 * </dl>
 * 
 * @param arg2 is zero or more of the following flags which specify when the 
 * command should be enabled/disabled and a few other things:
 * 
 * <dl>
 * <dt>VSARG2_CMDLINE</dt><dd>Command supports the command 
 * line.</dd>
 * 
 * <dt>VSARG2_CMDLINE</dt><dd>allows a 
 * fundamental mode key binding to 
 * be inherited by the command line</dd>
 * 
 * <dt>VSARG2_MARK ON_SELECT</dt><dd>event should pass 
 * control on to this command and 
 * not deselect text first.
 * Ignored if command does not require an editor control</dd>
 * 
 * <dt>VSARG2_QUOTE</dt><dd>Indicates that this command must 
 * be quoted when called during 
 * macro recording.  Needed only if 
 * command name is an invalid 
 * identifier or keyword.</dd>
 * 
 * <dt>VSARG2_LASTKEY</dt><dd>Command requires last_event 
 * value to be set when called during 
 * macro recording.</dd>
 * 
 * <dt>VSARG2_MACRO</dt><dd>This is a recorded macro 
 * command. Used for completion.</dd>
 * 
 * <dt>VSARG2_TEXT_BOX</dt><dd>Command supports any text box 
 * control. VSARG2_TEXT_BOX 
 * allows a fundamental mode  key 
 * binding to be inherited by a text 
 * box</dd>
 * 
 * <dt>VSARG2_NOEXIT_SCROLL</dt><dd>Do not exit scroll caused by using 
 * scroll bars. Ignored if command 
 * does not require an editor control.</dd>
 * 
 * <dt>VSARG2_EDITORCTL</dt><dd>Command allowed in editor 
 * control. VSARG2_EDITORCTL 
 * allows a fundamental mode key 
 * binding to be inherited by a non-
 * MDI editor control</dd>
 * 
 * <dt>VSARG2_NOUNDOS</dt><dd>Do not automatically call 
 * _undo('s').  Require macro to call 
 * _undo('s') to start a new level of 
 * undo.</dd>
 * 
 * <dt>VSARG2_READ_ONLY</dt><dd>Command allowed when editor 
 * control is in strict read only mode. 
 * Ignored if command does not 
 * require an editor control</dd>
 * 
 * <dt>VSARG2_ICON</dt><dd>Command allowed when editor 
 * control window is iconized.  
 * Ignored if command does not 
 * require an editor control</dd>
 * 
 * <dt>VSARG2_REQUIRES_EDITORCTL</dt><dd>Command requires an editor 
 * control.</dd>
 * 
 * <dt>VSARG2_REQUIRES_MDI_EDITORCTL</dt><dd>
 * 	Command requires MDI editor 
 * control</dd>
 * 
 * <dt>VSARG2_REQUIRES_AB_SELECTION</dt><dd>
 * 	Command requires selection in 
 * active buffer.</dd>
 * 
 * <dt>VSARG2_REQUIRES_BLOCK_SELECTION</dt><dd>
 * 	Command requires block/column 
 * selection in any buffer</dd>
 * 
 * <dt>VSARG2_REQUIRES_CLIPBOARD</dt><dd>Command requires editor control 
 * clipboard</dd>
 * 
 * <dt>VSARG2_REQUIRES_FILEMAN_MODE</dt><dd>
 * 	Command requires active buffer 
 * to be in fileman mode.</dd>
 * 
 * <dt>VSARG2_REQUIRES_TAGGING</dt><dd>Command requires 
 * <ext>_proc_search/find-tag 
 * support.</dd>
 *  
 * <dt>VSARG2_REQUIRES_SELECTION</dt><dd>Command requires a selection in 
 * any buffer.</dd>
 * 
 * <dt>VSARG2_REQUIRES_MDI</dt><dd>Command requires MDI interface 
 * may be because it opens a new 
 * file or uses _mdi object. 
 * Commands with this attribute are 
 * removed from pop-up menus 
 * which the MDI interface is not 
 * available (editor control OEMs).</dd>
 * </dl>
 * 
 * @param return-type may be one of the following
 * 
 * <ul>
 * <li>VSPSZ</li>
 * <li>VSPLSTR</li>
 * <li>int</li>
 * <li>long</li>
 * <li>void</li>
 * </ul>
 * 
 * @example
 * <pre>
 * 	    static int VSAPI MyCommand()
 * 	    {
 * 	          vsMessageBox("Got here");
 * 	    }
 * 	
 * 	    extern "C" int VSAPI vsDllInit()
 * 	    {
 * 	        vsLibExport("_command int MyCommand()", 
 * 	                VSARG_MULTI_FILE,0,
 *                                      MyCommand);
 * 	         // Bind this command to F12
 * 	         vsSetEventTabIndex(
 * 	                vsQDefaultEventTab(),
 * 	                vsEvent2Index(VS_OFFSET_FKEYS +11)  // F12,
 * 	                vsFindIndex("MyCommand", VSTYPE_COMMAND));
 * 	
 * 	    }
 * </pre>
 * 
 * @see vsDllExport
 * 
 * @categories Macro_Programming_Functions
 * 
 */ 
int VSAPI vsLibExport(const char *func_proto_p,const char *name_info_p,int arg2,void *pfn);
/**
 * <p>Registers a DLL command or function that can be called from the 
 * Slick-C macro.  See simple.c for a complete example.  DLL 
 * commands may be invoked from the command line or bound to a key.</p>
 * 
 * <p>The syntax for <i>pszFuncProto</i> is:<br>
 * 
 * [_command] [<i>return-type</i>] [<i>dllname</i>:]<i>func-
 * name</i>([<i>type</i> [<i>var-name</i>] [, <i>type</i> [<i>var-
 * name</i>]]...])
 * </p>
 * 
 * @return Returns 0 if successful.  Otherwise a non-zero error code is returned.
 * 
 * @param func-name is the name of the DLL function to be registered.  
 * <i>dllname</i> is optional and indicates the name of the DLL which 
 * contains the function.  Currently the function names are case 
 * insensitive.
 * 
 * @param type may be one of the following:
 * 
 * <dl>
 * <dt>VSPSZ</dt><dd>NULL terminated string</dd>
 * <dt>VSPLSTR</dt><dd>See typedef in "vsapi.h".</dd>
 * <dt>int</dt>
 * <dt>long</dt>
 * <dt>VSHVAR</dt><dd>Handle to interpreter variable</dd>
 * <dt>VSHREFVAR</dt><dd>Call by reference handle to interpreter 
 * variable.  This type can be used as input to 
 * functions which accept VSHVAR parameters.</dd>
 * </dl>
 * 
 * @param pszNameInfo specifies completion for arguments to a 
 * command.  A '*' character may be appended to the end of a completion 
 * constant to indicate that one or more of the arguments may be entered.  
 * One or more of the follow string completion constants separated with 
 * spaces may be specified:
 * 
 * <dl> 
 * <dt>VSARG_FILE</dt><dd>One filename</dd>
 * <dt>VSARG_MULTI_FILE</dt><dd>Multiple filenames</dd>
 * <dt>VSARG_BUFFER</dt><dd>Buffer name</dd>
 * <dt>VSARG_COMMAND</dt><dd>Slick-C command 
 * function</dd>
 * <dt>VSARG_PICTURE</dt><dd>Already loaded picture</dd>
 * <dt>VSARG_FORM</dt><dd>Dialog box template</dd>
 * <dt>VSARG_MODULE</dt><dd>Loaded Slick-C module</dd>
 * <dt>VSARG_MACRO</dt><dd>User recorded Slick-C 
 * command function</dd>
 * <dt>VSARG_MACROTAG</dt><dd>Slick-C tag name</dd>
 * <dt>VSARG_VAR</dt><dd>Slick-C global variable</dd>
 * <dt>VSARG_ENV</dt><dd>Environment variable</dd>
 * <dt>VSARG_MENU</dt><dd>Menu name</dd>
 * <dt>VSARG_TAG</dt><dd>Tag name</dd>
 * </dl>
 * 
 * @param arg2 is zero or more of the following flags which specify when 
 * the command should be enabled/disabled and a few other things:
 * 
 * <dl>
 * <dt>VSARG2_CMDLINE</dt><dd>Command supports the command 
 * line.</dd>
 * 
 * <dt>VSARG2_CMDLINE</dt><dd>allows a 
 * fundamental mode key binding to 
 * be inherited by the command line</dd>
 * 
 * <dt>VSARG2_MARK</dt><dd>ON_SELECT event should pass 
 * control on to this command and 
 * not deselect text first.
 * Ignored if command does not require an editor control</dd>
 * 
 * <dt>VSARG2_QUOTE</dt><dd>Indicates that this command must 
 * be quoted when called during 
 * macro recording.  Needed only if 
 * command name is an invalid 
 * identifier or keyword.</dd>
 * 
 * <dt>VSARG2_LASTKEY</dt><dd>Command requires last_event 
 * value to be set when called during 
 * macro recording.</dd>
 * 
 * <dt>VSARG2_MACRO</dt><dd>This is a recorded macro 
 * command. Used for completion.</dd>
 * 
 * <dt>VSARG2_TEXT_BOX</dt><dd>Command supports any text box 
 * control. VSARG2_TEXT_BOX 
 * allows a fundamental mode  key 
 * binding to be inherited by a text 
 * box</dd>
 * 
 * <dt>VSARG2_NOEXIT_SCROLL</dt><dd>Do not exit scroll caused by using 
 * scroll bars. Ignored if command 
 * does not require an editor control.</dd>
 * 
 * <dt>VSARG2_EDITORCTL</dt><dd>Command allowed in editor 
 * control. VSARG2_EDITORCTL 
 * allows a fundamental mode key 
 * binding to be inherited by a non-
 * MDI editor control</dd>
 * 
 * <dt>VSARG2_NOUNDOS</dt><dd>Do not automatically call 
 * _undo('s').  Require macro to call 
 * _undo('s') to start a new level of 
 * undo.</dd>
 * 
 * <dt>VSARG2_READ_ONLY</dt><dd>Command allowed when editor 
 * control is in strict read only mode. 
 * Ignored if command does not 
 * require an editor control
 * <dt>VSARG2_ICON	Command allowed when editor 
 * control window is iconized.  
 * Ignored if command does not 
 * require an editor control</dd>
 * 
 * <dt>VSARG2_REQUIRES_EDITORCTL</dt><dd>Command requires an editor 
 * control.</dd>
 * 
 * <dt>VSARG2_REQUIRES_MDI_EDITORCTL</dt><dd>
 * 	Command requires MDI editor 
 * control</dd>
 * 
 * <dt>VSARG2_REQUIRES_AB_SELECTION</dt><dd>
 * 	Command requires selection in 
 * active buffer.</dd>
 * 
 * <dt>VSARG2_REQUIRES_BLOCK_SELECTION</dt><dd>
 * 	Command requires block/column 
 * selection in any buffer</dd>
 * 
 * <dt>VSARG2_REQUIRES_CLIPBOARD</dt><dd>Command requires editor control 
 * clipboard</dd>
 * 
 * <dt>VSARG2_REQUIRES_FILEMAN_MODE</dt><dd>
 * 	Command requires active buffer 
 * to be in fileman mode.</dd>
 * 
 * <dt>VSARG2_REQUIRES_TAGGING</dt><dd>Command requires 
 * <ext>_proc_search/find-tag 
 * support.</dd>
 * 
 * <dt>VSARG2_REQUIRES_SELECTION</dt><dd>Command requires a selection in 
 * any buffer.</dd>
 * 
 * <dt>VSARG2_REQUIRES_MDI</dt><dd>Command requires MDI interface 
 * may be because it opens a new 
 * file or uses _mdi object. 
 * Commands with this attribute are 
 * removed from pop-up menus 
 * which the MDI interface is not 
 * available (editor control OEMs).</dd>
 * </dl>
 * 
 * @param return-type may be one of the following
 * 
 * <ul>
 * <li>VSPSZ</li>
 * <li>VSPLSTR</li>
 * <li>int</li>
 * <li>long</li>
 * <li>void</li>
 * </ul>
 * 
 * <p>If the _command keyword is specified, the DLL function may be 
 * bound to a key or executed from the command line.  Otherwise, the 
 * only way to call the function is to call it from a Slick-C macro.</p>
 * 
 * <p>Performance considerations:  For best performance, use the VSHVAR 
 * or VSREFVAR parameter type when operating on long strings instead 
 * of VSPSZ or VSPLSTR.  Then use the <b>vsHvarGetLstr</b> 
 * function to return a pointer to the interpreter variable. WARNING:  
 * Pointers to interpreter variables returned by the 
 * <b>vsHvarGetLstr</b> function are NOT VALID after any interpreter 
 * variable is set.  Be sure to reset any pointer after setting other 
 * interpreter variables or calling other macros. You may modify the 
 * contents of the VSPLSTR pointer returned by <b>vsHvarGetLstr</b> 
 * so long as you do not make the string any longer.  We suspect that 
 * using the int and long parameter types are no slower than using the 
 * VSHVAR type and converting the parameter yourself.</p>
 * 
 * @examples
 * <pre>
 * 	    vsDllExport("_command int JustLikeEdit(VSPSZ pszFilenames)", 
 * VSARG_MULTI_FILE,
 * 	VSARG2_CMDLINE|VSARG2_REQUIRES_MDI);
 * 	    vsDllExport("_command void MultiComplete(VSPSZ pszFilename, 
 * VSPSZ pszEnvVar)",
 * 	          VSARG_FILE" "VSARG_ENV, 0);
 * </pre>
 * 
 * @see vsLibExport
 * 
 * @categories Macro_Programming_Functions
 * 
 */ 
int VSAPI vsDllExport(const char *pszFuncProto,const char *pszNameInfo,int arg2);
/**
 * @return Returns value of integer property.
 * 
 * @param wid	Window id of object or index to resource 
 * returned by <b>vsFindIndex</b>, 
 * <b>vsNameMatch</b>, 
 * <B>VSP_CHILD</B>, or 
 * <B>VSP_NEXT</B>.  0 specifies the 
 * current object.
 * 
 * @param prop_id	One of the VSP_??? constants in "vs.h".
 * 
 * @example
 * <pre>
 * 	    int col;
 * 	    col=vsPropGetI(0,VSP_COL);
 * </pre>
 * 
 * @see vsPropGetB
 * @see vsPropGetZ
 * @see vsPropSetZ
 * @see vsPropSetB
 * @see vsPropGetI
 * @see vsPropSetI
 * @see vsPropGetL
 * @see vsPropSetL
 * 
 * @appliesTo All_Window_Objects
 * 
 * @categories Miscellaneous_Functions
 * 
 */ 
int VSAPI vsPropGetI(int wid,int prop_id);
/**
 * Copies string value of property into <i>pszValue</i>.  The returned 
 * string is always null terminated.  No more than <i>BufLen</i> 
 * characters are copied.
 * 
 * @return Returns number of characters copied
 * 
 * @param wid	Window id of object or index to resource 
 * returned by <b>vsFindIndex</b>, 
 * <b>vsNameMatch</b>, 
 * <B>VSP_CHILD</B>, or 
 * <B>VSP_NEXT</B>.  0 specifies the 
 * current object.
 * 
 * @param prop_id	One of the VSP_??? constants in "vs.h".
 * 
 * @param pszValue	Ouput buffer for null terminate string.  This 
 * can be 0.
 * 
 * @param BufLen	Number of characters allocated to 
 * <i>pszValue</i>.
 * 
 * @param pBufLen	If this is not 0, this is set to the number of 
 * characters you need to allocate to 
 * <i>pBufLen</i>.
 * 
 * @example
 * <pre>
 * 	    int len;
 * 	    char bufname[100];
 * 
 * 	    len=vsPropGetZ(0,VSP_BUFNAME,bufname,100);
 * </pre>
 * 
 * @see vsPropGetB
 * @see vsPropGetZ
 * @see vsPropSetZ
 * @see vsPropSetB
 * @see vsPropGetI
 * @see vsPropSetI
 * @see vsPropGetL
 * @see vsPropSetL
 * 
 * @appliesTo All_Window_Objects
 * 
 * @categories Miscellaneous_Functions
 * 
 */ 
int VSAPI vsPropGetZ(int wid,int prop_id,char *pszValue,int ValueLen,int *pValueLen VSDEFAULT(0));
/**
 * Copies string value of property into <i>pBuf</i>.  No more than 
 * <i>BufLen</i> bytes are copied.
 * 
 * @return Returns number of bytes copied
 * 
 * @param wid	Window id of object or index to resource 
 * returned by <b>vsFindIndex</b>, 
 * <b>vsNameMatch</b>, 
 * <B>VSP_CHILD</B>, or 
 * <B>VSP_NEXT</B>.  0 specifies the 
 * current object.
 * 
 * @param prop_id	One of the VSP_??? constants in "vs.h".
 * <i>pBuf</i>	Output buffer for string value.  Buffer is not 
 * null terminated.  This can be 0.
 * 
 * @param BufLen	Number of bytes allocated to <i>pBuf</i>.
 * 
 * @param pBufLen	If  this is not 0, this is set to the number of 
 * characters you need to allocate to 
 * <i>pBuf</i>.
 * 
 * @example
 * <pre>
 * 	    int len;
 * 	    char bufname[100];
 * 
 * 	    len=vsPropGetB(0,VSP_BUFNAME,bufname,100);
 * </pre>
 * 
 * @see vsPropGetB
 * @see vsPropGetZ
 * @see vsPropSetZ
 * @see vsPropSetB
 * @see vsPropGetI
 * @see vsPropSetI
 * @see vsPropGetL
 * @see vsPropSetL
 * 
 * @appliesTo All_Window_Objects
 * 
 * @categories Edit_Window_Methods, Editor_Control_Methods
 * 
 */ 
int VSAPI vsPropGetB(int wid,int prop_id,void *pBuf,int BufLen,int *pBufLen VSDEFAULT(0));

/**
 * Sets value of integer property to <i>value</i>.  For documentation on 
 * the properties, you must translate the VSP_??? constants into the 
 * Slick-C property name.  For example, VSP_BUFNAME corresponds 
 * to <b>p_buf_name</b> and VSP_LINE corresponds to 
 * <b>p_line</b>.
 * 
 * @param wid	Window id of object or index to resource 
 * returned by <b>vsFindIndex</b>, 
 * <b>vsNameMatch</b>, 
 * <B>VSP_CHILD</B>, or 
 * <B>VSP_NEXT</B>.  0 specifies the 
 * current object.
 * 
 * @param prop_id  One of the VSP_??? constants in "vs.h".
 * 
 * @param value	New value for property.
 * 
 * @example
 * <pre>
 * 	    // Go to line 5 in current buffer
 * 	    vsPropSetI(0,VSP_LINE,5);
 * </pre>
 * 
 * @see vsPropGetB
 * @see vsPropGetZ
 * @see vsPropSetZ
 * @see vsPropSetB
 * @see vsPropGetI
 * @see vsPropSetI
 * @see vsPropGetL
 * @see vsPropSetL
 * 
 * @appliesTo All_Window_Objects
 * 
 * @categories Miscellaneous_Functions
 * 
 */ 
void VSAPI vsPropSetI(int wid,int prop_id,int value);
/**
 * Sets value of string property to <i>pszValue</i>.
 * 
 * @param wid	Window id of object.  0 specifies the current 
 * object.
 * 
 * @param prop_id	One of the VSP_??? constants in "vs.h".
 * 
 * @param pszValue	New value for property.
 * 
 * @example
 * <pre>
 * 	    vsPropSetZ(0,VSP_BUFNAME,"c:\\autoexec.bat");
 * </pre>
 * 
 * @see vsPropGetB
 * @see vsPropGetZ
 * @see vsPropSetZ
 * @see vsPropSetB
 * @see vsPropGetI
 * @see vsPropSetI
 * @see vsPropGetL
 * @see vsPropSetL
 * 
 * @appliesTo All_Window_Objects
 * 
 * @categories Miscellaneous_Functions
 * 
 */ 
void VSAPI vsPropSetZ(int wid,int prop_id,const char *pszValue);

/**
 * Sets value of string property to <i>pBuf</i>.  For documentation on 
 * the properties, you must translate the VSP_??? constants into the 
 * Slick-C property name.  For example, VSP_BUFNAME corresponds 
 * to <b>p_buf_name</b> and VSP_LINE corresponds to 
 * <b>p_line</b>.
 * 
 * @param wid	Window id of object or index to resource 
 * returned by <b>vsFindIndex</b>, 
 * <b>vsNameMatch</b>, 
 * <B>VSP_CHILD</B>, or 
 * <B>VSP_NEXT</B>.  0 specifies the 
 * current object.
 * 
 * @param prop_id	One of the VSP_??? constants in "vs.h".
 * 
 * @param pBuf	Buffer containing new value.
 * 
 * @param BufLen	Number of charactes to copy from 
 * <i>pBuf</i>.
 * 
 * @example
 * <pre>
 * 	    vsPropSetB(0,VSP_BUFNAME,"c:\\autoexec.bat",15);
 * </pre>
 * 
 * @see vsPropGetB
 * @see vsPropGetZ
 * @see vsPropSetZ
 * @see vsPropSetB
 * @see vsPropGetI
 * @see vsPropSetI
 * @see vsPropGetL
 * @see vsPropSetL
 * 
 * @appliesTo All_Window_Objects
 * 
 * @categories Miscellaneous_Functions
 * 
 */ 
void VSAPI vsPropSetB(int wid,int prop_id,const void *pBuf,int BufLen);

/**
 * Opens the file specified with access specified by <i>option</i>.
 * 
 * @return If successful, a handle to file which may be used by other vsFilexxx 
 * functions.  Otherwise a negative error code is returned.
 * 
 * @param option may be one of the following.
 * 
 * <dl>
 * <dt>0</dt><dd>Open file for shared reading.</dd>
 * 
 * <dt>1</dt><dd>Open file for writing.  File is created if it does not 
 * exist.  File is truncated.</dd>
 * 
 * <dt>2</dt><dd>Open file for reading (read shared) and writing.  
 * File is created if it does not exist.  File is truncated.</dd>
 * 
 * <dt>3</dt><dd>Open file for reading (read shared) and writing.  
 * FILE_NOT_FOUND_RC is returned if the file does 
 * not exist.  File is NOT truncated.</dd>
 * 
 * <p>UNIX, unfortunately does not support sharing.  On UNIX it is possible 
 * for the compiler to be reading a file that you are writing to.</p>
 * 
 * @see vsFileOpen
 * @see vsFileClose
 * @see vsFileRead
 * @see vsFileWrite
 * @see vsFileSeek
 * @see vsFileMove
 * 
 * @categories File_Functions
 * 
 */ 
int VSAPI vsFileOpen(const char *pszFilename,int option);
/**
 * Closes the file handle <i>fh</i>.  <i>fh</i> must have been returned 
 * by <b>vsFileOpen</b>.
 * 
 * @return Returns 0 if successful.
 * 
 * @see vsFileOpen
 * @see vsFileClose
 * @see vsFileRead
 * @see vsFileWrite
 * @see vsFileSeek
 * @see vsFileMove
 * 
 * @categories File_Functions
 * 
 */ 
int VSAPI vsFileClose(int fh);
/**
 * Reads number of bytes specified by <i>BufLen</i> into <i>pBuf</i>.
 * 
 * @return If successful, the number of bytes read is returned.  Otherwise a 
 * negative error code is returned.
 * 
 * @see vsFileOpen
 * @see vsFileClose
 * @see vsFileRead
 * @see vsFileWrite
 * @see vsFileSeek
 * @see vsFileMove
 * 
 * @categories File_Functions
 * 
 */ 
int VSAPI vsFileRead(int fh,void *pBuf,int BufLen);
/**
 * Write number of bytes specified by <i>BufLen</i> to the file 
 * specified by <i>fh</i>.  <i>pBuf</i> points to the data to be written.
 * 
 * @return If successful, the number of bytes written is returned.  Otherwise a 
 * negative error code is returned.
 * 
 * @see vsFileOpen
 * @see vsFileClose
 * @see vsFileRead
 * @see vsFileWrite
 * @see vsFileSeek
 * @see vsFileMove
 * 
 * @categories File_Functions
 * 
 */ 
int VSAPI vsFileWrite(int fh,const void *pBuf,int BufLen);
/**
 * Changes the file position for the file specified by <i>fh</i>.
 * 
 * @return If successful, the new seek position is returned.  Otherwise a negative 
 * error code is returned.
 * 
 * @param option changes the meaning of <i>SeekPos</i> as follows:
 * 
 * <dl>
 * <dt>0</dt><dd>SeekPos is absolute position.</dd>
 * <dt>1</dt><dd>SeekPos is relative to current position.</dd>
 * <dt>2</dt><dd>SeekPos is relative to end of file.</dd>
 * </dl>
 * 
 * @see vsFileOpen
 * @see vsFileClose
 * @see vsFileRead
 * @see vsFileWrite
 * @see vsFileSeek
 * @see vsFileMove
 * 
 * @categories File_Functions
 * 
 */ 
long VSAPI vsFileSeek(int fh,long seekpos,int option);
/**
 * Forces the operating system to flush cached file data to disk.
 * 
 * @return Returns 0 if successful.
 * 
 * @see vsFileOpen
 * @see vsFileClose
 * @see vsFileRead
 * @see vsFileWrite
 * @see vsFileSeek
 * @see vsFileMove
 * 
 * @categories File_Functions
 * 
 */ 
int VSAPI vsFileFlush(int fh);

/**
 * Renames the file specified.  This function will fail if the destination 
 * file exists or the destionation path is on a different drive or file system.
 * 
 * @return Returns 0 if successful.
 * 
 * @param pszDestFilename	New name for file.
 * 
 * @param pszSrcFilename	Existing name of file.
 * 
 * @see vsFileOpen
 * @see vsFileClose
 * @see vsFileRead
 * @see vsFileWrite
 * @see vsFileSeek
 * @see vsFileMove
 * 
 * @categories File_Functions
 * 
 */ 
int VSAPI vsFileMove(const char *pszDestFilename,const char *pszSrcFilename);


#define VSTYPE_PROC      0x1
#define VSTYPE_VAR       0x4
#define VSTYPE_EVENTTAB  0x8
#define VSTYPE_COMMAND   0x10
#define VSTYPE_GVAR      0x20
#define VSTYPE_GPROC     0x40
#define VSTYPE_MODULE    0x80
#define VSTYPE_PICTURE   0x100
#define VSTYPE_BUFFER    0x200
#define VSTYPE_OBJECT    0x400
#define VSTYPEC_OBJECTMASK    0xf800
#define VSTYPEC_OBJECTSHIFT   11
#define VSTYPE_INFO      0x10000
#define VSTYPE_MISC      0x20000000
#define VSTYPE_DLLCALL   0x40000   /* Entries with this flag MUST also have the
                                  VSTYPE_COMMAND or VSTYPE_PROC flag. */
#define VSTYPE_DLLMODULE 0x80000
#define VSTYPE_BUILT_IN  0x40000000

#define vsoi2type(oi) (VSTYPE_OBJECT|(oi<<VSTYPEC_OBJECTSHIFT))


/**
 * This function is used to set command function attributes or user 
 * defined additional name information.
 * 
 * @return Returns 0 if successful.
 * 
 * @param index	Index into names table of item.
 * 
 * @param pInfo	New name information string.
 * 
 * @param InfoLen Number of characters in <i>pInfo</i>.  -1 
 * means <i>pInfo</i> is null terminated.
 * 
 * @see vsFindIndex
 * @see vsNameMatch
 * @see vsNameName
 * @see vsNameType
 * @see vsNameInfo
 * @see vsNameSetInfo
 * @see vsNameInfoArg2
 * @see vsCallIndex
 * @see vsNameInsert
 * @see vsNameReplace
 * @see vsNameDelete
 * @see vsNameCallable
 * @see vsNameDllAddr
 * 
 * @categories Names_Table_Functions
 * 
 */ 
int VSAPI vsNameSetInfo(int index,char *pInfo,int InfoLen VSDEFAULT( -1));
/**
 * This function is used to get command function attributes or user 
 * defined additional name information.
 * 
 * @return Returns <i>pszInfo</i>.
 * 
 * @param index	Index into names table of item.
 * 
 * @param pszInfo	Output buffer for name information string.  
 * This can be 0.
 * 
 * @param MaxInfoLen	Number of characters allocated to 
 * <i>pszInfo</i>.  We recommend 
 * VSMAXNAMEINFO.
 * 
 * @param pMaxInfoLen	If this is not 0, this is set to the number of 
 * characters you need to allocate to 
 * <i>pszInfo</i>.
 * 
 * @see vsFindIndex
 * @see vsNameMatch
 * @see vsNameName
 * @see vsNameType
 * @see vsNameInfo
 * @see vsNameSetInfo
 * @see vsNameInfoArg2
 * @see vsCallIndex
 * @see vsNameInsert
 * @see vsNameReplace
 * @see vsNameDelete
 * @see vsNameCallable
 * @see vsNameDllAddr
 * 
 * @categories Names_Table_Functions
 * 
 */ 
char *VSAPI vsNameInfo(int index,char *pszInfo,int MaxInfoLen,int *pMaxInfoLen VSDEFAULT(0));
/**
 * @return Returns name table type flags for index.
 * 
 * @param index	Index into names table of item.
 * 
 * @see vsFindIndex
 * @see vsNameMatch
 * @see vsNameName
 * @see vsNameType
 * @see vsNameInfo
 * @see vsNameSetInfo
 * @see vsNameInfoArg2
 * @see vsCallIndex
 * @see vsNameInsert
 * @see vsNameReplace
 * @see vsNameDelete
 * @see vsNameCallable
 * @see vsNameDllAddr
 * 
 * @categories Names_Table_Functions
 * 
 */ 
int VSAPI vsNameType(int index);
/**
 * @return Returns index into the name table of the module to which the 
 * procedure or command, corresponding to <i>index,</i> is linked.  If 
 * <i>index</i> is invalid or does not correspond to a procedure or 
 * command, 0 is returned.
 * 
 * @example
 * <pre>
 * 	      index=vsFindIndex("upcase_filter");
 * 	      if (!vsNameCallable(index) ) {
 * 	           vsMessage("upcase_filter name in not in names table or not 
 * linked");
 * 	      } else {
 * 	           vsMessage("upcase_filter is defined and callable");
 * 	      }
 * </pre>
 * 
 * @see vsFindIndex
 * @see vsNameMatch
 * @see vsNameName
 * @see vsNameType
 * @see vsNameInfo
 * @see vsNameSetInfo
 * @see vsNameInfoArg2
 * @see vsCallIndex
 * @see vsNameInsert
 * @see vsNameReplace
 * @see vsNameDelete
 * @see vsNameCallable
 * @see vsNameDllAddr
 * 
 * @categories Names_Table_Functions
 * 
 */ 
long VSAPI vsNameCallable(int index);
/**
 * @return Returns address of function.  0 is returned if index is not valid or can 
 * not be resolved.
 * 
 * @param index	Index into names table of global function.
 * 
 * @see vsFindIndex
 * @see vsNameMatch
 * @see vsNameName
 * @see vsNameType
 * @see vsNameInfo
 * @see vsNameSetInfo
 * @see vsNameInfoArg2
 * @see vsCallIndex
 * @see vsNameInsert
 * @see vsNameReplace
 * @see vsNameDelete
 * @see vsNameCallable
 * @see vsNameDllAddr
 * 
 * @categories Names_Table_Functions
 * 
 */ 
long VSAPI vsNameDllAddr(int index);
/**
 * @return Returns pszName.
 * 
 * @param index	Index into names table of item.
 * 
 * @param pszName	Output buffer to receive name of names 
 * table item. This can be 0.
 * 
 * @param MaxNameLen	Number of characters allocated to 
 * <i>psName</i>.  We recommend 
 * VSMAXNAME.
 * 
 * @param pMaxNameLen	If this is not 0, this is set to the number of 
 * characters you need to allocate.
 * 
 * @see vsFindIndex
 * @see vsNameMatch
 * @see vsNameName
 * @see vsNameType
 * @see vsNameInfo
 * @see vsNameSetInfo
 * @see vsNameInfoArg2
 * @see vsCallIndex
 * @see vsNameInsert
 * @see vsNameReplace
 * @see vsNameDelete
 * @see vsNameCallable
 * @see vsNameDllAddr
 * 
 * @categories Names_Table_Functions
 * 
 */ 
char *VSAPI vsNameName(int index,char *pszName,int MaxNameLen,int *pMaxNameLen VSDEFAULT(0));
/**
 * This function creates a new names table item.  
 * 
 * @return If successful, the index of new names table item is returned.  
 * Otherwise, a negative error code is returned.  0 is never returned.
 * 
 * @param pszName	Name for new names table item.  For 
 * kind==VSTYPE_PICTURE, 
 * <i>pszName</i> is the filename of a ".bmp" 
 * or ".xpm" (UNIX only) whose path will be 
 * stripped off.   Your picture should start with 
 * an "_" (ex. "c:\vslick\_stackex.bmp") to 
 * indicate that your bitmap is global.  
 * Otherwise when the configuration is written 
 * your bitmap will get deleted if it is not 
 * attatched to a Slick-C dialog box.
 * 
 * @param kind	Type of new names table item.  May be 
 * VSTYPE_MISC, VSTYPE_PICTURE, 
 * VSTYPE_EVENTTAB, or 
 * VSTYPE_MENU.
 * 
 * @param pszInfo	Optional name information for new names 
 * table item.  Use <b>vsNameInfo</b> 
 * function to retrieve this information later.
 * 
 * @see vsFindIndex
 * @see vsNameMatch
 * @see vsNameName
 * @see vsNameType
 * @see vsNameInfo
 * @see vsNameSetInfo
 * @see vsNameInfoArg2
 * @see vsCallIndex
 * @see vsNameInsert
 * @see vsNameReplace
 * @see vsNameDelete
 * @see vsNameCallable
 * @see vsNameDllAddr
 * 
 * @categories Names_Table_Functions
 * 
 */ 
int VSAPI vsNameInsert(const char *pszName,int kind,const char *pszInfo VSDEFAULT(0),int reserved VSDEFAULT(0));
/**
 * @param index	Index into names table of item to delete.  For 
 * safety, Slick-C functions or DLL functions 
 * which have explicit calls from Slick-C are 
 * not removed.  In addition, variables 
 * (VSTYPE_VAR) and modules 
 * (VSTYPE_MODULE) may not be deleted.
 * Removes name entry corresponding to name table <i>index</i>.
 * 
 * @see vsFindIndex
 * @see vsNameMatch
 * @see vsNameName
 * @see vsNameType
 * @see vsNameInfo
 * @see vsNameSetInfo
 * @see vsNameInfoArg2
 * @see vsCallIndex
 * @see vsNameInsert
 * @see vsNameReplace
 * @see vsNameDelete
 * @see vsNameCallable
 * @see vsNameDllAddr
 * 
 * @categories Names_Table_Functions
 * 
 */ 
void VSAPI vsNameDelete(int index,int reserved VSDEFAULT(0));
/**
 * @return If successful, returns index.  Otherwise a negative error code is 
 * returned.
 * 
 * @param index	Index into names table of item.
 * 
 * @param pszName	New name.
 * 
 * @param pszInfo	Optional new name information.  If null, 
 * current name information is preserved.
 * This function is used to rename a names table item.
 * 
 * @see vsFindIndex
 * @see vsNameMatch
 * @see vsNameName
 * @see vsNameType
 * @see vsNameInfo
 * @see vsNameSetInfo
 * @see vsNameInfoArg2
 * @see vsCallIndex
 * @see vsNameInsert
 * @see vsNameReplace
 * @see vsNameDelete
 * @see vsNameCallable
 * @see vsNameDllAddr
 * 
 * @categories Names_Table_Functions
 * 
 */ 
int VSAPI vsNameReplace(int index,const char *pszName,const char *pszInfo VSDEFAULT(0),int reserved VSDEFAULT(0));
/**
 * @return Returns name table <i>index</i> of the name with prefix matching 
 * <i>pszNamePrefix</i> and where (<i>flags</i> & 
 * name_type(<i>index</i>)) is true.  A non-zero value for 
 * <i>find_first</i>, begins a new search.  If <i>find_first</i> is zero, 
 * the next matching index is returned. 0 is returned  if no match is 
 * found.  Search is case sensitive unless one of the flags 
 * VSTYPE_MODULE, VSTYPE_PICTURE, or 
 * VSTYPE_IGNORECASE is given.  When one of the flags 
 * VSTYPE_MODULE or VSTYPE_PICTURE is given, search is case 
 * sensitive for file systems like UNIX which is case sensitive.  The 
 * search is always case insensitive when the VSTYPE_IGNORECASE 
 * flag is given.  Underscores in <i>pszName</i> are translated to dashes 
 * before search takes place unless VSTYPE_PICTURE or 
 * VSTYPE_MODULE is specified.
 * 
 * @param pszNamePrefix 	Find names matching this prefix.
 * 
 * @param start	Specify 0 to search for the first match.   
 * Then use the return value of this function to 
 * search for the next match.
 * 
 * @param flags	One or more of the VSTYPE_??? flags Ored 
 * together.
 * 
 * @example
 * <pre>
 * 	      flags= VSTYPE_COMMAND;
 * 	      char *pszNamePrefix="p"; // Find names that start with p
 * 	      int index;
 * 	      index= vsNameMatch(pszNamePrefix,0,flags);   // Find first
 * 	      // Press Ctrl-Break to break a macro during a messageNwait
 * 	      for (int i=0;i<10;++i) {  // Only display first 10.
 * 	          if (!index ) break;
 * 	          char temps[1024];
 * 	          vsMessageBox(vsNameName(index,temps,1024));
 * 	          index= vsNameMatch(pszNamePrefix,index,flags) // Find next
 * 	      }
 * </pre>
 * 	      
 * @see vsFindIndex
 * @see vsNameMatch
 * @see vsNameName
 * @see vsNameType
 * @see vsNameInfo
 * @see vsNameSetInfo
 * @see vsNameInfoArg2
 * @see vsCallIndex
 * @see vsNameInsert
 * @see vsNameReplace
 * @see vsNameDelete
 * @see vsNameCallable
 * @see vsNameDllAddr
 * 
 * @categories Names_Table_Functions
 * 
 */ 
int VSAPI vsNameMatch(const char *pszNamePrefix,int start,int flags);
/**
 * @return Returns name table index to <i>pszName</i> of one of the types 
 * specified by <i>flags</i>. 0 is returned if a match is not found.  A 
 * name type match is considered if  (<i>flags</i> & 
 * <b>vsNameType</b>(<i>index</i>)) is true.  Search is not case 
 * sensitive except for names of type VSTYPE_PICTURE and 
 * VSTYPE_MODULE under UNIX.  All underscore characters in 
 * <i>name</i> are converted to dash characters before searching takes 
 * place except for names of type VSTYPE_PICTURE or 
 * VSTYPE_MODULE.  The name type flags are listed in the file "vs.h".
 * 
 * @param pszName	Name to find.
 * 
 * @param flags	One or more of the VSTYPE_??? flags Ored 
 * together.
 * 
 * <dl> 
 * <dt>VSTYPE_PROC</dt><dd>Matches function</dd>
 * <dt>VSTYPE_VAR</dt><dd>Matches variable</dd>
 * <dt>VSTYPE_EVENTTAB</dt><dd>Matches event table</dd>
 * <dt>VSTYPE_COMMAND</dt><dd>Matches command</dd>
 * <dt>VSTYPE_MODULE</dt><dd>Matches module</dd>
 * <dt>VSTYPE_PICTURE</dt><dd>Matches picture.</dd>
 * <dt>VSTYPE_OBJECT</dt><dd>Matches any type of 
 * dialog box template.  
 * Use 
 * vsoi2type(VSOI_???) to 
 * find a specific type of 
 * object.</dd>
 * <dt>VSTYPE_MISC</dt><dd>Matches miscellaneous.</dd>
 * </dl>
 * 
 * @example
 * <pre>
 * 	    int index=vsFindIndex("form1",vsoi2type(VSOI_FORM));
 * </pre>
 * 
 * @see vsFindIndex
 * @see vsNameMatch
 * @see vsNameName
 * @see vsNameType
 * @see vsNameInfo
 * @see vsNameSetInfo
 * @see vsNameInfoArg2
 * @see vsCallIndex
 * @see vsNameInsert
 * @see vsNameReplace
 * @see vsNameDelete
 * @see vsNameCallable
 * 
 * @categories Names_Table_Functions
 * 
 */ 
int VSAPI vsFindIndex(const char *pszName,int flags);
/**
 * <p>Calls a Slick-C function or method corresponding to the names table 
 * <i>index</i> specified with the arguments specified.  Any return 
 * value can be retrieved by accessing the VSHVAR_RC variable handle.   
 * If you want to call a command (Slick-C <b>_command</b> or DLL 
 * <b>_command</b>) and speed is not an issue, use the more 
 * convenient <b>vsExecute</b> function.  <b>vsCallIndex</b> may be 
 * used to call any registered DLL function.</p>
 * 
 * <p>This function can not be used to call "built-in" Slick-C function or 
 * method such as <b>_default_option</b> function.  However, you can 
 * write your own Slick-C function to call a built-in and then use this 
 * function to call it.  To determine if a Slick-C function is a built-in, try 
 * the using the vsFindIndex function with 
 * VSTYPE_PROC|VSTYPE_COMMAND.  If 0 is returned, the 
 * function is a built-in.</p>
 * 
 * @example
 * <pre>
 *    // Call a Slick-C function which returns a Slick-C array or struct
 *    int index;
 *    index=vsFindIndex("ProcReturnsArray ",VSTYPE_PROC);
 *    if (!index) {
 *        vsMessage("not found");
 *        return;
 *    }
 *    VSARGTYPE ArgList[1];
 *    ArgList[0].kind=VSARGTYPE_PSZ;ArgList[0].u.psz="some * message";
 *    vsCallIndex(0,index,1,ArgList);
 *    // Get first element of array or struct
 *    VSHVAR hvar;
 *    hvar=vsHvarArrayEl(VSHVAR_RC,0);
 *    VSPLSTR  plstr;
 *    // Interpreter L strings are NULL terminated.
 *    plstr=vsHvarGetLstr(hvar);
 *    vsMessage((char *)plstr->str);
 * </pre>
 * 
 * @see vsHvarSetI
 * @see vsHvarSetB
 * @see vsHvarSetZ
 * @see vsHvarGetZ
 * @see vsHvarGetLstr
 * @see vsHvarGetI
 * @see vsArg
 * @see vsHvarAlloc
 * @see vsHvarFree
 * @see vsHvarHashtabEl
 * @see vsHvarArrayEl
 * @see vsFindIndex
 * 
 * @appliesTo Edit_Window, Editor_Control
 * 
 * @categories Miscellaneous_Functions
 * 
 */ 
void VSAPI vsCallIndex(int wid,int index,int Nofargs,VSARGTYPE *pArgList);
void VSAPI vsCallPtr(int wid,VSCALLPTR *pCallPtr,int Nofargs,VSARGTYPE *pArgList);


/**
 * @categories Miscellaneous_Functions
 * @param pszName  Name of environment variable to set.
 * @param pszValue Value of variable to set
 * 
 * @return 0 if successful
 * @see vsSetEnv
 * 
 * @categories Miscellaneous_Functions
 * 
 */
int VSAPI vsSetEnv(const char *pszName,const char *pszValue);

/**
 * @return Returns value of environment variable given.  0 is returned if the 
 * environment variable does not exist.
 * 
 * @param pszName	Name of environment variable to retrieve value of.
 * 
 * @see vsSetEnv
 * 
 * @categories Miscellaneous_Functions
 * 
 */ 
char * VSAPI vsGetEnv(const char *pszName);

/**
 * Frees memory allocated by the <b>vsAlloc</b> function.  If a NULL 
 * pointer is given, this function does nothing.
 * 
 * @categories Miscellaneous_Functions
 * @param pBuf      Pointer to memory allocated by vsAlloc or vsRealloc.
 * 
 * @see vsAlloc
 * @see vsRealloc
 * 
 */
void VSAPI vsFree(void *pBuf);

/**
 * Allocates memory.  The memory is not initialized with 
 * zeros.  Use the {@link vsFree} function to free memory 
 * allocated by this function.
 * 
 * @param len    Number of bytes to allocated.
 * 
 * @return If successful, returns a pointer to len allocated 
 *         bytes of memory.  Otherwise 0 is returned.
 * @see vsFree
 * @see vsRealloc
 * 
 * @categories Miscellaneous_Functions
 * 
 */
void *VSAPI vsAlloc(int len);
/**
 * Reallocates memory.
 * 
 * @param pBuf   Null pointer or pointer allocated by {@link vsAlloc}.
 * @param len    New allocation size for <i>pBuf</i>.
 * 
 * @return If successful, resizes the memory allocated by {@link vsAlloc}
 *         to allow up to <i>len</i> bytes and returns a pointer to the
 *         newly allocated memory.  <i>pBuf</i> may be 0 to allocate new
 *         memory.  Otherwise 0 is returned.  The new memory is
 *         initialized to the previous value if any pointed to by
 *         <i>pBuf</i>.  Use the {@link vsFree} function to free memory allocated
 *         by this function.
 * @see vsFree
 * @see vsAlloc
 * 
 * @see vsFree
 * @see vsAlloc
 * 
 * @categories Miscellaneous_Functions
 * 
 */
void *VSAPI vsRealloc(void *pBuf,int len);

/**
 * @return Returns handle to global variable corresponding to the name table 
 * <i>index</i> given.
 * 
 * @param index	Names table index returned by 
 * <b>vsFindIndex</b> or 
 * <b>vsNameMatch</b>.
 * 
 * @example
 * <pre>
 * 	      VSHVAR hvar;
 * 	      VSPLSTR plstr;
 * 	      char buffer[100];
 * 
 * 	      // The rc variable is a global variable which always exists.
 * 	      index=vsFindIndex("rc",VSTYPE_VAR);
 * 	      // Get handle to interpreter variable
 * 	      hvar=vsGetVar(index);
 * 	      // Convert contents of typeless variable into <B>ASCIIZ</B> 
 * buffer.
 * 	      vsZLstrcpy(buffer,vsHvarGetLstr(hvar),100);
 * </pre>
 * 	
 * @see vsHvarSetI
 * @see vsHvarSetB
 * @see vsHvarSetZ
 * @see vsHvarGetZ
 * @see vsHvarGetLstr
 * @see vsHvarGetI
 * @see vsArg
 * @see vsHvarAlloc
 * @see vsHvarFree
 * @see vsHvarHashtabEl
 * @see vsHvarArrayEl
 * 
 * @categories Miscellaneous_Functions
 * 
 */ 
VSHVAR VSAPI vsGetVar(int index);

/**
 * @return If <i>ParamNum</i> is zero, the number of parameters passed to the 
 * function are returned.  If <i>ParamNum</i> is greater than the number 
 * of parameters passed to the function, 0 (null VSHVAR) is returned.  
 * Otherwise, a valid VSHVAR is returned corresponding to the 
 * parameter number specified.  A VSHVAR is a handle to an interpreter 
 * typeless variable.  The vsHvar<i>xxx</i> functions can be used to get 
 * VSHVARs.
 * 
 * @see vsHvarGetI
 * @see vsHvarGetZ
 * @see vsHvarGetLstr
 * @see vsHvarSetB
 * @see vsHvarSetI
 * @see vsHvarSetZ
 * @see vsHvarHashtabEl
 * @see vsHvarArrayEl
 * @see vsHvarAlloc
 * @see vsHvarFree
 * 
 * @categories Miscellaneous_Functions
 * 
 */ 
VSHVAR VSAPI vsArg(int ParamNum);

/**
 * Converts VSPLSTR to ASCIIZ string.  No more than <i>DestLen</i> 
 * are written.
 * 
 * @return Returns <i>pszDest</i>.
 * 
 * @categories Miscellaneous_Functions
 * 
 */ 
char * VSAPI vsZLstrcpy(char *pszDest,VSPLSTR plstrSource,int DestLen);


/**
 * @return Returns 0 if the variable specified is valid.  This function frees a 
 * variable allocated by the <b>vsHvarAlloc</b> function.
 * 
 * @example
 * <pre>
 *    int index;
 *    index=vsFindIndex("popup_message",VSTYPE_COMMAND);
 *    if (!index) {
 *        vsMessage("popup_message not found");
 *        return;
 *    }
 *    // Note that we could call the popup_message method by using
 *    // VSARG_PSZ instead of allocating a Slick-C variable.
 *    VSHVAR hVar;
 *    hVar=vsHvarAlloc(0);
 *    vsHvarSetZ(hVar,"this is a message");
 *    VSARGTYPE ArgList[1];
 *    ArgList[0].kind=VSARGTYPE_HVAR;ArgList[0].u.hVar=hVar;
 *    vsCallIndex(0,index,1,ArgList);
 *    vsHvarFree(hVar);
 * </pre>
 * 	
 * @see vsHvarGetI
 * @see vsHvarSetI
 * @see vsHvarSetB
 * @see vsHvarSetZ
 * @see vsHvarGetZ
 * @see vsHvarGetLstr
 * @see vsGetVar
 * @see vsArg
 * @see vsHvarHashtabEl
 * @see vsHvarArrayEl
 * @see vsHvarAlloc
 * 
 * @categories Miscellaneous_Functions
 * 
 */ 
int VSAPI vsHvarFree(VSHVAR hVar);
/**
 * @return Returns a handle to a newly created Slick-C variable.  You need to 
 * used this function if you want to call a Slick-C function or method 
 * which takes a call by reference input parameter.  You may also need to 
 * used this function when calling a Slick-C function or method which 
 * takes a more complex argument type like a Slick-C array.  If 
 * <i>InitTohVar</i> is non-zero, the returned variable is a copy of the 
 * input variable.  Use <b>vsHvarFree</b> to free a variable allocated by 
 * this function.
 * 
 * @example
 * <pre>
 *    int index;
 *    index=vsFindIndex("popup_message",VSTYPE_COMMAND);
 *    if (!index) {
 *        vsMessage("popup_message not found");
 *        return;
 *    }
 *    // Note that we could call the popup_message method by using
 *    // VSARG_PSZ instead of allocating a Slick-C variable.
 *    VSHVAR hVar;
 *    hVar=vsHvarAlloc(0);
 *    vsHvarSetZ(hVar,"this is a message");
 *    VSARGTYPE ArgList[1];
 *    ArgList[0].kind=VSARGTYPE_HVAR;ArgList[0].u.hVar=hVar;
 *    vsCallIndex(0,index,1,ArgList);
 *    vsHvarFree(hVar);
 * </pre>
 * 	
 * @see vsHvarGetI
 * @see vsHvarSetI
 * @see vsHvarSetB
 * @see vsHvarSetZ
 * @see vsHvarGetZ
 * @see vsHvarGetLstr
 * @see vsGetVar
 * @see vsArg
 * @see vsHvarHashtabEl
 * @see vsHvarArrayEl
 * @see vsHvarFree
 * 
 * @categories Miscellaneous_Functions
 * 
 */ 
VSHVAR VSAPI vsHvarAlloc(VSHVAR InitTohVar VSDEFAULT(0));
int VSAPI vsHvarGetLstr2(VSHVAR hVar,VSLSTR **pplstr,VSLSTR *ptemps);

int VSAPI vsHvarGetBool(VSHVAR hVar,int *pbool);
int VSAPI vsHvarGetI2(VSHVAR hVar,int *pi);
int VSAPI vsHvarIsInt(VSHVAR hVar);
int VSAPI vsHvarSetL(VSHVAR hVar,long i);
int VSAPI vsHvarSetLstr(VSHVAR hVar,VSLSTR *plstr);
int VSAPI vsHvarGetCallptr(HVAR hvar, VSCALLPTR *pcallptr);



#define VSVF_FREE     0   // Variable is on free list
               // If you get this, you screwed up with pointers.
#define VSVF_LSTR     2
#define VSVF_INT      3
#define VSVF_ARRAY    4
#define VSVF_HASHTAB  5
#define VSVF_PTR      7
#define VSVF_EMPTY    8
#define VSVF_FUNPTR   9

/**
 * @return Returns variable format of <i>hvar</i>.  One of the VSVF_??? 
 * constants.
 * 
 * @param hvar	Handle to Slick-C variable.
 * 
 * @categories Macro_Programming_Functions
 */ 
int VSAPI vsHvarFormat(VSHVAR hVar);

int vsShell(const char *pszCommand,const char *pszOptions,const char *pszAltShell);

/**
 * Sets value of long integer property to <i>value</i>.
 * 
 * @param wid	Window id of object or index to resource 
 * returned by <b>vsFindIndex</b>, 
 * <b>vsNameMatch</b>, 
 * <B>VSP_CHILD</B>, or 
 * <B>VSP_NEXT</B>.  0 specifies the 
 * current object.
 * 
 * @param prop_id	One of the VSP_??? constants in "vs.h".
 * 
 * @param value	New value for property.
 * 
 * @see vsPropGetB
 * @see vsPropGetZ
 * @see vsPropSetZ
 * @see vsPropSetB
 * @see vsPropGetI
 * @see vsPropSetI
 * @see vsPropGetL
 * @see vsPropSetL
 * 
 * @appliesTo All_Window_Objects
 * 
 * @categories Miscellaneous_Functions
 * 
 */ 
void VSAPI vsPropSetL(int wid,int prop_id,long value);
/**
 * @return Returns value of long integer property.
 * 
 * @param wid	Window id of object or index to resource 
 * returned by <b>vsFindIndex</b>, 
 * <b>vsNameMatch</b>, 
 * <B>VSP_CHILD</B>, or 
 * <B>VSP_NEXT</B>.  0 specifies the 
 * current object.
 * 
 * @param prop_id	One of the VSP_??? constants in "vs.h".
 * 
 * @example
 * <pre>
 * 	    HWND hwnd;
 * 	    hwnd=(HWND)vsPropGetL(0,VSP_HWND);
 * </pre>
 * 
 * @see vsPropGetB
 * @see vsPropGetZ
 * @see vsPropSetZ
 * @see vsPropSetB
 * @see vsPropGetI
 * @see vsPropSetI
 * @see vsPropGetL
 * @see vsPropSetL
 * 
 * @appliesTo All_Window_Objects
 * 
 * @categories Miscellaneous_Functions
 * 
 */ 
long VSAPI vsPropGetL(int wid,int prop_id);
int VSAPI vsTopLstr(VSPLSTR *pplstr);

#define VSSTRPOSFLAG_IGNORE_CASE  1
#define VSSTRPOSFLAG_RE    2
#define VSSTRPOSFLAG_WORD  4
//#define VSSTRPOSFLAG_EXACT 8
//#define VSSTRPOSFLAG_VERSION 16
#define VSSTRPOSFLAG_UNIXRE 32
#define VSSTRPOSFLAG_BINARY  64
#define VSSTRPOSFLAG_BRIEFRE 128
#define VSSTRPOSFLAG_ACP   256


/**
 * @return Searches forward from start position specified for string given.  If 
 * string is found, the position of the string found is returned.  First 
 * character of string is 1 and NOT 0.  Returns 0 if the string is not 
 * found.
 * 
 * @param pSearchFor	String to search for.
 * 
 * @param SearchForLen	Number of bytes in <i>pSearchFor</i>.
 * You can specify -1 if pSearchFor is NULL 
 * terminated.
 * 
 * @param pBuf	Buffer to search in.
 * 
 * @param BufLen	Number of bytes in <i>pBuf</i>.
 * 
 * @param start	Character position to start searching from 
 * 1..<i>BufLen</i>.  Specify 1 to start search 
 * from firstcharacter.
 * 
 * @param SearchFlags	One or more of the following flags:
 * 
 * <dl>
 * <dt>VSSTRPOSFLAG_IGNORE_CASE</dt><dd>
 * 	Case insensitive search.</dd>
 * <dt>VSSTRPOSFLAG_RE</dt><dd>
 * 	SlickEdit regular expression search.  See
 * <b>SlickEdit Regular Expressions</b>.</dd>
 * <dt>VSSTRPOSFLAG_WORD</dt><dd>
 * 	Reserved for future used.</dd>
 * <dt>VSSTRPOSFLAG_UNIXRE</dt><dd>
 * 	UNIX regular expression search.  See
 * <b>UNIX Regular Expressions</b>.</dd>
 * <dt>VSSTRPOSFLAG_BINARY</dt><dd>
 * 	Binary search.  This allows start positions in
 * the middle of a DBCS or UTF-8 character.
 * This option is useful when editing binary
 * files (in SBCS/DBCS mode) which may 
 * contain characters which look like DBCS 
 * but are not.  For example, if you search for
 * the character ‘a’, it will not be found as the
 * second character of a DBCS sequence unless
 * this option is specified.</dd>
 * <dt>VSSTRPOSFLAG_ACP </dt><dd>
 * 	Specifies that pSearchFor and pBuf contain
 * active code page data and that an
 * SBCS/DBCS mode search should be
 * performed.  This flag is ignored if Unicode 
 * support is not active. </dd>
 * <dt>VSSTRPOSFLAG_BRIEFRE</dt><dd>
 * 	Brief regular expression search.  See
 * <b>Brief Regular Expressions</b>.</dd>
 * </dl>
 * 
 * @example
 * <pre>
 *    int i;
 *    char *ptext;
 *    ptext="t(h.s)";
 *    i=vsStrPos("t{h?s}",-1,
 *      "WHERE IS THIS",-1,
 *      1,
 *      VSSTRPOSFLAG_IGNORE_CASE|VSSTRPOSFLAG_RE);
 *    if (i) {
 *       // The first tagged expression for SlickEdit RE's is 0
 *       char word[100];
 *       int wordlen;
 *       wordlen=vsStrPosMatchLength(0);
 *       memcpy(word,ptext+vsStrPosMatchStart(0)-1,wordlen);
 *       word[wordlen]=0;
 *       vsMessageBox(word,"Tagged Expression");
 * 
 *       wordlen=vsStrPosMatchLength(-1);
 *       memcpy(word,ptext+vsStrPosMatchStart(-1)-1,wordlen);
 *       word[wordlen]=0;
 *       vsMessageBox(word,"Whole word found");
 *    }
 * 
 *    ptext="t(h.s)";
 *    StrPos(ptext,-1,
 *        "WHERE IS THIS",-1,
 *        1,
 *        
 * VSSTRPOSFLAG_IGNORE_CASE|VSSTRPOSFLAG_UNIXR
 * E);
 *    if (i) {
 *       // The first tagged expression for UNIX is 1 and not 0.
 *       char word[100];
 *       int wordlen;
 *       wordlen=vsStrPosMatchLength(1);
 *       memcpy(word,ptext+vsStrPosMatchStart(1)-1,wordlen);
 *       word[wordlen]=0;
 *       vsMessageBox(word,"Tagged Expression");
 * 
 *       wordlen=vsStrPosMatchLength(-1);
 *       memcpy(word,ptext+vsStrPosMatchStart(-1)-1,wordlen);
 *       word[wordlen]=0;
 *       vsMessageBox(word,"Whole word found");
 *    }
 * </pre>
 * 
 * @see vsStrLastPos
 * @see vsStrPosMatchLength
 * @see vsStrPosMatchStart
 * 
 * @categories String_Functions
 * 
 */ 
int VSAPI vsStrPos(const char *pSearchFor,int SearchForLen,
                   const char *pBuf,int BufLen, int start,int SearchFlags);

/**
 * @return Returns length of tagged expression found for last search
 * performed by vsStrPos, or vsStrLastPos.  Result is not defined if the
 * tagged expression was not found.
 * <p>
 * For SlickEdit and Brief regular expressions the first tagged expression
 * is 0 and the last is 9.  For UNIX, the first tagged expression is 1 and
 * the last is 0.
 *
 * @param TaggedExpression    Tagged expression number.
 *
 * @example See {@link vsStrPos} for an example.
 *
 * @see vsStrPos
 * @see vsStrLastPos
 * @see vsStrPosMatchStart
 * 
 * @categories String_Functions
 * 
 */
int VSAPI vsStrPosMatchLength(int MatchGroup);

/**
 * @return Returns start of tagged expression found for last search
 * performed by vsStrPos, or vsStrLastPos.  Result is not defined if the
 * tagged expression was not found.
 * <p>
 * For SlickEdit and Brief regular expressions the first tagged expression
 * is 0 and the last is 9.  For UNIX, the first tagged expression is 1 and
 * the last is 0.
 *
 * @param TaggedExpression	Tagged expression number.  For 
 * SlickEdit and Brief regular expressions the 
 * first tagged expression is 0 and the last is 9.  
 * For UNIX, the first tagged expression is 1 
 * and the last is 0.
 * @example See {@link vsStrPos} for an example.
 *
 * @see vsStrPos
 * @see vsStrLastPos
 * @see vsStrPosMatchLength
 * 
 * @categories String_Functions
 * 
 */
int VSAPI vsStrPosMatchStart(int MatchGroup);
/**
 * Searches backward from start position specified for string given.  If
 * string is found, the position of the string found is returned.  First
 * character of string is 1 and NOT 0.  Returns 0 if the string is not
 * found.
 *
 * @param pSearchFor	String to search for.
 * @param SearchForLen	Number of bytes in pSearchFor.
 *                      You can specify -1 if pSearchFor is NULL terminated.
 * @param pBuf	        Buffer to search in.
 * @param BufLen	    Number of bytes in pBuf.
 * @param start	        Character position to start searching from 1..BufLen.
 *                      Specify 1 to start search from first character.
 * @param SearchFlags	One or more of the following flags:
 *    <ul>
 *    <li>VSSTRPOSFLAG_IGNORE_CASE -- Case insensitive search.
 *    <li>VSSTRPOSFLAG_RE          -- SlickEdit regular expression search.
 *                                    See help on SlickEdit Regular Expressions.
 *    <li>VSSTRPOSFLAG_WORD        -- Reserved for future used.
 *    <li>VSSTRPOSFLAG_UNIXRE      -- UNIX regular expression search.
 *                                    See UNIX Regular Expressions.
 *    <li>VSSTRPOSFLAG_BINARY      -- Binary search.  This allows start positions
 *                                    in the middle of a DBCS or UTF-8 character.
 *                                    This option is useful when editing binary files
 *                                    (in SBCS/DBCS mode) which may contain characters
 *                                    which look like DBCS but are not.  For example,
 *                                    if you search for the character 'a', it will not
 *                                    be found as the second character of a DBCS
 *                                    sequence unless this option is specified.
 *    <li>VSSTRPOSFLAG_ACP         -- Specifies that pSearchFor and pBuf contain
 *                                    active code page data and that an SBCS/DBCS
 *                                    mode search should be performed.
 *                                    This flag is ignored if Unicode support is not active.
 *    <li>VSSTRPOSFLAG_BRIEFRE     -- Brief regular expression search.
 *                                    See help on Brief Regular Expressions.
 *    </ul>
 *
 * @example See {@link vsStrPos} for an example.
 *
 * @see vsStrPos
 * @see vsStrPosMatchLength
 * @see vsStrPosMatchStart
 * @see vsStrPosGetFlags
 * 
 * @categories String_Functions
 * 
 */
int VSAPI vsStrLastPos(const char *pSearchFor,int SearchForLen,
                       const char *pBuf,int BufLen, int start,int SearchFlags);

/**
 * Translate the string-style search arguments to vsStrPos() style arguments.
 * 
 * @return Bitset of VSSTRPOSFLAG_* flags required by by <b>vsStrPos</b> 
 * and <b>vsStrLastPos</b>.
 * 
 * @param pSearchFlags	One or more of the flags supported by 
 * <b>pos</b>.
 * 	
 * @see vsStrPos
 * @see vsStrLastPos
 * 
 * @categories String_Functions
 */ 
int VSAPI vsStrPosGetFlags(const char * char_flags);

/**
 * @return Returns <i>pInputStr</i> with all occurrences of <i>pSearchStr</i> 
 * replaced with <i>pReplaceStr</i>.  See <b>vsStrPos</b> function for 
 * information on valid search <i>options</i>.
 * 
 * @param pOutput	(output) Character array to copy output to.
 * 
 * @param OutputLen	Number of bytes allocated to output array.
 * 
 * @param pBytesRequired	Number of bytes required for pOutput (can 
 * be NULL).
 * 
 * @param pInputStr	Input string to translate.
 * 
 * @param InputLen	Length of input string, -1 if null-terminated.
 * 
 * @param pReplaceStr	String to replace search matches with.
 * 
 * @param ReplaceLen	Length of replace string, -1 if null-
 * terminated.
 * 
 * @param pSearchStr	String to search for.
 * 
 * @param SearchLen	Length of search string, -1 if null-
 * terminated.
 * 
 * @param SearchFlags	One or more of the following flags:
 * 
 * <dl>
 * <dt>VSSTRPOSFLAG_IGNORE_CASE</dt><dd>
 * 	Case insensitive search.</dd>
 * <dt>VSSTRPOSFLAG_RE</dt><dd>
 * 	SlickEdit regular expression search.  See 
 * SlickEdit Regular Expressions.</dd>
 * <dt>VSSTRPOSFLAG_WORD</dt><dd>
 * 	Reserved for future used.</dd>
 * <dt>VSSTRPOSFLAG_UNIXRE</dt><dd>
 * 	UNIX regular expression search.  See UNIX 
 * Regular Expressions.</dd>
 * <dt>VSSTRPOSFLAG_BINARY</dt><dd>
 * 	Binary search.  This allows start positions in 
 * the middle of a DBCS or UTF-8 character.  
 * This option is useful when editing binary 
 * files (in SBCS/DBCS mode) which may 
 * contain characters which look like DBCS 
 * but are not.  For example, if you search for 
 * the character ‘a’, it will not be found as the 
 * second character of a DBCS sequence unless 
 * this option is specified.</dd>
 * <dt>VSSTRPOSFLAG_ACP </dt><dd>
 * 	Specifies that pSearchFor and pBuf contain 
 * active code page data and that an 
 * SBCS/DBCS mode search should be 
 * performed.  This flag is ignored if Unicode 
 * support is not active. </dd>
 * <dt>VSSTRPOSFLAG_BRIEFRE</dt><dd>
 * 	Brief regular expression search.  See Brief 
 * Regular Expressions.</dd>
 * </dl>
 * 
 * @see <b>vsStrPos</b>
 * @see <b>vsStrPosGetFlags</b>
 * 
 * @categories String_Functions
 * 
 */
int VSAPI vsStrTranslate(char *pOutput, int OutputLen, int *pBytesRequired,
                         const char *pInputStr, int InputLen,
                         const char *pReplaceStr, int ReplaceLen,
                         const char *pSearchStr, int SearchLen,
                         int SearchFlags=0);


void VSAPI vsError(int errcode);


EXTERN_C_END

#endif
