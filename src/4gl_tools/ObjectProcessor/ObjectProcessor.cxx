
#include <Profiler/Region_Timer.hxx>
#include <object_load.hxx>
#include <EVO_ExternalRef.hxx>
#include <TestProg.hxx>
#include <vector>

using namespace std;

// DEFINITIONS *****************************************************************

//include this for AIO_Save -- maybe we can get rid of it later
//#include <aio.hxx>

// This variable somehow ensures that other module that contains it in
// ev_lib, namely $ms/rtm/AIOSaves.cxx, won't be bound to this program.
// AIOSaves.cxx contains the dummy stubbs for all of the base symbol
// virtual save routines.

extern int ev_i_am_object_mgr;


enum JobType
{
    NoJob,
    Load,
    LoadObjFile,
    LoadObjects,
    Save,
    SaveObjects,
    SaveObjectsEx,
    CheckFile,
    CheckDepth,
    ImportCSV,
    ExportCSV,
    LoadLastSearchPath,
    LoadSearchPaths
};

enum ErrorType
{
    NoError,
    BadOption,
    MultipleJobOptions,
    IncompleteOptions,
    CannotOpenFile,
    CannotOverlay,
    UnableToImport,
    UnableToExport
};

struct EnumStrings
{
    const char* str;
    int         val;
};

const EnumStrings ErrorMessages[] = {
    {"Command Line Option Not Recognized", BadOption},
    {"Cannot Open File", CannotOpenFile},
    {"Multiple Command Line Job Options", MultipleJobOptions},
    {"Command Line Options Not Fully Specified", IncompleteOptions},
    {"Unable to import CSV File", UnableToImport},
    {"Unable to export CSV File", UnableToExport},
    {NULL, 0}};

struct ArgContents
{
    static JobType my_job;

    ErrorType                Error;
    JobType                  Job;
    char*                    ProgName;
    char*                    FileName;
    boolean                  AutoCompile; // method auto compilation
    boolean                  AutoBins;
    boolean                  ProductionMode;
    boolean                  MakeExtRef;
    int                      my_num_objects;
    std::vector<const char*> my_object_list;
    boolean                  IgnoreDupeError;
    boolean                  OverlayTestProg;
    boolean                  JustSave; // don't prompt for overwrite on save

    ArgContents()
        : Error(NoError)
        , Job(NoJob)
        , ProgName(NULL)
        , FileName(NULL)
        , AutoCompile(FALSE)
        , AutoBins(FALSE)
        , ProductionMode(TRUE)
        , my_num_objects(0)
        , MakeExtRef(FALSE)
        , my_object_list()
        , IgnoreDupeError(FALSE)
        , OverlayTestProg(FALSE)
        , JustSave(FALSE)
        , my_standalone(FALSE)
        , my_pattern(FALSE)
        , my_yacc(FALSE)
    {
    }

    boolean Parse(int argc, char** argv, Region_Timer& rt);
    void    SetJob(JobType job);
    void    SetFileName(int argc, char** argv, int& argIndex);
    void    usage(void) const;
    void    ParseObjectList(int argc, char** argv, int& arg);

    void PrintErrorAndExit()
    {
        if (Error != NoError)
            PrintError(Error, TRUE);
    }

    void    PrintError(ErrorType error, boolean out = FALSE);
    boolean is_standalone(void) const { return my_standalone; }
    boolean is_chk_pattern(void) const { return my_pattern; }
    boolean is_chk_yacc(void) const { return my_yacc; }

private:
    boolean my_standalone;
    boolean my_pattern;
    boolean my_yacc;
};

JobType ArgContents::my_job = NoJob;

void ArgContents::SetJob(JobType job)
{
    if (Job == NoJob)
        Job = job;
    else
        Error = MultipleJobOptions;

    my_job = Job;
}

void ArgContents::SetFileName(int argc, char** argv, int& argIndex)
{
    // I don't have to flag an error for this because it should be
    // caught through SetJob for MultipleJobOptions.
    if (FileName != NULL)
        return;

    // If the next character position (index 2 in this argv) or
    // the next argument position is not an option indicator,
    // then its our file name
    if (argv[argIndex][0] != '-')
        FileName = argv[argIndex];
    else if ((argc > (argIndex + 1)) && (argv[argIndex + 1][0] != '-'))
        FileName = argv[(++argIndex)];
}

