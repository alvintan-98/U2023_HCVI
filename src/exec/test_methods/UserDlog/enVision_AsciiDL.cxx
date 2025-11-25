/******************************************************************************

  Module      : enVision_Ascii.cxx

  Purpose     : Datalog Formatter to generate easily readable ASCII output in
                a format closely corresponding to the STDF v4 binary standard.

  History     :

    000801    zim   R2.0  Renamed enVision_Ascii (to parallel STDFV4_BinaryDL)
                          Modularized code to separate record population
                          routines (shared with STDFV4_BinaryDL) from output
                          routines (shared with the stand-alone stlist
                          program).  (Population routines now live in
                          generate_STDFV4_records.cxx, output routines live in
                          STDFV4_formatter_classes.cxx.)

    990930    zim   R1.0  Created original version (enVisionDlist.cxx).
    010703    jfa         Added support for datalog message.
    030317    ldo         Changed units for TestFrequency in
                          generate_PTR_record call from HZ to Hz.

*******************************************************************************/

#include "enVision_AsciiDL.hxx"
#include "enVision_AsciiDL.mid"

#include <ev_datalog.hxx>
#include "HWT_Primitives.hxx"
#include "MemoryBitMap.hxx"
#include <PatternLV.hxx>
#include "generate_STDFV4_records.hxx"

#define PROGRAM_NAME "enVision_AsciiDL"
#define REV "2.0"

static u4_integer load_time = 0;

// The following static objects need to be implemented as arrays in case this
// formatter is enabled for more than one dlog index...
static boolean file_initialized[EV_MAX_DLOG_FUNC];
static boolean lot_initialized[EV_MAX_DLOG_FUNC];
static boolean wafer_initialized[EV_MAX_DLOG_FUNC];
static boolean part_initialized[EV_MAX_DLOG_FUNC][ev_MaxSite + 1];

// STDF formatter class object(s) that will be used to output the data...
static ascii_STDF_formatter *formatter[EV_MAX_DLOG_FUNC]
           = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };

// STDF data generator class object(s) which will populate the records and
// use the formatter object(s) to output them...
static STDF_generator *STDFgen[EV_MAX_DLOG_FUNC]
           = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };


// Local function prototypes:
static void initialize_datalogger(EV_DlogBase &dlog, boolean immed);
static void initialize_test(EV_DlogBase &dlog, FILE *fpp);
static void print_extended_setup_info(EV_DlogHeaderBase &dlog, FILE *fpp);
static char *get_force(EV_DlogParamBase &dlog, const char *unit);
static void print_extended_param_info(EV_DlogParamBase &dlog, FILE *ffp,
                                      const char *name, const char *force_unit);
static void print_extended_testfloat_info(EV_FloatDlog &dlog, FILE *ffp);
static void print_extended_testint_info(EV_IntDlog &dlog, FILE *ffp);
static void print_extended_func_info(EV_DlogFuncBase &dlog, FILE *ffp);
static void print_extended_redundancy_info(EV_RedundancyDlog &dlog, FILE *ffp);
static void print_extended_text_info(EV_TextDlog &dlog, FILE *ffp);
static void check_testId_errors(int findex);


// Local functions:
static void initialize_datalogger(EV_DlogBase &dlog, boolean immed)
{
    int findex = dlog.GetDlogFormatIndex();

    file_initialized[findex] = 0;
    lot_initialized[findex] = 0;
    wafer_initialized[findex] = 0;
    memset(part_initialized[findex], 0, sizeof(part_initialized[findex]));

    if (!formatter[findex])
         formatter[findex] = new ascii_STDF_formatter(PROGRAM_NAME, REV);

    if (load_time)
        (formatter[findex]->get_MIR())->setup_t = load_time;

    if (!STDFgen[findex])
        STDFgen[findex] = new STDF_generator(formatter[findex]);

    STDFgen[findex]->initialize_test(immed);

    // method-specific initializations...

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

    if (!file_initialized[findex])
    {
        initialize_datalogger(dlog, immed);

        STDFgen[findex]->generate_FAR_record(fout);
        file_initialized[findex] = TRUE;
    }

    if (!lot_initialized[findex])
    {
        STDFgen[findex]->generate_MIR_record(fout, dlog);

        if (EV_DlogProgInfo::GetExtendedDlog() && immed)
        {
            print_extended_setup_info(dlog, fout);
        }

        if (formatter[findex]->get_MIR()->rtst_cod == 'Y')
            STDFgen[findex]->generate_RDR_record(fout);


        STDFgen[findex]->generate_SDR_record(fout);

        // FOR TESTING - FORCE PMR/PGR GENERATION...
	if (EV_DlogProgInfo::GetDlogPinsOpVar())
        {
            formatter[findex]->set_enabled(PMR_REC, TRUE);
            formatter[findex]->set_enabled(PGR_REC, TRUE);
        }

        STDFgen[findex]->generate_PMR_record(fout);
        STDFgen[findex]->generate_PGR_record(fout);
        lot_initialized[findex] = TRUE;
    }

    if (!wafer_initialized[findex])
    {
        STDFgen[findex]->initialize_wafer();
        STDFgen[findex]->generate_WCR_record(fout);
        STDFgen[findex]->generate_WIR_record(fout, dlog);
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
        if (EV_DlogProgInfo::GetExtendedDlog() && immed)
        {
            // extended data is not compatible with multicolumn formatting
            // (the extended-data flag takes precedence)...
            formatter[findex]->set_multicolumn_flag(FALSE);
        }
        else
        {
            formatter[findex]->set_multicolumn_flag(EV_DlogProgInfo::GetMulticolumnDlog());
        }

        formatter[findex]->reset_record_headers();
        STDFgen[findex]->generate_PIR_record(fout, dlog);
    }
}

