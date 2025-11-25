/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: shmem

	Created: Don Organ, April 12, 1990

	Purpose: A browser for shared memory.

	History:
	  6-24-93  vas  Revised ifdef D50/D100/MM for multiple TPAs
	  3-17-94  vas  Corrected bits multiple TPA selection
	  5-16-97  vas  Revised 'bits' value to call 'strtoul' instead of 'strtol'
	  7-29-97  MWS  Removed M_TPA code.
 	  10-2-97  VG   Changed ALL printf, fprintfs to send output to ONE stream.
	  6-18-99  vas  Revised calls of GetPinLog() for multi-site (SPR LTXun3434)
         03-01-00  jhj  LTXun07690: Changed to pass tester_tcid to tr_init_tpa()
                        for hardware initialization.
	  08-15-00 alam Added ab_table, ab_table_dbg

  *  *  *  *  *  N O T E   F R O M   T H E   U I   D E P A R T M E N T  *  *  *  *  *
    
  *  Please refrain from using 'printf', 'fprintf(stdout' and 'fprintf(stderr'      *
     in the code below. With the mix that was in here, io redirection resulted in
  *  incomplete listings compared to the screen. Please use 'fprintf(output_stream',
     otherwise Randy will personally come to where ever you may be located, and
  *  have a 'hissy-fit'. Thank you.  -Val                                           *

  *  *  *  *  *  N O T E   F R O M   T H E   U I   D E P A R T M E N T  *  *  *  *  *
   

 ***************************************************************************/

#include "stgcore/licensing/client/Check.h"
LICENSE_CHECK("Development");

#define COMPILE_SCCS 1
#undef COMPILE_SCCS


#include <stdio.h>
#include <ctype.h>
#include <signal.h>
#include <tpa_stage3.h>

#include <TestProg_TRIL.hxx>
#include <Device.hxx>
#include <Pwid.hxx>
#include <GhostExec.hxx>

#include <X11/Xlib.h>
#include <motif_common.hxx>
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <stdlib.h>
#include <Xm/Xm.h>
#include <UTL_UDSTaskDescription.h>
#include <UTL_FocusFrequency.h>

#include <Vx6_Attr.hxx>

#include <envdebug/ENVDebugOption.hxx>
#include <Profiler/ProfilerSetup.hxx>

#include <mtplib/mtbf_log.hxx>

static const char *prog_name;
static FILE *output_stream = stdout; //// LTXtr13337, 10-2-97 VG

#define INTERACTIVE_DUMP "inter"
#define STDERR_DUMP "stderr"
#define OBJECT_DUMP "object"
#define ENVDEBUG_DUMP "envdebug"
#define SHMPTR_DUMP "shmptr"
#define EXPR_DUMP "expr"
#define SHARED_STRING_DUMP "shared_string"
#define RESOURCE_MANAGER_DUMP "resource_manager"
#define WID_MANAGER "wids"
#define LTSA_MANAGER "ltsa"
#define PATTERN_MANAGER "patinfo"
#define ATTR_DUMP  "attr"
#define ARRAY_DUMP  "array"
#define XLATE_TABLE "xlate"
#define PGID_DUMP "pgid"
#define PWID_DUMP "pwid"
#define SPID_DUMP "spid"
#define BITS_STUFF "bits"
#define PLID_DUMP "plid"
#define FILE_DUMP "read"
#define STATEMENT_ID_DUMP "statement_id"
#define SYMTAB_DUMP "symtab"
#define VCFID_DUMP "vcfid"
#define WFTID_DUMP "wftid"
#define WFT_NAMEID_DUMP "wft_nameid"
#define WF_TRANSITION_ACTIVITY "wf_transition_activity"
#define PROG_STUFF "prog"
#define TEST_PROG_DUMP "testprog"
#define LINK_EDGES "link"
#define CONTROL_PROGRAM "control"
#define TR_SP_DUMP "tr_sp"
#define EV_TS_DUMP "ev_ts"
#define EV_SID_DUMP "ev_sid"
#define DYNAMICLINK  "DynamicLink"
#define GCELL_DUMP "gcell"
#define VECTORID_DUMP "vector_id"
#define DIRID_DUMP "dirid"
#define DOMAIN_DIRID_DUMP "domain_dirid"
#define PSELID_DUMP "pselid"
#define DOMAIN_PSELID_DUMP "domain_pselid"
#define ALIASGROUPID_DUMP "aliasgroupid"
#define IDGWID_DUMP "gwid"
#define PAIRID_DUMP "pair_id"
#define UDSTASK_DUMP "UDStasks"
#define FFF_DUMP "FocusFrequency"
#define GLOBAL_OPTIONS "UDSGlobalOptions"
#define VERIFY_PATTERN "verify_pat"

int tr_single_pass = 1;

#define ALIGN_DOWN_8(add) (reinterpret_cast<intptr_t>(add) & ~0x7)      // 32_to_64_porting
#define ALIGN_UP_8(add) (((reinterpret_cast<intptr_t>(add))+8) & ~0x7)  // 32_to_64_porting


// diana, 3/2005
// This debug symbol is never defined.
// These function use to be called for the "shmptr save" and "shmptr load" commands 
// But saving and loading binary files (evc files) has not been supported for some
// time. So we are not keeping these commands in the new implementation - but I want
// to leave the code here for reference if this is ever to be resurrected.
#ifdef OLD_SHARED_MEMORY
void shmptr::
save_to_file (char *file_name)
{
    ev_shmmem::MapAll ();
    FILE *fid;

    if ((fid = fopen (file_name, "w")) == NULL) {
	fprintf ( output_stream, "Can't open %s for writing!\n", EV_NS(file_name));
	return;
    }
    int size = SHARED_MEM_SEGMENT_SIZE;

    for (int segment = 1; ev_shmmem::segment_list[segment] -> segment != 0; segment++) {
	int bytes_written = fwrite ((char *) &(ev_shmmem::segment_list[segment] -> segment), 1, size, fid);

	if (bytes_written != size) {
	    fprintf ( output_stream, "Error writing to %s. Tried to write %d bytes, wrote %d\n", EV_NS(file_name), size, bytes_written);
	    fclose (fid);
	    return;
	}
    }				       /* for segment */
    fclose (fid);
}				       /* save_to_file */

void shmptr::
restore_from_file (char *file_name)
{
    ev_shmmem::MapAll ();
    FILE *fid;

    if ((fid = fopen (file_name, "r")) == NULL) {
	fprintf ( output_stream, "Can't open %s for reading!\n", EV_NS(file_name));
	return;
    }
    for (int segment = 1; feof (fid) == 0; segment++) {

	unsigned bytes_to_read = ev_shmmem::Map(segment);


	int total_bytes_read = 0;

	do {
	    int bytes_read = fread ((char *) (&ev_shmmem::segment_list[segment] -> segment) + total_bytes_read, 1, bytes_to_read, fid);

	    if (bytes_read == 0)
		break;
	    total_bytes_read += bytes_read;
	    bytes_to_read -= bytes_read;
	} while (bytes_to_read > 0);
    }				       /* for segment */
    fclose (fid);
}				       /* save_to_file */


void
save (char *base_file_name)
{
    FILE *fid;
    char file_name[200];

    sprintf (file_name, "%s.tr_sp", EV_NS(base_file_name));
    if ((fid = fopen (file_name, "w")) == NULL) {
	fprintf (output_stream, "Can't open %s for writing!\n", EV_NS(file_name));
	return;
    }
    int size = sizeof (*tr_sp);
    int bytes_written = fwrite ((char *) tr_sp, 1, size, fid);

    if (bytes_written != size) {
	fprintf (output_stream,"Error writing to %s. Tried to write %d bytes, wrote %d\n", EV_NS(file_name), size, bytes_written);
	fclose (fid);
	return;
    }
    fclose (fid);
    sprintf (file_name, "%s.shmptr", EV_NS(base_file_name));
    shmptr ptr;
    ptr.save_to_file (file_name);

}				       /* save */

void
load (char *base_file_name)
{
    FILE *fid;
    char file_name[200];

    sprintf (file_name, "%s.tr_sp", EV_NS(base_file_name));
    if ((fid = fopen (file_name, "r")) == NULL) {
	fprintf (output_stream,"Can't open %s for reading!\n", EV_NS(file_name));
	return;
    }
    int bytes_to_read = sizeof (*tr_sp);
    int total_bytes_read = 0;

    do {
	int bytes_read = fread (((char *) tr_sp) + total_bytes_read, 1, bytes_to_read, fid);


	if (bytes_read == 0) {
	    fprintf (output_stream,"Error reading from %s. Tried to read %d bytes, read %d\n", 
		    EV_NS(file_name), bytes_to_read + total_bytes_read, total_bytes_read);
	    fclose (fid);
	    return;
	}			       /* if bytes_read == 0 */
	total_bytes_read += bytes_read;
	bytes_to_read -= bytes_read;
    } while (bytes_to_read > 0);

    fclose (fid);
    sprintf (file_name, "%s.shmptr", EV_NS(base_file_name));
    shmptr ptr;
    ptr.restore_from_file (file_name);

}				       /* load */
#endif  /* OLD_SHARED_MEMORY */


/*-------------------------------------------
	dump_char()
  -------------------------------------------*/

#if defined(isprint)
#undef isprint
#endif

#define isprint(ch)	( ((ch)>=0x20) && ((ch) <= 0x7e) )	/* Use this since Sun's doesn't
								   consider the sign bit. */
void
dump_char (void *address)
{
    char *ptr = (char *) ALIGN_DOWN_8 (address);	/* Get to lowest 8 byte boundary */

    while (ptr < (char *) address) {
	fprintf (output_stream,".");
	ptr++;
    }
    while (reinterpret_cast<intptr_t>(ptr) < ALIGN_UP_8 (address)) {  // 32_to_64_porting
	char ch = *ptr & 0xff;

	fprintf (output_stream,"%c", isprint (ch) ? ch : '.');
	ptr++;
    }
}

/*-------------------------------------------
	dump_hex()
  -------------------------------------------*/
void
dump_hex (void *address)
{
    int *ptr = (int *) ALIGN_DOWN_8 (address);	/* Get to lowest 8 byte boundary */

    while (ptr < (int *) address) {
	fprintf (output_stream,"         ");
	ptr++;
    }
    while (ptr < (int *) ALIGN_UP_8 (address)) {
	fprintf (output_stream,"%08x ", *ptr);
	ptr++;
    }
}

/*-------------------------------------------
	dump_int()
  -------------------------------------------*/
void
dump_int (void *address)
{
    int *ptr = (int *) ALIGN_DOWN_8 (address);	/* Get to lowest 8 byte boundary */

    while (ptr < (int *) address) {
	fprintf (output_stream,"            ");
	ptr++;
    }
    while (ptr < (int *) ALIGN_UP_8 (address)) {
	fprintf (output_stream,"%12d ", *ptr);
	ptr++;
    }
}

/*-------------------------------------------
	dump_float()
  -------------------------------------------*/
void
dump_float (void *address)
{
    float *ptr = (float *) ALIGN_DOWN_8 (address);	/* Get to lowest 8 byte boundary */

    while (ptr < (float *) address) {
	fprintf (output_stream,"                ");
	ptr++;
    }
    while (ptr < (float *) ALIGN_UP_8 (address)) {
	fprintf (output_stream,"%12g ", *ptr);
	ptr++;
    }
}



/*-------------------------------------------
	dump_double()
  -------------------------------------------*/
void
dump_double (void *address)
{
    double *ptr = (double *) ALIGN_DOWN_8 (address);	/* Get to lowest 8 byte boundary */

    while (ptr < (double *) address) {
	fprintf (output_stream,"                ");
	ptr++;
    }
    while (ptr < (double *) ALIGN_UP_8 (address)) {
	fprintf (output_stream,"%12g ", *ptr);
	ptr++;
    }
}

/*-------------------------------------------
	dump_block()
  -------------------------------------------*/
void
dump_block (void *address, int count)
{
    fprintf (output_stream,"Starting Virtual Address = %p	Dumping %d bytes\n", address, count);
    fprintf (output_stream,"Address                :  ASCII   :       32 bit integers      :    hexadecimal     :           float            :   double\n");

    char *cptr = (char *) address;     /* use char * to facilitate byte addressing */

    /* Dump 8 bytes at a time, in 5 formats: character, int (hex), int (decimal), float and double */
    for (int ii = 0; ii < count; ii += 8) {
	fprintf (output_stream,"%08lx ", ALIGN_DOWN_8 (&cptr[ii]));
	shmptr s1 ((void *) ALIGN_DOWN_8 (&cptr[ii]));
	fprintf (output_stream,"%-15s ", EV_NS(s1.to_cmd_line ()));
	dump_char ((void *) ALIGN_DOWN_8 (&cptr[ii]));
	fprintf (output_stream," : ");
	dump_int ((void *) ALIGN_DOWN_8 (&cptr[ii]));
	fprintf (output_stream," : ");
	dump_hex ((void *) ALIGN_DOWN_8 (&cptr[ii]));
	fprintf (output_stream," : ");
	dump_float ((void *) ALIGN_DOWN_8 (&cptr[ii]));
	fprintf (output_stream," : ");
	dump_double ((void *) ALIGN_DOWN_8 (&cptr[ii]));
	fprintf (output_stream,"\n");
    }
}

