/*****************************************************************************************

  Module      : STDFV4_BinaryDL.cxx
  Purpose     : STDF v4 Binary Datalog Formatter

  History     :

    970730  wmk   Rev 0.1  Original coding.

    971204  wmk            Changed type of c1_string from c1_string[2] to
                           char (single char). This affected
                           MIR.mode_cod/rtst_cod/prot_cod/cmod_cod,
                           MRR.disp_cod, HBR.hbin_pf, SBR.sbin_pf,
                           WCR.wf_flat/pos_x/pos_y, and TSR.test_typ.  991103
                           vas Revised calls to EV_FrequencyDlog::GetValue()
                           (SPR LTXun007349).

    000824  zim  Rev 2.0   Complete redesign.  Data population code moved to
                           generate_STDFV4_records.cxx (so it can be shared
                           with enVision_AsciiDL datalogger).  Output
                           routines now part of the binary_STDF_formatter
                           class defined in STDFV4_formatter_classes.cxx.

    010703   jfa           Added support for datalog message.

    030317    ldo         Changed units for TestFrequency in
                          generate_PTR_record call from HZ to Hz.

    Using TR_DEBUG1 to output STDF record data and debug data in Ev_exec.
    To invoke:  %shmem bits +Cx ghost 0x8000

 *****************************************************************************************/

#include "STDFV4_BinaryDL.hxx"
#include "STDFV4_BinaryDL.mid"

#include <time.h>
#include <signal.h>

#include <ev_datalog.hxx>
#include "generate_STDFV4_records.hxx"

#include <evxa/ProgramControl.hxx>
#include <evxa/TestheadConnection.hxx>
#include <evxa/EVX_Types.hxx>
#include <evxa/EVXA_Structs.hxx>
#include <tester_struct.h>
#include <stdlib.h>


#define   PROGRAM_NAME  "STDFV4_BinaryDL"
#define   REV           "2.0"


static u4_integer load_time = 0;

// The following static objects need to be implemented as arrays in case this
// formatter is enabled for more than one dlog index...
static boolean stdf_file_open[EV_MAX_DLOG_FUNC]
                                = { FALSE, FALSE, FALSE, FALSE, FALSE,
                                    FALSE, FALSE, FALSE, FALSE, FALSE };
static boolean lot_initialized[EV_MAX_DLOG_FUNC]
                                = { FALSE, FALSE, FALSE, FALSE, FALSE,
                                    FALSE, FALSE, FALSE, FALSE, FALSE };
static boolean wafer_initialized[EV_MAX_DLOG_FUNC]
                                = { FALSE, FALSE, FALSE, FALSE, FALSE,
                                    FALSE, FALSE, FALSE, FALSE, FALSE };
static boolean part_initialized[EV_MAX_DLOG_FUNC][ev_MaxSite + 1];

// STDF formatter class object(s) that will be used to output the data...
static binary_STDF_formatter *formatter[EV_MAX_DLOG_FUNC]
           = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };

// STDF generator class object(s) which will populate the records and use the
// formatter object(s) to output them...
static STDF_generator *STDFgen[EV_MAX_DLOG_FUNC]
           = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };

FILE  *STDF_FILE[EV_MAX_DLOG_FUNC] = { NULL, NULL, NULL, NULL, NULL,
                                       NULL, NULL, NULL, NULL, NULL };

// Default file stuff (retained for backwards compatibility...
char  STDF_filename[MAXPATHLEN] = "";
char  STDF_filename_opened[MAXPATHLEN] = "";
char  STDF_filename_locked[MAXPATHLEN] = "";

char  start_date_stamp[14] = "";

// output_to_stream, TRUE  = Output handled by I/O Streams setup,
//                   FALSE = Output handled by datalogger.
static boolean  output_to_stream[EV_MAX_DLOG_FUNC]
                                = { FALSE, FALSE, FALSE, FALSE, FALSE,
                                    FALSE, FALSE, FALSE, FALSE, FALSE };


// Local function prototypes...