static void print_extended_setup_info(EV_DlogHeaderBase&, FILE *fpp)
{
    FILE *fp = fpp ? fpp : stderr;

    fprintf(fp, "\n");
    fprintf(fp, "Program Path:              %s\n",
            EV_NS(EV_DlogProgInfo::GetTestProgFileName()));
    fprintf(fp, "Shift:                     %s\n",
            EV_NS(EV_DlogProgInfo::GetShift()));
    fprintf(fp, "Lot Description:           %s\n",
            EV_NS(EV_DlogProgInfo::GetLotDescription()));
    fprintf(fp, "Active Trigger:            %s\n",
            EV_NS(EV_DlogProgInfo::GetActiveTrigger()));
    fprintf(fp, "\n");
}


static char *get_force(EV_DlogParamBase &dlog, const char *unit)
{
    double value = dlog.GetForce();
    const int digit = 5;
    static char buff[25] = "";

    buff[0] = '\0';

    if ((value != TR_NO_FLOAT) && (value != TR_AUTO_RANGE)
        && (value != EV_MIN_CONSTRAINT) && (value != EV_MAX_CONSTRAINT))
    {
        if (unit == NULL || strlen(unit) == 0)
            sprintf(buff,"%f",value);
        else
            sprintf(buff,"%s%s", EV_NS(feng(value,digit)), unit);
    }
    return (buff);
}