/*-------------------------------------------
	dump_enums()
  -------------------------------------------*/
void
dump_enums ()
{

    fprintf (output_stream,"Enumeration Type and Element\t\t\t\tValue\tType\tElement\n");

    int number_of_types = ev_EnumNumberOfTypes ();

    for (int enum_type = 0; enum_type < number_of_types; enum_type++) {
	int number_of_elements = ev_EnumNumberOfElements (enum_type);

	for (int enum_element = 0; enum_element < number_of_elements; enum_element++)
	    fprintf (output_stream,"%20s%-20s\t\t%d\t%d\t%d\n", EV_NS(ev_EnumTypeName (enum_type)), EV_NS(ev_EnumGetElement (enum_type, enum_element)), ev_EnumGetValue (enum_type, enum_element), enum_type, enum_element);
    }				       /* for enum_type */
    fflush(output_stream); // 8-26-99 VG

};				       /* dump_enums() */



/*************************************************************************
	shmptr dump
*************************************************************************/

/*-------------------------------------------
	usage_shmptr()
  -------------------------------------------*/
static void
usage_shmptr ()
{
  const char *myTab = "        ";
  fprintf (output_stream, "Usage:\n");
  fprintf (output_stream,
           "  %s %s used\n"
           "%sDisplays information about shared memory usage.\n", 
           prog_name, SHMPTR_DUMP, myTab);
  fprintf (output_stream,
           "  %s %s stat [<address>]\n"
           "%sDisplay various shared memory statistics.\n"
           "%sIf address is given, display info only for that shared memory address.\n",
           prog_name, SHMPTR_DUMP, myTab, myTab);
  fprintf (output_stream,
           "  %s %s <address> [<size> | all]\n"
           "%sDump the shared memory block with the given address,\n"
           "%sformat of <address> is shm:<key>:<offset>.\n"
           "%sA default of 256 bytes will be dumped unless 'all' is specified.\n"
           "%sNote that 'all' means all of the block after the specified address,\n"
           "%swhich may or may not correspond to the beginning of the block.\n"
           "%sTo dump the block from its beginning, <address> must point there.\n", 
           prog_name, SHMPTR_DUMP, myTab, myTab, myTab, myTab, myTab, myTab); //SPR 161389
  fprintf (output_stream,
           "  %s %s enums\n"
           "%sThis capability has been moved to the expr command.\n", 
           prog_name, SHMPTR_DUMP, myTab);
  fprintf (output_stream,
           "  %s envdebug <various-commands>\n"
           "%sThe envdebug command provides additional shared memory debug capabilities.\n", 
           prog_name, myTab);
}				       /* usage_shmptr */

static void
shmptr_dump (int argc, char **argv)
{
    if (argc < 2) {
	usage_shmptr ();
	return;
    }

    EV_RefString refString;

    if (strcmp (argv[1], "stat") == 0) {
      if (argc == 3) {
          // stat on one address
          shmptr s1 (argv[2]);
          s1.DebugDump(output_stream);
	}
	else {
          EV_SharedMemory::PrintStats(&refString);
          Expr::stats(&refString);
	}
        fprintf(output_stream, "%s\n", refString.getSafeString());
    }
    else if (strcmp (argv[1], "used") == 0) {
      EV_SharedMemory::PrintMemoryUsed(&refString);
      fprintf(output_stream, "%s\n", refString.getSafeString());
    }
    else if (strncmp (argv[1], "shm:", 4) == 0) {

      unsigned32 totalBlockSize = 0;
      unsigned32 blockOffset = 0;

      // make the shmptr and dump its header - we want to handle the possiblity that
      // the shmptr might not be pointing to the beginning of the block so we need
      // the DumpHeader function (which handles that for us) to tell us the total
      // block size and our offset into it
      shmptr s1 (argv[1]);
      s1.DumpHeader(totalBlockSize, blockOffset, &refString);

      // this is the amount of the block that is after our pointer
      unsigned32 blockSize = totalBlockSize - blockOffset;

      unsigned32 sizeToDump = blockSize;
      if (argc == 3) {
        // if the arg is all we already set the size to the blockSize
        // otherwise read the size specified
        if (strcmp (argv[2], "all") != 0)
          sizeToDump = atoi(argv[2]);
      }
      else
        // if there is no size given, don't dump more than 256
        if (sizeToDump > 256)
          sizeToDump = 256;

      if (blockSize > sizeToDump)
        refString.concatSprintf
          ("\nThis memory block has %d bytes beyond the address you provided: %s!\n"
           "Dumping only %d. To dump all - pass in 'all' as the size.\n", 
           blockSize, argv[1], sizeToDump);
      if (totalBlockSize > blockSize)
        refString.concatSprintf
          ("\nThis memory block contains %d bytes before the address you provided: %s.\n"
           "To dump the block from its start, subtract this value from the offset.\n",
           totalBlockSize - blockSize, argv[1]);

      fprintf(output_stream, "%s\n\n", refString.getSafeString());
      dump_block (s1.dref(), sizeToDump);
    }
    else
      usage_shmptr ();
}


/*************************************************************************
	shmptr debug feature interface
*************************************************************************/
static void
envdebug_dump (int argc, char **argv)
{
  ENVDebugOption *dbgOption = ENVDebugOption::instance();
  if (dbgOption == NULL) {
    fprintf(output_stream, "Sorry - can't find the ENVDebugOption instance\n");
    return;
  }

  // increment over the "envdebug" command and call the option execute
  const char **firstArg = (const char**)(argv+1);
  const ENVDebugOptionData &commandData =
    dbgOption->parsing(argc-1, firstArg, OptionExecute);

  // print the results
  const EV_RefString help = commandData.GetHelp();
  if (!help.isEmpty())
    fprintf(output_stream, "%s\n", help.getString());

  const EV_RefString badArg = commandData.GetUnknownArgs();
  if (!badArg.isEmpty())
    fprintf(output_stream, "\nUnknown argument: %s\n\n", badArg.getString());

  const EV_RefString err = commandData.GetErrorMsg();
  if (!err.isEmpty())
    fprintf(output_stream, "%s\n", err.getString());

  const EV_RefString rep = commandData.GetReport();
  if (!rep.isEmpty())
    fprintf(output_stream, "%s\n", rep.getString());
}

static void
resource_manager_dump()
{
   UTL_RESOURCE_MANAGER* mgr = UTL_RESOURCE_MANAGER::instance();
   if( mgr ) mgr->DebugDump( output_stream );
   else fprintf( output_stream, "can't get resource manager info\n" );
}

/*************************************************************************
	shared_string dump
*************************************************************************/

/*-------------------------------------------
    usage_shared_string()
  -------------------------------------------*/
static void
usage_shared_string ()
{
    fprintf (output_stream,"Usage: %s %s shared_string\n", EV_NS(prog_name), EV_NS(SHARED_STRING_DUMP));
    fprintf (output_stream,"\texpr_address is a shared memory address in format\n");
    fprintf (output_stream,"\tof shm:key:offset\n");
}				       /* usage */

static void
shared_string_dump (int argc, char **argv)
{
    if (argc == 2) {
	SharedString *ptr = NULL;
	if (strncmp ("shm:", argv[1], sizeof ("shm:") - 1) == 0) {	/* shared memory address */
	    SharedStringPtr s1 (argv[1]);


	    ptr = s1.dref ();
	}
	if( ptr ) ptr -> DebugDump (output_stream);
	fflush(output_stream); // 8-26-99 VG
    }
    else
	usage_shared_string ();
}

/*************************************************************************
	expr dump
*************************************************************************/

/*-------------------------------------------
    usage_expr()
  -------------------------------------------*/
static void
usage_expr ()
{
  const char *myTab = "        ";
  fprintf (output_stream, "Usage:\n");
  fprintf (output_stream, 
           "  %s %s <expr_address> | <expr_name> \n"
           "%sexpr_address is a shared memory address formatted as shm:key:offset\n",
           prog_name, EXPR_DUMP, myTab);

  fprintf (output_stream,
           "  %s %s enums\n"
           "%sList the enumerations available to expressions.\n", 
           prog_name, EXPR_DUMP, myTab);

  fprintf (output_stream,
           "  %s %s multi-site\n"
           "%sList the multi-site expressions found in the ExprTable\n"
           "%sof each BaseSymbol along with their NeedsEval state.\n", 
           prog_name, EXPR_DUMP, myTab, myTab);

  fprintf (output_stream,
           "  %s %s all\n"
           "%sList the all expressions found in the ExprTable\n"
           "%sof each BaseSymbol along with their NeedsEval state.\n", 
           prog_name, EXPR_DUMP, myTab, myTab);

}				       /* usage */

static void
expr_dump (int argc, char **argv)
{
    if (argc == 2) {
      if (strcmp (argv[1], "enums") == 0) {
        dump_enums ();
      }
      else if (strcmp (argv[1], "multi-site") == 0 ||  strcmp (argv[1], "all") == 0) {
        int numSymbols = TR_GetNumOfNames(EV_NOTHING);
        BaseSymbol **symList = new BaseSymbol*[numSymbols];
        EV_GetObjectPtrList(symList, numSymbols, EV_NOTHING);

        for (int sym = 0; sym < numSymbols; sym++) {
          BaseSymbol *nextBaseSymbol = symList[sym];
          if (nextBaseSymbol == NULL) 
            continue;

          ev_ExprTable &exprTable = nextBaseSymbol->GetExprTable();
          int numExpr = exprTable.NumDataTableEntries();
          for (int i = 0; i < numExpr; i++) {
            const ev_ExprTableData *tableData = exprTable.GetTableData(i);
            if (tableData != NULL  &&  !tableData->IsArray()) {
              Expr *expr = tableData->GetExpr();
              if (expr != NULL  &&  expr->IsStatusFlagSet (MULTI_VALUED)) {
                const char *exprName = expr->GetName();
                fprintf(output_stream, 
                        "In BaseSymbol %s, expr %s is multi-site, NeedsEval is %s\n",
                        nextBaseSymbol->GetFullName(), 
                        ((exprName == NULL) ? expr->to_cmd_line() : exprName),
                        ((expr->NeedsEval()) ? "true" : "false"));
              }
              else if (expr != NULL  &&  strcmp (argv[1], "all") == 0) {
                const char *exprName = expr->GetName();
                fprintf(output_stream, 
                        "In BaseSymbol %s, expr %s is single valued, NeedsEval is %s\n",
                        nextBaseSymbol->GetFullName(), 
                        ((exprName == NULL) ? expr->to_cmd_line() : exprName),
                        ((expr->NeedsEval()) ? "true" : "false"));
              }
            }
          }
          nextBaseSymbol = nextBaseSymbol->GetNextEvaObject();
        }
      }
      else {
	Expr *ptr = NULL;
	if (strncmp ("shm:", argv[1], sizeof ("shm:") - 1) == 0) {	/* shared memory address */
	    ExprPtr s1 (argv[1]);

	    ptr = s1.dref ();
	}
	else
	    ptr = BaseSymbol::ExprLookup (argv[1]);
	if (ptr == NULL) {
	    fprintf (output_stream,"%s %s: bad expression name\n", EV_NS(prog_name), EV_NS(argv[1]));
	    return;
	}
	ptr -> DebugDump (output_stream);
	char buffer[8192];
	unsigned int chk_sum;
	int size = ptr -> FlattenRPN (buffer, sizeof (buffer), chk_sum);
	fprintf (output_stream, "FlattenRPN = %d 0x%X -> %s <-\n",  size, chk_sum, EV_NS(buffer));
	fflush(output_stream); // 8-26-99 VG
      }
    }
    else
	usage_expr ();
}


static void verify_pattern_usage () 
{
    fprintf (output_stream,"Usage:\t%s %s <pattern name>\n", EV_NS(prog_name), EV_NS(VERIFY_PATTERN));
}

static void
VerifyPattern (int argc, char **argv)
{

    if (argc < 2) {
	verify_pattern_usage ();
	return;
    }


    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);
    BaseSymbol* obj = TR_FindSymbol(argv[1]);
    if (obj != NULL)

    EV_Command(EXEC_UNISON_VERIFY_PATTERN, obj);
}