boolean check_STDF_file(const char *fname);
static void open_STDF_file(FILE *fout, int findex);
static void close_STDF_file(int findex);
static void initialize_datalogger(EV_DlogBase &dlog, boolean immed);
static void initialize_test(EV_DlogBase &dlog, FILE *fpp, boolean immed);


boolean check_STDF_file(const char *fname)
{
    boolean status = TRUE;
    struct stat st;
    char tmp[MAXPATHLEN] = "";

    strcpy(tmp, fname);

    // First check if file already exists && contains data...
    if (stat(tmp, &st) == 0)
    {
        if (st.st_size > 0)
        {
            fprintf(stderr, "Unable to write to user-specified file %s.\n",
                    tmp);
            fprintf(stderr, "File already contains data.\n");
            status = FALSE;
        }
        else if (access(tmp, W_OK) != 0)
        {
            fprintf(stderr, "Unable to write to user-specified file %s.\n",
                    tmp);
            fprintf(stderr, "File is write-protected.\n");
            status = FALSE;
        }
    }
    else  // File doesn't exist - check parent directory...
    {
        char *tok;
        char path[MAXPATHLEN] = "";

        // strtok() will strip off any leading '/', so we need to restore it...
        char* l;
        if(tmp[0] = '/')
            strcpy(path, "/");

        tok = strtok_r(tmp, "/", &l);

        while (tok != NULL)
        {
            if (path[0])
            {
                if (stat(path, &st) == 0)
                {   // directory exists
                    if ((st.st_mode & S_IFMT) != S_IFDIR)
                    {
                        fprintf(stderr,
                                "Unable to write to user-specified file %s.\n",
                                fname);
                        fprintf(stderr,
                                "File %s exists and is not a directory.\n", path);
                        status = FALSE;
                        break;
                    }
                }
                else if (mkdir(path, 0777) != 0)
                {
                char errmsg[MAXPATHLEN];
                sprintf(errmsg, "Unable to create directory %s", path);
                perror(errmsg);
                status = FALSE;
                break;
                }
            }
            if (!strlen(path) || path[strlen(path) - 1] != '/')
                strcat(path, "/");
            strcat(path, tok);
            tok = strtok_r(NULL, "/", &l);
        }

        if (tok = strrchr(path, '/'))
            *tok = '\0';                 // strip off filename

        // now check permission on parent directory of STDF file...
        if (status == TRUE && access (path, W_OK|X_OK) != 0)
        {
            fprintf(stderr,
                    "Unable to write to user-specified file %s.\n",
                    fname);
            fprintf(stderr,
                    "Directory %s is write-protected.\n", path);
            status = FALSE;
        }
    }
    return (status);
}