static void print_extended_param_info(EV_DlogParamBase &dlog, FILE *ffp,
                                      const char *name, const char *force_unit)
{
    FILE *fp = ffp ? ffp : stderr;

    int32 result_size = dlog.GetResultSize();
    const EV_DlogPgid &pin_info = dlog.GetPinInfo();

    if ((result_size > 0))
    {
        char result_buf[30] = "";

        switch (dlog.GetCompositeResult())
        {
          case EV_DLOG_RESULT_FAIL:
            sprintf(result_buf,"  **FAIL**                   ");
            break;
          case (EV_DLOG_RESULT_PASS | EV_DLOG_OVERRIDE_FAIL):
            sprintf(result_buf,"  OVERRIDE                   ");
            break;
          case (EV_DLOG_RESULT_FAIL | EV_DLOG_OVERRIDE_FAIL):
            sprintf(result_buf,"  **FAIL:OVERRIDE**          ");
            break;
          default:
            sprintf(result_buf,"                             ");
            break;
        }

        int dlog_bits = EV_DlogProgInfo::GetTestEvent();

        int FirstIndex = 0;

        char tid_str[100] = "";
        sprintf(tid_str, "%s", (dlog.GetTestId()).GetTestId());

        if (result_size == 1)
        {
            const char *pin_name = pin_info.GetName();
            if (pin_name == NULL)
            { 
                if ((strcmp(name, "ADC") == 0)
                    || (strcmp(name, "CAPACITANCE") == 0)
                    || (strcmp(name, "FREQUENCY") == 0))
                {
                    fprintf(fp, "%s                                                          TestId: %s   Pin Group: %d\n\n",
                            EV_NS(result_buf),
                            EV_NS(tid_str),
                            pin_info.GetPgid());
                }
                else
                {
                    fprintf(fp, "%s                                                          TestId: %s   Pin Group: %d   Force: %s\n\n",
                            EV_NS(result_buf),
                            EV_NS(tid_str),
                            pin_info.GetPgid(),
                            EV_NS(get_force(dlog, force_unit)));
                }
            }
            else
            {
                if (strcmp(name, "ADC") == 0
                    || (strcmp(name, "CAPACITANCE") == 0)
                    || (strcmp(name, "FREQUENCY") == 0))
                {
                    fprintf(fp, "%s                                                          TestId: %s\n\n",
                            EV_NS(result_buf),
                            EV_NS(tid_str));
                }
                else
                {
                    fprintf(fp, "%s                                                          TestId: %s   Force: %s\n\n",
                            EV_NS(result_buf),
                            EV_NS(tid_str),
                            EV_NS(get_force(dlog, force_unit)));
                }
            }
        }
        else
        {        // more than one row
            if (dlog_bits & EV_DLOG_FAIL_ONLY)
            {
                for (int ii = FirstIndex; ii < result_size; ii++)
                {
                    if (!dlog.GetAttr(ii)) break;
                    FirstIndex++;
                }
            }
            const char *FailID = "**";
            if (dlog.GetAttr(FirstIndex))
                FailID = "  ";

            const char *pin_name = pin_info.GetPin(FirstIndex);

            if (pin_name == NULL)
            {
                if ((strcmp(name, "ADC") == 0)
                    || (strcmp(name, "CAPACITANCE") == 0)
                    || (strcmp(name, "FREQUENCY") == 0))
                {
                    fprintf(fp, "%s                                                          TestId: %s   Pin Group: %d\n",
                            EV_NS(result_buf),
                            EV_NS(tid_str),
                            pin_info.GetPgid(FirstIndex));
                }
                else
                {
                    fprintf(fp, "%s                                                          TestId: %s   Pin Group: %d   Force %s\n\n",
                            EV_NS(result_buf),
                            EV_NS(tid_str),
                            pin_info.GetPgid(FirstIndex),
                            EV_NS(get_force(dlog, force_unit)));
                }
            }
            else
            {
                if ((strcmp(name,"ADC") == 0)
                    || (strcmp(name,"CAPACITANCE") == 0)
                    || (strcmp(name, "FREQUENCY") == 0))
                {
                    fprintf(fp, "%s                                                          TestId: %s\n",
                            EV_NS(result_buf),
                            EV_NS(tid_str));
                }
                else
                {
                    fprintf(fp, "%s                                                          TestId: %s    Force: %s\n\n",
                            EV_NS(result_buf),
                            EV_NS(tid_str),
                            EV_NS(get_force(dlog, force_unit)));
                }
            }
        }
    }  // end of if
    if (TR_DEBUG(GHOST,BIT_15,0))
        dlog.DebugDump();
}


static void print_extended_testfloat_info(EV_FloatDlog &dlog, FILE *ffp)
{
    FILE *fp = ffp ? ffp : stderr;

    char tid_str[100] = "";
    sprintf(tid_str, "%s", (dlog.GetTestId()).GetTestId());
    fprintf(fp, "                                                                                       TestId: %s\n\n",
            EV_NS(tid_str));

    if (TR_DEBUG(GHOST,BIT_15,0))
        dlog.DebugDump();
}


static void print_extended_testint_info(EV_IntDlog &dlog, FILE *ffp)
{
    FILE *fp = ffp ? ffp : stderr;

    char tid_str[100] = "";
    sprintf(tid_str, "%s", (dlog.GetTestId()).GetTestId());
    fprintf(fp, "                                                                                       TestId: %s\n\n",
            EV_NS(tid_str));

    if (TR_DEBUG(GHOST,BIT_15,0))
        dlog.DebugDump();
}


static void print_extended_func_info(EV_DlogFuncBase &dlog, FILE *ffp)
{
    // Nearly all of the data that was formerly handled as extended data for functional
    // tests has been mapped into STDF FTR records, allowing it to be handled as part of the
    // standard data set.  The only field that remains in the extended set is the TestID
    // string...
    FILE *fp = ffp ? ffp : stderr;

    char tid_str[100] = "";
    sprintf(tid_str, "%s", (dlog.GetTestId()).GetTestId());
    fprintf(fp, "%59sTestId: %s\n\n", " ", EV_NS(tid_str));

    if (TR_DEBUG(GHOST,BIT_15,0))
        dlog.DebugDump();
}