/*************************************************************************
	object dump
*************************************************************************/
static void
usage_object ()
{
    fprintf (output_stream,"Usage:\n");
    fprintf (output_stream,"%s %s [name1 name2 name3 ...] [-V] [-A] [-T ev_type]\n", EV_NS(prog_name), EV_NS(OBJECT_DUMP));
    fprintf (output_stream,"\tname#\t\t:optional argument, if specified, only objects with the names given are dumped\n");
    fprintf (output_stream,"\t\t\t  NOTE: the -A argument overrides the names to be dumped.\n");
    fprintf (output_stream,"\t-V\t\t: Verbose mode. Defaults to NON_Verbose mode\n");
    fprintf (output_stream,"\t\t\t  NON_Verbose simply verifies the existence of an object\n");
    fprintf (output_stream,"\t-A\t\t: Dump all objects in symbol table\n");
    fprintf (output_stream,"\t-T\t\t: Dump all objects of a certain type\n");
    fprintf (output_stream,"\n");
}


static void
object_dump (int argc, char **argv)
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

    extern int tr_sw_test_trace;
    char *name[100];
    int name_index = 0;
    char *file = NULL;

    if ((argc > 7) || (argc < 2)) {
	usage_object ();
	return;
    }

    int start = 0;
    boolean dumpall = FALSE;
    int old_test_trace = tr_sw_test_trace;
    ev_type type = EV_NOTHING;

    boolean verbose = FALSE;
    boolean unison_dump = FALSE;

    for (int ii = 1; ii < argc; ii++) {
	if (argv[ii][0] == '-') {
	    switch (argv[ii][1]) {
	    case 'V':
	    case 'v':
		verbose = TRUE;
		break;
	    case 'U':
	    case 'u':
		unison_dump = TRUE;
		break;
	    case 'A':
	    case 'a':
		dumpall = TRUE;
		break;
	    case 'T':
	    case 't':
		type = ev_GetType (argv[++ii]);
		if (type == EV_NOTHING) {
		    fprintf (output_stream,"No such type %s\n", EV_NS(argv[ii]));
		    return;
		}
		break;
	    default:
		break;
	    }
	}
	else
	    name[name_index++] = argv[ii];
    }

    if ((name_index == 0) || dumpall)
      {
	  EV_DebugDump (output_stream, 0, type, NULL, verbose);
	  fflush(output_stream); // 8-26-99 VG
      }
    else {
      for (int jj = 0; jj < name_index; jj++)
	{
	  if (unison_dump == FALSE) {
	    EV_DebugDump (output_stream, 0, type, name[jj], verbose);
	    fflush(output_stream); // 8-26-99 VG
	  }
	  else
	    {
	      BaseSymbol* obj = TR_FindSymbol(name[jj]);
	      if (obj != NULL)
		EV_Command(EXEC_UNISON_DEBUG_DUMP, obj);
	    }
	}	    
    }
}

/*************************************************************************
	control_program()
*************************************************************************/

static void
control_program ()
{
    char command_buffer[100];
    sprintf (command_buffer, "control_ev +C %d +P %d&", tr_sp -> tcid, tr_sp -> test_prog_index);
    fprintf (output_stream,"Spawning %s\n", EV_NS(command_buffer));
    system(command_buffer);

}

/*************************************************************************
	array_dump()
*************************************************************************/

static boolean
array_dump (int argc, char **argv)
{
    boolean usage = FALSE;
    boolean status = FALSE;
    int arrayNum = -1;     // -1 for array num to debug dumps prints all
    char *arrayNumEnd = NULL;
    
    switch (argc) {
      case 2:
        if (strcmp(argv[1], "memory") == 0) {
            usage = TRUE;
            status = TRUE;
            ev_ArrayId::MemoryStats(FALSE);
            break;
        }
        if (strcmp(argv[1], "all") != 0)
            arrayNum = strtol(argv[1], &arrayNumEnd, 10);
        if (arrayNumEnd != argv[1]) {
            usage = TRUE;
            status = ev_ArrayId::DebugDumpData(arrayNum);
        }
        break;
      case 3:
        if (strcmp(argv[1], "memory") == 0) {
            usage = TRUE;
            status = TRUE;
            if (strcmp(argv[2], "summary") == 0)
                ev_ArrayId::MemoryStats(FALSE);
            else if (strcmp(argv[2], "full") == 0)
                ev_ArrayId::MemoryStats();
            else {
                usage = FALSE;
            }
            break;
        }
        if (strcmp(argv[1], "stats") == 0) {
            if (strcmp(argv[2], "all") != 0)
                arrayNum = strtol(argv[2], &arrayNumEnd, 10);
            if (arrayNumEnd != argv[2]) {
                usage = TRUE;
                status = ev_ArrayId::DebugDumpStats(arrayNum);
            }
        }
        break;   
      default:
        break;
    }
    fflush(output_stream); // 8-26-99 VG

    if (usage == FALSE) {
	fprintf(output_stream,"Usage:\n1. %s %s [stats] {all | array-number}\n",
                EV_NS(prog_name), EV_NS(ARRAY_DUMP));
	fprintf(output_stream,"\n2. %s %s memory [summary | full]\n",
                EV_NS(prog_name), EV_NS(ARRAY_DUMP));
    }
    else if (status == FALSE)
        fprintf(output_stream,"Invalid array number: %d\n", arrayNum);
    return status;
}

/*************************************************************************
	attr_dump()
*************************************************************************/

/*-------------------------------------------
	attr_usage()
  -------------------------------------------*/
static void
attr_usage ()
{
    fprintf (output_stream,"Usage:\t%s %s [all] [decode <hex number>] [encode <field_name> ...]\n", EV_NS(prog_name), EV_NS(ATTR_DUMP));
}

/*-------------------------------------------
	attr_dump()
  -------------------------------------------*/
static boolean
attr_dump (int argc, char **argv)
{
    if (argc < 2) {
	attr_usage ();
	return FALSE;
    }

    if (strcmp (argv[1], "all") == 0) {
	Vx6_Attr::TableDebugDump (output_stream);
	return TRUE;
    }
    else if (strcmp (argv[1], "decode") == 0) {
	if (argc != 3) {
	    attr_usage ();
	    return FALSE;
	}

	unsigned32 data[4];
	if (sscanf (argv[2], "%x:%x:%x:%x", &data[0], &data[1], &data[2], &data[3]) < 4)
	    fprintf (output_stream, "attr decode must be in form hex_num:hex_num:hex_num:hex_num (01234567:89abcdef:01234567:89abcdef)\n");
	else {
	    TS_Attr attr (data);
	    fprintf (output_stream,"%s =", EV_NS(argv[2]));
	    fprintf (output_stream, "DriveMajor = %d : CompareMajor = %d\n", attr.DriveMajor(), attr.CompareMajor());
	    attr.DebugDump (output_stream);
	}

	printf ("\n");
    }
    else if (strcmp (argv[1], "encode") == 0) {
	if (argc >= 3) {
	    TS_Attr attr (AttrNorm);
	    AttrFieldIndex MaxField = attr.MaxFieldIndex ();
	    for (int field_name = 2; field_name < argc; field_name++) {
		for (AttrFieldIndex ii = 0; ii <= MaxField; ii++) {
		    AttrValueIndex value_index = attr.FindValueName (ii, argv[field_name]);
		    if (value_index != EVA_VALUE_NOT_VALID) {
			attr.Substitute (ii, value_index);
			break;
		    }
		}
	    }
	    fprintf (output_stream,"Attribute bits = %s\n", EV_NS(attr.id ()));
	    fflush(output_stream); // 8-26-99 VG
	}
	else
	    attr_usage ();
    }
    else
	attr_usage ();
    return 2;    //Added for Insure ++
}

/*************************************************************************
	ltsa_mgr_dump()
*************************************************************************/
/*-------------------------------------------
	ltsa_mgr_dump()
  -------------------------------------------*/
static void
ltsa_mgr_dump (int, char **)
{
}

/*************************************************************************
	pattern_mgr_dump()
*************************************************************************/
/*-------------------------------------------
	pattern_mgr_dump()
  -------------------------------------------*/
static void
pattern_mgr_dump (int, char **)
{
    EV_Command(EXEC_DUMP_VSA);
}

/*************************************************************************
	xlate_dump()
*************************************************************************/

/*-------------------------------------------
	xlate_usage()
  -------------------------------------------*/
static void
xlate_usage ()
{
    fprintf (output_stream,"Usage:\t%s %s [all] [drive] [cmp]\n", EV_NS(prog_name), EV_NS(XLATE_TABLE));
}

/*-------------------------------------------
	xlate_dump()
  -------------------------------------------*/
static void
xlate_dump (int argc, char *argv[])
{
	if (argc < 2)
	{
		xlate_usage ();
		return;
	}

	boolean DrvDump = FALSE, CmpDump = FALSE;
	boolean WfdDump = FALSE, EntryDump = FALSE;
	int major = 0, minor = 0;
	if (strcmp("all", argv[1]) == 0)
	{
		DrvDump = TRUE;
		CmpDump = TRUE;
	}
	else if (strcmp("drive", argv[1]) == 0)
		DrvDump = TRUE;
	else if (strcmp("cmp", argv[1]) == 0)
		CmpDump = TRUE;
	else
	{
		fprintf(output_stream, "Invalid argument [%s]\n", argv[1]);
		xlate_usage();
		return;
	}

	if (DrvDump)
	{
		EV_WaveformValidate &drv = EV_CURTP -> GetDriveWFValidate();
		drv.DebugDump(output_stream, 0);
	}
	if (CmpDump)
	{
		EV_WaveformValidate &cmp = EV_CURTP -> GetCompareWFValidate();
		cmp.DebugDump(output_stream, 0);
	}
}

/*************************************************************************
	pgid_dump()
*************************************************************************/

static void
pgid_usage ()
{
    fprintf (output_stream,"Usage:\t%s %s [ all [ pin | group] | stats | <int> | <name> ]\n", EV_NS(prog_name), EV_NS(PGID_DUMP));
}

static void
pgid_print_stats()
{
    int pins = 0;
    int groups = 0;

    if (EV_CURTP != NULL) {
	Loadboard *lb = (Loadboard *) EV_CURTP -> GetActiveLoadboard ();
	if (lb != NULL) {
	    pins = lb -> NumOfPins ();
	}
    }
    fprintf (output_stream, "Number of PGID pins: %d\n", pins );
    fprintf (output_stream, "Number of PGID groups: %d\n", EV_Pgid::NumGroups () );
}

void pgid_print_pin( FILE* the_file = stdout, int the_indent = 0 );
void pgid_print_group( FILE* the_file = stdout, int the_indent = 0 );

static void
pgid_dump (int argc, char **argv)
{
    if (argc < 2) {
	pgid_usage ();
	return;
    }

    if (strcmp ("all", argv[1]) == 0) {
	if (argc == 3) {
	    if (argv[2][0] == 'p') {
		pgid_print_pin ( output_stream );
	    }
	    else if (argv[2][0] == 'g') {
		pgid_print_group ( output_stream );
	    }
	    else
		pgid_usage ();
	    return;
	}
	pgid_print_pin ( output_stream );
	pgid_print_group ( output_stream );
	return;
    }
    if( strcmp ("stats", argv[1]) == 0) {
	pgid_print_stats();
	return;
    }
    if (argv[1][0] >= '0' && argv[1][0] <= '9') {
	int len = strlen (argv[1]);
	EV_Pgid pgid ((int) strtol (argv[1], (char **) NULL, 10));
	pgid.DebugDump ();
    }
    else {
	(EV_Pgid::NameToPin (argv[1])).DebugDump ();
    }
}

/*************************************************************************
	pwid_dump()
*************************************************************************/
/*-------------------------------------------
	pwid_usage()
  -------------------------------------------*/
static void
pwid_usage ()
{
    fprintf (output_stream,"Usage:\t%s %s <hex>\n", EV_NS(prog_name), EV_NS(PWID_DUMP));
}


/*-------------------------------------------
	pwid_dump()
  -------------------------------------------*/
static void
pwid_dump (int argc, char **argv)
{
    if (argc < 2) {
	pwid_usage ();
	return;
    }

    EV_Pwid pwid (argv[1]);
    fprintf (output_stream,"Pwid:\tType = %d\n", pwid.Type ());
    fprintf (output_stream,"\tWid = %d\n", pwid.Wid ());
}

/*************************************************************************
	BITS_STUFF
*************************************************************************/

int boot_prom_reset (int tpa);

static ev_StatementIdData *BitsPtr[4] = { NULL, NULL, NULL, NULL };

enum BitsPlaceMode {
    PLACE_TC_ONLY = 0,
    PLACE_HW__TPA,
    PLACE_SIM_TPA
};

static const char *PlaceString[] = {
    " TC shared memory ",
    " Hardware TPA ",
    " Simulated TPA "
};