static void open_STDF_file(FILE *fout, int findex)
{
    STDF_filename[0] = '\0';
    STDF_FILE[findex] = fout;

    // If file has already been opened as an I/O client, just use it...

    // To be safe, do not cache the ProgramControl pointer as it gets
    // re-instantiated after a reset occurs, so old values will be invalid.
    ProgramControl *PrgCtrlPtr = NULL;
    TestheadConnection *THCPtr = NULL;
    if ((PrgCtrlPtr = EV_DlogProgInfo::GetDlogProgControlPtr()) != NULL
        && (THCPtr = PrgCtrlPtr->getTestheadConnection()) != NULL)
    {
        char              clientName[MAX_CLIENT_NAME + 1];
        EV_IO_TYPE        io_type  = EV_IO_TYPE_BEGIN;
        EV_IO_FLUSH       io_flush = EV_IO_FLUSH_BEGIN;
        long unsigned int stream   = 0;
        char              apath[MAXPATHLEN+1];
        long              pid      = 0;

        // get number of columns defined in I/O Streams dialog...
        int col, num_columns = THCPtr->getNumClients();
        if (TR_DEBUG(GHOST, BIT_15, 0)) fprintf(stderr, "Number of I/O Streams columns : %d\n", num_columns);

        for (col = 0; col < num_columns; col++)
        {
            const int max_evxio_attempts = 3;
#ifdef DEBUG
            boolean report_each_fail = TRUE;
#else
            boolean report_each_fail = FALSE;
#endif
            for (int attempt = 1; attempt <= max_evxio_attempts; ++attempt)
            {
                clientName[0]  = '\0';
                apath[0]       = '\0';
                THCPtr->clearStatus();
                EVXAStatus IOStreamSetup
                    = THCPtr->getClient(col,         // which column is it
                                        clientName,  // name of column
                                        &io_type,    // I/O client type
                                        &io_flush,   // when to output
                                        &stream,     // selected output streams
                                        apath,       // complete file pathname
                                        &pid);       // pid, if it is a program
    
                if (IOStreamSetup == EVXA::OK)
                {
                    if (io_type == EV_IO_TYPE_FILE || io_type == EV_IO_TYPE_SOCKET)
                    {
                        if (TR_DEBUG(GHOST, BIT_15, 0))
                        {
                            fprintf(stderr, "evxio column %d is a %s:\n", col, (io_type == EV_IO_TYPE_FILE) ? "file" : "socket");
                            fprintf(stderr, "The name is %s\n", EV_NS(clientName));
                            fprintf(stderr, "DLUSER%d = %0x, stream = %0x\n", findex, (DLUSER0 >> findex), stream);
                        }
    
                        if (stream & (DLUSER0 >> findex))
                        {
                            output_to_stream[findex] = TRUE;
                            if (io_type == EV_IO_TYPE_FILE)
                            {
                                formatter[findex]->set_output_file_name(EV_NS(clientName));
                                stdf_file_open[findex] = TRUE;
                                if (TR_DEBUG(GHOST, BIT_15, 0)) fprintf(stderr, "STDFV4_BinaryDL (dlog%d) is setup for FileI/O\n", findex);
                            }
                            else // io_type == EV_IO_TYPE_SOCKET
                            {
                                if (TR_DEBUG(GHOST, BIT_15, 0)) fprintf(stderr, "STDFV4_BinaryDL (dlog%d) is setup for Socket I/O\n", findex);
                            }
                        }
    
                        if (TR_DEBUG(GHOST, BIT_15, 0))
                        {
                            if (stream & DLUSER0) fprintf(stderr, "DLUSER0 is set\n");
                            if (stream & DLUSER1) fprintf(stderr, "DLUSER1 is set\n");
                            if (stream & DLUSER2) fprintf(stderr, "DLUSER2 is set\n");
                            if (stream & DLUSER3) fprintf(stderr, "DLUSER3 is set\n");
                            if (stream & DLUSER4) fprintf(stderr, "DLUSER4 is set\n");
                            if (stream & DLUSER5) fprintf(stderr, "DLUSER5 is set\n");
                            if (stream & DLUSER6) fprintf(stderr, "DLUSER6 is set\n");
                            if (stream & DLUSER7) fprintf(stderr, "DLUSER7 is set\n");
                            if (stream & DLUSER8) fprintf(stderr, "DLUSER8 is set\n");
                            if (stream & DLUSER9) fprintf(stderr, "DLUSER9 is set\n");
                        }
                    }
                    if (attempt > 1 && report_each_fail) { fprintf(stderr, "open_STDF_file: Retry reading evxio column %d successful\n", col); }
                    break; // quit the retry loop
                }
                else
                {   // the getClient call failed
                    if (attempt == max_evxio_attempts || report_each_fail)
                    {   fprintf(stderr, "open_STDF_file: An error occurred reading evxio column %d\n"
                                        "Status = %s - %s\n", col, EVXA::codeString(IOStreamSetup), EV_NS(THCPtr->getStatusBuffer()));
                    }
                    if (attempt < max_evxio_attempts) { sleep(attempt); } // give system some (increasing) time to recover
                }
            } // end for retry
        } // end for (col = 0; col < num_columns; col++)
    } // end if PrgCtrlPtr != NULL...
    else
    {
        fprintf(stderr, "open_STDF_file: Unable to obtain testhead connection.\n");
    }

    if (!output_to_stream[findex])
    {
        // FOR BACKWARDS COMPATIBILITY...
        // If no I/O client exists for this datalogger,
        // check if the STDF_filename operator variable has been set...
        const char *stdfn = EV_DlogProgInfo::GetSTDFFileName();
        if ((stdfn != NULL) && stdfn[0]
               && strcmp(stdfn, "???") != 0
               && check_STDF_file(stdfn))
        {
                // strip of ".std" suffix, if necessary...
	    safecpy(STDF_filename, stdfn);
            char *suffix = strrchr(STDF_filename, '.');
            if (suffix && !strcmp(suffix, ".std"))
                    *suffix = '\0';
        }

        // If no I/O client exists for this datalogger AND the STDF_filename
        // operator variable is not set, revert to the old default behavior
        // (generate a default filename and explicitly open it).,
        if (!STDF_filename[0])
        {
            // filename was not set from opvar, generate default name...

            // Get start date stamp.
            time_t start_time = time((time_t *)0);
            tm t;
            struct tm *sts = localtime_r(&start_time, &t);
            strftime(start_date_stamp, sizeof(start_date_stamp), "%Y%m%d%H%M%S", sts);    // Y2K compliant with "Y"

            sprintf(STDF_filename, "/ltx/testers/%s/dlog/", tr_sp->tester_name);

            if (EV_DlogProgInfo::GetTestProgName() != NULL)
                strcat(STDF_filename, EV_DlogProgInfo::GetTestProgName());
            else
                strcat(STDF_filename, "TestProgName");
            strcat(STDF_filename, "_");

            if (EV_DlogProgInfo::GetLotID() != NULL)
                strcat(STDF_filename, EV_DlogProgInfo::GetLotID());
            else
                strcat(STDF_filename, "NoLotID");
            strcat(STDF_filename, "_");

            if (EV_DlogProgInfo::GetSubLotID() != NULL)
                strcat(STDF_filename, EV_DlogProgInfo::GetSubLotID());
            else
                strcat(STDF_filename, "NoSubLotID");

            if (EV_DlogProgInfo::GetWaferID() != NULL)
            {
                strcat(STDF_filename, "_");
                strcat(STDF_filename, EV_DlogProgInfo::GetWaferID());
            }

            strcat(STDF_filename, "_");
            strcat(STDF_filename, start_date_stamp);
            fprintf(stderr,
                    "Using default STDF filename %s.std.\n", STDF_filename);
        }

        strcpy(STDF_filename_opened, STDF_filename);
        strcat(STDF_filename_opened, ".std_open");

        if ((STDF_FILE[findex] = fopen64(STDF_filename_opened, "w")) != NULL)
        {
            stdf_file_open[findex] = TRUE;
            formatter[findex]->set_output_file_name(STDF_filename_opened);
            fprintf(stderr, "STDF(v4) file \"%s.std_open\" opened. \n",
                    STDF_filename);
        }
        else
        {
            fprintf(stderr, "Can't open STDF(v4) file : \"%s\"\n\a\a\a",
                    STDF_filename_opened);
            formatter[findex]->set_output_file_name("");
            stdf_file_open[findex] = FALSE;
        }
    }  // end if !output_to_stream
} // end open_STDF_file()