static void print_extended_redundancy_info(EV_RedundancyDlog &dlog, FILE *ffp)
{
    FILE *fp = ffp ? ffp : stderr;

    EV_BitMapContainer *bitmap_holder = (EV_BitMapContainer *)dlog.GetBitMapPtr();

    const ev_SiteInfo &LoadedSites = dlog.GetDLogSiteInfo();
    ev_SiteIterator SiteLoop (LoadedSites);

    int one_site = 0;
    for (ev_SiteNumber Site = SiteLoop.Start ();
         SiteLoop.Done () == FALSE;
         Site = SiteLoop.Next())
    {
        one_site = Site;
        break;
    }


    if (one_site < 1)
        return;

    EV_MemoryBitMap *bitmap = (*bitmap_holder)[one_site - 1];
    if (bitmap == NULL)
        return;
    char name_buf[256];
    sprintf (name_buf, "Site [%d]", one_site);

    char tid_str[100];
    sprintf(tid_str, "%s", dlog.GetTestIdStr());
    char result_buf[100];
    sprintf(result_buf, "%s", BooleanName (dlog.GetResult ()));;

    fprintf (fp, "        \nMemory Bit Map %s : %s\n", EV_NS (bitmap_holder -> GetName ()), name_buf);
    fprintf (fp, "%s: TestObject/TestTitle/TestId: %s/%s/%s\n",
             EV_NS(result_buf),
             EV_NS(dlog.GetTestObject()),
             EV_NS(dlog.GetTestColTitle()),
             EV_NS(tid_str));

    int32 xmax = 0, ymax = 0, dmax = 0;
    int32 rmax = 0, cmax = 0;
    bitmap -> Header ().MemoryOrganization (xmax, ymax, dmax);

    const EV_MemoryDescriptor *mdesc = bitmap -> MemoryDescriptor ();
    EV_BitMapViewType View = (mdesc != NULL) ? mdesc -> GetDefaultView () : EVM_Logical;

    const evM_AddressPack &Pack = bitmap -> GetPackInfo ();
    Pack.GetRowCol ().GetConfig (rmax, cmax);
    if ((rmax > 0) || (cmax > 0))
    {
        fprintf (fp, "          XMAX    YMAX    DMAX        RMAX    CMAX.\n");
        fprintf (fp, "      %8d%8d%8d    %8d%8d\n", xmax, ymax, dmax, (1 << rmax) - 1, (1 << cmax) - 1);
        if (View == EVM_AsDefined)
            View = EVM_Physical;
    }
    else
    {
        fprintf (fp, "          XMAX    YMAX    DMAX.\n");
        fprintf (fp, "      %8d%8d%8d\n", xmax, ymax, dmax);
        View = EVM_Logical;
    }
    int num_fails = bitmap -> NumberOfFails ();

    fprintf (fp, "          Total number of fails = %d. View = %s.\n",
             num_fails, EV_NS (EV_BitMapViewTypeToName (View)));

    EV_BitMapViewType SaveView = bitmap -> GetViewMode ();
    bitmap -> SetViewMode (View);
    num_fails = bitmap -> NumberOfSparseFails ();
    fprintf (fp, "          Number of sparse fails = %d.\n", num_fails);
    //    fprintf (fp, "          XAddr     YAddr     DataBit.\n");
    const EV_FlmyInfo *fails = bitmap -> AllSparseFails ();
    int ii = 0;
    for (ii = 0; ii < num_fails; ii++)
    {
        const char *str = fails[ii].SparseFail.Id ();
        if (str != NULL)
            fprintf (fp, "              %s\n", str);

    }
    num_fails = bitmap -> NumberOfRowColFails ();
    fprintf (fp, "          Number of bit/word line fails = %d.\n", num_fails);
    const EV_FlmyInfo *fails1 = bitmap -> AllRowColFails ();
    //    fprintf (fp, "          From_XAddr To_XAddr From_YAddr To_YAddr DataBit.\n");
    for (ii = 0; ii < num_fails; ii++)
    {
        const char *str = fails1[ii].RowColFail.Id ();
        if (str != NULL)
            fprintf (fp, "              %s\n", str);

        //        int xfrom = (fails1[ii].RowColFail.GetStatusA () == EV_XAddress)
        //                    ? fails1[ii].RowColFail.GetAAddr ()
        //                    : fails1[ii].RowColFail.GetBAddrFrom ();
        //        int yfrom = (fails1[ii].RowColFail.GetStatusA () == EV_YAddress)
        //                    ? fails1[ii].RowColFail.GetAAddr ()
        //                    : fails1[ii].RowColFail.GetBAddrFrom ();
        //        int xto = (fails1[ii].RowColFail.GetStatusA () == EV_XAddress)
        //                  ? fails1[ii].RowColFail.GetAAddr ()
        //                  : fails1[ii].RowColFail.GetBAddrTo ();
        //        int yto = (fails1[ii].RowColFail.GetStatusA () == EV_YAddress)
        //                  ? fails1[ii].RowColFail.GetAAddr ()
        //                  : fails1[ii].RowColFail.GetBAddrTo ();
        //        fprintf (fp, "      %10d%9d%10d%9d%7d.\n",
        //                 xfrom, xto, yfrom, yto, fails1[ii].RowColFail.GetData ());
    }
    bitmap -> SetViewMode (SaveView);
}