enum BitsUsageMode {
    USE_DEBUG = 0,
    USE_BREAK,
    USE_TRACE
};

static const char *UsageString[] = {
    " TR_DEBUG ",
    " EV_BREAK ",
    " Trace "
};


static BitsUsageMode UsageFlag = USE_DEBUG;
static BitsPlaceMode PlaceFlag = PLACE_TC_ONLY;

static int TPA_Num = 0;
static int DoLoop = 0;

static void
bits_usage ()
{
    fprintf (output_stream,"Usage: %s %s [-b | -t] [-l] ", EV_NS(prog_name), EV_NS(BITS_STUFF));
    fprintf (output_stream,"[ -h# | -s# ] statement_name [bits]  ");
    fprintf (output_stream,"\n");

    fprintf (output_stream," -b	: set the EV_BREAK arrays instead of TR_DEBUG arrays.\n");
    fprintf (output_stream," -t	: set the trace arrays instead of TR_DEBUG arrays.\n");
    fprintf (output_stream," -l	: put bits into an input loop so new values can be entered for an id\n");
    fprintf (output_stream," -h#	: use hardware TPA # (0 = TPA0, 1=TPA1, anything above 1 is viewed as a bit field (ie: 3 is TPA0 and TPA1)\n");
    fprintf (output_stream," -s#	: use simulated TPA # (0 = TPA0, 1=TPA1, anything above 1 is viewed as a bit field (ie: 3 is TPA0 and TPA1)\n");
    fprintf (output_stream,"	if either one of these two flags is left out, set bits in TC \n");
    fprintf (output_stream," statement_name	: either a lowercase string or a simple(with *) pattern.\n");
    fprintf (output_stream," bits	: debug_value (in hex without '0x' prefix).\n");

    fprintf (output_stream,"Examples:\n");
    fprintf (output_stream," %s %s sur_main\n", EV_NS(prog_name), EV_NS(BITS_STUFF));
    fprintf (output_stream,"	Print the contents of the TR_DEBUG bits for sur_main.\n");
    fprintf (output_stream," %s %s sur_main ffff\n", EV_NS(prog_name), EV_NS(BITS_STUFF));
    fprintf (output_stream,"	Set the TR_DEBUG bits for sur_main to 0xFFFF.\n");
    fprintf (output_stream," %s %s -t \"*write*\" 1\n", EV_NS(prog_name), EV_NS(BITS_STUFF));
    fprintf (output_stream,"	Set trace to true for all statement_id's matching \"*write*\".\n");
    fprintf (output_stream," %s %s -b -h0 tpa_server \n", EV_NS(prog_name), EV_NS(BITS_STUFF));
    fprintf (output_stream,"	Print the content of the EV_BREAK flag in the hardware TPA #0.\n");
    fprintf (output_stream," %s %s -b -s0 tpa_server f0 \n", EV_NS(prog_name), EV_NS(BITS_STUFF));
    fprintf (output_stream,"	Set the EV_BREAK flag in the simulator TPA #0 to 0xF0.\n");
}


int
bit_process_args (int &argc, char **&argv)
{
    argv++;
    argc--;
    BitsPtr[0] = ev_sid_ptr;
    UsageFlag = USE_DEBUG;
    PlaceFlag = PLACE_TC_ONLY;

    TPA_Num = 0;
    DoLoop = 0;

    while (argc) {
	if (argv[0][0] == '-') {       /* if it is a switch */
	    switch (argv[0][1]) {      /* look what it is */
	    case 'S':
	    case 's':
              if (PlaceFlag == PLACE_TC_ONLY) {
                  BitsPtr[0] = NULL;
                  TPA_Num = atoi (&(argv[0][2]));
                  if (TPA_Num == 2) { // to be backward compatible
                      TPA_Num = 1;
                  }
                  PlaceFlag = PLACE_SIM_TPA;

                  ev_attach_sim_tpa (TPA_Num, tr_tpa, 0);
                  BitsPtr[TPA_Num] = tr_tpa[TPA_Num].StatementIdArea;
		}
		else {
		    bits_usage ();
		    return FALSE;
		}
		break;
	    case 'H':
	    case 'h':
		if (PlaceFlag == PLACE_TC_ONLY) {
                    BitsPtr[0] = NULL;
		    TPA_Num = atoi (&(argv[0][2]));
                    int ret = -1;
                    if (TPA_Num == 2) { // to be backward compatible
                        TPA_Num = 1;
                    }
		    PlaceFlag = PLACE_HW__TPA;

                    ret = ev_attach_hw_tpa (TPA_Num, tr_tpa, 0);
                    if (ret != -1)  {
                        BitsPtr[TPA_Num] = &(tr_tpa[TPA_Num].tpa_dpr -> StatementIdArea);
                    }

                    if (ret == -1) {
			fprintf (output_stream,"ERROR(%s %s): ", EV_NS(prog_name), EV_NS(BITS_STUFF));
			fprintf (output_stream,"cannot attach to Hardware TPA %d\n", TPA_Num);
			return FALSE;
		    }
		}
		else {
		    bits_usage ();
		    return FALSE;
		}
		break;
	    case 't':
	    case 'T':
		if (UsageFlag == USE_DEBUG) {
		    UsageFlag = USE_TRACE;
		}
		else {
		    bits_usage ();
		    return FALSE;
		}
		break;
	    case 'b':
	    case 'B':
		if (UsageFlag == USE_DEBUG) {
		    UsageFlag = USE_BREAK;
		}
		else {
		    bits_usage ();
		    return FALSE;
		}
		break;
	    case 'l':
	    case 'L':
		DoLoop = 1;
		break;
	    default:
		bits_usage ();
		return FALSE;
	    }
	    argc--;
	    argv++;
	}
	else
	    break;
    }
    fflush(output_stream); // 8-26-99 VG


    return TRUE;
}

static void
do_one_id (int id, char *bits)
{
    for(int cnt = 0; cnt < MAX_TPA; cnt++) {
    if (BitsPtr[cnt] != NULL) {
    unsigned32 val = 0;
    unsigned32 *bits_ptr = &BitsPtr[cnt] -> data[id].DebugFlags;
    switch (UsageFlag) {
    case USE_BREAK:
	bits_ptr = &BitsPtr[cnt] -> data[id].BreakFlags;
	break;
    case USE_TRACE:
	bits_ptr = &BitsPtr[cnt] -> data[id].TraceFlags;
	break;
    case USE_DEBUG:
	bits_ptr = &BitsPtr[cnt] -> data[id].DebugFlags;
	break;
    }

    if (bits != NULL) {
	val = strtoul (bits, NULL, 16);
	*bits_ptr = val;
    }

    fprintf (output_stream,"Bits (%d): in ", cnt);
    fprintf (output_stream,PlaceString[(int) PlaceFlag]);
    if (PlaceFlag != PLACE_TC_ONLY) {
	fprintf (output_stream," #%d ", cnt);
    }
    fprintf (output_stream,UsageString[(int) UsageFlag]);
    fprintf (output_stream,"[%d, %s] == 0x%08x\n", 
	    id, EV_NS(statement_id_to_name ((statement_id) id)), *bits_ptr);

    if (PlaceFlag == PLACE_HW__TPA) {
	fprintf (output_stream,"\t Address == ");
	switch (UsageFlag) {
	case USE_DEBUG:
	    fprintf (output_stream,"%ld\n",
		    reinterpret_cast<char*>(&(BitsPtr[cnt] -> data[id].DebugFlags))
		    - tr_tpa[cnt].base_ptr);
	    break;
	case USE_TRACE:
	    fprintf (output_stream,"%ld\n",
		    reinterpret_cast<char*>(&(BitsPtr[cnt] -> data[id].TraceFlags))
		    - tr_tpa[cnt].base_ptr);
	    break;
	case USE_BREAK:
	    fprintf (output_stream,"%ld\n",
		    reinterpret_cast<char*>(&(BitsPtr[cnt] -> data[id].BreakFlags))
		    - tr_tpa[cnt].base_ptr);
	    break;
	default:
	    break;
	}
    }
    }
    }
}

int
bits_stuff (int argc, char **argv)
{
    char buff[80];
    statement_id id = FIRST_ID;
    int tmp;

    if (!bit_process_args (argc, argv)) {
	return FALSE;
    }


    switch (argc) {
    case 1:			       /* statement_id */
	if (match_name_to_statement_id (argv[0], &id)) {
	    while (match_name_to_statement_id (argv[0], &id)) {
		do_one_id (id, NULL);
		tmp = id;	       /* Added the variable tmp to get around the problem of
				          incrementing enums under C++ 3.0    Neela */
		tmp++;
		id = (statement_id) tmp;	/* make sure we are not looking for the same id
						   again */
	    }
	}
	else {
	    do_one_id (id, NULL);
	    if (DoLoop) {
		fprintf (output_stream, "... Looping on this id. type 'q' to quit\n");
	    }
	    while (DoLoop) {	       /* go into an loop */
		fgets (buff, 80, stdin);	/* get a line */
		if (buff[0] == 'q' || buff[0] == '\n') {
		    DoLoop = 0;
		}
		do_one_id (id, buff);
	    }
	}
	break;
    case 2:			       /* statement_id value */
	if (match_name_to_statement_id (argv[0], &id)) {
	    while (match_name_to_statement_id (argv[0], &id)) {
		do_one_id (id, argv[1]);
		tmp = id;
		tmp++;
		id = (statement_id) tmp;;	/* make sure we are not looking for the same id
						   again */
	    }
	}
	else {
	    do_one_id (id, argv[1]);
	    if (DoLoop) {
		fprintf (output_stream, "... Looping on this id. type 'q' to quit\n");
	    }
	    while (DoLoop) {	       /* go into an loop */
		fgets (buff, 80, stdin);	/* get a line */
		if (buff[0] == 'q' || buff[0] == '\n') {
		    DoLoop = 0;
		}
		do_one_id (id, buff);
	    }
	}
	break;
    default:
	bits_usage ();
	break;
    }
    return TRUE;
}



void tr_shmem_tpa_init (int32, int, fifo_ptr *, fifo_ptr *, tpa_struct *);
int tr_init_tpa (int32, int, fifo_ptr *, fifo_ptr *, tpa_struct *, int);


/*************************************************************************
	plid_dump
*************************************************************************/

/*-------------------------------------------
	plid_usage()
  -------------------------------------------*/
static void
plid_usage ()
{
    fprintf (output_stream,"%s %s <int>\n", EV_NS(prog_name), EV_NS(PLID_DUMP));
}

/*-------------------------------------------
	plid_dump()
  -------------------------------------------*/
static void
plid_dump (int argc, char **argv)
{
    if (argc != 2) {
	plid_usage ();
	return;
    }

    int len = strlen (argv[1]);
    for (int ii = 0; ii < len; ii++)
	if (!isdigit (argv[1][ii])) {
	    plid_usage ();
	    return;
	}

    EV_Plid plid (atoi (argv[1]));
    if (plid.Valid ()) {
	EV_PatternLabelData *pl_data = plid.GetPLData ();
	if (pl_data != NULL)
	    pl_data -> DebugDump (output_stream);
	else
	    fprintf (output_stream,"No pattern label for plid %s\n", EV_NS(argv[1]));
    }
    else
	fprintf (output_stream,"Invalid plid %s\n", EV_NS(argv[1]));
}

/*************************************************************************
        wftid_dump
*************************************************************************/

/*-------------------------------------------
        wftid_usage()
  -------------------------------------------*/
static void
wftid_usage ()
{
    fprintf (output_stream,"%s %s [all] [int]\n", EV_NS(prog_name), EV_NS(WFTID_DUMP));
}

/*-------------------------------------------
        wftid_dump()
  -------------------------------------------*/
static void
wftid_dump (int argc, char **argv)
{
    if (argc != 2) {
	wftid_usage ();
	return;
    }
    if ((strcmp (argv[1], "all") == 0) || (strcmp (argv[1], "ALL") == 0)) {
	int num_ids = EV_CURTP -> Stage2 () -> GetNumWFTids ();
	fprintf (output_stream,"The test program contains %d WFTids \n", num_ids);
	
	for (int ii = 0; ii < num_ids; ii++) {
	    EV_WFTid wftid (ii);
	    if (wftid.Valid ()) {
		wftid.DebugDump (output_stream);
		fprintf (output_stream, "\n");
	    }
	}
	return;
    }

    EV_WFTid wftid (atoi (argv[1]));
    if (wftid.Valid ())
	wftid.DebugDump (output_stream);
    else
	fprintf (output_stream,"Invalid WFTid %s\n", EV_NS(argv[1]));
    fflush(output_stream); // 8-26-99 VG
}


/*-------------------------------------------
        gcell_usage()
  -------------------------------------------*/