static void close_STDF_file(int findex)
{
    if (stdf_file_open[findex] && !output_to_stream[findex])
    {
        fclose(STDF_FILE[findex]);

        // create final 'locked' filename...
        strcpy(STDF_filename_locked, STDF_filename);
        strcat(STDF_filename_locked, ".std");

        // move temporary output file to final file.
        char command[300] = "";
        strcpy(command, "/bin/mv ");
        strcat(command, STDF_filename_opened);
        strcat(command, " ");
        strcat(command, STDF_filename_locked);
        
        system( command ); // run command

        fprintf(stderr, "Output saved as STDF(v4) file %s.\n",
                STDF_filename_locked);
    }

    output_to_stream[findex] = FALSE;

    // Even if the output file is user-defined we want to set the
    // stdf_file_open flag to False to prevent any more data from being
    // written to the file...
    stdf_file_open[findex] = FALSE;
}

static void initialize_datalogger(EV_DlogBase &dlog, boolean immed)
{
    int findex = dlog.GetDlogFormatIndex();

    stdf_file_open[findex] = 0;
    lot_initialized[findex] = 0;
    wafer_initialized[findex] = 0;
    memset(part_initialized[findex], 0, sizeof(part_initialized[findex]));

    if (!formatter[findex])
         formatter[findex] = new binary_STDF_formatter(PROGRAM_NAME, REV);

    if (load_time)
        (formatter[findex]->get_MIR())->setup_t = load_time;

    if (!STDFgen[findex])
        STDFgen[findex] = new STDF_generator(formatter[findex]);

    STDFgen[findex]->initialize_test(immed);

    // Datalog method-specific initializations...


    // generic stdf record initialization...
    STDFgen[findex]->initialize_STDF_data(dlog);
}

