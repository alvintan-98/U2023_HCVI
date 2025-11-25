// mtp_proc_info.hxx -- Facility to manage procedure information

// Revision History
// Date      Who     What
// 03-30-02  phud    Change VOID* proc_id to LWORD proc_id in writeProc().
//

#ifndef MTP_PROC_INFO_HXX
#define MTP_PROC_INFO_HXX

#ifdef CLASS_DOC

NAME

    CADENCE_PROC_NAME, ARG_INFO, MTP_PROC_INFO, BASE_PROC_INFO, and
    CADENCE_PROC_INFO

BASE CLASS
    
    Class LL_ENTRY is the base class of ARG_INFO, CADENCE_PROC_NAME, and
    MTP_PROC_INFO. Class BASE_PROC_INFO has no base class.

DESCRIPTION

    The class CADENCE_PROC_NAME stores a procedure name and its id.

    Class ARG_INFO stores argument name, type and parameter passing type.
 
    Class MTP_PROC_INFO stores the procedure name, name, number and type of 
    arguments, type of return data of the procedure/function.
    The argument linked list, arg_ll, consists of class ARG_INFO elements.

    Class BASE_PROC_INFO deals with packing, unpacking, and sending messages.

    In TCIF system, CADENCE_PROC_INFO is used to read in data from a .vti
    file, unpacks the data, and  then sets up MTP_PROC_INFO_HASH table.
    In the Debugger, CADENCE_PROC_INFO is used to get ETICS from enVison.

METHODS
    
    In ARG_INFO:

       VOID setArgName(TEXT *name)
         Sets argument name.
         
       TEXT *getArgName(VOID)
         Gets argument name.

       VOID setArgPassType(WORD type)
         Sets parameter passing type.

       WORD getArgPassType(VOID)
         Gets parameter passing type.

       TDEF getArgType(VOID)
         Gets argument type.

   In MTP_PROC_INFO:

       VOID setProcName(TEXT *name) 
         Sets procedure name.
	 
       TEXT *getProcName(VOID)
         Gets procedure name.

       VOID set_proc_num(LWORD p_num)
         Sets procedure id

       LWORD get_proc_num(VOID)
         Gets procedure id

       VOID setNumIn(COUNT num) 
         Sets number of arguments whose passing type is IN.
	 
       COUNT getNumIn(VOID) 
         Gets number of arguments whose passing type is IN.
	 
       VOID setNumOut(COUNT num) 
         Sets number of arguments whose passing type is OUT.
	 
       COUNT getNumOut(VOID)
         Gets number of arguments whose passing type is OUT.
	 
       VOID setNumInOut(COUNT num) 
         Sets number of arguments whose passing type is IN_OUT.
	 
       COUNT getNumInOut(VOID) 
         Gets number of arguments whose passing type is IN_OUT.
         	 
       VOID setNumInOut(COUNT num) 
         Sets number of arguments whose passing type is IN_OUT.

       TDEF getReturnType(VOID) 
	 Gets the type of return data.
	 
       VOID setReturnElemBSize(LWORD size)
	 Set the bsize of an element of a return array.
 
       WORD getReturnElemBSize(VOID)
	 Get the bsize of an element of a return array.

       VOID appendArg (ARG_INFO *entry) 
         Appends entry to the end of the argument list.
	 
       VOID insertArg (ARG_INFO *entry) 
         Inserts entry on the front of the argument list.

       ARG_INFO  *argNext () 
         Returns the next item in the list.
	 
       ARG_INFO  *argIterate()
	 Sets up the list for iteration. It returns the first element in
	 the list.
       ARG_INFO  *argDelHead() 
	 Deletes the first element in the list and returns a pointer to it.

   In BASE_PROC_INFO:

       MTP_PROC_INFO *iterate()
	 Returns a pointer to the first element in the proc_hash table.
	 
       MTP_PROC_INFO *next() 
         Returns the next item in the list.Returns NULL after the last item 
         has been returned.  Must be initialized by calling iterate().
	
       CADENCE_PROC_NAME *iterateName()
         Returns a pointer to the first element in the proc_name_hash table.
	 
       CADENCE_PROC_NAME *nextName() 
	 Returns the next item in the list.
	 
       writeProc(SOCK_IPC *sock_ipc, WORD dest, WORD head, LWORD proc_id,
		 WORD cmd, STS &sts)
       writeProc(SOCK_IPC *sock_ipc, WORD dest, WORD head,
		 WORD cmd, STS &sts)
         Writes proc_hash table to the socket. Procedure info needs to
         be built up before calling this method.
       
       VOID writeProcName(SOCK_IPC *sock_ipc,  WORD dest, WORD head,
			  WORD cmd, STS &sts)
         Writes proc_name_hash table to the socket. Procedure info needs to
         be built up before calling this method.
	 
       MTP_PROC_INFO_HASH *buildProcInfoAll(STRM &ipcMsg, STS &sts)
	 Reads in data from a socket/file and then builds entire procedure
	 information table.

       VOID writeProcInfoToFile(FILE *fp, STS &sts)
	 Writes procedure info proc_hash table to a file
	 
       VOID dumpProcAll(PrintFn pf)
	 Prints the entire procedure proc_hash table.
	 
       VOID dumpProcOne(MTP_PROC_INFO *proc, PrintFn pf)
         Prints the procedure info stored in proc.

       VOID dumpProcName(PrintFn pf)
	 Prints the entire procedure name proc_name_hash table.   