static void
gcell_usage ()
{
    fprintf (output_stream,"%s %s [all] [int]\n", EV_NS(prog_name), EV_NS(GCELL_DUMP));
}

/*-------------------------------------------
        gcell_dump()
  -------------------------------------------*/
static void
gcell_dump (int argc, char **argv)
{
    if (argc != 2) {
	gcell_usage ();
	return;
    }
    if ((strcmp (argv[1], "all") == 0) || (strcmp (argv[1], "ALL") == 0)) 
      {
	EVP_ExecModeIterator ExecModes;
	while (ExecModes.Next()) 
	  {
	    EVP_ExecutionMode exec_mode = ExecModes.GetExecMode();

	    EVP_IDLookupTable& gcell_table = EV_CURTP ->Stage2 ()->GetGCellTable(exec_mode);
	    int num_gcells = gcell_table.GetNumberOfIds();
	    fprintf (output_stream, "Dump of GCell Table[%s], NumGcells = %d\n", 
		     EVP_ExecutionModeName(exec_mode), num_gcells);
	    if (num_gcells > 0) gcell_table.DebugDump(output_stream, 0);
	  }

	return;
      }

   
    // dump the normal (Vx125 mode) gcell
    int normal_mode_valid = FALSE;
    EVP_GCellID gcellid (atoi (argv[1]), EVP_ID_GCellID);
    if (normal_mode_valid = gcellid.Valid ())
	gcellid.DebugDump (output_stream, 0);

    if (normal_mode_valid == FALSE)
	fprintf (output_stream,"Invalid GCellid %s\n", EV_NS(argv[1]));

}

/*-------------------------------------------
        vector_id_usage()
  -------------------------------------------*/
static void
vectorid_usage ()
{
    fprintf (output_stream,"%s %s [all] [int]\n", EV_NS(prog_name), EV_NS(VECTORID_DUMP));
}

/*-------------------------------------------
        vectorid_dump()
  -------------------------------------------*/
static void
vectorid_dump (int argc, char **argv)
{
    if (argc != 2) {
	vectorid_usage ();
	return;
    }

    if ((strcmp (argv[1], "all") == 0) || (strcmp (argv[1], "ALL") == 0)) 
      {
	EVP_IDLookupTable& vectorid_table = EV_CURTP ->Stage2 ()->GetVectorIDTable();
	int num_vectorids = vectorid_table.GetNumberOfIds();
	fprintf (output_stream, "Dump of VectorID Table, NumVectorids = %d\n", 
		 num_vectorids);
	if (num_vectorids > 0) vectorid_table.DebugDump(output_stream, 0);

	return;
      }
    
   
    // dump the specified vectorid
    int normal_mode_valid = FALSE;
    EVP_VectorID vectorid (atoi (argv[1]), EVP_ID_VectorID, EVP_ExecuteNormal);
    if (normal_mode_valid = vectorid.Valid ())
	vectorid.DebugDump (output_stream, 0);


    if (normal_mode_valid == FALSE)
	fprintf (output_stream,"Invalid VectorID %s\n", EV_NS(argv[1]));
    fflush(output_stream); // 8-26-99 VG

}


/*-------------------------------------------
        dir_id_usage()
  -------------------------------------------*/
static void
dirid_usage ()
{
    fprintf (output_stream,"%s %s [all] [int]\n", EV_NS(prog_name), EV_NS(DIRID_DUMP));
}

/*-------------------------------------------
        dirid_dump()
  -------------------------------------------*/
static void
dirid_dump (int argc, char **argv)
{
    if (argc != 2) {
	dirid_usage ();
	return;
    }

    if ((strcmp (argv[1], "all") == 0) || (strcmp (argv[1], "ALL") == 0)) 
      {
	EVP_IDLookupTable& dirid_table = EV_CURTP ->Stage2 ()->GetIdDirTable();
	int num_dirids = dirid_table.GetNumberOfIds();
	fprintf (output_stream, "Dump of DirectionID Table, NumDirIds = %d\n", 
		 num_dirids);
	if (num_dirids > 0) dirid_table.DebugDump(output_stream, 0);

	return;
      }
    
   
    // dump the specified vectorid
    int normal_mode_valid = FALSE;
    EVP_IdDir dirid (atoi (argv[1]), EVP_ID_PDIR);
    if (normal_mode_valid = dirid.Valid ())
	dirid.DebugDump (output_stream, 0);


    if (normal_mode_valid == FALSE)
	fprintf (output_stream,"Invalid DirectionID %s\n", EV_NS(argv[1]));
    fflush(output_stream); // 8-26-99 VG

}


/*-------------------------------------------
        psel_id_usage()
  -------------------------------------------*/
static void
pselid_usage ()
{
    fprintf (output_stream,"%s %s [all] [int]\n", EV_NS(prog_name), EV_NS(PSELID_DUMP));
}

/*-------------------------------------------
        pselid_dump()
  -------------------------------------------*/
static void
pselid_dump (int argc, char **argv)
{
    if (argc != 2) {
	pselid_usage ();
	return;
    }

    if ((strcmp (argv[1], "all") == 0) || (strcmp (argv[1], "ALL") == 0)) 
      {
	EVP_IDLookupTable& pselid_table = EV_CURTP ->Stage2 ()->GetPSELIdTable();
	int num_pselids = pselid_table.GetNumberOfIds();
	fprintf (output_stream, "Dump of PatSelectId Table, NumPatSelectIds = %d\n", 
		 num_pselids);
	if (num_pselids > 0) pselid_table.DebugDump(output_stream, 0);

	return;
      }
    
   
    // dump the specified vectorid
    int normal_mode_valid = FALSE;
    EVP_PSELId pselid (atoi (argv[1]), EVP_ID_PSelID);
    if (normal_mode_valid = pselid.Valid ())
	pselid.DebugDump (output_stream, 0);


    if (normal_mode_valid == FALSE)
	fprintf (output_stream,"Invalid PatSelectId %s\n", EV_NS(argv[1]));
    fflush(output_stream); // 8-26-99 VG

}


//==================

/*-------------------------------------------
        domain_dir_id_usage()
  -------------------------------------------*/
static void
domain_dirid_usage ()
{
    fprintf (output_stream,"%s %s [all] [int]\n", EV_NS(prog_name), EV_NS(DOMAIN_DIRID_DUMP));
}

/*-------------------------------------------
        domain_dirid_dump()
  -------------------------------------------*/
static void
domain_dirid_dump (int argc, char **argv)
{
    if (argc != 2) {
	domain_dirid_usage ();
	return;
    }

    if ((strcmp (argv[1], "all") == 0) || (strcmp (argv[1], "ALL") == 0)) 
      {
	EVP_IDLookupTable& domain_dirid_table = EV_CURTP ->Stage2 ()->GetDomainDirIdTable();
	int num_domain_dirids = domain_dirid_table.GetNumberOfIds();
	fprintf (output_stream, "Dump of Domain DirID Table, NumDonainDirIds = %d\n", 
		 num_domain_dirids);
	if (num_domain_dirids > 0) domain_dirid_table.DebugDump(output_stream, 0);

	return;
      }
    
   
    // dump the specified vectorid
    int normal_mode_valid = FALSE;
    EVP_DomainDirId domain_dirid (atoi (argv[1]), EVP_ID_DOMAIN_DIRID);
    if (normal_mode_valid = domain_dirid.Valid ())
	domain_dirid.DebugDump (output_stream, 0);


    if (normal_mode_valid == FALSE)
	fprintf (output_stream,"Invalid Domain DirID %s\n", EV_NS(argv[1]));
    fflush(output_stream); // 8-26-99 VG

}


/*-------------------------------------------
        psel_id_usage()
  -------------------------------------------*/
static void
domain_pselid_usage ()
{
    fprintf (output_stream,"%s %s [all] [int]\n", EV_NS(prog_name), EV_NS(DOMAIN_PSELID_DUMP));
}

/*-------------------------------------------
        pselid_dump()
  -------------------------------------------*/
static void
domain_pselid_dump (int argc, char **argv)
{
    if (argc != 2) {
	domain_pselid_usage ();
	return;
    }

    if ((strcmp (argv[1], "all") == 0) || (strcmp (argv[1], "ALL") == 0)) 
      {
	EVP_IDLookupTable& domain_pselid_table = EV_CURTP ->Stage2 ()->GetDomainPSelIdTable();
	int num_domain_pselids = domain_pselid_table.GetNumberOfIds();
	fprintf (output_stream, "Dump of DomainPatSelectId Table, NumDomainPatSelectIds = %d\n", 
		 num_domain_pselids);
	if (num_domain_pselids > 0) domain_pselid_table.DebugDump(output_stream, 0);

	return;
      }
    
   
    // dump the specified vectorid
    int normal_mode_valid = FALSE;
    EVP_PSELId domain_pselid (atoi (argv[1]), EVP_ID_DOMAIN_PSELID);
    if (normal_mode_valid = domain_pselid.Valid ())
	domain_pselid.DebugDump (output_stream, 0);


    if (normal_mode_valid == FALSE)
	fprintf (output_stream,"Invalid PatSelectId %s\n", EV_NS(argv[1]));
    fflush(output_stream); // 8-26-99 VG

}



/*-------------------------------------------
        pairid_dump()
  -------------------------------------------*/
static void
pairid_dump (int, char **)
{

  EVP_IDLookupTable& pairid_table = EV_CURTP ->Stage2 ()->GetCellIdPairTable();
  int num_pairids = pairid_table.GetNumberOfIds();
  fprintf (output_stream, "Dump of PairId Table, NumPairids = %d\n", 
	   num_pairids);
  if (num_pairids > 0) pairid_table.DebugDump(output_stream, 0);
  
  return;
}

/*-------------------------------------------
        aliasgroupid_usage()
  -------------------------------------------*/
static void
aliasgroupid_usage ()
{
    fprintf (output_stream,"%s %s [all] [int]\n", EV_NS(prog_name), EV_NS(ALIASGROUPID_DUMP));
}

/*-------------------------------------------
        aliasgroupid_dump()
  -------------------------------------------*/
static void
aliasgroupid_dump (int argc, char **argv)
{
    if (argc != 2) {
	aliasgroupid_usage ();
	return;
    }
    if ((strcmp (argv[1], "all") == 0) || (strcmp (argv[1], "ALL") == 0)) 
    {
	EVP_IDLookupTable& aliasgroupid_table = EV_CURTP ->Stage2 ()->GetAliasGroupIDTable();
	int num_alias_group_ids= aliasgroupid_table.GetNumberOfIds();
	fprintf (output_stream, "Dump of AliasGroupID Table, NumAliasGroupIds = %d\n", num_alias_group_ids);
	if (num_alias_group_ids> 0) aliasgroupid_table.DebugDump(output_stream, 0);
	
	for (int ii = 0; ii < num_alias_group_ids; ii++) {
	    EVP_AliasGroupID aliasgroupid(ii, EVP_ID_AliasGroupID);
	    if (aliasgroupid.Valid ()) {
		aliasgroupid.DebugDump (output_stream, 1);
		fprintf (output_stream, "\n");
	    }
            else {
	      fprintf (output_stream,"Invalid AliasGroupID %s\n", EV_NS(argv[1]));
	    }
	}
	return;
    }
    // dump the specified aliasgroupid
    int normal_mode_valid = FALSE;
    EVP_AliasGroupID aliasgroupid (atoi (argv[1]), EVP_ID_AliasGroupID);
    if (normal_mode_valid = aliasgroupid.Valid ())
	aliasgroupid.DebugDump (output_stream, 0);


    if (normal_mode_valid == FALSE)
	fprintf (output_stream,"Invalid AliasGroupID%s\n", EV_NS(argv[1]));
    fflush(output_stream); 

}

/*-------------------------------------------
        gwid_dump()
  -------------------------------------------*/

static void
gwid_usage()
{
    fprintf (output_stream,"%s %s [all] [int]\n", EV_NS(prog_name), EV_NS(IDGWID_DUMP));
}

/*-------------------------------------------
        gwid_dump()
  -------------------------------------------*/
static void
gwid_dump(int argc, char **argv)
{
    if (argc != 2) {
	gwid_usage();
	return;
    }
    if ((strcmp (argv[1], "all") == 0) || (strcmp (argv[1], "ALL") == 0)) 
    {
	EVP_IDLookupTable& gwid_table = EV_CURTP ->Stage2 ()->GetIdGWIDTable();
	int num_gwids = gwid_table.GetNumberOfIds();
	int max_gwid = gwid_table.GetMaxIds();
	fprintf (output_stream, "Dump of IdGWID Table, NumGwids = %d\n", num_gwids);
	if (num_gwids> 0) gwid_table.DebugDump(output_stream, 0);
	
	for (int ii = 0; ii <= max_gwid ; ii++) {
	    EVP_IdGWID gwid(ii, EVP_ID_GWID);
	    if (gwid.Valid ()) {
		gwid.DebugDump (output_stream, 1);
		fprintf (output_stream, "\n");
	    }
            else {
	      fprintf (output_stream,"Invalid Gwid%s\n", EV_NS(argv[1]));
	    }
	}
	return;
    }
    // dump the specified aliasgroupid
    int normal_mode_valid = FALSE;
    EVP_IdGWID gwid(atoi(argv[1]), EVP_ID_GWID);
    if (normal_mode_valid = gwid.Valid ())
	gwid.DebugDump (output_stream, 0);


    if (normal_mode_valid == FALSE)
	fprintf (output_stream,"Invalid Gwid%s\n", EV_NS(argv[1]));
    fflush(output_stream); 
}