boolean ArgContents::Parse(int argc, char** argv, Region_Timer& rt)
{
    if (ObjectProcess::DEBUG_OBJPROC)
        for (int ii = 0; ii < argc; ii++)
            cout << "Argument[" << ii << "]: <" << EV_NS(argv[ii]) << ">" << endl;

    ProgName = (char*)"ObjectProcessor";
    int arg  = 0;

    for (; arg < argc; arg++)
    {
        if (argv[arg][0] == '-')
        {
            switch (argv[arg][1])
            {
            case 'u':
            case 'U':
                if (strcmp(argv[arg], "-unison") == 0)
                {
                }
                break;
            case 'a':
            case 'A':
                if (strcmp(argv[arg], "-autobins") == 0)
                    AutoBins = TRUE;
                break;
            case 'c':
            case 'C':
                if (strcmp(argv[arg], "-compile") == 0)
                    AutoCompile = TRUE;
                else
                {
                    rt.set_event("C: Check File", __FILE__, __LINE__);
                    SetJob(CheckFile);
                    SetFileName(argc, argv, arg);
                }
                break;
            case 'e':
            case 'E':
                if (strcmp(argv[arg], "-eng") == 0)
                    ProductionMode = FALSE;
                else
                {
                    rt.set_event("E: Export CSV", __FILE__, __LINE__);
                    SetJob(ExportCSV);
                    SetFileName(argc, argv, arg);
                }
                break;
            case 'm':
            case 'M':
                if (strcmp(argv[arg], "-makeExtRef") == 0)
                    MakeExtRef = TRUE;
                break;
            case 'i':
            case 'I':
            {
                if (strcmp(argv[arg], "-ignoreDupeError") == 0)
                {
                    IgnoreDupeError = TRUE;
                }
                else
                {
                    const char* title = "I: Load File";
                    JobType     job   = Load;
                    if (strcmp(argv[arg], "-import") == 0)
                    {
                        title = "I: Import CSV";
                        job   = ImportCSV;
                    }
                    rt.set_event(title, __FILE__, __LINE__);
                    SetJob(job);
                    SetFileName(argc, argv, arg);
                }
                break;
            }
            case 's':
            case 'S':
                rt.set_event("S: Save Test Program", __FILE__, __LINE__);
                SetJob(Save);
                SetFileName(argc, argv, arg);
                break;

            case 'j':
                if (strcmp(argv[arg], "-justSave") == 0)
                    JustSave = TRUE;
                break;

            case 'o':
            case 'O':
                if (strcmp(argv[arg], "-overlayTestProg") == 0)
                    OverlayTestProg = TRUE;
                else
                {
                    rt.set_event("O: Load .evo file", __FILE__, __LINE__);
                    SetJob(LoadObjFile);
                    SetFileName(argc, argv, arg);
                }

                if (EV_CURTP->GetProtectedProgram())
                    Error = CannotOverlay;

                break;
            case 'p':
            case 'P':
                if ((strcmp(argv[arg], "-pat") == 0) || (strcmp(argv[arg], "-pattern") == 0))
                    my_pattern = TRUE;
                else
                {
                    rt.set_event("P: Save Objects", __FILE__, __LINE__);
                    SetJob(SaveObjects);
                    ParseObjectList(argc, argv, arg);
                }
                break;
            case 'f':
            case 'F':
                rt.set_event("F: Save Objects to excluded file", __FILE__, __LINE__);
                SetJob(SaveObjectsEx);
                SetFileName(argc, argv, arg);     // file name
                ParseObjectList(argc, argv, arg); // # of objects and list of object names
                break;
            case 'g':
            case 'G':
                rt.set_event("G: Load Objects", __FILE__, __LINE__);
                SetJob(LoadObjects);
                ParseObjectList(argc, argv, arg);
                break;
            case 'd':
            case 'D':
                rt.set_event("D: Depth Check", __FILE__, __LINE__);
                SetJob(CheckDepth);
                SetFileName(argc, argv, arg);
                break;
            case 'l':
            case 'L':
                if (strcmp(argv[arg], "-lsp") == 0)
                {
                    rt.set_event("L: Load from the Search Path", __FILE__, __LINE__);
                    SetJob(LoadSearchPaths);
                }
                else
                {
                    rt.set_event("L: Load from the last Search Path", __FILE__, __LINE__);
                    SetJob(LoadLastSearchPath);
                }
                break;
            case 'y':
            case 'Y':
                my_yacc = TRUE;
                break;
            case 'h':
            case 'H':
                usage();
                ObjectProcessorCleanup(1);
                break;
            default:
                Error = BadOption;
                break;
            }
        }
    }

    if (my_pattern && (Job != CheckDepth))
        Error = IncompleteOptions;
    if (Job == NoJob)
        Error = IncompleteOptions;
    if (Error != NoError)
        return FALSE;
    return TRUE;
}