// The following routine is called at the beginning of every parametric and
// function test event to ensure that the required header records are
// generated, even when the StartOfTest event does not occur (for example,
// when the test filter is set to Fails Only).
static void initialize_test(EV_DlogHeaderBase &dlog, FILE *fout, boolean immed)
{
    int findex = dlog.GetDlogFormatIndex();

    if (!stdf_file_open[findex] && !output_to_stream[findex])
    {
        initialize_datalogger(dlog, immed);

        open_STDF_file(fout, findex);

        STDFgen[findex]->generate_FAR_record(STDF_FILE[findex]);
    }

    if (!lot_initialized[findex])
    {
        STDFgen[findex]->generate_MIR_record(STDF_FILE[findex], dlog);

        if (formatter[findex]->get_MIR()->rtst_cod == 'Y')
            STDFgen[findex]->generate_RDR_record(STDF_FILE[findex]);

        STDFgen[findex]->generate_SDR_record(STDF_FILE[findex]);
        STDFgen[findex]->generate_PMR_record(STDF_FILE[findex]);
        STDFgen[findex]->generate_PGR_record(STDF_FILE[findex]);
        lot_initialized[findex] = TRUE;
    }

    if (!wafer_initialized[findex])
    {
        STDFgen[findex]->initialize_wafer();
        STDFgen[findex]->generate_WCR_record(STDF_FILE[findex]);
        STDFgen[findex]->generate_WIR_record(STDF_FILE[findex], dlog);
        wafer_initialized[findex] = TRUE;
    }

    ev_SiteNumber site;
    boolean init_done = FALSE;
    const ev_SiteInfo &SelectedSites = dlog.GetDLogSiteInfo();
    ev_SiteIterator nSites (SelectedSites);
    for (site = nSites.Start(); !nSites.Done(); site = nSites.Next())
    {
        if (!part_initialized[findex][site])
        {
            part_initialized[findex][site] = TRUE;
            init_done = TRUE;
        }
    }

    if (init_done)
    {
        STDFgen[findex]->generate_PIR_record(STDF_FILE[findex], dlog);
    }
}


/////////////////////////////////////////////////////////////////////////////
///////////////// STDFV4_BinaryDL VIRTUAL DATALOG FUNCTIONS /////////////////
/////////////////////////////////////////////////////////////////////////////

void STDFV4_BinaryDL::Setup(EV_SetupDlog &dlog, FILE *fout, boolean immed, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "STDFV4_BinaryDL::Setup()\n");

    int findex = dlog.GetDlogFormatIndex();

    // Force new output file...
    close_STDF_file(findex);

    fprintf(stderr, "\nSTDF(v4) Datalogger, Version %s\n\n", REV);

    initialize_datalogger(dlog, immed);
    open_STDF_file(fout, findex);

    STDFgen[findex]->initialize_test(immed);

    STDFgen[findex]->generate_FAR_record(STDF_FILE[findex]);
}


void STDFV4_BinaryDL::ExecStart(EV_ExecStartDlog&, FILE*, boolean, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "STDFV4_BinaryDL::ExecStart()\n");

    fprintf(stderr, "\nSTDF(v4) Datalogger, Version %s\n\n", REV);
}