static void print_extended_text_info(EV_TextDlog &dlog, FILE *ffp)
{
    FILE *fp = ffp ? ffp : stderr;
    fprintf (fp, "%s", dlog.GetDlogText());
}

static void check_testId_errors(int findex)
{
	/* SPR 106855 .MED. tr_error_handler is not thread safe and we don't have time
		to convert it for R14.1.0. So I changed these warnings over to printf
		to Dataviewer for the interim. */

    if (STDFgen[findex]->get_non_int_id_warning_flag())
    {
        char EVt_temp_msg[EVt_MAX_SIZE_OF_ERR_MSG * 2] = "";
        sprintf(EVt_temp_msg,
                "\nProgram contains Test Objects with non-integer MajorIds.\nNon-integer MajorIds will be ignored when computing Test Numbers.\n");
	fprintf(stdout, "WARNING:%s\n", EV_NS(EVt_temp_msg));
//        tr_error_handler(ERR_ADVISORY, TEST_METHOD, TR, "ERROR_1_STR",
//                         0,  __FILE__, __LINE__, EVt_temp_msg);
        STDFgen[findex]->set_non_int_id_warning_flag(FALSE);
    }
    if (STDFgen[findex]->get_duplicate_id_warning_flag())
    {
        char EVt_temp_msg[EVt_MAX_SIZE_OF_ERR_MSG * 2] = "";
        sprintf(EVt_temp_msg,
                "\nProgram contains duplicate Test Numbers.\n(See the Test Result Summary for a list of non-unique Test Numbers.)\n");
	fprintf(stdout, "WARNING:%s\n", EV_NS(EVt_temp_msg));
//        tr_error_handler(ERR_ADVISORY, TEST_METHOD, TR, "ERROR_1_STR",
//                         0,  __FILE__, __LINE__, EVt_temp_msg);
        STDFgen[findex]->set_duplicate_id_warning_flag(FALSE);
    }
}

/////////////////////////////////////////////////////////////////////////////
///////////////// enVision_AsciiDL VIRTUAL DATALOG FUNCTIONS ////////////////
/////////////////////////////////////////////////////////////////////////////

void enVision_AsciiDL::Setup(EV_SetupDlog &dlog, FILE *fout, boolean immed, void*)
{
    int findex = dlog.GetDlogFormatIndex();

    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "enVision_AsciiDL::Setup()\n");

    initialize_datalogger(dlog, immed);
    STDFgen[findex]->generate_FAR_record(fout);
    file_initialized[findex] = TRUE;

    // Force reinitialization...
    lot_initialized[findex] = FALSE;
    wafer_initialized[findex] = FALSE;
    for (ev_SiteNumber site = 0; site <= ev_MaxSite; site++)
        part_initialized[findex][site] = FALSE;
}


void enVision_AsciiDL::ExecStart(EV_ExecStartDlog&, FILE*, boolean, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "enVision_AsciiDL::ExecStart()\n");
}


void enVision_AsciiDL::ExecEnd(EV_ExecEndDlog &dlog, FILE* fout, boolean, void*)
{
    int findex = dlog.GetDlogFormatIndex();

    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "enVision_AsciiDL::ExecEnd()\n");

    if(file_initialized[findex])
    {
        STDFgen[findex]->generate_TSR_record(fout);
        // Can't generate HBR/SBR here  (requires Summary event)
        // STDFgen[findex]->generate_HBR_record(fout, dlog);
        // STDFgen[findex]->generate_SBR_record(fout, dlog);
        STDFgen[findex]->generate_PCR_record(fout, dlog);
        STDFgen[findex]->generate_MRR_record(fout);
        fprintf(fout, "\n");
        lot_initialized[findex] = FALSE;
        file_initialized[findex] = FALSE;
    }
}


void enVision_AsciiDL::StartOfTest(EV_TestDlog &dlog, FILE*fout, boolean immed, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "enVision_AsciiDL::StartOfTest()\n");

    int findex = dlog.GetDlogFormatIndex();

    initialize_test(dlog, fout, immed);
}