/*************************************************************************
        wf_transition_activity
*************************************************************************/
 
/*-------------------------------------------
        wf_transition_activity()
  -------------------------------------------*/
static void
wf_transition_activity (int,  char **)
{
}

/*************************************************************************
        wft_nameid_dump
*************************************************************************/

/*-------------------------------------------
        wft_nameid_usage()
  -------------------------------------------*/
static void
wft_nameid_usage ()
{
    fprintf (output_stream,"%s %s [all] [int]\n", EV_NS(prog_name), EV_NS(WFT_NAMEID_DUMP));
}

/*-------------------------------------------
        wft_nameid_dump()
  -------------------------------------------*/
static void
wft_nameid_dump (int argc, char **argv)
{
    if (argc != 2) {
	wft_nameid_usage ();
	return;
    }
    if ((strcmp (argv[1], "all") == 0) || (strcmp (argv[1], "ALL") == 0)) {
	int num_ids = EV_CURTP -> Stage2 () -> GetNumWFTids ();
	for (int ii = 0; ii < num_ids; ii++) {
	    EV_WFTNameId wft_nameid (ii);
	    if (wft_nameid.Valid ()) {
		wft_nameid.DebugDump (output_stream);
		fprintf (output_stream, "\n");
	    }
	}
	return;
    }

    EV_WFTNameId wft_nameid (atoi (argv[1]));
    if (wft_nameid.Valid ())
	wft_nameid.DebugDump (output_stream);
    else
	fprintf (output_stream,"Invalid WFTid %s\n", EV_NS(argv[1]));
}




/*************************************************************************
        vcfid_dump
*************************************************************************/

/*-------------------------------------------
        vcfid_usage()
  -------------------------------------------*/
/*************************************************************************
        vcfid_dump
*************************************************************************/
/*-------------------------------------------
        vcfid_dump()
  -------------------------------------------*/
static void
#if defined(DON_STILL_WORKS_AT_LTX)
vcfid_dump (int argc, char **argv)
#else
vcfid_dump (int, char **)
#endif
{
#if defined(DON_STILL_WORKS_AT_LTX)
    if (argc != 2) {
	vcfid_usage ();
	return;
    }
    if ((strcmp (argv[1], "all") == 0) || (strcmp (argv[1], "ALL") == 0)) {
/*	int num_ids = EV_Vcfid::NumVcfids (); */
	int num_ids = EV_CURTP -> Stage2 () -> GetNumVcfids ();
	for (int ii = 0; ii < num_ids; ii++) {
	    EV_Vcfid vcfid (ii);
	    if (vcfid.Valid ()) {
		vcfid.DebugDump (output_stream);
		fprintf (output_stream, "\n");
	    }
	}
	return;
    }

    EV_Vcfid vcfid (atoi (argv[1]));
    if (vcfid.Valid ())
	vcfid.DebugDump (output_stream);
    else
	printf ("Invalid vcfid %s\n", EV_NS(argv[1]));
#endif
}



/*************************************************************************
	statement_id_dump()
*************************************************************************/

/*-------------------------------------------
	statement_id_usage()
  -------------------------------------------*/
static void
statement_id_usage ()
{
    fprintf (output_stream,"%s %s [all] [ [<name> | <number base 10 or 16>] ...]\n", EV_NS(prog_name), EV_NS(STATEMENT_ID_DUMP));
}

/*-------------------------------------------
    print_statement_id()
  -------------------------------------------*/
static void
print_statement_id (statement_id id)
{
    fprintf (output_stream,"%5d, hex=%02x, x4=%03lx: %s\n",  id, id, id * sizeof (int), EV_NS(statement_id_to_name (id)));
}				       /* printit() */


/*-------------------------------------------
	statement_id_dump()
  -------------------------------------------*/

static void
statement_id_dump (int argc, char **argv)
{
    statement_id id;
    int ii;

    if (argc < 2) {
	statement_id_usage ();
	return;
    }

    if (strcmp (argv[1], "all") == 0) {
	if (argc != 2) {
	    statement_id_usage ();
	    return;
	}

	for (ii = FIRST_ID; ii <= LAST_ID; ii++)
	    print_statement_id ((statement_id) ii);
    }				       /* if argc <= 1 */
    else {			       /* process command line arguments */
	for (ii = 1; ii < argc; ii++) {/* loop through each argument */
	    if ((id = name_to_statement_id (argv[ii])) != FIRST_ID)	/* is it a statement_id? */
		print_statement_id (id);
	    else if ((id = (statement_id) atoi (argv[ii])) != 0)	/* is it a decimal number? */
		print_statement_id (id);
	    else if ((id = (statement_id) strtol (argv[ii], (char **) NULL, 16)) != 0)	/* is it a hexadecimal
											   number? */
		print_statement_id (id);
	    else		       /* What else can it be? Give up trying. */
		printf ("%s: What is %s? (Can't decode it)\n", EV_NS(argv[0]), EV_NS(argv[ii]));
	}			       /* for ii */
    }				       /* if argc else */
}				       /* main() */

/*-------------------------------------------
  -------------------------------------------*/
static void
main_help ()
{
    fprintf (output_stream,"Usage:\t%s %-15s\tput shmem in interactive mode so command can be given until 'quit'\n", 
	    EV_NS(prog_name), EV_NS(INTERACTIVE_DUMP));
    fprintf ( output_stream, "Usage:\t%s %-15s\troute shmem outout to stderr\n", 
	    EV_NS(prog_name), EV_NS(STDERR_DUMP));
    fprintf (output_stream,"\t%s %-15s\tdump pattern attribute info\n", EV_NS(prog_name), EV_NS(ATTR_DUMP));
    fprintf (output_stream,"\t%s %-15s\tchange bits in tr_sp\n", EV_NS(prog_name), EV_NS(BITS_STUFF));
    fprintf (output_stream,"\t%s %-15s\tspawn the control program (for changing TR_DEBUG bits)\n", EV_NS(prog_name), EV_NS(CONTROL_PROGRAM));
    fprintf (output_stream,"\t%s %-15s\tdump expr info\n", EV_NS(prog_name), EV_NS(EXPR_DUMP));
    fprintf (output_stream,"\t%s %-15s\tdump object info\n", EV_NS(prog_name), EV_NS(OBJECT_DUMP));
    fprintf (output_stream,"\t%s %-15s\tdump pgid info\n", EV_NS(prog_name), EV_NS(PGID_DUMP));
    fprintf (output_stream,"\t%s %-15s\tdump plid information\n", EV_NS(prog_name), EV_NS(PLID_DUMP));
    fprintf (output_stream,"\t%s %-15s\tdump pwid stuff\n", EV_NS(prog_name), EV_NS(PWID_DUMP));
    fprintf (output_stream,"\t%s %-15s\t\n", EV_NS(prog_name), EV_NS(PROG_STUFF));
    fprintf (output_stream,"\t%s %-15s\tdump shmptr info.\n", EV_NS(prog_name), EV_NS(SHMPTR_DUMP));
    fprintf (output_stream,"\t%s %-15s\tenvision debug feature reporting and control\n", EV_NS(prog_name), EV_NS(ENVDEBUG_DUMP));
    fprintf (output_stream,"\t%s %-15s\tdump resource manager info\n", EV_NS(prog_name), EV_NS(RESOURCE_MANAGER_DUMP));
    fprintf (output_stream,"\t%s %s [field]\t\tdump the shmem struct (pointed to by tr_sp)\n", EV_NS(prog_name), EV_NS(TR_SP_DUMP));
    fprintf (output_stream,"\t%s %s [field]\t\tdump the tester struct (pointed to by ev_ts)\n", EV_NS(prog_name), EV_NS(EV_TS_DUMP));
    fprintf (output_stream,"\t%s %s [field]\t\tdump the StatementIdData (pointed to by ev_sid_ptr)\n", EV_NS(prog_name), EV_NS(EV_SID_DUMP));
    fprintf (output_stream,"\t%s %-15s\tdump shared string info\n", EV_NS(prog_name), EV_NS(SHARED_STRING_DUMP));
    fprintf (output_stream,"\t%s %-15s\tdump statment_ids\n", EV_NS(prog_name), EV_NS(STATEMENT_ID_DUMP));
    fprintf (output_stream,"\t%s %-15s\tsymbol table info\n", EV_NS(prog_name), EV_NS(SYMTAB_DUMP));
    fprintf (output_stream,"\t%s %-15s\tdump the test program object (EV_TestProg)\n", EV_NS(prog_name), EV_NS(TEST_PROG_DUMP));
    fprintf (output_stream,"\t%s %-15s {filename}\tread lines in the named file and execute it. Default file name is shmemrc \n", EV_NS(prog_name), EV_NS(FILE_DUMP));
    fprintf (output_stream,"\t%s %-15s\tdump vcfid information\n", EV_NS(prog_name), EV_NS(VCFID_DUMP));
    fprintf (output_stream,"\t%s %-15s\tdump wftid information\n", EV_NS(prog_name), EV_NS(WFTID_DUMP));
    fprintf (output_stream,"\t%s %-15s\tdump gcells information\n", EV_NS(prog_name), EV_NS(GCELL_DUMP));
    fprintf (output_stream,"\t%s %-15s\tdump vector_ids information\n", EV_NS(prog_name), EV_NS(VECTORID_DUMP));
    fprintf (output_stream,"\t%s %-15s\tdump pselids information\n", EV_NS(prog_name), EV_NS(PSELID_DUMP));
    fprintf (output_stream,"\t%s %-15s\tdump dirids information\n", EV_NS(prog_name), EV_NS(DIRID_DUMP));
    fprintf (output_stream,"\t%s %-15s\tdump domain pselids information\n", EV_NS(prog_name), EV_NS(DOMAIN_PSELID_DUMP));
    fprintf (output_stream,"\t%s %-15s\tdump domain ddirids information\n", EV_NS(prog_name), EV_NS(DOMAIN_DIRID_DUMP));
    fprintf (output_stream,"\t%s %-15s\tdump pair_ids information\n", EV_NS(prog_name), EV_NS(PAIRID_DUMP));
    fprintf (output_stream,"\t%s %-15s\tdump wft nameid information\n", EV_NS(prog_name), EV_NS(WFT_NAMEID_DUMP));
    fprintf (output_stream,"\t%s %-15s\tdump alias group id information\n", EV_NS(prog_name), EV_NS(ALIASGROUPID_DUMP));
    fprintf (output_stream,"\t%s %-15s\tdump gwid information\n", EV_NS(prog_name), EV_NS(IDGWID_DUMP));
    fprintf (output_stream,"\t%s %-15s\tdump wid manager table\n", EV_NS(prog_name), EV_NS(WID_MANAGER));
    fprintf (output_stream,"\t%s %-15s\tdump translation table\n", EV_NS(prog_name), EV_NS(XLATE_TABLE));
    fprintf (output_stream,"\t%s %-15s\tdump UDSTasks info\n", EV_NS(prog_name), EV_NS(UDSTASK_DUMP));
    fprintf (output_stream,"\t%s %-15s\tdump FocusFrequency info\n", EV_NS(prog_name), EV_NS(FFF_DUMP));
    fprintf (output_stream,"\t%s %-15s\tdump UDSGlobalOptions info\n", EV_NS(prog_name), EV_NS(GLOBAL_OPTIONS));
    fprintf (output_stream,"\t%s %-15s\tShowing autoprofiling\n", EV_NS(prog_name), ProfilerControl::ArgumentName+1);
    fprintf (output_stream,"\t%s %-15s\tShowing Dynamic Linked Library Files and methods installed\n", EV_NS( prog_name ), EV_NS( DYNAMICLINK ));
    fprintf (output_stream,"\t%s %-15s\tdump ltsa manager table\n", EV_NS(prog_name), EV_NS(LTSA_MANAGER));
    fprintf (output_stream,"\t%s %-15s\tdump pattern manager table\n", EV_NS(prog_name), EV_NS(PATTERN_MANAGER));
}