void STDFV4_BinaryDL::ExecEnd(EV_ExecEndDlog &dlog, FILE*, boolean, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "STDFV4_BinaryDL::ExecEnd()\n");

    int findex = dlog.GetDlogFormatIndex();

    if (stdf_file_open[findex] || output_to_stream[findex])
    {
        STDFgen[findex]->generate_TSR_record(STDF_FILE[findex]);
        // Can't generate HBR/SBR here  (requires Summary event)
        // STDFgen[findex]->generate_HBR_record(STDF_FILE[findex], dlog);
        // STDFgen[findex]->generate_SBR_record(STDF_FILE[findex], dlog);
        STDFgen[findex]->generate_PCR_record(STDF_FILE[findex], dlog);
        STDFgen[findex]->generate_MRR_record(STDF_FILE[findex]);
        lot_initialized[findex] = FALSE;
        close_STDF_file(findex);
    }
}


void STDFV4_BinaryDL::StartOfTest(EV_TestDlog &dlog, FILE *fout,
                                  boolean immed, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "STDFV4_BinaryDL::StartOfTest()\n");

    initialize_test(dlog, fout, immed);
}


void STDFV4_BinaryDL::EndOfTest(EV_EndOfTestDlog &dlog, FILE*, boolean, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "STDFV4_BinaryDL::EndOfTest()\n");

    int findex = dlog.GetDlogFormatIndex();
    ev_SiteNumber site;
    boolean parts_dlogged = FALSE;

    const ev_SiteInfo &SelectedSites = dlog.GetDLogSiteInfo();
    ev_SiteIterator nSites (SelectedSites);
    for (site = nSites.Start(); !nSites.Done(); site = nSites.Next())
    {
        if (part_initialized[findex][site])
        {
            part_initialized[findex][site] = FALSE;
            parts_dlogged = TRUE;
        }
    }

    if (parts_dlogged)
    {
        STDFgen[findex]->generate_PRR_record(STDF_FILE[findex], dlog);
    }
}


void STDFV4_BinaryDL::Reset(EV_ResetDlog&, FILE*, boolean,void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "STDFV4_BinaryDL::Reset()\n");
}


void STDFV4_BinaryDL::Text(EV_TextDlog &dlog, FILE* fout, boolean immed, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "STDFV4_BinaryDL::Text()\n");

    int findex = dlog.GetDlogFormatIndex();

    initialize_test(dlog, fout, immed);

    if (!dlog.GetExtendedOnlyFlag())
    {
        STDFgen[findex]->generate_DTR_record(STDF_FILE[findex], dlog);
    }
}


void STDFV4_BinaryDL::Summary(EV_SummaryDlog &dlog, FILE*, boolean, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "STDFV4_BinaryDL::Summary()\n");

    int findex = dlog.GetDlogFormatIndex();

    if ((stdf_file_open[findex] || output_to_stream[findex])
        && (dlog.CheckUnloadEvent() || dlog.CheckFileCloseEvent()))
    {
        STDFgen[findex]->generate_TSR_record(STDF_FILE[findex]);
        STDFgen[findex]->generate_HBR_record(STDF_FILE[findex], dlog);
        STDFgen[findex]->generate_SBR_record(STDF_FILE[findex], dlog);
        STDFgen[findex]->generate_PCR_record(STDF_FILE[findex], dlog);
        STDFgen[findex]->generate_MRR_record(STDF_FILE[findex]);

        STDFgen[findex]->DeleteRedundantHash(); //rb2010202

        lot_initialized[findex] = FALSE;
        close_STDF_file(findex);
    }
}


void STDFV4_BinaryDL::Wafer(EV_WaferDlog &dlog, FILE*, boolean, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "STDFV4_BinaryDL::Wafer()\n");

    int findex = dlog.GetDlogFormatIndex();

    STDFgen[findex]->generate_WRR_record(STDF_FILE[findex], dlog);
    wafer_initialized[findex] = FALSE;
}


void STDFV4_BinaryDL::Characterize(EV_CharacterizeDlog&, FILE*, boolean, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "STDFV4_BinaryDL::Characterize()\n");
}


void STDFV4_BinaryDL::Release(EV_ReleaseDlog&, FILE*,boolean, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "STDFV4_BinaryDL::Release()\n");
}