EXAMPLE

       1. The codes below from editor/mtp_proc_mgr.cxx try to build an
          entire procedure information hash table from the Debugger and
          write it to a file.
	 
       //build mtp procedure information table
       buildProcInfo (sts); 
       if(!sts.ok())
	  return;
       //write out the table to a file      
       writeProcInfoToFile(fp, sts);
    

       2. If you want to access MTP_PROC_INFO objects in the proc_hash,
	  you can write codes like this:

       BASE_PROC_INFO mtpProcInfo;
       //Set up procedure information hash table from a file(FILE *fin)
       F_STRM in_strm (fin);
       mtpProcInfo.buildProcInfoAll(in_strm, sts);
       if(!sts.ok())
 	  return NULL;
       //print MTP_PROC_INFO to your stdout
       for(MTP_PROC_INFO *proc = mtpProcInfo.iterate(); proc;
	                                     proc = mtpProcInfo.next())
           {
	   printf("Procedure Name:    %s\n", proc->getProcName());
	   printf("Procedure ID       %ld\n",proc->getProcId());
	   printf("Number of in args: %d\n", proc->getNumIn());
	   ....
	   }

      3. If you would like to access CADENCE_PROC_NAME objects in the
         proc_name_hash, you can do as follows:
      
        BASE_PROC_INFO mtpProcName;
        <Set up procedure name hash table>
        for(CADENCE_PROC_NAME *proc = mtpProcName.iterateName(); proc;
	                                     proc = mtpProcName.nextName())
           {
	   printf("Procedure Name:    %s\n", proc->getProcName());
	   printf("Procedure ID       %ld\n",proc->getProcId());
	   }
     

SEE ALSO

      IPC_MSG, SOCK_IPC, editor/test_proc_info.cxx

REVISION HISTORY

    97-07-22     jtao    Created


*****************************************************************************

 Please NOTE:

      If you modify anything in MTP_PROC_INFO, ARG_INFO or CADENCE_PROC_NAME
      classes, make sure that you update the following member functions in
      BASE_PROC_INFO class:

 receiver:

           BASE_PROC_INFO::buildProc()
           BASE_PROC_INFO::unpackArg()
 sender:
 
           BASE_PROC_INFO::packProc()
           BASE_PROC_INFO::packArg().

      Please update the test program at editor/test_proc_info.cxx and run
      test_proc_info_auto Korn shell script.

*****************************************************************************

#endif // CLASSDOC
       
#include <stdlib.h>
#include <stdio.h>	 
#include <stdarg.h>	 
#include "mtplib/struct.h"
#include "include/ltx_std.hxx"
#include "include/symbol_defs.h"
#include "include/hash.hxx"
#include "mtplib/evx_msg.hxx"	 
	 
// If you change PROC_ID_TO_MODULE_ID, also change EVO_BaseMid::GetModuleId
#define PROC_ID_TO_MODULE_ID(PROC_ID) ((PROC_ID) >> 16)
#define MODULE_ID_TO_PROC_ID(MOD_ID)  ((MOD_ID)  << 16)

// Only need to increment version when pack PROC_INFO additions are made that 
// go beyond the info_flags mechanism in MTP_PROC_INFO and ARG_INFO. 
const WORD CURRENT_PROC_INFO_VERSION = 1;