void enVision_AsciiDL::EndOfTest(EV_EndOfTestDlog &dlog, FILE*fout, boolean, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "enVision_AsciiDL::EndOfTest()\n");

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
        STDFgen[findex]->generate_PRR_record(fout, dlog);
    }
}


void enVision_AsciiDL::Reset(EV_ResetDlog&, FILE*, boolean, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "enVision_AsciiDL::Reset()\n");
}


void enVision_AsciiDL::Text(EV_TextDlog &dlog, FILE* fout, boolean immed, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "enVision_AsciiDL::Text()\n");

    int findex = dlog.GetDlogFormatIndex();

    initialize_test(dlog, fout, immed);

    if (dlog.GetExtendedOnlyFlag())
    {
        if (EV_DlogProgInfo::GetExtendedDlog())
            print_extended_text_info(dlog, fout);
    }
    else
    {
        STDFgen[findex]->generate_DTR_record(fout, dlog);
    }
}


void enVision_AsciiDL::Summary(EV_SummaryDlog &dlog, FILE* fout, boolean, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "enVision_AsciiDL::Summary()\n");

    int findex = dlog.GetDlogFormatIndex();

    if(file_initialized[findex] && dlog.CheckFileCloseEvent())
    {
        sleep(1);			// insure Default summary finishes first
        STDFgen[findex]->generate_TSR_record(fout);
        STDFgen[findex]->generate_HBR_record(fout, dlog);
        STDFgen[findex]->generate_SBR_record(fout, dlog);
        STDFgen[findex]->generate_PCR_record(fout, dlog);
        STDFgen[findex]->generate_MRR_record(fout);
        fprintf(fout, "\n");

        STDFgen[findex]->DeleteRedundantHash(); //rb2010202

        lot_initialized[findex] = FALSE;
        file_initialized[findex] = FALSE;
    }
    else if (file_initialized[findex] && (dlog.GetSummaryType(EVX_UpdateFinal) == FALSE))
    {
        sleep(1);			// insure Default summary finishes first
        STDFgen[findex]->generate_TSR_record(fout, true);
	if (getenv("LTX_ASCII_NO_PARTIAL_BINS") == NULL) {
            STDFgen[findex]->generate_HBR_record(fout, dlog, true);
            STDFgen[findex]->generate_SBR_record(fout, dlog, true);
	    STDFgen[findex]->generate_PCR_record(fout, dlog);
	}
    }
    if ( file_initialized[findex] && dlog.CheckUnloadEvent() )
    {
        STDFgen[findex]->DeleteRedundantHash(); //rb2010202
    }
    
}


void enVision_AsciiDL::Wafer(EV_WaferDlog &dlog, FILE* fout, boolean, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "enVision_AsciiDL::Wafer()\n");

    int findex = dlog.GetDlogFormatIndex();

    STDFgen[findex]->generate_WRR_record(fout, dlog);
    wafer_initialized[findex] = FALSE;
}


void enVision_AsciiDL::Characterize(EV_CharacterizeDlog&, FILE*, boolean, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "enVision_AsciiDL::Characterize()\n");
}


void enVision_AsciiDL::Release(EV_ReleaseDlog&, FILE*, boolean, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "enVision_AsciiDL::Release()\n");
}


void enVision_AsciiDL::TestVoltagePMU(EV_VoltagePMUDlog &dlog, FILE*fout,
                                      boolean immed, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "enVision_AsciiDL::TestVoltagePMU()\n");

    initialize_test(dlog, fout, immed);

    int findex = dlog.GetDlogFormatIndex();

    if (dlog.GetResultSize() > 1)
        STDFgen[findex]->generate_MPR_record(fout, dlog, dlog.GetLogMsg(), "V");
    else
        STDFgen[findex]->generate_PTR_record(fout, dlog, dlog.GetLogMsg(), "V");

    if (immed)
        check_testId_errors(findex);

    if (EV_DlogProgInfo::GetExtendedDlog() && immed)
        print_extended_param_info(dlog, fout, dlog.GetLogMsg(), "A");
}


void enVision_AsciiDL::TestVoltageADC(EV_VoltageAdcDlog &dlog, FILE *fout,
                                      boolean immed, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "enVision_AsciiDL::TestVoltageADC()\n");

    initialize_test(dlog, fout, immed);

    int findex = dlog.GetDlogFormatIndex();

    if (dlog.GetResultSize() > 1)
        STDFgen[findex]->generate_MPR_record(fout, dlog, "ADC", "V");
    else
        STDFgen[findex]->generate_PTR_record(fout, dlog, "ADC", "V");

    if (immed)
        check_testId_errors(findex);

    if (EV_DlogProgInfo::GetExtendedDlog() && immed)
        print_extended_param_info(dlog, fout, "ADC", "A");
}