#include "UsageHeader.hxx" // From /vobs/src/tools/SyntaxCheck
void ArgContents::usage(void) const
{
    display_usage(ProgName, is_standalone());
    SharedMemory::lock shmLock;
    ObjectProcess*     op = ObjectProcess::instance(ObjectProcess::CHECK, "");
} // ArgContents::usage */

//------------------------------------------------------------------------------
void ArgContents::PrintError(ErrorType error, boolean out)
{
    for (int ii = 0; ErrorMessages[ii].str != NULL; ii++)
        if (ErrorMessages[ii].val == error)
            fprintf(stderr, "%s %s\n", EV_NS(ProgName),
                    EV_NS(ErrorMessages[ii].str));
    if (out)
    {
        usage();
        ObjectProcessorCleanup(1);
    }
} // ArgContents::PrintError */

//------------------------------------------------------------------------------
void ArgContents::ParseObjectList(int argc, char** argv, int& arg)
{
    Region_Timer rt("ParseObjectList", __FILE__, __LINE__, 0);

    char* parse_pointer = NULL;
    if (argv[arg][0] == '-' && argv[arg][2] != '\0') // if no space after option
        parse_pointer = &argv[arg][2];
    else if (((arg + 1) < argc) && (argv[arg + 1][0] != '-'))
        parse_pointer = argv[++arg];

    if (parse_pointer && isdigit(parse_pointer[0]))
    {
        char* ascii_num = strdup(parse_pointer);
        my_num_objects  = atoi(ascii_num);
        free(ascii_num);

        my_object_list.reserve(my_num_objects);
        for (int ii = 0, jj = 0; ii < my_num_objects; ii++)
        {
            int index = arg + 1;
            if ((index < argc) && (argv[index] && argv[index][0]))
            {
                my_object_list.push_back(argv[index]);
                jj++;
                arg++;
            }
            else
                Error = BadOption;
        } // for
    }     // if digit is given
} // ArgContents::ParseObjectList */

namespace {
    void checkAndDisplayLoadErrors()
    {
        if (!EV_CURTP->TestStatusFlag(EVG_StatusFlags::EVG_ErrorOnProgramLoad))
            return;
        std::ostringstream strm;
        strm << "Errors were detected in loading of the program. To insure the error does not cause "
                "false passes, all final Bin results will be set to evResetBin (FAIL) for this load "
                "of the test program. If you are doing production, please raise this issue. If you "
                "are doing engineering, your test Flow and datalog should show what is happening but "
                "your final Bin results will not.\n";
        tr_error_handler(ERR_SEVERE, EV_OBJLOAD, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, strm.str().c_str());
    }