#ifdef UNUSED_CADENCE
const WORD CADENCE_PROCEDURE_INFO   = 0;
const WORD CADENCE_TEST_METHOD_INFO = 1;
#endif // UNUSED_CADENCE

const WORD word_size = sizeof(WORD);
const WORD lword_size = sizeof(LWORD);
const WORD lcount_size = sizeof(LCOUNT);
const WORD count_size = sizeof(COUNT);

const LWORD BAD_TMETHOD_PTR = 0xffffffff;

const INT   PSIZE = 8192;           // Size of procedure info hash table

enum SortType {BY_NAME, BY_ID};   // Key word of procedure info hash table
//For enVison calling  Cadence proc info, the proc hash table is sorted by
//proc id. When Cadence calling enVison etics, proc hash table is sorted by
//etic name. 

enum MethodName {
    NOT_AN_ENTRY_POINT = -1,
    EXECUTE_METHOD = 0,
    PARAM_CHECK_METHOD,
    INITIALIZE_METHOD,
    NUM_METHOD_NAMES   // Must be last
};

struct MethodInfo {
    LWORD proc_id;
    TDEF  return_tdef;            // no_typ implies procedure
    // BOBG: May need in future: LWORD return_len;    // Return length in bytes
    TEXT *return_env_modifier;    // Handles "tm_rlst" in "word tm_rlst" 
};


class ARG_INFO : public LL_ENTRY
    {
public:
	ARG_INFO(const char *name=NULL);
	~ARG_INFO();


	TEXT *getArgName(VOID) {return arg_name;}
	VOID setArgPassType(WORD type) {s_type = type;}
	WORD getArgPassType(VOID) {return s_type;}
	TDEF getArgType(VOID) {return typ;}
	VOID setArgBSize(LCOUNT b_size) {bsize = b_size;}
	LCOUNT getArgBSize (VOID) { return bsize;}
        INT  getIntDefaultValue()            { return default_int; }
        DOUBLE getDoubleDefaultValue()       { return default_double; }
        TEXT *getTextDefaultValue()          { return default_text; }
        TEXT *getDefaultValueString()        { return default_value_string; }

        // Version 1 additions 
        // NOTE: Bits in info_flags allow future expansions without 
        //       incrementing version number.
        VOID  setInfoFlags(LWORD flags)      { info_flags = flags; }
        LWORD getInfoFlags()                 { return info_flags; }
        VOID  setDefaultType(BASE_TYP type)  { default_type = type; }
        LWORD getDefaultType()               { return default_type; }
        TEXT  *getDisplayExpr()              { return display_expr; }
        TEXT  *getEnvTypeModifier()          { return env_type_modifier; }
        VOID  setObjectType(ev_type type)    { object_type = type; }
        ev_type getObjectType()              { return object_type; }
        TEXT  *getArgComment()               { return arg_comment; }
	VOID  setArgStructNum(StructNum num) { struct_num = num; }
	StructNum getArgStructNum()          { return struct_num; }
        BOOL  isArrayOf()  
              { return is_array_of_type(typ.base_typ); }
	
private:
	TEXT   *arg_name;  //argument name
	WORD   s_type;     //parameter passing type IN, OUT, IN_OUT
	LCOUNT bsize;      //declared size of a basic element: bits for sets, bytes for others 
	TDEF   typ;        //argument type float, integer, ...
        TEXT   *default_value_string; // Default value of the argument
        DOUBLE default_double;
        INT    default_int;
        TEXT   *default_text;
 
        // Version 1 additions
        LWORD info_flags;         // Uses info flag constants (see "symbol_defs.h")
        TEXT *env_type_modifier;  // Handles "tm_rlst" in "word tm_rlst" 
        ev_type object_type;      // Handles EV_BIN for "bin object" and "string bin"
        BASE_TYP default_type;    // Default type
        TEXT *display_expr;       // Handles: display if "ENVISION_EXPRESSION"
        TEXT *arg_comment;        // Handles: Arg comment after arg declaration
        StructNum struct_num;     // Struct num
    };

//define an arg_info linked list
DEFINE_LL(ARG_INFO);