void enVision_AsciiDL::TestCurrentPMU(EV_CurrentPMUDlog &dlog, FILE *fout,
                                      boolean immed, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "enVision_AsciiDL::TestCurrentPMU()\n");

    initialize_test(dlog, fout, immed);

    int findex = dlog.GetDlogFormatIndex();

    if (dlog.GetResultSize() > 1)
        STDFgen[findex]->generate_MPR_record(fout, dlog, dlog.GetLogMsg(), "A");
    else
        STDFgen[findex]->generate_PTR_record(fout, dlog, dlog.GetLogMsg(), "A");

    if (immed)
        check_testId_errors(findex);

    if (EV_DlogProgInfo::GetExtendedDlog() && immed)
        print_extended_param_info(dlog, fout, dlog.GetLogMsg(), "V");
}


void enVision_AsciiDL::TestCurrentPS(EV_CurrentPSDlog &dlog, FILE *fout,
                                     boolean immed, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "enVision_AsciiDL::TestCurrentPS()\n");

    initialize_test(dlog, fout, immed);

    int findex = dlog.GetDlogFormatIndex();

    if (dlog.GetResultSize() > 1)
        STDFgen[findex]->generate_MPR_record(fout, dlog, dlog.GetLogMsg(), "A");
    else
        STDFgen[findex]->generate_PTR_record(fout, dlog, dlog.GetLogMsg(), "A");

    if (immed)
        check_testId_errors(findex);

    if (EV_DlogProgInfo::GetExtendedDlog() && immed)
        print_extended_param_info(dlog, fout,  dlog.GetLogMsg(), "V");
}


void enVision_AsciiDL::TestCurrentPSPattern(EV_CurPSPatDlog &dlog, FILE *fout,
                                            boolean immed, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "enVision_AsciiDL::TestCurrentPSPattern()\n");

    initialize_test(dlog, fout, immed);

    int findex = dlog.GetDlogFormatIndex();

    if (dlog.GetResultSize() > 1)
        STDFgen[findex]->generate_MPR_record(fout, dlog, dlog.GetLogMsg(), "A");
    else
        STDFgen[findex]->generate_PTR_record(fout, dlog, dlog.GetLogMsg(), "A");

    if (immed)
        check_testId_errors(findex);

    if (EV_DlogProgInfo::GetExtendedDlog() && immed)
        print_extended_param_info(dlog, fout, dlog.GetLogMsg(), "V");
}


void enVision_AsciiDL::TestPatterns(EV_PatsDlog &dlog, FILE *fout, boolean immed, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "enVision_AsciiDL::TestPatterns()\n");

    initialize_test(dlog, fout, immed);

    int findex = dlog.GetDlogFormatIndex();

    STDFgen[findex]->generate_FTR_record(fout, dlog, dlog.GetLogMsg());

    if (immed)
        check_testId_errors(findex);

    if (EV_DlogProgInfo::GetExtendedDlog() && immed)
        print_extended_func_info(dlog, fout);
}


void enVision_AsciiDL::TestPins(EV_PinsDlog &dlog, FILE *fout, boolean immed, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "enVision_AsciiDL::TestPins()\n");

    initialize_test(dlog, fout, immed);

    int findex = dlog.GetDlogFormatIndex();

    STDFgen[findex]->generate_FTR_record(fout, dlog, dlog.GetLogMsg());

    if (immed)
        check_testId_errors(findex);

    if (EV_DlogProgInfo::GetExtendedDlog() && immed)
        print_extended_func_info(dlog, fout);
}


void enVision_AsciiDL::TestPinsSeq(EV_PSeqDlog &dlog, FILE *fout, boolean immed, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "enVision_AsciiDL::TestPinsSeq()\n");

    if (EV_DlogProgInfo::GetExtendedDlog() && immed)
    {
        initialize_test(dlog, fout, immed);
        print_extended_func_info(dlog, fout);
    }
}


void enVision_AsciiDL::TestPinsType(EV_PinsTypeDlog&, FILE*, boolean, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "enVision_AsciiDL::TestPinsType()\n");
}