static char CmdBuffer[1024];	       /* command buffer to hold the typed lines */
static char OldCmdBuffer[1024];	       /* command buffer to hold the typed lines */
static char *ArgvBuffer[20];	       /* holds the pointers to the read arguments */

int
GetCommandLine (const char *prompt, int &argc, char **&argv)
{
    argc = 0;
    argv = &(ArgvBuffer[0]);
    fprintf (output_stream,"%s", EV_NS(prompt));
    if (fgets (CmdBuffer, 1024, stdin) != NULL) {
	if (strncmp (CmdBuffer, "!!", 2) == 0) {	/* repeat previous line */
	    strcpy (CmdBuffer, OldCmdBuffer);	/* copy the old into the new */
	}
	else
	    strcpy (OldCmdBuffer, CmdBuffer);	/* otherwise copy new into old */

	if (strncmp (CmdBuffer, "quit", 4) == 0) {	/* time to quit */
	    return (FALSE);
	}
	if (strncmp (CmdBuffer, "help", 4) == 0) {	/* time to quit */
	    main_help ();
	    return (GetCommandLine (prompt, argc, argv));
	}
    char* l;
	argv[argc] = strtok_r (CmdBuffer, " 	\n", &l);
	while (argv[argc] != NULL) {
	    argv[++argc] = strtok_r (NULL, " 	\n", &l);
	}

    }
    return (TRUE);
}


/*-------------------------------------------
	main_usage()
  -------------------------------------------*/

static void
main_usage ()
{
    main_help ();
    exit (1);
}

void
symtab_usage ()
{
    fprintf (output_stream, "%s %s info: Dump basic info about symbol table\n", EV_NS(prog_name), EV_NS(SYMTAB_DUMP));
    fprintf (output_stream, "%s %s dump: Dump basic status and entire state machine for symbol table\n", EV_NS(prog_name), EV_NS(SYMTAB_DUMP));
    fprintf (output_stream, "%s %s alphabet: Dump alphabet mapping for current symbol table\n", EV_NS(prog_name), EV_NS(SYMTAB_DUMP));
    fprintf (output_stream, "%s %s state <int>: Dump info about a specific state in the symbol table's state machine\n", EV_NS(prog_name), EV_NS(SYMTAB_DUMP));
    fprintf (output_stream, "%s %s id <int>: Dump info about a specific data_id in the symbol table\n", EV_NS(prog_name), EV_NS(SYMTAB_DUMP));
}

void
symtab_dump (int argc, char **argv)
{
    if (argc < 2)
	symtab_usage ();
    else if (strcmp (argv[1], "info") == 0)
	EV_CURTP -> GetSymbolTable ().DumpInfo ();
    else if (strcmp (argv[1], "alphabet") == 0)
	EV_CURTP -> GetSymbolTable ().DumpAlphabet ();
    else if (strcmp (argv[1], "state") == 0) {
	int state = atoi (argv[2]);
	if (state >= 0)
	    EV_CURTP -> GetSymbolTable ().StateDump (state);
	else
	    symtab_usage ();
    }
    else if (strcmp (argv[1], "dump") == 0)
	EV_CURTP -> GetSymbolTable ().DebugDump ();
    else if (strcmp (argv[1], "id") == 0) {
	int data_id = atoi (argv[2]);
	if (data_id >= 0)
	    EV_CURTP -> GetSymbolTable ().DumpDataId (data_id);
	else
	    symtab_usage ();
    }
    else
	symtab_usage ();
    fflush(output_stream); // 8-26-99 VG
}

void
testprog_usage ()
{
    fprintf (output_stream, "%s %s section\n", EV_NS(prog_name), EV_NS(TEST_PROG_DUMP));
    fprintf (output_stream, "\twhere section is one of:\n");
    fprintf (output_stream, "\tall\t\tdump all sections\n");
    fprintf (output_stream, "\tchildren\tlist pids of all processes in the test program\n");
    fprintf (output_stream, "\tstatus\t\tinformation from the OperatorTool's status window\n");
    fprintf (output_stream, "\tlot\t\tlot information\n");
    fprintf (output_stream, "\ttester\t\ttester status information\n");
    fprintf (output_stream, "\tbreakstack\n");
    fprintf (output_stream, "\ttrigger\n");
    fprintf (output_stream, "\texpr\t\talso timers and counters\n");
    fprintf (output_stream, "\tdatalog\n");
    fprintf (output_stream, "\tsummary\n");
    fprintf (output_stream, "\tdiag\t\ttester init and quick diag\n");
    fprintf (output_stream, "\toutput\n");
    fprintf (output_stream, "\tfunckey\n");
    fprintf (output_stream, "\ttestoptions\n");
    fprintf (output_stream, "\tbin\n");
    fprintf (output_stream, "\tmetrics\n");
    fprintf (output_stream, "\tzipper\n");
    fprintf (output_stream, "\tplid\t\tpattern label id information\n");
    fprintf (output_stream, "\tspid\t\tsuper pattern id information\n");
    fprintf (output_stream, "\twn\t\twindow notify information\n");
    fprintf (output_stream, "\tparamcheck\n");
    fprintf (output_stream, "\tcal\t\tcalibration\n");
    fprintf (output_stream, "\tstoredstate\n");
    fprintf (output_stream, "\tvcfid\t\tvector cycle-format id information\n");
    fprintf (output_stream, "\ttestid\n");
    fprintf (output_stream, "\tpin_info\n");
    fprintf (output_stream, "\tprofiler\tDisplay profiler operation information\n");
    fprintf (output_stream, "\tpublic\n");
    fprintf (output_stream, "\tstate\t\t[notify | EV_TESTPROGSTATE ]\n");
    fprintf (output_stream, "\tsharedstrings\tDump the SharedStringTable used by BaseSymbol\n");
    fprintf (output_stream, "\tasciifile\tAscii IO information\n");
    fprintf (output_stream, "\tpin\t\tDisplay pin configuration information\n");
    fprintf (output_stream, "\tDynamicLink\tDisplay all the opened Dynamic-Linked Method Library files.\n" );
    fprintf (output_stream, "\tab_table\tDisplay Action Symbol Translation Table\n");
    fprintf (output_stream, "\tab_table_dbg\tDisplay Action Symbol Translation Table(More Info)\n");
    fprintf (output_stream, "\tpat_fails\tDisplay pattern fails summary\n");
    fprintf (output_stream, "\tpat_numbers\tDisplay pattern number table\n");
    fprintf (output_stream, "\tmultisite\tDisplay site information\n");
    fprintf (output_stream, "\tsegments\tDisplay segment / domain information\n");
    fprintf (output_stream, "\thsio_memory\tDisplay HSIO memory manager information\n");
    fprintf (output_stream, "\tPatternLoad\tDisplay pattern load allocation information\n");
};

static const char *test_prog_data[] = {
    "EV_TP_LOADING",
    "EV_TP_RELEASING",
    "EV_TP_READY",
    "EV_TP_RUNNING",
    "EV_TP_BREAK",
    "EV_TP_RESET",
    "EV_TP_ABORT",
    "EV_TP_SAVING",
    "EV_TP_QUITTING",
    "EV_TP_DELETING",
    "EV_TP_CALIBRATING",
    "EV_TP_PATLOADING",
    "EV_TP_RESOLVING",
    "EV_TP_CT_LINKING",
    "EV_TP_CALFILE_LOAD",
    "EV_TP_CALFILE_SAVE",
    "EV_TP_TRANSLATING",
    "EV_TP_VALIDATING",
    "EV_TP_CADENCE_BREAK",
    "EV_TP_LIBCOMPILING"
    "EV_TP_PATCOMPILING"
};


void
testprog_dump (int argc, char **argv)
{
    if (argc < 2) {
	testprog_usage ();
	return;
    }
    else if (strcmp ("state", argv[1]) == 0) {	/* do Program State stuff in more detail */
	int index = (int) EV_CURTP -> GetState ();
	if (index >= 0 && index < sizeof (test_prog_data)) {
	    fprintf (output_stream, "The Test Program State is %s\n", 
		     EV_NS(test_prog_data[index]));
	}
	else
	    fprintf (output_stream, "The Test Program State is %d\n", index);
	if (argc > 2 && argc < 4) {    /* have some arguments */
	    if (DisplayP == NULL) {
		DisplayP = XOpenDisplay ("");
	    }
	    if (strcmp ("notify", argv[2]) == 0) {
		fprintf (output_stream, "Send a NotifyState()\n");
		EV_CURTP -> NotifyState ();
	    }
	    else
		for (int cnt = 0; cnt < sizeof (test_prog_data); cnt++) {
		    if (strcmp (argv[2], test_prog_data[cnt]) == 0) {
			EV_CURTP -> SetState ((EV_TESTPROGSTATE) cnt);
			EV_CURTP -> NotifyState ();
			break;
		    }
		    if (cnt >= sizeof (test_prog_data)) {
			fprintf (output_stream, "Unknown state %s\n", EV_NS(argv[2]));
		    }
		}
	}

    } else if (!strcmp(argv[1], "pin_info")) {	// changed from "pin" to "pin_info", so as for "pin" it dumps from TestProg.Debugdump ()

      ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
      for (int site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
	  fprintf(output_stream,"\nSite: %d", site);
	  for (int cnt = 0; cnt < EV_MAX_POSSIBLE_PINS; cnt++) {
	      if ((cnt % 8) == 0) fprintf(output_stream,"\n%04d: ", cnt);
	      fprintf(output_stream,"[%3d]%08X ", EV_CURTP->GetPinLog(cnt,site),EV_CURTP->GetPinFlag(cnt));
	  }
	  fprintf(output_stream,"\n");
      }
	fprintf(output_stream,"\n");
    }
    else if (argc == 2) {
	EV_CURTP -> DebugDump (output_stream, 0, argv[1]);
	fflush(output_stream); // 8-26-99 VG
    }
    else {
	testprog_usage ();
	return;
    }
}


void
ev_ts_usage ()
{
    fprintf (output_stream, "Usage: %s %s [field]\n", EV_NS(prog_name), EV_NS(EV_TS_DUMP));
}

void
ev_ts_dump (int argc, char **argv)
{
    if ((argc != 1) && (argc != 2)) {
	ev_ts_usage ();
	return;
    }
    const char *section = NULL;
    if (argc == 2)
	section = argv[1];
    ev_ts -> DebugDump (output_stream, 1, section);
}

void
tr_sp_usage ()
{
    fprintf (output_stream, "Usage: %s %s [field]\n", EV_NS(prog_name), EV_NS(TR_SP_DUMP));
}

void
tr_sp_dump (int argc, char **argv)
{
    if ((argc != 1) && (argc != 2)) {
	tr_sp_usage ();
	return;
    }
    const char *section = NULL;
    if (argc == 2)
	section = argv[1];
    tr_sp -> DebugDump (output_stream, 1, section);
    fflush(output_stream); // 8-26-99 VG
}

void
ev_sid_usage ()
{
    fprintf (output_stream, "Usage: %s %s [field]\n", EV_NS(prog_name), EV_NS(EV_SID_DUMP));
}

void
ev_sid_dump (int argc, char **argv)
{
    if ((argc != 1) && (argc != 2)) {
	ev_sid_usage ();
	return;
    }
    const char *section = NULL;
    if (argc == 2)
	section = argv[1];
    ev_sid_ptr -> DebugDump (output_stream, 1, section);
    fflush(output_stream); // 8-26-99 VG
}


void
prog_usage ()
{
    fprintf (output_stream, "%s %s list: list available programs\n", EV_NS(prog_name), EV_NS(PROG_STUFF));
    fprintf (output_stream, "%s %s switch <int>: switch to program number <int>\n", EV_NS(prog_name), EV_NS(PROG_STUFF));
}

void
prog_stuff (int argc, char **argv)
{
    if (argc < 2)
	prog_usage ();
    else {
	if (strcmp (argv[1], "list") == 0) {
	    if (argc != 2)
		prog_usage ();
	    else {
		int num = EV_NumOfTestProgs ();
		for (int ii = 0; ii < num; ii++) {
		    EV_TestProg *tp = EV_GetTestProgPtr (ii);
		    if (tp != NULL)
			fprintf (output_stream, "%5d%20s\n",  ii, EV_NS(tp -> GetProgName ()));
		}
	    }
	}
	else if (strcmp (argv[1], "switch") == 0) {
	    if (argc < 3)
		prog_usage ();
	    else {
		int progno = atoi (argv[2]);
		int num = EV_NumOfTestProgs ();
		if ((progno >= 0) && (progno < num) && (EV_GetTestProgPtr (progno) != NULL))
		    TR_SwitchTestProgram (progno);
	    }
	}
	else if (strcmp (argv[1], "delete") == 0) {
	    if (argc < 3)
		prog_usage ();
	    else {
		int progno = atoi (argv[2]);
		int num = EV_NumOfTestProgs ();
		if ((progno >= 0) && (progno < num) && (EV_GetTestProgPtr (progno) != NULL)) {
		    EV_TestProg *tp = EV_GetTestProgPtr (progno);
		    delete tp;
		}
	    }
	}
	else
	    prog_usage ();
    }
    fflush(output_stream); // 8-26-99 VG
}