class MTP_PROC_INFO : public LL_ENTRY
    {
public:
	MTP_PROC_INFO(const char *name=NULL);
 	~MTP_PROC_INFO();

	TEXT *getProcName(VOID)   {return proc_name;}
	TEXT *getModuleName(VOID) {return proc_name;}  // same as getProcName()

        MethodInfo *getMethodInfo(MethodName enum_name)  
             { return &method_info[enum_name]; }

	LWORD getMethodProcID(MethodName enum_name) {return method_info[enum_name].proc_id;}
	void  setMethodProcID(MethodName enum_name, LWORD procid)
              { method_info[enum_name].proc_id = procid; }

	LWORD getProcId(VOID)     {return proc_id;}
	VOID  setProcId(LWORD id) {proc_id = id;}
	LWORD getModuleId(VOID)   {return PROC_ID_TO_MODULE_ID(proc_id);}  // 1st 16 bits of proc_id is module id

	WORD getNumIn(VOID) {return num_in;}
	VOID setNumIn(WORD num) {num_in = num;}
	WORD getNumOut(VOID) {return num_out;}
	VOID setNumOut(WORD num) {num_out = num;}
	WORD getNumInOut(VOID) {return num_in_out;}
	VOID setNumInOut(WORD num) {num_in_out = num;}

	WORD getNumArg(VOID) {return num_arg;}
	VOID setNumArg(WORD args) {num_arg = args;}

	TDEF getReturnType(VOID) {return return_type;}
	WORD getReturnElemBSize(VOID) { return elem_bsize;}
	VOID setReturnElemBSize(LWORD bsize) {elem_bsize = bsize;}

	TEXT *getSigStamp(VOID) {return sig_stamp;}
	VOID setSigStamp(const char *sig_stamp); 
	
	VOID appendArg (ARG_INFO *entry) {arg_ll.append(entry);}
	VOID insertArg (ARG_INFO *entry) {arg_ll.insert(entry);}
	ARG_INFO  *argNext ()   {return arg_ll.next();}
	ARG_INFO  *argIterate() {return arg_ll.iterate();}
	ARG_INFO  *argDelHead() {return arg_ll.del_head();}
	
	//compare() is a virtual function in LL_ENTRY
	INT compare (const char *str);
	INT compare (INT i) { return (LL_ENTRY::compare (i));} 
	INT compare (const LL_ENTRY *e) { return (LL_ENTRY::compare (e));}   
	INT compare (VOID *val, WORD num);


        // Version 1 additions
        // NOTE: Bits in info_flags allow future expansions without 
        //       incrementing version number.
#ifdef UNUSED_CADENCE
        WORD  getProcInfoType()            { return proc_info_type; }
        VOID  setProcInfoType(WORD type)   { proc_info_type = type; }
        BOOL  contains_procedure_info()    { return (proc_info_type == CADENCE_PROCEDURE_INFO); }
#endif // UNUSED_CADENCE
        LWORD getInfoFlags()               { return info_flags; }
        VOID  setInfoFlags(LWORD flags)    { info_flags = flags; }
        TEXT *getMethodPath()              { return method_path; }
        TEXT  *getReturnEnvTypeModifier()  { return return_env_type_modifier; }
        WORD  getPhases()                   { return phases; }
        VOID  setPhases(WORD set_phases)   { phases = set_phases; }

        VOID  dumpMethodInfo(PrintFn pf, MethodName enum_name);


private:
	TEXT *proc_name;     // procedure name
	WORD num_in;         // number of IN arguments 
	WORD num_out;        // number of OUT arguments 
	WORD num_in_out;     // number of IN_OUT arguments
	WORD num_arg;        // number of total arguments 
	LWORD proc_id;       // procedure id ie. which procedure 

        WORD phases;         // Number of phases supported by procedure
	
	TDEF  return_type;   // none implies a procedure
	LWORD elem_bsize;    // Bsize of an array element in a return array

        TEXT *sig_stamp;     // signature stamp
	ARG_INFO_LL arg_ll;  // list of arguments in the procedure
	                              
	VOID deleteArgList(); // delete argument list

        // Version 1 additions
#ifdef UNUSED_CADENCE
	WORD  proc_info_type; // CADENCE_PROCEDURE_INFO, CADENCE_TEST_METHOD_INFO
#endif // UNUSED_CADENCE
        LWORD info_flags;     // Uses info flag constants (see "symbol_defs.h")
	TEXT *method_path;    // Method path (only for CADENCE_TEST_METHOD_INFO)
        TEXT *return_env_type_modifier;  // Handles "tm_rlst" in "word tm_rlst" 
	MethodInfo method_info[NUM_METHOD_NAMES];
    };

//define MTP_PROC_INFO hash table
DEFINE_HASH (MTP_PROC_INFO, MTP_PROC_INFO_HASH);

#endif 