void enVision_AsciiDL::TestFloat(EV_FloatDlog &dlog, FILE *fout, boolean immed, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "enVision_AsciiDL::TestFloat()\n");

    initialize_test(dlog, fout, immed);

    int findex = dlog.GetDlogFormatIndex();

    if (dlog.GetResultSize() > 1)
        STDFgen[findex]->generate_MPR_record(fout, dlog,
                                     dlog.GetLogMsg(), dlog.GetUnit());
    else
        STDFgen[findex]->generate_PTR_record(fout, dlog,
                                     dlog.GetLogMsg(), dlog.GetUnit());

    if (immed)
        check_testId_errors(findex);

    if (EV_DlogProgInfo::GetExtendedDlog() && immed)
        print_extended_testfloat_info(dlog, fout);
}


void enVision_AsciiDL::TestInt(EV_IntDlog &dlog, FILE *fout, boolean immed, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "enVision_AsciiDL::TestInt()\n");

    initialize_test(dlog, fout, immed);

    int findex = dlog.GetDlogFormatIndex();

    if (dlog.GetResultSize() > 1)
        STDFgen[findex]->generate_MPR_record(fout, dlog,
                                     dlog.GetLogMsg(), dlog.GetUnit());
    else
        STDFgen[findex]->generate_PTR_record(fout, dlog,
                                     dlog.GetLogMsg(), dlog.GetUnit());

    if (immed)
        check_testId_errors(findex);

    if (EV_DlogProgInfo::GetExtendedDlog() && immed)
        print_extended_testint_info(dlog, fout);
}


void enVision_AsciiDL::TestCapacitance(EV_CapacitanceDlog &dlog, FILE *fout,
                                       boolean immed, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "enVision_AsciiDL::TestCapacitance()\n");

    initialize_test(dlog, fout, immed);

    int findex = dlog.GetDlogFormatIndex();

    if (dlog.GetResultSize() > 1)
        STDFgen[findex]->generate_MPR_record(fout, dlog, dlog.GetLogMsg(), "F");
    else
        STDFgen[findex]->generate_PTR_record(fout, dlog, dlog.GetLogMsg(), "F");

    if (immed)
        check_testId_errors(findex);

    if (EV_DlogProgInfo::GetExtendedDlog() && immed)
        print_extended_param_info(dlog, fout, dlog.GetLogMsg(), NULL);
}


void enVision_AsciiDL::TestLinearity(EV_LinearityDlog&, FILE*, boolean, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "enVision_AsciiDL::TestLinearity()\n");

    // formatter[dlog.GetDlogFormatIndex()]->get_PTR()->test_num
    //     = TestIDNumber(dlog.GetTestId(), dlog.GetTestObject());
}


void enVision_AsciiDL::TestFrequency(EV_FrequencyDlog &dlog, FILE *fout,
                                     boolean immed, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "enVision_AsciiDL::TestFrequency()\n");

    initialize_test(dlog, fout, immed);

    int findex = dlog.GetDlogFormatIndex();

    if (dlog.GetResultSize() > 1)
        STDFgen[findex]->generate_MPR_record(fout, dlog, dlog.GetLogMsg(), "Hz");
    else
        STDFgen[findex]->generate_PTR_record(fout, dlog, dlog.GetLogMsg(), "Hz");

    if (immed)
        check_testId_errors(findex);

    if (EV_DlogProgInfo::GetExtendedDlog() && immed)
        print_extended_param_info(dlog, fout, dlog.GetLogMsg(), NULL);
}


void enVision_AsciiDL::ProgramLoad(void)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "enVision_AsciiDL::ProgramLoad()\n");

    load_time = convert_time_gmt_to_local((u4_integer)time((time_t *)0));
}


void enVision_AsciiDL::ProgramUnLoad(void)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "enVision_AsciiDL::ProgramUnLoad()\n");
}


void enVision_AsciiDL::ProcessStart(void)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "enVision_AsciiDL::ProcessStart()\n");
}


void enVision_AsciiDL::ProcessEnd(void)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "enVision_AsciiDL::ProcessEnd()\n");
}


void enVision_AsciiDL::ResetRecover(void)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "enVision_AsciiDL::ResetRecover()\n");
}


void enVision_AsciiDL::TestRedundancy(EV_RedundancyDlog &dlog, FILE *fout,
                                      boolean immed, void*)
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "enVision_AsciiDL::TestRedundancy()\n");

    if (EV_DlogProgInfo::GetExtendedDlog() && immed)
    {
        initialize_test(dlog, fout, immed);
        print_extended_redundancy_info(dlog, fout);
    }

}


const char* enVision_AsciiDL::CompileDate()
{
    if (TR_DEBUG(GHOST, BIT_15, 0))
        fprintf(stderr, "enVision_AsciiDL::CompileDate()\n");

    return __DATE__ " " __TIME__;
}

// End of file.