    // function to return if a job is a 'load' type. Do not want to set load error flags if a save fails
    // as it corrupts execution.
    bool isLoadJobType(JobType job)
    {
        bool isLoad = true;
        switch(job)
        {
            case Save:
            case SaveObjects:
            case SaveObjectsEx:
            case ExportCSV:
                isLoad = false;
                break;
            //case NoJob:
            //case Load:
            //case LoadObjFile:
            //case LoadObjects:
            //case CheckFile:
            //case CheckDepth:
            //case ImportCSV:
            //case LoadLastSearchPath:
            //case LoadSearchPaths:
            default:
                break;
        }
        return isLoad;
    }
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
int tr_main_helper(int argc, char** argv)
{
    if (ObjectProcess::DEBUG_OBJPROC)
        tr_error_handler(ERR_YES_NO, EV_OBJLOAD, ERR_TR, "ERROR_1_STR", 0,
                         __FILE__, __LINE__, "attach workshop?");
    ev_i_am_object_mgr = 1;

    // wait on utlrt to be finished loading in the system enums
    if (ObjectProcess::DEBUG_OBJPROC)
        fprintf(stderr, "ObjectProcessor is waiting for the system enums to be loaded...\n");

    {
        SharedMemory::reverse_lock reverseShmLock;
        while (!EV_CURTP->IsExprSystemEnumsLoaded())
        {
            sleep(1);
            if (ObjectProcess::DEBUG_OBJPROC)
                fprintf(stderr, ".");
        }
    }

    if (ObjectProcess::DEBUG_OBJPROC)
        fprintf(stderr, "...system enums are loaded\n");

    // Outer-most Region Timer block
    boolean status = TRUE;
    {
        Region_Timer rt("tr_main -- ObjectProcessor", __FILE__, __LINE__, 0);

        ArgContents args;
        args.Parse(argc, argv, rt);
        args.PrintErrorAndExit();

        ExprProcessType ptype = Expr::GetProcessType();
        Expr::SetProcessType(EXPR_PROC_LOADER);

        { // Grab the semaphore
            SharedMemory::lock shmLock;
            switch (args.Job)
            {
            case CheckDepth:
            case CheckFile:
            {
                Region_Timer rt1("Job: Check", __FILE__, __LINE__, 0);
                SetBlockNotify(TRUE); // block window notify during load
                if (args.FileName)
                {
                    ObjectProcess::Job aJob = ObjectProcess::CHECK;
                    if (args.is_chk_yacc())
                        aJob = ObjectProcess::PARSE;
                    if (args.Job == CheckDepth)
                    {
                        aJob = (args.is_chk_pattern()
                                    ? ObjectProcess::DEPTH_PATTERN
                                    : ObjectProcess::DEPTH_CHECK);
                        if (args.is_chk_yacc())
                            aJob = ObjectProcess::DEPTH_PARSE;
                    }
                    ObjectProcess* op = ObjectProcess::instance(aJob,
                                                                args.FileName);
                    status            = (op ? op->load_file(args.AutoCompile, args.AutoBins) : FALSE);
                }
                else
                {
                    status = FALSE;
                    args.PrintError(IncompleteOptions /*exit ??*/);
                }
                break;
            }
            case Load:
            case LoadObjFile:
            {
                Region_Timer rt1("Job: Load", __FILE__, __LINE__, 0);
                // user shouldn't be allowed to overlay a protected program
                if (args.Error == ErrorType::CannotOverlay)
                {
                    tr_error_handler(ERR_EVERROR, EV_OBJLOAD, TR, "ERROR_1_STR", 0,
                        __FILE__, __LINE__,
                        "Cannot overlay a protected program.\n");
                    break;
                }
                SetBlockNotify(TRUE); // block window notify during load

                if (args.FileName)
                {
                    ObjectProcess* op = ObjectProcess::instance(ObjectProcess::LOAD,
                                                                args.FileName,
                                                                (args.Job == LoadObjFile),
                                                                0,
                                                                false,
                                                                args.IgnoreDupeError,
                                                                args.OverlayTestProg);
                    if (op)
                        op->setMakeExtRef(args.MakeExtRef);
                    status = (op ? op->load_file(args.AutoCompile, args.AutoBins) : FALSE);

                    void CreateSubFlow(boolean the_production);
                    CreateSubFlow(args.ProductionMode);

                    boolean NullSymbolLookupWarning(void);
                    NullSymbolLookupWarning();
                }
                else
                {
                    status = FALSE;
                    args.PrintError(IncompleteOptions /*exit ??*/);
                }
                EV_CURTP->SetStatusBits(EVG_StatusFlags::EVG_ProgramLoaded);
                checkAndDisplayLoadErrors();
                break;
            }
            case Save:
            {
                // It is possible to get into some reset scenarios (see SPR148195)
                // where optool will still let you do a Save. But then in
                // ObjectProcess::save_objects, after it has made the new file and put
                // the headline in, the object loop doesn't save any objects because
                // it gates off this flag. So check it here and if we are in reset
                // don't do anything.
                if (tr_sp->reset_flag == EVs_SOFT_RESET)
                {
                    tr_error_handler(ERR_EVERROR, EV_OBJLOAD, TR, "ERROR_1_STR", 0,
                                     __FILE__, __LINE__,
                                     "Cannot save Test Program while in Reset.\n");
                    break;
                }

                Region_Timer   rt1("Job: Save", __FILE__, __LINE__, 0);
                ObjectProcess* op = ObjectProcess::instance(ObjectProcess::SAVE,
                                                            args.FileName,
                                                            0,
                                                            0,
                                                            false,
                                                            false,
                                                            false,
                                                            args.JustSave);
                auto save_status       = (op ? op->save_file() : ObjectProcess::SaveFileResult::FAILURE);
                if (save_status == ObjectProcess::SaveFileResult::FAILURE)
                    args.PrintError(CannotOpenFile /*exit ??*/);
                break;
            }

            case LoadObjects:
            {
                Region_Timer rt1("Job: LoadObjects", __FILE__, __LINE__, 0);
                SetBlockNotify(TRUE); // block window notify during load

                if (args.my_num_objects)
                    status = EVO_ExternalRef::LoadGivenObjects(args.my_num_objects,
                                                               args.my_object_list.data(),
                                                               args.AutoCompile, args.AutoBins);
                else
                {
                    status = FALSE;
                    args.PrintError(IncompleteOptions);
                }
                break;
            }

            case SaveObjects:
            {
                // See comment above in Save. Not sure if we can get here in that
                // scenario or not but add this to be safe.
                if (tr_sp->reset_flag == EVs_SOFT_RESET)
                {
                    tr_error_handler(ERR_EVERROR, EV_OBJLOAD, TR, "ERROR_1_STR", 0,
                                     __FILE__, __LINE__,
                                     "Cannot save Test Program while in Reset.\n");
                    break;
                }

                Region_Timer rt1("Job: SaveObjects", __FILE__, __LINE__, 0);
                if (args.my_num_objects)
                    status = EVO_ExternalRef::SaveGivenObjects(args.my_num_objects,
                                                               args.my_object_list.data());
                else
                {
                    status = FALSE;
                    args.PrintError(IncompleteOptions);
                }
                break;
            }

            case SaveObjectsEx:
            {
                // See comment above in Save. Not sure if we can get here in that
                // scenario or not but add this to be safe.
                if (tr_sp->reset_flag == EVs_SOFT_RESET)
                {
                    tr_error_handler(ERR_EVERROR, EV_OBJLOAD, TR, "ERROR_1_STR", 0,
                                     __FILE__, __LINE__,
                                     "Cannot save Test Program while in Reset.\n");
                    break;
                }

                // if we are in a reset state
                //tr_sp->reset_flag != EVs_SOFT_RESET;

                // save given objects to a file which is excluded from the test program
                // i.e. the file is not included using ExternalRef
                Region_Timer rt1("Job: SaveObjectsEx", __FILE__, __LINE__, 0);
                if (args.FileName && args.my_num_objects)
                {
                    ObjectProcess* op = ObjectProcess::instance(ObjectProcess::SAVE,
                                                                args.FileName);
                    op->saveObjectArray(args.my_object_list.data(), args.my_num_objects);
                }
                else
                {
                    status = FALSE;
                    args.PrintError(IncompleteOptions);
                }
                break;
            }

            case ImportCSV:
            {
                Region_Timer rt1("Job: Import", __FILE__, __LINE__, 0);
                SetBlockNotify(TRUE);

                ObjectProcess* op = ObjectProcess::instance(ObjectProcess::IMPORT_CSV);
                status            = (op ? op->import_object(args.FileName) : FALSE);
                if (!status)
                    args.PrintError(UnableToImport);
                break;
            }

            case ExportCSV:
            {
                Region_Timer   rt1("Job: Export", __FILE__, __LINE__, 0);
                ObjectProcess* op = ObjectProcess::instance(ObjectProcess::EXPORT_CSV);
                status            = (op ? op->export_object(args.FileName) : FALSE);
                if (!status)
                    args.PrintError(UnableToExport);
                break;
            }

            case LoadLastSearchPath:
            {
                Region_Timer rt1("Job: LoadLastSearchPath", __FILE__, __LINE__, 0);
                SetBlockNotify(TRUE); // block window notify during load

                ObjectProcess* op = ObjectProcess::instance(ObjectProcess::LOAD_LAST_SEARCHPATH, 0, 1);
                status            = (op ? op->load_file(0, 0) : FALSE);

                boolean NullSymbolLookupWarning(void);
                NullSymbolLookupWarning();
                break;
            }

            case LoadSearchPaths:
            {
                Region_Timer rt1("Job: LoadSearchPaths", __FILE__, __LINE__, 0);
                SetBlockNotify(TRUE); // block window notify during load

                ObjectProcess* op = ObjectProcess::instance(ObjectProcess::LOAD_SEARCHPATHS);
                status            = (op ? op->load_file(0, 0) : FALSE);

                boolean NullSymbolLookupWarning(void);
                NullSymbolLookupWarning();
                break;
            }

            default:
                args.PrintError(IncompleteOptions /*exit ??*/);
                break;
            }
        } // Release the semaphore

        SetBlockNotify(FALSE);
        Expr::SetProcessType(ptype);

        tr_sp->reset_flag    = EVs_RUN_MODE; /* reset on entry and exit */
        tr_sp->obj_man_reset = -1;

        // don't set load error flags if it was not a load job
        if (isLoadJobType(args.Job))
        {
            if (status)
                tr_sp->load_mode_flag = EVx_LOAD_OK;
            else
            {
                tr_sp->load_mode_flag = EVx_LOAD_STOP;
                EV_CURTP->SetStatusBits(EVG_StatusFlags::EVG_ErrorOnProgramLoad);
            }
        }

        boolean standalone = ObjectProcess::is_stand_alone();
        ObjectProcessorCleanup(!status && !standalone, 1, args.Job != CheckFile);
    } // End Outer-most Region Timer block

    ProfilerControl::argumentTransfer("ObjectProcessor");
    return 0;
} // tr_main_helper

//------------------------------------------------------------------------------
int ExecObjectProcessor(const char* cmd)
{
    int ret = 0;

    int wait_on_start = 0;
    /* We'll hang here waiting for a debugger to connect that can reset the value
 * of wait_on_start to 0.
 */
    if (getenv("OBJECTPROCESSOR_WAIT_ON_START") != NULL)
        wait_on_start = 1;

    while (wait_on_start == 1)
    {
        sleep(1);
    }

    vector<char*> args;
    char          tmp[strlen(cmd) + 1];
    strcpy(tmp, cmd);

    char* saveptr;
    char* arg = strtok_r(tmp, " \t", &saveptr);
    while (arg)
    {
        char* str = new char[strlen(arg) + 1];
        strcpy(str, arg);
        args.push_back(str);
        arg = strtok_r(NULL, " \t", &saveptr);
    }

    int   argc = args.size();
    char* argv[argc];

    for (int i = 0; i < argc; i++)
        argv[i] = args[i];

    if ((tr_sp->tester_name == NULL) || (tr_sp->tester_name[0] == 0))
    {
        const char* ltx_tester = getenv("LTX_TESTER");
        if (ltx_tester && ltx_tester[0])
            strncpy(tr_sp->tester_name, ltx_tester, MAX_TESTER_NAME);
    }

    ret = tr_main_helper(argc, argv);

    for (auto it = args.begin(); it != args.end(); ++it)
        delete[] * it;

    return ret;
}