// DYNAMIC LINKED METHOD *******************************************************
void dynamic_link_description( int, const char** )
{
   const EVSODscp_List* dscp = EV_CURTP->all_opened_dlls();
   dscp->DebugDump( output_stream );
} // dynamic_link_description */

//==============================================================================
void ProfilerArgs( int argc, const char** argv )
{
   ProfilerSetup ps( argc, argv );

   const ENVDebugOptionData& data = ps.data();
   ps.setupControl();

   const EV_RefString help( data.GetHelp() );
   if( help.hasString() )
      fprintf( output_stream, "%s\n", help.getSafeString() );

   const EV_RefString unknown( data.GetUnknownArgs() );
   if( unknown.hasString() )
      fprintf( output_stream, "\nUnknown argument: %s\n\n", unknown.getSafeString() );

   const EV_RefString err( data.GetErrorMsg() );
   if( err.hasString() )
      fprintf( output_stream, "\nError: %s\n\n", err.getSafeString() );

   const EV_RefString report( data.GetReport() );
   if( report.hasString() )
      fprintf( output_stream, "%s\n", report.getSafeString() );
}


//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

static void
usage_UDSTasks ()
{
    fprintf (output_stream,"Usage:\n");
    fprintf (output_stream,"%s %s [taskName]\n", EV_NS(prog_name), EV_NS(UDSTASK_DUMP));
    fprintf (output_stream,"\tTaskName\t\t:optional argument, if specified, only Task with the names given are dumped\n");
    fprintf (output_stream,"\t        \t\t Otherwise, all tasks will be dumped\n");
    fprintf (output_stream,"\n");
}


static void
UDSTasks_dump(int argc, char **argv)
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

    if (argc > 2) {
        usage_UDSTasks();
        return;
    }
    const char *taskName = NULL;
    fprintf( output_stream, "===========  UDSTasks Dump Begin ==================\n\n\n");
	if (argv[1] && (*argv[1] != '\0') )
        taskName = argv[1];
    EV_CURTP->GetUDSGlobalTaskList()->DebugDump(output_stream, taskName);
    fprintf( output_stream, "===========  UDSTasks Dump End   ==================\n\n\n");
    fflush( output_stream );
}


static void
usage_FocusFrequencies ()
{
    fprintf (output_stream,"Usage:\n");
    fprintf (output_stream,"%s %s\n", EV_NS(prog_name), EV_NS(FFF_DUMP));
    fprintf (output_stream,"\t\t\t All focus frequencies will be dumped\n");
    fprintf (output_stream,"\n");
}


static void
FocusFrequency_dump(int argc, char **argv)
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

    if (argc > 1) {
        usage_FocusFrequencies();
        return;
    }
    fprintf( output_stream, "===========  FocusFrequencies Dump Begin ==================\n\n\n");
    EV_CURTP->GetFocusFrequencyObject()->DebugDump(output_stream, 0);
    fprintf( output_stream, "===========  FocusFrequencies Dump End   ==================\n\n\n");
    fflush( output_stream );
}



static void
usage_GlobalOptions ()
{
    fprintf (output_stream,"Usage:\n");
    fprintf (output_stream,"%s %s\n", EV_NS(prog_name), EV_NS(GLOBAL_OPTIONS));
    fprintf (output_stream,"\t\t\t UDSGlobalOptions object will be dumped\n");
    fprintf (output_stream,"\n");
}


static void
GlobalOptions_dump(int argc, char **argv)
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

    if (argc > 1) {
        usage_GlobalOptions();
        return;
    }
    fprintf( output_stream, "===========  UDSGlobalOptions Dump Begin ==================\n\n\n");
    EV_CURTP->GetUDSGlobalOptions()->DebugDump(output_stream);
    fprintf( output_stream, "===========  UDSGlobalOptions Dump End   ==================\n\n\n");
    fflush( output_stream );
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

static int DoFile(const char *File = NULL);

void
DoDumpStuff (int argc, char **argv)
{
    if (argc < 1)
	return;

    if (strcmp (argv[0], BITS_STUFF) == 0)
	bits_stuff (argc, argv);
    else if (strcmp (argv[0], SHMPTR_DUMP) == 0)
	shmptr_dump (argc, argv);
    else if (strcmp (argv[0], ENVDEBUG_DUMP) == 0)
	envdebug_dump (argc, argv);
    else if (strcmp (argv[0], RESOURCE_MANAGER_DUMP) == 0)
       resource_manager_dump();
    else if (strcmp (argv[0], EXPR_DUMP) == 0)
	expr_dump (argc, argv);
    else if (strcmp (argv[0], OBJECT_DUMP) == 0)
	object_dump (argc, argv);
    else if (strcmp (argv[0], CONTROL_PROGRAM) == 0)
	control_program ();
    else if (strcmp (argv[0], ATTR_DUMP) == 0)
	attr_dump (argc, argv);
    else if (strcmp (argv[0], ARRAY_DUMP) == 0)
	array_dump (argc, argv);
    else if (strcmp (argv[0], LTSA_MANAGER) == 0)
	ltsa_mgr_dump (argc, argv);
    else if (strcmp (argv[0], PATTERN_MANAGER) == 0)
	pattern_mgr_dump (argc, argv);
    else if (strcmp (argv[0], XLATE_TABLE) == 0)
	xlate_dump (argc, argv);
    else if (strcmp (argv[0], PGID_DUMP) == 0)
	pgid_dump (argc, argv);
    else if (strcmp (argv[0], PWID_DUMP) == 0)
	pwid_dump (argc, argv);
    else if (strcmp (argv[0], PLID_DUMP) == 0)
	plid_dump (argc, argv);
    else if (strcmp (argv[0], SHARED_STRING_DUMP) == 0)
	shared_string_dump (argc, argv);
    else if (strcmp (argv[0], STATEMENT_ID_DUMP) == 0)
	statement_id_dump (argc, argv);
    else if (strcmp (argv[0], SYMTAB_DUMP) == 0)
	symtab_dump (argc, argv);
    else if (strcmp (argv[0], TEST_PROG_DUMP) == 0)
	testprog_dump (argc, argv);
    else if (strcmp (argv[0], TR_SP_DUMP) == 0)
	tr_sp_dump (argc, argv);
    else if (strcmp (argv[0], EV_SID_DUMP) == 0)
	ev_sid_dump (argc, argv);
    else if (strcmp (argv[0], EV_TS_DUMP) == 0)
	ev_ts_dump (argc, argv);
    else if (strcmp (argv[0], PROG_STUFF) == 0)
	prog_stuff (argc, argv);
    else if (strcmp (argv[0], VCFID_DUMP) == 0)
	vcfid_dump (argc, argv);
    else if (strcmp (argv[0], WFTID_DUMP) == 0)
	wftid_dump (argc, argv);
    else if (strcmp (argv[0], GCELL_DUMP) == 0)
        gcell_dump (argc, argv);
    else if (strcmp (argv[0], VECTORID_DUMP) == 0)
        vectorid_dump (argc, argv);
    else if (strcmp (argv[0], PSELID_DUMP) == 0)
        pselid_dump (argc, argv);
    else if (strcmp (argv[0], DIRID_DUMP) == 0)
        dirid_dump (argc, argv);
    else if (strcmp (argv[0], DOMAIN_PSELID_DUMP) == 0)
        domain_pselid_dump (argc, argv);
    else if (strcmp (argv[0], DOMAIN_DIRID_DUMP) == 0)
        domain_dirid_dump (argc, argv);
    else if (strcmp (argv[0], PAIRID_DUMP) == 0)
        pairid_dump (argc, argv);
    else if (strcmp (argv[0], WFT_NAMEID_DUMP) == 0)
	wft_nameid_dump (argc, argv);
    else if (strcmp (argv[0], ALIASGROUPID_DUMP) == 0)
        aliasgroupid_dump (argc, argv);
    else if (strcmp (argv[0], IDGWID_DUMP) == 0)
        gwid_dump (argc, argv);

    else if (strcmp (argv[0], FILE_DUMP) == 0) {
	if (argc > 1) {
		DoFile(argv[1]);
	} else {
		fprintf(output_stream,"Doing default file shmemrc\n");
		DoFile();
	}
    } else if (strcmp (argv[0], WF_TRANSITION_ACTIVITY) == 0)
	wf_transition_activity (argc, argv);

    else if( strcmp( argv[0], ProfilerControl::ArgumentName+1 ) == 0 )
       ProfilerArgs( argc, ( const char** )argv );

    else if( strcmp( argv[0], DYNAMICLINK ) == 0 )
       dynamic_link_description( argc,( const char** )argv );

    
    else if( strcmp( argv[0], UDSTASK_DUMP ) == 0 ) 
       UDSTasks_dump(argc, argv);
    else if( strcmp( argv[0], FFF_DUMP ) == 0 )
       FocusFrequency_dump(argc, argv);
    else if( strcmp( argv[0], GLOBAL_OPTIONS) == 0 ) 
       GlobalOptions_dump(argc, argv);
    else if (strcmp( argv[0], VERIFY_PATTERN) == 0 )
	VerifyPattern(argc, argv);

    else if (strcmp (argv[0], "q") == 0)
	exit (0);
    else
	main_help ();
}



static int
DoFile(const char *file)
{
    const char *open_file = file;
    if (file == NULL) {
	open_file = "shmemrc";
//     } else {
// 	open_file = new char[strlen(file) + 5];
// 	strcpy(open_file, file);
    }
    int ret = FALSE;
    char* l;
    FILE *fd = fopen(open_file, "r");
    if (fd != NULL) {
	    while  (fgets (CmdBuffer, 1024, fd) != NULL) {
		fprintf(output_stream,"%s: %s", EV_NS(open_file),EV_NS(CmdBuffer));
		int argc = 0;
		char **argv = &(ArgvBuffer[0]);
		argv[argc] = strtok_r (CmdBuffer, " 	\n", &l);
		while (argv[argc] != NULL) {
		    argv[++argc] = strtok_r (NULL, " 	\n", &l);
		}
		DoDumpStuff (argc, argv);
		ret = TRUE;
	    }
	    fclose(fd);
    }
//     if (file != NULL && open_file != NULL) {
// 	delete open_file;
//     }
    return ret;
}

bool SetShmemUnsafeMutex()
{
    // shmem is a debug command that does "bad things" with shared memory
    // We want shmem to be able to do these things, so allow it despite
    // how dangerous this is
    SharedMemory::UnsafelySetProcessLocked();
    return true;
}

static bool __attribute__((used)) dummy = SetShmemUnsafeMutex();

/*-------------------------------------------
	tr_main()
  -------------------------------------------*/
int
tr_main (int argc, char **argv)
{
    if (EV_CURTP->GetProtectedProgram())
    {
	fprintf(output_stream, "Cannot run because the test program is encrypted.\n");
        return 0;
    }

    user_config_struct *user_config = NULL;
    STS sts;
    read_user_config (tr_sp->tester_name, user_config, &sts);
    evC_TesterType = user_config->digital_crate;  /* set the global digital hardware type here */

    prog_name = argv[0];
    /* adjust the arguments for taking out number zero */
    argv++;
    argc--;

    if( argv[0] && (strcmp ( argv[0], STDERR_DUMP ) == 0)) // fixed 8-26-99 VG
      {
	output_stream = stderr; // 8-20-97 VG
	fprintf ( stderr, "Shmem sending text to stderr\n" );
	argv++;
	argc--;
      }

    if (argc < 1) {
	if (!DoFile()) {
	    main_usage ();
	}
	return 0;
    }   

    if( argv[0] && ( strcmp (argv[0], INTERACTIVE_DUMP) == 0)) {	/* go into loop mode */
	prog_name = "";
	int arg = 0;
	char **args = (char **) NULL;
	DoFile();
	while (GetCommandLine ("command > ", arg, args)) {
	    EV_SharedMemory::MapAll ();	/* Since the shmem program cheats on semaphores, and the
						the semaphores are the mechanism used to map in
						all the segments, then all segements created by
						another program since may not have been mapped into
						this program. This is brute-force to ensure all
						segments are mapped. */
	    DoDumpStuff (arg, args);
	    fflush(output_stream); // 8-26-99 VG
	}
    }
    else {
	DoDumpStuff (argc, argv);
	fflush(output_stream); // 8-26-99 VG
    }
    return 0;			       /* Added for C++3.0 comaptability since return type is int
				          Neela */
}				       /* tr_main */


void preExit()
{
}