void STDFV4_BinaryDL::TestVoltagePMU(EV_VoltagePMUDlog &dlog, FILE *fout,
                                     boolean immed, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "STDFV4_BinaryDL::TestVoltagePMU()\n");

    int findex = dlog.GetDlogFormatIndex();
    char *test = (char *)(dlog.GetPpmu() ? "PPMU" : "PMU");

    initialize_test(dlog, fout, immed);

    if (dlog.GetResultSize() > 1)
        STDFgen[findex]->generate_MPR_record(STDF_FILE[findex], dlog, dlog.GetLogMsg(), "V");
    else
        STDFgen[findex]->generate_PTR_record(STDF_FILE[findex], dlog, dlog.GetLogMsg(), "V");
}


void STDFV4_BinaryDL::TestVoltageADC(EV_VoltageAdcDlog &dlog, FILE *fout,
                                     boolean immed, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "STDFV4_BinaryDL::TestVoltageADC()\n");

    int findex = dlog.GetDlogFormatIndex();

    initialize_test(dlog, fout, immed);

    if (dlog.GetResultSize() > 1)
        STDFgen[findex]->generate_MPR_record(STDF_FILE[findex], dlog, "ADC", "V");
    else
        STDFgen[findex]->generate_PTR_record(STDF_FILE[findex], dlog, "ADC", "V");
}


void STDFV4_BinaryDL::TestCurrentPMU(EV_CurrentPMUDlog &dlog, FILE *fout,
                                     boolean immed, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "STDFV4_BinaryDL::TestCurrentPMU()\n");

    int findex = dlog.GetDlogFormatIndex();

    initialize_test(dlog, fout, immed);

    if (dlog.GetResultSize() > 1)
        STDFgen[findex]->generate_MPR_record(STDF_FILE[findex], dlog, dlog.GetLogMsg(), "A");
    else
        STDFgen[findex]->generate_PTR_record(STDF_FILE[findex], dlog, dlog.GetLogMsg(), "A");
}


void STDFV4_BinaryDL::TestCurrentPS(EV_CurrentPSDlog &dlog, FILE *fout,
                                    boolean immed, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "STDFV4_BinaryDL::TestCurrentPS()\n");

    int findex = dlog.GetDlogFormatIndex();

    initialize_test(dlog, fout, immed);

    if (dlog.GetResultSize() > 1)
        STDFgen[findex]->generate_MPR_record(STDF_FILE[findex], dlog, dlog.GetLogMsg(), "A");
    else
        STDFgen[findex]->generate_PTR_record(STDF_FILE[findex], dlog, dlog.GetLogMsg(), "A");
}


void STDFV4_BinaryDL::TestCurrentPSPattern(EV_CurPSPatDlog &dlog, FILE *fout,
                                           boolean immed, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "STDFV4_BinaryDL::TestCurrentPSPattern()\n");

    int findex = dlog.GetDlogFormatIndex();

    initialize_test(dlog, fout, immed);

    if (dlog.GetResultSize() > 1)
        STDFgen[findex]->generate_MPR_record(STDF_FILE[findex], dlog, dlog.GetLogMsg(), "A");
    else
        STDFgen[findex]->generate_PTR_record(STDF_FILE[findex], dlog, dlog.GetLogMsg(), "A");
}


void STDFV4_BinaryDL::TestPatterns(EV_PatsDlog &dlog, FILE *fout,
                                   boolean immed, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "STDFV4_BinaryDL::TestPatterns()\n");

    int findex = dlog.GetDlogFormatIndex();

    initialize_test(dlog, fout, immed);

    STDFgen[findex]->generate_FTR_record(STDF_FILE[findex], dlog, dlog.GetLogMsg());
}


void STDFV4_BinaryDL::TestPins(EV_PinsDlog &dlog, FILE *fout,
                               boolean immed, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "STDFV4_BinaryDL::TestPins()\n");

    int findex = dlog.GetDlogFormatIndex();

    initialize_test(dlog, fout, immed);

    STDFgen[findex]->generate_FTR_record(STDF_FILE[findex], dlog, dlog.GetLogMsg());
}


void STDFV4_BinaryDL::TestPinsSeq (EV_PSeqDlog&, FILE*, boolean, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "STDFV4_BinaryDL::TestPinsSeq()\n");
}


void STDFV4_BinaryDL::TestPinsType(EV_PinsTypeDlog&, FILE*, boolean, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "STDFV4_BinaryDL::TestPinsType()\n");
}


void STDFV4_BinaryDL::TestFloat(EV_FloatDlog &dlog, FILE *fout,
                                boolean immed, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "STDFV4_BinaryDL::TestFloat()\n");

    int findex = dlog.GetDlogFormatIndex();

    initialize_test(dlog, fout, immed);

    if (dlog.GetResultSize() > 1)
        STDFgen[findex]->generate_MPR_record(STDF_FILE[findex], dlog,
                                             dlog.GetLogMsg(), dlog.GetUnit());
    else
        STDFgen[findex]->generate_PTR_record(STDF_FILE[findex], dlog,
                                             dlog.GetLogMsg(), dlog.GetUnit());
}


void STDFV4_BinaryDL::TestInt(EV_IntDlog &dlog, FILE *fout, boolean immed, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "STDFV4_BinaryDL::TestInt()\n");

    int findex = dlog.GetDlogFormatIndex();

    initialize_test(dlog, fout, immed);

    if (dlog.GetResultSize() > 1)
        STDFgen[findex]->generate_MPR_record(STDF_FILE[findex], dlog,
                                             dlog.GetLogMsg(), dlog.GetUnit());
    else
        STDFgen[findex]->generate_PTR_record(STDF_FILE[findex], dlog,
                                             dlog.GetLogMsg(), dlog.GetUnit());
}


void STDFV4_BinaryDL::TestCapacitance(EV_CapacitanceDlog &dlog, FILE *fout,
                                      boolean immed, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "STDFV4_BinaryDL::TestCapacitance()\n");

    int findex = dlog.GetDlogFormatIndex();

    initialize_test(dlog, fout, immed);

    if (dlog.GetResultSize() > 1)
        STDFgen[findex]->generate_MPR_record(STDF_FILE[findex], dlog, dlog.GetLogMsg(), "F");
    else
        STDFgen[findex]->generate_PTR_record(STDF_FILE[findex], dlog, dlog.GetLogMsg(), "F");
}


void STDFV4_BinaryDL::TestLinearity(EV_LinearityDlog&, FILE*,
                                    boolean, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "STDFV4_BinaryDL::TestLinearity()\n");

    //    PTR_record.test_num
    //        = TestIDNumber(dlog.GetTestId(), dlog.GetTestObject());
}


void STDFV4_BinaryDL::TestFrequency(EV_FrequencyDlog &dlog, FILE *fout,
                                    boolean immed, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "STDFV4_BinaryDL::TestFrequency()\n");

    int findex = dlog.GetDlogFormatIndex();

    initialize_test(dlog, fout, immed);

    if (dlog.GetResultSize() > 1)
        STDFgen[findex]->generate_MPR_record(STDF_FILE[findex], dlog, dlog.GetLogMsg(), "Hz");
    else
        STDFgen[findex]->generate_PTR_record(STDF_FILE[findex], dlog, dlog.GetLogMsg(), "Hz");
}


void STDFV4_BinaryDL::ProgramLoad(void)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "STDFV4_BinaryDL::ProgramLoad()\n");

    load_time = convert_time_gmt_to_local((u4_integer)time((time_t *)0));
}


void STDFV4_BinaryDL::ProgramUnLoad(void)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "STDFV4_BinaryDL::ProgramUnLoad()\n");

}


void STDFV4_BinaryDL::ProcessStart(void)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "STDFV4_BinaryDL::ProcessStart()\n");

}


void STDFV4_BinaryDL::ProcessEnd(void)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "STDFV4_BinaryDL::ProcessEnd()\n");

}


void STDFV4_BinaryDL::ResetRecover(void)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "STDFV4_BinaryDL::ResetRecover()\n");

}


void STDFV4_BinaryDL::TestRedundancy(EV_RedundancyDlog&, FILE*, boolean, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "STDFV4_BinaryDL::TestRedundancy()\n");
}


const char* STDFV4_BinaryDL::CompileDate()
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "STDFV4_BinaryDL::CompileDate()\n");

    return __DATE__ " " __TIME__;
}

// end of file
