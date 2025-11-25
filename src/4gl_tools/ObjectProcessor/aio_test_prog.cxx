
// #include "CodedString.hxx"

#include <UTL_ApplicationLibrary.h>
#include <stdio.h>
// #include "aio_test_prog.hxx"
// #include "aio.hxx"
// #include "include/object_load.hxx"
#include <UTL_BaseMid.h>
// #include <aio.tab.h>
#include <UTL_PlotDefaults.h>
#include <mtplib/mtp_client.hxx>
#include <mtplib/evxio_client.hxx>
#include <evxa/ProgramControl.hxx>
#include <sstream>
#include "BaseSymbolLoadVisitor.h"
#include "ObjectProcessorUtils.h"
#include "ProgramDataObjectFactory.h"
#include "program_data/TestProgram.h"
#include "converters/convertBaseObject.h"
#include "converters/convertTestProgram.h"
#include "converters/convertAsciiIO.h"
#include "program_data/AdapterBoard.h"
#include "include/object_load.hxx"
#include <filestuff.h>
#include "comm_utils/TraceLog.h"

extern int tr_sw_test_program;
using namespace std;
using namespace stgcore;
using namespace stgcore::ObjectProcessor;

// Register the GetTestProgram function (which takes a TestProgram BaseSymbol object as input and
// outputs a ProgramData::TestProgram object) with the central dispatcher.
std::shared_ptr<ProgramData::TestProgram> GetTestProgram(const BaseSymbol* object);

namespace {
    RegisterFactoryFunction registerTestProgram(EV_TEST_PROG, GetTestProgram);

    void LoadDiagnosticMode(const ProgramData::TestProgram& programDataObject)
    {
        if (programDataObject.diagnosticMode)
        {
            ProgramData::TestProgram_DiagnosticMode diagnosticMode(*programDataObject.diagnosticMode);
            if (EV_CURTP->IsDiagProg() == UDSHeadlinePresent && diagnosticMode != ProgramData::TestProgram_DiagnosticMode::UDSBoardUser && diagnosticMode != ProgramData::TestProgram_DiagnosticMode::UDSEngDev)
                ObjectProcessorError("Invalid Diag program mode '%s' when Unison-UDS is present "
                                     "in the file header",
                                     to_string(diagnosticMode).c_str());
            EV_CURTP->SetDiagProg(ProgramData::convert(diagnosticMode));
        }
    }

    void LoadActiveBinMap(const ProgramData::TestProgram& programDataObject)
    {
        if (programDataObject.activeBinMap)
        {
            BaseSymbol* symbol = GetReferencedObject(*programDataObject.activeBinMap);
            if (symbol != NULL)
            {
                if (!symbol || symbol->GetType() != EV_BIN_MAP)
                    ObjectProcessorError("Can't make %s the active BinMap", symbol ? symbol->Id() : "(unknown)");
                else
                    EV_CURTP->SetDefaultBinMap(symbol);
            }
        }
    }

    void LoadOperatorVariables(const ProgramData::TestProgram& programDataObject)
    {
        EVO_OptionArray* array = EV_CURTP->GetOptionArray();
        int              len   = array->LargestDefined() + 1;
        for (int optionIndex = 0; optionIndex < programDataObject.operatorVariables.size(); ++optionIndex)
        {
            const ProgramData::Field<ProgramData::OperatorVariable_Reference> opvarField = programDataObject.operatorVariables[optionIndex];
            if (opvarField)
            {
                BaseSymbol* sym = GetReferencedObject(*opvarField);
                for (int i = 0; i < len; i++)
                {
                    EVO_Option* opt = (*array)[i].dref();
                    if (opt == sym)
                    {
                        // found it, now swap it
                        EVO_Option* tmp       = (*array)[optionIndex].dref();
                        (*array)[optionIndex] = (EVO_Option*)sym;
                        (*array)[i]           = tmp;
                    }
                }
            }
        }
    }

    //------------------------------------------------------------------------------
    void LoadAdapterBoard(const ProgramData::TestProgram& programDataObject, bool partial)
    {
        if (!programDataObject.activeAdapterBoard && ObjectProcess::DefaultAdapterboard.empty())
        {
            if (EV_CURTP->GetDefaultLoadboard())
            {
                if (!partial)
                    EV_WARNING1(0, "No AdapterBoard defined for TestProg, so setting active loadboard to be %s",
                                EV_CURTP->GetDefaultLoadboard()->GetName());
            }
            else
                EV_WARNING0(0, "Can't find active loadboard, no active loadboard has been set for TestProg");
        }
        else
        {
            BaseSymbol* symbol = nullptr;
            std::string defaultAdapterBoardName;
            // ObjectProcess::DefaultAdapterboard is an optional command line parameter for utlrt
            if (!ObjectProcess::DefaultAdapterboard.empty())
            {
                defaultAdapterBoardName = ObjectProcess::DefaultAdapterboard;
                stgcore::CommUtils::TraceLog::info(__FUNCTION__) << " recieved default adapter on command line: " << defaultAdapterBoardName << std::endl;

                std::shared_ptr<ProgramData::BaseObject> defaultAdapterFromCommandLine = GetBaseObjectFromName(ObjectProcess::DefaultAdapterboard);
                if (defaultAdapterFromCommandLine)
                    symbol = GetReferencedObject(defaultAdapterFromCommandLine);
            }
            else
            {
                ProgramData::AdapterBoard_Reference activeAdapterBoard = *programDataObject.activeAdapterBoard;
                defaultAdapterBoardName = activeAdapterBoard.name.value_or("(undefined)");
                symbol = GetReferencedObject(*programDataObject.activeAdapterBoard);
            }
            if (symbol)
            {
                EV_CURTP->SetDefaultLoadboard(symbol);
                stgcore::CommUtils::TraceLog::info(__FUNCTION__) << " set default adapterboard: " << EV_CURTP->GetDefaultLoadboard()->GetName() << std::endl;
            }
            else if (EV_CURTP->GetDefaultLoadboard())
            {
                stgcore::CommUtils::TraceLog::info(__FUNCTION__) << " cant find adapterboard: " << defaultAdapterBoardName << " using " << EV_CURTP->GetDefaultLoadboard()->GetName() << std::endl;
                
                EV_WARNING2(0, "Can't find %s loadboard, so set active loadboard to "
                               "be %s",
                            defaultAdapterBoardName.c_str(),
                            EV_CURTP->GetDefaultLoadboard()->GetName());
            }
        }
    }

    void LoadActiveFlow(const ProgramData::TestProgram& programDataObject)
    {
        if (programDataObject.activeFlow)
        {
            BaseSymbol* symbol = GetReferencedObject(*programDataObject.activeFlow);
            if (symbol)
                EV_CURTP->SetDefaultNewFlow(symbol);
        }
    }

    void LoadActiveWaferDescriptor(const ProgramData::TestProgram& programDataObject)
    {
        if (programDataObject.activeWaferDescriptor)
        {
            BaseSymbol* symbol = GetReferencedObject(*programDataObject.activeWaferDescriptor);
            if (symbol)
                EV_CURTP->SetDefaultWaferMap(symbol);
        }
    }

    void LoadActiveLimitTable(const ProgramData::TestProgram& programDataObject, const bool forceDefaultTable)
    {
        if (programDataObject.activeLimitTable)
        {
            BaseSymbol* symbol = GetReferencedObject(*programDataObject.activeLimitTable);
            if (symbol)
                EV_CURTP->SetDefaultLimitTable(symbol);
        }
        else if (forceDefaultTable)
        { // set the first limit table as active if not specified
            int         maxObject = 1024;
            BaseSymbol* objects[maxObject];
            int         num = EV_GetObjectPtrList(objects, maxObject, EV_LIMIT_TABLE, NULL, TRUE);
            if (num > 0 && objects[0])
                EV_CURTP->SetDefaultLimitTable(objects[0]);
        }
    }

    void LoadActiveExternalInterface(const ProgramData::TestProgram& programDataObject)
    {
        if (programDataObject.activeExternalInterface)
        {
            BaseSymbol* symbol = GetReferencedObject(*programDataObject.activeExternalInterface);
            if (symbol)
                EV_CURTP->SetActiveExtIntf(symbol);
        }
    }

    void LoadCalibrationMethod(const ProgramData::TestProgram& programDataObject, const EVO_TestProgData* testProgram)
    {
        if (programDataObject.calibrationMethod)
        {
            Expr* ee = (Expr*)testProgram->GetCalMethodExpr();
            LoadExpression(ee, *programDataObject.calibrationMethod);
        }
    }

    void LoadTestId(const ProgramData::TestProgram& programDataObject)
    {
        if (programDataObject.testId)
        {
            ProgramData::TestProgram_TestId testId(*programDataObject.testId);
            ev_TestId&                      current_test_id = EV_CURTP->GetTestIdObj();

            if (testId.defaultGenerator)
                current_test_id.SetGeneratorString(testId.defaultGenerator->c_str());
            if (testId.defaultInt)
                current_test_id.SetNextMajorIdDefault(*testId.defaultInt);
            if (testId.concatString)
                current_test_id.SetConcatString(testId.concatString->c_str());
            if (testId.mode)
            {
                switch (*testId.mode)
                {
                case ProgramData::TestIdMode::Concatenate: current_test_id.SetMode(ev_TestId::Concat); break;
                case ProgramData::TestIdMode::Add: current_test_id.SetMode(ev_TestId::Add); break;
                }
            }
        }
    }

    //------------------------------------------------------------------------------
    void LoadDatalogObject(int index, const ProgramData::TestProgram_DatalogObject& datalogObject)
    {
        UTL_DatalogMethod* mid = nullptr;

        if (datalogObject.method)
        {

            if (datalogObject.format)
                (EV_CURTP->GetUTLDlogFormatNames())[index].strcpy(datalogObject.format->c_str(), BASE_SHMINFO);

            // TODO: Delete this automatic conversion. It will require updating over 400 unit test una files
            bool summary = (*datalogObject.method == "LTXC_Summary");
            if (*datalogObject.method == "LTXC_Datalog" || summary)
                mid = (UTL_DatalogMethod*)TR_FindSymbol("UnisonDatalog", EV_MID_DATALOG_METHOD);
            else
                mid = (UTL_DatalogMethod*)TR_FindSymbol(datalogObject.method->c_str(), EV_MID_DATALOG_METHOD);
            if (mid)
            {
                switch (*datalogObject.mode)
                {
                case ProgramData::TestProgram_DatalogMode::Immediate:
                    (EV_CURTP->GetUTLDlogImmediate())[index] = *mid; // copy mid into the dlog array
                    break;
                case ProgramData::TestProgram_DatalogMode::Buffered:
                    (EV_CURTP->GetUTLDlogBuffered())[index] = *mid; // copy mid into the dlog array
                    break;
                default:
                    break;
                } // switch
                //
                // iterate over the attributes defined by the mid. If we find an entry matching the name in our map, load it.
                int numAttributes = mid->GetNumAttributes();
                for (int ii = 0; ii < numAttributes; ii++)
                {
                    std::string attributeName = EV_NS(mid->GetAttributeName(ii));
                    // search our loaded attribute names and values for an entry with the same name
                    auto iter = find_if(datalogObject.attributes.begin(), datalogObject.attributes.end(), [attributeName](const ProgramData::Field<ProgramData::TestProgram_DatalogAttribute>& attributeField) {
                        return (attributeField && attributeField->name && *attributeField->name == attributeName);
                    });
                    if (iter != datalogObject.attributes.end()) // found one
                    {
                        const ProgramData::TestProgram_DatalogAttribute& attributeField(**iter);
                        if (attributeField.value)
                            EV_CURTP->SetUTLDlogAttribute(index, ii, *attributeField.value); // set the value
                    }

                    // part of translation from LTXC_Summary to UnisonDatalog
                    if (summary && attributeName == "ASCIISummaryOnly")
                        EV_CURTP->SetUTLDlogAttribute(index, ii, true);
                }
            }
            else
                ObjectProcessorError("Cant find dlog mid %s", datalogObject.method->c_str());
        }
        if (datalogObject.datalogFilter)
        {
            const ProgramData::Expression& datalogFilter(*datalogObject.datalogFilter);
            if (datalogFilter.inputString)
                EV_CURTP->SetDLogFilterExpr(index, datalogFilter.inputString->c_str());
        }

        if (datalogObject.samplingSize)
            EV_CURTP->SetDlgSamplingSize(*datalogObject.samplingSize, index);

        if (datalogObject.testIdFilter)
        {
            const ProgramData::Expression& testIdFilter(*datalogObject.testIdFilter);
            if (testIdFilter.inputString)
                EV_CURTP->SetTestIdFilter(index, testIdFilter.inputString->c_str());
        }

        if (datalogObject.fileFrequency)
        {
            const ProgramData::Expression& fileFrequency(*datalogObject.fileFrequency);
            if (fileFrequency.inputString)
                EV_CURTP->SetDlgFileFreq(index, fileFrequency.inputString->c_str());
        }

        if (datalogObject.destination)
            EV_CURTP->SetFileDestination(index, datalogObject.destination->c_str());

        if (datalogObject.type)
            EV_CURTP->SetDlogType(index, *datalogObject.type == ProgramData::TestProgram_DatalogType::InlineQA);
    }

    void LoadDatalog(const ProgramData::TestProgram& programDataObject)
    {
        size_t numDatalogObjects = programDataObject.datalogObjects.size();
        for (int i = 0; i < numDatalogObjects; ++i)
            if (programDataObject.datalogObjects[i])
                LoadDatalogObject(i, *programDataObject.datalogObjects[i]);

        EV_CURTP->SetCollectTestSummaryInfo(programDataObject.collectTestSummaryInfo.value_or(true));

        if (programDataObject.functionalFails)
            EV_CURTP->SetDlgFuncFails(*programDataObject.functionalFails);
        if (programDataObject.scanFails)
            EV_CURTP->SetDlgScanFails(*programDataObject.scanFails);
    }

    // This needs to get done before we load the application libraries, so
    // it's a separate call from the rest of the TestProg object load.
    void SetupSearchPaths(const ProgramData::TestProgram& programDataObject)
    {
        UTL_ApplLibSearchPath* path = EV_CURTP->getSearchPath();
        if (path)
        {
            if (programDataObject.siteConfigurationName)
                path->setSiteConfigName(programDataObject.siteConfigurationName->c_str());

            for (auto searchPath : programDataObject.searchPaths)
                if (searchPath)
                    path->addSearchPath(searchPath->c_str());
        }
    }
} // anonymous namespace
//------------------------------------------------------------------------------
static int find_evxio_client(ostream&      os,
                             EVXIO_CLIENT& the_evxio,
                             const char*   client_name)
{
    if ((client_name == NULL) || (client_name[0] == '\0'))
        return -1;

    STS sts;
    int total_clients = the_evxio.evxioGetNumClients(sts);
    if (!sts.ok())
    {
        os << "      Unable to get the total number of EVXIO's clients because "
           << EV_NS(sts.msg()) << endl;
        return -1;
    }

    for (int ii = 0; ii < total_clients; ii++)
    {
        sts.clear();
        EVXIO_CLIENT_MSG msg;
        the_evxio.evxioGetClient(ii, &msg, sts);
        if ((msg.name && msg.name[0] && (strstr(msg.name, client_name))))
            return ii;
    }

    return -1;
} // find_default_dataviewer */

//----------------------------------------------------------------------------------

static pid_t spawning_iostream(EV_IO_TYPE   the_io_type,
                               const char*  the_client,
                               const char*  the_toolname,
                               std::string& err)
{
    pid_t pid = 0;

    if ((the_io_type == EV_IO_TYPE_SOCKET) && ((the_toolname == 0) || (the_toolname[0] == 0)))
    {
        err = "No socket base application given for the evxio";
        return 0;
    }

    char  argument[4096] = ""; // full argument line
    char* argv[10]       = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    int   argc           = 0;

    if (the_io_type == EV_IO_TYPE_SOCKET)
    {
        argv[argc] = new char[strlen(the_toolname) + 1];
        strcpy(argv[argc], the_toolname);
        argc++;
    }
    else
    {
        const char* toolname = "dataviewer";
        argv[argc]           = new char[strlen(toolname) + 1];
        strcpy(argv[argc], toolname);
        argc++;
    }

    if (the_client && the_client[0])
    {
        const char* name = "-name";
        argv[argc]       = new char[strlen(name) + 1];
        strcpy(argv[argc], name);
        argc++;

        argv[argc] = new char[strlen(the_client) + 1];
        strcpy(argv[argc], the_client);
        argc++;
    }

    const char* tester_name = tr_sp->tester_name;

    if (tester_name && tester_name[0])
    {
        const char* sim_tester = "-tester";
        argv[argc]             = new char[strlen(sim_tester) + 1];
        strcpy(argv[argc], sim_tester);
        argc++;

        argv[argc] = new char[strlen(tester_name) + 1];
        strcpy(argv[argc], tester_name);
        argc++;
    }

    if (strncmp(argv[0], "dataviewer", 10) == 0)
    {
        int head_num = 1;

        char head_str[3];
        sprintf(head_str, "%d", head_num);

        const char* sim_head = "-head";
        argv[argc]           = new char[strlen(sim_head) + 1];
        strcpy(argv[argc], sim_head);
        argc++;

        argv[argc] = new char[strlen(head_str) + 1];
        strcpy(argv[argc], head_str);
        argc++;
    }

    argv[argc] = 0;

    if (the_io_type == EV_IO_TYPE_DATAVIEWER && (strstr(the_client, "DataViewerDefault") == the_client))
    {
        EVXAStatus status = EVXA::startTool(argv, &pid);

        if (status != EVXA::OK)
            err = EVXA::getStatusBuffer();
    }
    else
    {
        strcpy(argument, argv[0]);

        for (int i = 1; i < argc; i++)
        {
            strcat(argument, " ");
            strcat(argument, argv[i]);
        }

        ObjectProcess::FptrEalSpawnTool EAL_spawn_tool_ptr = ObjectProcess::get_EAL_spawn_tool_ptr();
        if (EAL_spawn_tool_ptr)
            pid = EAL_spawn_tool_ptr(EVX_dataviewer, 1, argument, NULL, NULL);
        else
            err = "ObjectProces::EAL_spawn_tool_ptr function pointer is not initialized.";
    }

    for (int ii = 0; ii < argc; ii++)
        delete[] argv[ii];

    return pid;
}

    void LoadIOStreamObject(int index, const ProgramData::TestProgram_IOStream& iostreamObject, EVXIO_CLIENT& evxio)
    {
        STS              sts;
        EVXIO_CLIENT_MSG msg;

        if (!iostreamObject.name) // find the default one
        {
            std::ostringstream dummy;
            int                pos = find_evxio_client(dummy, evxio, "DataViewerDefault");
            if (pos < 0)
                return; // no default one, don't load
            evxio.evxioGetClient(pos, &msg, sts);
        }
        else if (iostreamObject.name == "DataViewerDefault" && iostreamObject.type == ProgramData::IOStreamType::DataViewIO)
            return; // If type is of DataViewer and name is DataViewerDefault, just return
        else
            strcpy(msg.name, iostreamObject.name->c_str());

        msg.io_type          = ProgramData::convertToEVIOType(iostreamObject.type.value_or(ProgramData::IOStreamType::DataViewIO));
        msg.strm_list        = iostreamObject.streamMask.value_or(0) | EV_DLOG;

        const char* filename = nullptr;
        {
            SharedMemory::lock shmLock;
            if (iostreamObject.file && iostreamObject.path)
            {
                std::string iostreamFile(iostreamObject.file.value());
                std::string iostreamPath(iostreamObject.path.value());
                filename = ResolveObjectFile(iostreamFile.c_str(), iostreamPath.c_str(), TRUE, EV_CURTP->GetAioDefaultPath());
            }
        }
        if (filename)
            strcpy(msg.path, filename);

        static const char* displayName = XDisplayName(NULL);
        strcpy(msg.display, displayName);

        sts.clear();
        if (!iostreamObject.name) // set the stream of the default one
            evxio.evxioSetStrm(&msg, sts);
        else
        {
            ObjectProcess::FptrEalAddClient EAL_addClient_ptr = ObjectProcess::get_EAL_addClient_ptr();

            if (EAL_addClient_ptr)
            {
                evxio.evxioAddClient(&msg, sts);

                if (sts.ok())
                {
                    string err;
                    pid_t  pid = 0;

                    if ((msg.io_type == EV_IO_TYPE_DATAVIEWER && !EV_CURTP->GetNoGUI()) || (msg.io_type == EV_IO_TYPE_SOCKET))
                    {
                        pid = spawning_iostream(msg.io_type, msg.name, msg.path, err);

                        if (pid <= 0)
                        {
                            evxio.evxioDelClient(&msg, sts);

                            EV_WARNING3(FALSE, "Unable to load the EVXIO client, %s of type %s "
                                               "because %s",
                                        (!iostreamObject.name ? "DefaultViewer" : iostreamObject.name->c_str()),
                                        iostreamObject.type ? to_string(*iostreamObject.type).c_str() : "undefined",
                                        err.c_str());
                            return;
                        }
                    }

                    if (strstr(msg.name, "DataViewerDefault") != msg.name)
                        EAL_addClient_ptr(msg.name, msg.io_type);
                }
            }
            else
            {
                ProgramControl* pc = EV_CURTP->GetProgramControlPtr();
                if (pc)
                {
                    pc->clearStatus();
                    if (pc->addClient(msg.name, msg.io_type, msg.flush_type, msg.strm_list,
                                      msg.path, msg.display)
                        != EVXA::OK)
                        sts.error(STS_ERROR, pc->getStatusBuffer());
                }
            }
        }

        if (!sts.ok())
        {
            EV_WARNING3(FALSE, "Unable to load the EVXIO client, %s of type %s "
                               "because %s",
                        (!iostreamObject.name ? "DefaultViewer" : iostreamObject.name->c_str()),
                        iostreamObject.type ? to_string(*iostreamObject.type).c_str() : "undefined",
                        EV_NS(sts.msg()));
        }
    }

void LoadIOStreams(const ProgramData::TestProgram& programDataObject)
{


    std::vector<ProgramData::Field<ProgramData::TestProgram_IOStream>> iostreamClients;

    SharedMemory::reverse_lock reverseShmMutex;
    STS                        sts;
    SOCK_IPC*                  socket = MTP_Client::GetSocket(eNicif, sts);
    if (!sts.ok())
    {
        EV_WARNING1(FALSE, "Unable to open connection to nicif because %s",
                    EV_NS(sts.msg()));
        return;
    }

    sts.clear();
    EVXIO_CLIENT evxio(socket, (int)tr_sp->test_head + 1, sts);
    if (!sts.ok())
        return;
    sts.clear();

    int numIOStreams = programDataObject.iostreamClients.size();
    for (int ii = 0; ii < numIOStreams; ii++)
        if (programDataObject.iostreamClients[ii])
            LoadIOStreamObject(ii, *programDataObject.iostreamClients[ii], evxio);
}

void BaseSymbolLoadVisitor::visit(const ProgramData::TestProgram& programDataObject)
{
    if (object->GetType() != EV_TEST_PROG)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    EVO_TestProgData* testProgram = static_cast<EVO_TestProgData*>(object);

    if (testProgram == nullptr)
        return;

    // Partial load: This is special for TestProg.
    // Some stuff needs to be done at the start of the load.
    // this comes through a separate call with the partial flag set.
    if (partial)
    {
        SetupSearchPaths(programDataObject);
        return;
    }
    LoadAdapterBoard(programDataObject, true);
    LoadBaseSymbol(programDataObject, object);

    testProgram->SetLoaded();

    if (programDataObject.name)
        EV_CURTP->SetProgName(programDataObject.name->c_str());

    if (programDataObject.comment)
        EV_CURTP->SetTPComment(programDataObject.comment->c_str());

    if (programDataObject.header)
        EV_CURTP->SetTPHeader(programDataObject.header->c_str());

    if (programDataObject.datalog)
    {
        ProgramData::TestProgram_TPInfo datalog = *programDataObject.datalog;
        if (datalog.comment)
            EV_CURTP->SetDlgComment(datalog.comment->c_str());
        if (datalog.header)
            EV_CURTP->SetDlgHeader(datalog.header->c_str());
    }
    if (programDataObject.summary)
    {
        ProgramData::TestProgram_TPInfo summary = *programDataObject.summary;
        if (summary.comment)
            EV_CURTP->SetSumComment(summary.comment->c_str());
        if (summary.header)
            EV_CURTP->SetSumHeader(summary.header->c_str());
    }
    if (programDataObject.init)
    {
        ProgramData::TestProgram_TPInfo init = *programDataObject.init;
        if (init.comment)
            EV_CURTP->SetInitComment(init.comment->c_str());
        if (init.header)
            EV_CURTP->SetInitHeader(init.header->c_str());
    }

    if (programDataObject.device)
        EV_CURTP->SetDevice(programDataObject.device->c_str());

    if (programDataObject.paramCheck)
        EV_CURTP->SetParamCheck(*programDataObject.paramCheck);

    LoadDiagnosticMode(programDataObject);
    LoadActiveBinMap(programDataObject);
    LoadOperatorVariables(programDataObject);
    LoadAdapterBoard(programDataObject, ObjectProcess::isOverlayTestProg());
    LoadActiveFlow(programDataObject);
    LoadActiveWaferDescriptor(programDataObject);
    LoadActiveLimitTable(programDataObject, !ObjectProcess::isOverlayTestProg());
    LoadActiveExternalInterface(programDataObject);
    LoadCalibrationMethod(programDataObject, testProgram);
    LoadTestId(programDataObject);
    LoadDatalog(programDataObject);

    if (programDataObject.dlogAllTestDescInfo)
        EV_CURTP->SetDlogAllTestDescInfo(*programDataObject.dlogAllTestDescInfo);

    // LOAD_ON_DEMAND - ProgramData::TestProgram_ResolveAndLoad::ResolveOnDemand
    // LOAD_ON_EVA_LOAD - ProgramData::TestProgram_ResolveAndLoad::ResolveOnLoad
    if (programDataObject.resolveAndLoad && *programDataObject.resolveAndLoad == ProgramData::TestProgram_ResolveAndLoad::ResolveOnLoad)
        EV_CURTP->SetTpaLoadFlag(EV_TPA_LOAD_FLAG(LOAD_ON_EVA_LOAD));


    // // The calls made by this function ultimately expect to find the
    // // DataViewer - so don't do this if being run by a unit test
    if (!tr_sw_test_program)
        LoadIOStreams(programDataObject);

    if (programDataObject.mode)
    {
        const ProgramData::TestProgram_Mode& mode(*programDataObject.mode);
        EV_CURTP->ModifyModeControls(mode.defs.value_or(0), mode.force.value_or(0), mode.mask.value_or(0));
    }
    EV_CURTP->SetUpdateBreakout(programDataObject.summaryBySite.value_or(false));
    if (programDataObject.lotTypeSummary)
        EV_CURTP->SetLotTypeSummary(to_string(*programDataObject.lotTypeSummary).c_str());

    if (programDataObject.reportSummary)
        EV_CURTP->SetReportSummary(to_string(*programDataObject.reportSummary).c_str());

    if (!ObjectProcess::isOverlayTestProg() || programDataObject.fastBinning)
        testProgram->SetFastBinning(programDataObject.fastBinning.value_or(false));
    EV_CURTP->setShowAllExecTime(programDataObject.showAllExecTime.value_or(false));

    if (programDataObject.privacyDefault)
        EV_CURTP->SetPrivacyDefault(ProgramData::convert(*programDataObject.privacyDefault));
}


ProgramData::TestProgram_DatalogObject GetDatalog(int datalogIndex, EV_TestProg* testProgram)
{
    ProgramData::TestProgram_DatalogObject rval;
    int                                    imm_size = (EV_CURTP->GetUTLDlogImmediate()).LargestDefined() + 1;
    int                                    buf_size = (EV_CURTP->GetUTLDlogBuffered()).LargestDefined() + 1;

    UTL_DatalogMethod*                   imm_mid = (datalogIndex < imm_size) ? (EV_CURTP->GetUTLDlogImmediate())[datalogIndex].dref() : NULL;
    UTL_DatalogMethod*                   buf_mid = (datalogIndex < buf_size) ? (EV_CURTP->GetUTLDlogBuffered())[datalogIndex].dref() : NULL;
    ProgramData::TestProgram_DatalogMode mode    = imm_mid ? ProgramData::TestProgram_DatalogMode::Immediate : ProgramData::TestProgram_DatalogMode::Buffered;
    UTL_DatalogMethod*                   mid     = imm_mid ?: buf_mid;
    if (mid)
    {
        const char* name    = mid->GetName();
        const char* fmtname = (EV_CURTP->GetUTLDlogFormatNames())[datalogIndex].dref();
        if (name && fmtname)
        {
            rval.method = name;
            rval.format = fmtname;
            rval.mode   = mode;
            rval.type   = testProgram->IsDlogTypeInlineQA(datalogIndex) ? ProgramData::TestProgram_DatalogType::InlineQA : ProgramData::TestProgram_DatalogType::Production;

            const Expr* expr = testProgram->GetDLogFilterExpr(datalogIndex);
            if (expr)
                rval.datalogFilter = GetExpression(expr);
            rval.samplingSize = testProgram->GetDlgSamplingSize(datalogIndex);
            expr              = testProgram->GetTestIdFilter(datalogIndex);
            if (expr)
                rval.testIdFilter = GetExpression(expr);

            expr = testProgram->GetDlgFileFreq(datalogIndex);
            if (expr)
                rval.fileFrequency = GetExpression(expr);

            const char* destination = testProgram->GetFileDestination(datalogIndex);
            if (destination && destination[0])
                rval.destination = "'" + string(destination) + "'";

            int numAttributes = mid->GetNumAttributes();
            for (int ii = 0; ii < numAttributes; ii++)
            {
                ProgramData::TestProgram_DatalogAttribute datalogAttribute;
                datalogAttribute.name  = mid->GetAttributeName(ii);
                datalogAttribute.value = testProgram->GetUTLDlogAttribute(datalogIndex, ii);
                rval.attributes.push_back(datalogAttribute);
            }
        }
    }
    return rval;
}

ProgramData::TestProgram_IOStream GetIOStreamClient(EVXIO_CLIENT_MSG client_msg)
{
    ProgramData::TestProgram_IOStream rval;

    if (client_msg.io_type == EV_IO_TYPE_STREAM)
        return rval;
    if ((client_msg.io_type == EV_IO_TYPE_SOCKET) && ((client_msg.path == 0) || (client_msg.path[0] == 0)))
        return rval;

    // If this stream destination is a file and is autogenerated for a dlog,
    // don't save it
    if ((client_msg.io_type == EV_IO_TYPE_FILE) && (((unsigned int)client_msg.strm_list) & UDLOGS))
    {
        int len = strlen(client_msg.name);
        if (len >= 5 && !strcmp(client_msg.name + len - 5, "_open"))
            return rval;
    }

    if (client_msg.name && client_msg.name[0] && (strstr(client_msg.name, "DataViewerDefault") == 0))
        rval.name = client_msg.name;

    if ((EV_IO_TYPE_BEGIN < client_msg.io_type) && (client_msg.io_type < EV_IO_TYPE_END))
        rval.type = ProgramData::convert(client_msg.io_type);

    if ((client_msg.io_type == EV_IO_TYPE_SOCKET) && client_msg.path && client_msg.path[0])
    {
        const char* file = file_part(client_msg.path);
        if (file && file[0])
            rval.file = file;
        const char* path = dir_part(client_msg.path);
        if (path && path[0])
            rval.path = path;
    }
    rval.streamMask = (unsigned int)client_msg.strm_list;

    return rval;
}

std::vector<ProgramData::Field<ProgramData::TestProgram_IOStream>> GetIOStreams(const EV_TestProg* testProgram)
{
    std::vector<ProgramData::Field<ProgramData::TestProgram_IOStream>> rval;
    STS                                                                sts;
    SOCK_IPC*                                                          socket = MTP_Client::GetSocket(eNicif, sts);
    ostringstream                                                      errMsg;
    if (!sts.ok())
    {
        errMsg << "      Unable to setup the socket between "
               << ObjectProcess::JustProcessName() << " and "
               << "Nicif because " << EV_NS(sts.msg()) << endl;
        // throw std::runtime_error(errMsg.str().c_str());
    }

    sts.clear();
    EVXIO_CLIENT evxio(socket, (int)tr_sp->test_head + 1, sts);
    if (!sts.ok())
    {
        errMsg << "      Unable to create the EVXIO because "
               << EV_NS(sts.msg()) << endl;
        // throw std::runtime_error(errMsg.str().c_str());
    }

    sts.clear();
    int total_clients = evxio.evxioGetNumClients(sts);
    if (!sts.ok())
    {
        errMsg << "      Unable to get the total number of EVXIO's clients because "
               << EV_NS(sts.msg()) << endl;
        // throw std::runtime_error(errMsg.str().c_str());
    }

    int total_written = 0;
    rval.resize(total_clients);
    for (int ii = 0; ii < total_clients; ii++)
    {
        sts.clear();
        EVXIO_CLIENT_MSG msg;
        evxio.evxioGetClient(ii, &msg, sts);
        if (!sts.ok())
        {
            errMsg << "      Unable to get EVXIO's client[" << ii << "] because "
                   << EV_NS(sts.msg()) << endl;
            // throw std::runtime_error(errMsg.str().c_str());
        }
        else
        {
            ProgramData::TestProgram_IOStream iostreamClient = GetIOStreamClient(msg);
            if (iostreamClient.streamMask)
                rval[ii] = iostreamClient;
        }
    }

    return rval;
}

ProgramData::TestProgram_TestId GetTestId(const ev_TestId& testId)
{
    ProgramData::TestProgram_TestId rval;

    if (testId.GetFieldChangeStatus() & ev_TestId::DEF_INT)
        rval.defaultInt = testId.GetMajorIdDefault();
    if (testId.GetFieldChangeStatus() & ev_TestId::DEF_GENERATOR)
        rval.defaultGenerator = testId.GetGeneratorString();
    ev_TestId::IntegerMode mode = testId.GetMode();
    if ((testId.GetFieldChangeStatus() & ev_TestId::CONCAT_STRING) && (testId.GetMode() == ev_TestId::Concat))
    {
        rval.mode         = ProgramData::TestIdMode::Concatenate;
        rval.concatString = testId.GetConcatString();
    }
    return rval;
}

std::shared_ptr<ProgramData::TestProgram> GetTestProgram(const BaseSymbol* object)
{
    tr_check_shm_sem_c                        CheckShm(__FILE__, __LINE__);
    std::shared_ptr<ProgramData::TestProgram> rval = std::shared_ptr<ProgramData::TestProgram>(new ProgramData::TestProgram());

    // verify passed in object is expected type
    if (!object || object->GetType() != EV_TEST_PROG)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    EV_TestProg* testProgram = EV_CURTP;

    SaveBaseSymbol(object, *rval);
    rval->name             = testProgram->GetProgName();
    rval->comment          = testProgram->GetTPComment();
    rval->header           = testProgram->GetTPHeader();
    rval->datalog->comment = testProgram->GetDlgComment();
    rval->datalog->header  = testProgram->GetDlgHeader();
    rval->summary->comment = testProgram->GetSumComment();
    rval->summary->header  = testProgram->GetSumHeader();
    rval->init->comment    = testProgram->GetInitComment();
    rval->init->header     = testProgram->GetInitHeader();

    const char* device = testProgram->GetDevice();
    if (device && device[0])
        rval->device = device;

    if (testProgram->GetParamCheck() >= 0)
        rval->paramCheck = testProgram->GetParamCheck();

    if (testProgram->IsDiagProg() != EV_DEVICE_PROG && testProgram->IsDiagProg() != UDSHeadlinePresent)
        rval->diagnosticMode = ProgramData::convert(testProgram->IsDiagProg());

    if (testProgram->GetTpaLoadFlag() == LOAD_ON_EVA_LOAD)
        rval->resolveAndLoad = ProgramData::TestProgram_ResolveAndLoad::ResolveOnLoad;

    EVO_OptionArray* optionArray = testProgram->GetOptionArray();
    int              size        = optionArray->LargestDefined() + 1;
    for (int oo = 0; oo < size; oo++)
    {
        if ((*optionArray)[oo].dref())
        {
            ProgramData::ObjectReference reference = GetReferenceToBaseSymbol((*optionArray)[oo].dref());
            rval->operatorVariables.push_back(static_cast<ProgramData::OperatorVariable_Reference*>(&reference));
        }
    }

    BaseSymbol* loadboard = testProgram->GetDefaultLoadboard();
    if (loadboard)
    {
        if (EV_CURTP->IsUDSProgram()) // UDS program, save empty adapterboard
            rval->activeAdapterBoard->reference = shared_ptr<ProgramData::AdapterBoard>(new ProgramData::AdapterBoard());
        else
        {
            ProgramData::ObjectReference reference = GetReferenceToBaseSymbol(loadboard);
            rval->activeAdapterBoard               = static_cast<ProgramData::AdapterBoard_Reference*>(&reference);
        }
    }
    BaseSymbol* flow = testProgram->GetDefaultNewFlow();
    if (flow)
    {
        ProgramData::ObjectReference reference = GetReferenceToBaseSymbol(flow);
        rval->activeFlow                       = static_cast<ProgramData::Flow_Reference*>(&reference);
    }

    BaseSymbol* wafer_desc = testProgram->GetDefaultWaferMap();
    if (wafer_desc)
    {
        ProgramData::ObjectReference reference = GetReferenceToBaseSymbol(wafer_desc);
        rval->activeWaferDescriptor            = static_cast<ProgramData::WaferDescriptor_Reference*>(&reference);
    }

    BaseSymbol* binmap = testProgram->GetDefaultBinMap();
    if (binmap)
    {
        ProgramData::ObjectReference reference = GetReferenceToBaseSymbol(binmap);
        rval->activeBinMap                     = static_cast<ProgramData::BinMap_Reference*>(&reference);
    }

    unsigned32 md_defs, md_force, md_mask;
    if (testProgram->GetModeControlFlags(md_defs, md_force, md_mask))
    {
        rval->mode->defs  = md_defs;
        rval->mode->force = md_force;
        rval->mode->mask  = md_mask;
    }

    BaseSymbol* limit_table = testProgram->GetDefaultLimitTable();
    if (limit_table != NULL)
    {
        ProgramData::ObjectReference reference = GetReferenceToBaseSymbol(limit_table);
        rval->activeLimitTable                 = static_cast<ProgramData::LimitTable_Reference*>(&reference);
    }

    rval->datalogObjects.resize(EV_MAX_DLOG_FUNC);
    for (int ii = 0; ii < EV_MAX_DLOG_FUNC; ii++)
    {
        auto datalogObject = GetDatalog(ii, testProgram);
        if (datalogObject.method)
            rval->datalogObjects[ii] = datalogObject;
    }
    if (EV_CURTP->GetDlogAllTestDescInfo())
        rval->dlogAllTestDescInfo = true;
    rval->collectTestSummaryInfo = (testProgram->GetCollectTestSummaryInfo() == TRUE);
    rval->functionalFails        = testProgram->GetDlgFuncFails();
    rval->scanFails              = testProgram->GetDlgScanFails();

    BaseSymbol* ext_int = testProgram->GetActiveExtIntf();
    if (ext_int)
    {
        ProgramData::ObjectReference reference = GetReferenceToBaseSymbol(ext_int);
        rval->activeExternalInterface          = static_cast<ProgramData::ExternalInterface_Reference*>(&reference);
    }

    const ev_TestId& current_test_id = EV_CURTP->GetTestIdObj();
    if (current_test_id.GetFieldChangeStatus() != ev_TestId::DEFAULT_VALUE)
        rval->testId = GetTestId(current_test_id);

    // Save the TestProgData stuff
    EVO_TestProgData* tpdata = (EVO_TestProgData*)TR_FindSymbol(EVO_TestProgData::TestProgDataName,
                                                                EV_TEST_PROG);
    tr_assert(tpdata != NULL);
    const Expr* ee = tpdata->GetCalMethodExpr();
    if ((ee != NULL)
        && (!ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE)))
        rval->calibrationMethod = GetExpression(ee);

    rval->iostreamClients = GetIOStreams(testProgram);

    // Save the Summary Update Final States only if it is not the default value (TRUE)
    if (testProgram->GetUpdateBreakout() == TRUE)
        rval->summaryBySite = true;

    rval->lotTypeSummary = testProgram->GetLotTypeSummary();

    rval->reportSummary = testProgram->GetReportSummary();

    if (tpdata->GetFastBinning())
        rval->fastBinning = true;

    if (!testProgram->isShowAllExecTime())
        rval->showAllExecTime = false;

    UTL_ApplLibSearchPath* utl = testProgram->getSearchPath();
    if (utl)
    {
        if (utl->siteConfigNameString().hasString())
            rval->siteConfigurationName = utl->siteConfigName();

        if (utl->getNumSearchPaths())
        {
            for (unsigned ii = 0; ii < utl->getNumSearchPaths(); ++ii)
            {
                const char* path = utl->getSearchPath(ii);
                if (path && *path)
                    rval->searchPaths.push_back(path);
            }
        }
    }
    auto privacyDefault = ProgramData::convert(testProgram->GetPrivacyDefault());
    if (privacyDefault != ProgramData::BaseObject_Privacy::Public)
        rval->privacyDefault = ProgramData::convert(testProgram->GetPrivacyDefault());
    return rval;
}
#ifdef LEGACY_ASCII

static EVO_DLMid1d* my_immediate;
static EVO_DLMid1d* my_buffered;

//------------------------------------------------------------------------------
void set_DlogArray(void)
{

} // EVA_DatalogObject::set_DlogArray */

//------------------------------------------------------------------------------
void reset_DlogArray(void)
{
    my_immediate = NULL;
    my_buffered  = NULL;
} // EVA_DatalogObject::reset_DlogArray */

//------------------------------------------------------------------------------
boolean EVA_TestProg::load_Old_DlogObject(void)
{
    EVO_DLMid1d* dlog_array = EV_CURTP->GetBufferedArray();
    int          ii         = 0;
    for (ii = 0; ii <= DlogBufferedFormat.get_last(); ii++)
        if (DlogBufferedFormat[ii])
        {
            EVO_DLMid* mid = (EVO_DLMid*)TR_FindSymbol(DlogBufferedFormat[ii],
                                                       EV_MID_DLOG_FORMAT);
            if (mid)
                (*dlog_array)[ii] = *mid;
            else
                EV_AIO_ERR_1("Can't find dlog mid %s", DlogBufferedFormat[ii]);
        }

    dlog_array = EV_CURTP->GetImmediateArray();
    for (ii = 0; ii <= DlogImmediateFormat.get_last(); ii++)
        if (DlogImmediateFormat[ii])
        {
            EVO_DLMid* mid = (EVO_DLMid*)TR_FindSymbol(DlogImmediateFormat[ii],
                                                       EV_MID_DLOG_FORMAT);
            if (mid)
                (*dlog_array)[ii] = *mid;
            else
                EV_AIO_ERR_1("Can't find dlog mid %s", DlogImmediateFormat[ii]);
        }

    if (SamplingSize >= 0)
        EV_CURTP->SetDlgSamplingSize(SamplingSize);

    for (ii = 0; ii < EV_MAX_DLOG_FUNC; ii++)
        if (PerFilter[ii])
        {
            const char* str = PerFilter[ii]->GetString();
            if (str)
                EV_CURTP->SetDLogFilterExpr(ii, str);
        }
    return TRUE;
} // EVA_TestProg::load_Old_DlogObject */

//------------------------------------------------------------------------------
boolean EVA_TestProg::load_DatalogObject(void)
{
    set_DlogArray();
    for (int ii = 0; ii <= my_dlog_obj.get_last(); ii++)
        if (my_dlog_obj[ii])
            my_dlog_obj[ii]->Load(ii);
    reset_DlogArray();

    return TRUE;
} // EVA_TestProg::load_DatalogObject */

//==============================================================================
void EV_TestProg::SaveDatalogObject(FILE* the_file, int the_indent)
{
    int        imm_size = 0, buf_size = 0;
    EVResource KeyWord(EV_KEYWORD);
    {
        imm_size = (EV_CURTP->GetUTLDlogImmediate()).LargestDefined() + 1;
        buf_size = (EV_CURTP->GetUTLDlogBuffered()).LargestDefined() + 1;
    }
    boolean extended_dlog = GetExtendedDlog();
    if (extended_dlog)
        fprintf(the_file, "%s%s = %s;\n", EV_NS(Indent(the_indent)),
                EV_NS(MAKE_KEYWORD(EVA_EXTENDED_DLOG)),
                MAKE_BOOL_STR(extended_dlog));
    //   int size = DLogFilters.LargestDefined() + 1;

    for (int ii = 0; ii < EV_MAX_DLOG_FUNC; ii++)
        SaveDatalogObjectHelper(ii, the_file, the_indent + 1, imm_size, buf_size);
} // EV_TestProg::SaveDatalogObject */

//------------------------------------------------------------------------------
void EV_TestProg::SaveDatalogObjectHelper(int the_index, FILE* the_file,
                                          int the_indent, int the_imm_total,
                                          int the_buf_total)
{
    UTL_DatalogMethod* the_mid = NULL;
    EVResource         KeyWord(EV_KEYWORD);
    // Lookup the method

    {
        UTL_DatalogMethod* imm_mid = (the_index < the_imm_total) ? (EV_CURTP->GetUTLDlogImmediate())[the_index].dref() : NULL;
        UTL_DatalogMethod* buf_mid = (the_index < the_buf_total) ? (EV_CURTP->GetUTLDlogBuffered())[the_index].dref() : NULL;
        int                mode    = -1;
        if (imm_mid != NULL)
        {
            mode    = EVA_IMMEDIATE;
            the_mid = imm_mid;
        }
        else if (buf_mid != NULL)
        {
            mode    = EVA_BUFFERED;
            the_mid = buf_mid;
        }
        else
            return;
        const char* name    = the_mid->GetName();
        const char* fmtname = (EV_CURTP->GetUTLDlogFormatNames())[the_index].dref();
        if ((name == NULL) || (fmtname == NULL))
            return;


        fprintf(the_file, "%s%s[%d] {\n", EV_NS(Indent(the_indent - 1)),
                EV_NS(MAKE_KEYWORD(EVA_DATALOG_OBJECT)), the_index);
        fprintf(the_file, "%s%s = %s;\n", EV_NS(Indent(the_indent)),
                EV_NS(MAKE_KEYWORD(EVA_METHOD)), name);
        fprintf(the_file, "%s%s = %s;\n", EV_NS(Indent(the_indent)),
                EV_NS(MAKE_KEYWORD(EVA_FORMAT)), fmtname);
        fprintf(the_file, "%s%s = %s;\n", EV_NS(Indent(the_indent)),
                EV_NS(MAKE_KEYWORD(EVA_MODE)), EV_NS(MAKE_KEYWORD(mode)));
    }

    int type = (IsDlogTypeInlineQA(the_index) ? UNA_ILQA : UNA_PRODUCTION);
    fprintf(the_file, "%s%s = %s;\n", EV_NS(Indent(the_indent)),
            EV_NS(MAKE_KEYWORD(EVA_TYPE)), EV_NS(MAKE_KEYWORD(type)));

    const Expr* expr = GetDLogFilterExpr(the_index);
    if (expr)
    {
        fprintf(the_file, "%s%s = ", EV_NS(Indent(the_indent)),
                EV_NS(MAKE_KEYWORD(EVA_DATALOG_FILTER)));
        expr->Save(the_file, the_indent);
    }

    int sampling_size = GetDlgSamplingSize(the_index);
    fprintf(the_file, "%s%s = %d;\n", EV_NS(Indent(the_indent)),
            EV_NS(MAKE_KEYWORD(EVA_SAMPLING_SIZE)), sampling_size);

    expr = GetTestIdFilter(the_index);
    if (expr)
    {
        fprintf(the_file, "%s%s = ", EV_NS(Indent(the_indent)),
                EV_NS(MAKE_KEYWORD(EVA_TESTID_FILTER)));
        expr->Save(the_file, the_indent);
    }

    expr = GetDlgFileFreq(the_index);
    if (expr)
    {
        fprintf(the_file, "%s%s = ", EV_NS(Indent(the_indent)),
                EV_NS(MAKE_KEYWORD(EVA_FILE_FREQUENCY)));
        expr->Save(the_file, the_indent);
    }

    const char* destination = GetFileDestination(the_index);
    if (destination && destination[0])
        fprintf(the_file, "%s%s = \"'%s'\";\n", EV_NS(Indent(the_indent)),
                EV_NS(MAKE_KEYWORD(EVA_DESTINATION)), destination);

    if (the_mid) // Unison only
    {
        int numAttributes = the_mid->GetNumAttributes();
        for (int ii = 0; ii < numAttributes; ii++)
        {
            const char* attributeName  = the_mid->GetAttributeName(ii);
            bool        attributeValue = EV_CURTP->GetUTLDlogAttribute(the_index, ii);
            fprintf(the_file, "%s%s %s = %s;\n", EV_NS(Indent(the_indent)),
                    EV_NS(MAKE_KEYWORD(EVA_ATTRIBUTE)), EV_NS(attributeName), MAKE_BOOL_STR(attributeValue));
        }
    }
    fprintf(the_file, "%s}\n", EV_NS(Indent(the_indent - 1)));
} // EV_TestProg::SaveDatalogObjectHelper */

boolean EVA_TestId::
    Load()
{

    CodedString buf;
    TR_DEBUG0(EV_OBJLOAD, BIT_0, FALSE, "ENTER EVA_TestId::Load()");
    ev_TestId& current_test_id = EV_CURTP->GetTestIdObj();
    current_test_id.SetGeneratorString(buf.GetDecodeString(GetMajorIdDefaultGenerator()));
    current_test_id.SetNextMajorIdDefault(GetMajorIdDefaultInt());
    current_test_id.SetConcatString(buf.GetDecodeString(GetConcatString()));
    current_test_id.SetMode(current_test_id.NameToIntegerMode(GetMode()));
    TR_DEBUG0(EV_OBJLOAD, BIT_0, FALSE, "EXIT EVA_TestId::Load()");
    return TRUE;
}

//------------------------------------------------------------------------------
boolean EVA_TestProg::LoadAdapterBoard(boolean the_partial)
{
    BaseSymbol* obj = TR_FindSymbol(EVO_TestProgData::TestProgDataName,
                                    EV_TEST_PROG);
    if (obj == NULL)
        return FALSE;
    if (!ActiveLoadboard.IsValid())
    {
        if (EV_CURTP->GetDefaultLoadboard())
        {
            if ((TR_GetNumOfNames(EV_LOADBOARD) > 1) && (the_partial == FALSE))
            {
                EV_WARNING1(0, "No AdapterBoard defined for TestProg, so setting active loadboard to be %s",
                            EV_CURTP->GetDefaultLoadboard()->GetName());
            }
            return TRUE;
        }
        else
        {
            EV_WARNING0(0, "Can't find active loadboard, no active loadboard has been set for TestProg");
            return FALSE;
        }
    }

    EVResource evr(EV_ASCII_TYPE_NAMES);
    ActiveLoadboard.SetOperationFlag(); /*mark the object to be loaded */
    BaseSymbol* symbol = ActiveLoadboard.GetObjAndLoad();
    /* I did not put forward reference here based on the old code?! */
    if (symbol)
    {
        if (symbol->GetType() != EV_LOADBOARD)
            EV_AIO_ERR_2("Can't make %s the active %s", symbol->Id(),
                         evr.GetResourceLabel(EV_LOADBOARD));
        else
            EV_CURTP->SetDefaultLoadboard(symbol);
    }
    else if (EV_CURTP->GetDefaultLoadboard())
    {
        EV_WARNING2(0, "Can't find %s loadboard, so set active loadboard to "
                       "be %s",
                    ActiveLoadboard.GetObjName(),
                    EV_CURTP->GetDefaultLoadboard()->GetName());
    }

    return TRUE;
}

// This needs to get done before we load the application libraries, so
// it's a separate call from the rest of the TestProg object load.
void EVA_TestProg::SetupSearchPaths()
{
    UTL_ApplLibSearchPath* path = EV_CURTP->getSearchPath();
    if (path)
    {
        if (!SiteConfigName.empty())
            path->setSiteConfigName(SiteConfigName.c_str());

        for (auto searchPath : SearchPaths)
            path->addSearchPath(searchPath.c_str());
    }
}


// This method only overlays a limited number of objects (only Datalogs and associated settings
//  and the external interfaces and the active one) on an already existing test program
void EVA_TestProg::
    overlayTestProg()
{
    load_DatalogObject();
    if (my_DlogAllDeviceInfo)
        EV_CURTP->SetDlogAllDeviceInfo(my_DlogAllDeviceInfo);
    if (my_DlogAllTestDescInfo)
        EV_CURTP->SetDlogAllTestDescInfo(my_DlogAllTestDescInfo);
    if (my_DlogAllSegmentInfo)
        EV_CURTP->SetDlogAllSegmentInfo(my_DlogAllSegmentInfo);

    EV_CURTP->SetCollectTestSummaryInfo(my_CollectTestSummaryInfo);
    EV_CURTP->SetUniformDlogUnitsScaling(my_UniformDlogUnitsScaling);

    if (FunctionalFails >= 0)
        EV_CURTP->SetDlgFuncFails(FunctionalFails);
    if (ScanFails >= 0)
        EV_CURTP->SetDlgScanFails(ScanFails);

    // The calls made by this function ultimately expect to find the
    // DataViewer - so don't do this if being run by an ART test.
    if (!tr_sw_test_program)
        load_IOStream(); // loading into EVXIO

    if (ActiveExtInt.IsValid())
    {
        ActiveExtInt.SetOperationFlag(); /*mark the object to be loaded */
        BaseSymbol* symbol = ActiveExtInt.GetObjAndLoad();
        /* I did not put forward reference here based on the old code?! */
        if (symbol != NULL)
        {
            if (symbol->GetType() != EV_EXTINTF)
            {
                EVResource evr(EV_ASCII_TYPE_NAMES);
                EV_AIO_ERR_2("Can't make %s the active %s", symbol->Id(), evr.GetResourceLabel(EV_EXTINTF));
            }
            else
                EV_CURTP->SetActiveExtIntf(symbol);
        }
    }
}

//------------------------------------------------------------------------------
boolean EVA_TestProg::
    Load()
{
    throw std::runtime_error(__PRETTY_FUNCTION__);

    if (ObjectProcess::isOverlayTestProg())
    {
        overlayTestProg();
        return TRUE;
    }

    tr_assert(EV_CURTP != NULL);

    EVO_TestProgData* testProgData = (EVO_TestProgData*)TR_FindSymbol(EVO_TestProgData::TestProgDataName, EV_TEST_PROG);
    if (testProgData == NULL)
        return FALSE;
    if (!testProgData->IsLoaded())
        testProgData->SetLoaded();

    if (GetShmAddr() != NULL)
        return TRUE;

    EVResource  evr(EV_ASCII_TYPE_NAMES);
    const char* name = GetName();
    if (name != NULL)
        EV_CURTP->SetProgName(name);
    CodedString buf;
    if (GetComment() != NULL)
        EV_CURTP->SetTPComment(buf.GetDecodeString(GetComment()));

    if (Header != NULL)
        EV_CURTP->SetTPHeader(buf.GetDecodeString(Header));
    if (DLogComment != NULL)
        EV_CURTP->SetDlgComment(buf.GetDecodeString(DLogComment));
    if (DLogHeader != NULL)
        EV_CURTP->SetDlgHeader(buf.GetDecodeString(DLogHeader));
    if (SumComment != NULL)
        EV_CURTP->SetSumComment(buf.GetDecodeString(SumComment));
    if (SumHeader != NULL)
        EV_CURTP->SetSumHeader(buf.GetDecodeString(SumHeader));
    if (InitComment != NULL)
        EV_CURTP->SetInitComment(buf.GetDecodeString(InitComment));
    if (InitHeader != NULL)
        EV_CURTP->SetInitHeader(buf.GetDecodeString(InitHeader));

    if (Device != NULL)
        EV_CURTP->SetDevice(buf.GetDecodeString(Device));
    EV_CURTP->SetParamCheck(ParamCheck);

    for (int zz = 0; zz < EV_MAX_PROG_TYPE; zz++)
    {
        if (DiagModeAsciiStr == ev_EV_DIAG_PROG_MODE_toName(EV_DIAG_PROG_MODE(zz)))
        {
            DiagMode = zz;
            break;
        }
    }
    if (EV_CURTP->IsDiagProg() == UDSHeadlinePresent && DiagMode != UDSBoardUser && DiagMode != UDSEngDev)
        EV_AIO_ERR_1("Invalid Diag program mode '%s' when Unison-UDS is present "
                     "in the file header",
                     ev_EV_DIAG_PROG_MODE_toName(EV_DIAG_PROG_MODE(DiagMode)));

    if (DiagMode != EV_DEVICE_PROG)
        EV_CURTP->SetDiagProg(EV_DIAG_PROG_MODE(DiagMode));

    if (ActiveBinMap.IsValid())
    {
        ActiveBinMap.SetOperationFlag(); /*mark the object to be loaded */
        BaseSymbol* symbol = ActiveBinMap.GetObjAndLoad();
        if (symbol != NULL)
        {
            if (symbol->GetType() != EV_BIN_MAP)
                EV_AIO_ERR_2("Can't make %s the active %s", symbol->Id(), evr.GetResourceLabel(EV_BIN_MAP));
            else
                EV_CURTP->SetDefaultBinMap(symbol);
        }
    }
    else if (Bin.get_last() >= 0)
    {
        char buff[256];
        if (name != NULL)
            sprintf(buff, "%s_BM", EV_NS(name));
        else
            strcpy(buff, "DefalutBM");
        EVO_BinMap* BMap = new (BASE_SHMINFO) EVO_BinMap(buff);
        tr_assert(BMap != NULL);
        EV_CURTP->SetDefaultBinMap(BMap);
        for (int ii = 0; ii <= Bin.get_last(); ii++)
        {
            if (Bin[ii] != NULL)
            {
                int softbin = Bin[ii]->GetIndex();
                FlowNodeBinMap::RegisterBin(Bin[ii]->Load(), softbin);
            }
        }
    }
    boolean rec_rv = FlowNodeBinMap::Reconcile();
    EV_ASSERT0(rec_rv,
               "Bad flownode reconciliation in eva convert");

    EVO_OptionArray* array = EV_CURTP->GetOptionArray();
    int              len   = array->LargestDefined() + 1;
    for (int oo = 0; oo <= Option.get_last(); oo++)
    {
        if (Option[oo] && Option[oo]->IsValid())
        {
            if (Option[oo]->IsValid())
            {
                Option[oo]->SetOperationFlag(); /*mark the object to be loaded */
                BaseSymbol* sym = Option[oo]->GetObjAndLoad();
                if (sym == NULL)
                    sym = Option[oo]->GetForwardRef();
                // put the array in the order specified in the TestProg block
                for (int i = 0; i < len; i++)
                {
                    EVO_Option* opt = (*array)[i].dref();
                    if (opt == sym)
                    {
                        // found it, now swap it
                        EVO_Option* tmp = (*array)[oo].dref();
                        (*array)[oo]    = (EVO_Option*)sym;
                        (*array)[i]     = tmp;
                        break;
                    }
                }
            }
        }
    }

    boolean success = LoadAdapterBoard();

    if (ActiveFlow.IsValid())
    {
        ActiveFlow.SetOperationFlag(); /*mark the object to be loaded */
        BaseSymbol* symbol = ActiveFlow.GetObjAndLoad();
        /* I did not put forward reference here based on the old code?! */
        if (symbol != NULL)
        {
            if (symbol->GetType() != EV_NEW_FLOW)
                EV_AIO_ERR_2("Can't make %s the active %s", symbol->Id(), evr.GetResourceLabel(EV_NEW_FLOW));
            else
                EV_CURTP->SetDefaultNewFlow(symbol);
        }
    }
    if (ActiveWaferDesc.IsValid())
    {
        ActiveWaferDesc.SetOperationFlag(); /*mark the object to be loaded */
        BaseSymbol* symbol = ActiveWaferDesc.GetObjAndLoad();
        /* I did not put forward reference here based on the old code?! */
        if (symbol != NULL)
        {
            if (symbol->GetType() != EV_WAFER_DESCRIPTOR)
                EV_AIO_ERR_2("Can't make %s the active %s", symbol->Id(), evr.GetResourceLabel(EV_WAFER_DESCRIPTOR));
            else
                EV_CURTP->SetDefaultWaferMap(symbol);
        }
    }

    if (ActiveLimitTable.IsValid())
    {
        ActiveLimitTable.SetOperationFlag();
        BaseSymbol* sym = ActiveLimitTable.GetObjAndLoad();
        if (sym)
            if (sym->GetType() != EV_LIMIT_TABLE)
                EV_AIO_ERR_2("Can't make %s the active %s", sym->Id(),
                             evr.GetResourceLabel(EV_LIMIT_TABLE));
            else
                EV_CURTP->SetDefaultLimitTable(sym);
    }
    else
    { // set the first limit table as active if not specified
        int         maxObject = 1024;
        BaseSymbol* objects[maxObject];
        int         num = EV_GetObjectPtrList(objects, maxObject, EV_LIMIT_TABLE, NULL, TRUE);
        if (num > 0 && objects[0])
            EV_CURTP->SetDefaultLimitTable(objects[0]);
    }

    if (ActiveTrig.IsValid())
    {
        ActiveTrig.SetOperationFlag(); /*mark the object to be loaded */
        BaseSymbol* symbol = ActiveTrig.GetObjAndLoad();
        /* I did not put forward reference here based on the old code?! */
        if (symbol != NULL)
        {
            if (symbol->GetType() != EV_TRIGGER)
                EV_AIO_ERR_2("Can't make %s the active %s", symbol->Id(), evr.GetResourceLabel(EV_TRIGGER));
            else
                EV_CURTP->SetActiveTrigger(symbol);
        }
    }

    if (ActiveExtInt.IsValid())
    {
        ActiveExtInt.SetOperationFlag(); /*mark the object to be loaded */
        BaseSymbol* symbol = ActiveExtInt.GetObjAndLoad();
        /* I did not put forward reference here based on the old code?! */
        if (symbol != NULL)
        {
            if (symbol->GetType() != EV_EXTINTF)
                EV_AIO_ERR_2("Can't make %s the active %s", symbol->Id(), evr.GetResourceLabel(EV_EXTINTF));
            else
                EV_CURTP->SetActiveExtIntf(symbol);
        }
    }

    if (CalMethod != NULL)
    {
        Expr* ee = (Expr*)testProgData->GetCalMethodExpr();
        ee->Change(CalMethod->GetString());
    }
    /* If there has been a new testid definition, overwrite the default values. Note that TestProg and TestId are
       already in shared memory.*/
    if (TestId != NULL)
        TestId->Load();

    EV_CURTP->SetTpaLoadFlag(EV_TPA_LOAD_FLAG(LoadFlag));

    load_DatalogObject();
    if (my_DlogAllDeviceInfo)
        EV_CURTP->SetDlogAllDeviceInfo(my_DlogAllDeviceInfo);
    if (my_DlogAllTestDescInfo)
        EV_CURTP->SetDlogAllTestDescInfo(my_DlogAllTestDescInfo);
    if (my_DlogAllSegmentInfo)
        EV_CURTP->SetDlogAllSegmentInfo(my_DlogAllSegmentInfo);

    EV_CURTP->SetCollectTestSummaryInfo(my_CollectTestSummaryInfo);
    EV_CURTP->SetUniformDlogUnitsScaling(my_UniformDlogUnitsScaling);

    if (FunctionalFails >= 0)
        EV_CURTP->SetDlgFuncFails(FunctionalFails);
    if (ScanFails >= 0)
        EV_CURTP->SetDlgScanFails(ScanFails);

    // The calls made by this function ultimately expect to find the
    // DataViewer - so don't do this if being run by an ART test.
    load_IOStream(); // loading into EVXIO
    EV_CURTP->ModifyModeControls(ModeDefs, ModeForce, ModeMask);

    EV_CURTP->SetUpdateBreakout(SummaryBySite);
    EV_CURTP->SetLotTypeSummary(LotTypeSummary.c_str());
    EV_CURTP->SetReportSummary(ReportSummary.c_str());
    testProgData->SetFastBinning(FastBinning);
    EV_CURTP->setShowAllExecTime(ShowAllExecTime);

    if (PlotDefaults)
        PlotDefaults->Load();

    return success;
    return true;
}


/*-------------------------------------------
		Save()
  -------------------------------------------*/
void ev_TestId::
    Save(FILE* file, int)
{

    tr_check_shm_sem_c CheckSem(__FILE__, __LINE__);

    TR_DEBUG0(EV_OBJLOAD, BIT_0, FALSE, "ENTER ev_TestId::Save()");
    EVResource  KeyWord(EV_KEYWORD);
    CodedString buf;
    if (FieldChangeStatus != DEFAULT_VALUE)
    {
        fprintf(file, "    %s {\n", EV_NS(MAKE_KEYWORD(EVA_TEST_ID)));
        if (FieldChangeStatus & DEF_INT)
            fprintf(file, "      %s = %d;\n", EV_NS(MAKE_KEYWORD(EVA_MAJ_ID_DEF)), MajorIdDefaultInt);
        if (FieldChangeStatus & DEF_GENERATOR)
            fprintf(file, "      %s = \"%s\";\n", EV_NS(MAKE_KEYWORD(EVA_MAJ_DEF_GEN)),
                    EV_NS(buf.GetEncodeString(MajorIdDefaultGenerator)));
        IntegerMode mode = GetMode();
        if ((FieldChangeStatus & CONCAT_STRING) && (mode == Concat))
        {
            fprintf(file, "      %s = %s;\n", EV_NS(MAKE_KEYWORD(EVA_TEST_ID_MODE)), EV_NS(Name(mode)));
            fprintf(file, "      %s = \"%s\";\n", EV_NS(MAKE_KEYWORD(EVA_CONCAT_STRING)),
                    EV_NS(buf.GetEncodeString(ConcatString)));
        }
        fprintf(file, "    }\n");
    }
    TR_DEBUG0(EV_OBJLOAD, BIT_0, FALSE, "EXIT ev_TestId::Save()");
}

void EV_TestProg::
    Save(FILE* file, int indent)
{

    tr_check_shm_sem_c CheckSem(__FILE__, __LINE__);

    TR_DEBUG0(EV_OBJLOAD, BIT_0, FALSE, "ENTER EV_TestProg::Save()");
    EVResource KeyWord(EV_KEYWORD);
    TR_DEBUG0(EV_OBJLOAD, BIT_1, FALSE, "\tSaving symbols");
    const char* name_str = GetProgName();
    fprintf(file, "%s%s %s {\n", EV_NS(Indent(indent)), EV_NS(ev_GetAsciiTypeStr(EV_TEST_PROG)), EV_NS((name_str != NULL ? name_str : "")));
    indent++;
    CodedString buf;
    const char* comment = GetTPComment();
    if (comment != NULL)
        fprintf(file, "%s%s = \"%s\";\n",
                EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_COMMENT)), EV_NS(buf.GetEncodeString(comment)));
    const char* header = GetTPHeader();
    if (header != NULL)
        fprintf(file, "%s%s = \"%s\";\n",
                EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_TPHEADER)), EV_NS(buf.GetEncodeString(header)));
    comment = GetDlgComment();
    header  = GetDlgHeader();
    if (header != NULL || comment != NULL)
    {
        fprintf(file, "%s%s {\n", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_TPDATALOG)));
        if (header != NULL)
            fprintf(file, "%s%s = \"%s\";\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_TPHEADER)),
                    EV_NS(buf.GetEncodeString(header)));
        if (comment != NULL)
            fprintf(file, "%s%s = \"%s\";\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_COMMENT)),
                    EV_NS(buf.GetEncodeString(comment)));
        fprintf(file, "%s}\n", EV_NS(Indent(indent)));
    }
    comment = GetSumComment();
    header  = GetSumHeader();
    if (header != NULL || comment != NULL)
    {
        fprintf(file, "%s%s {\n", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_TPSUMMARY)));
        if (header != NULL)
            fprintf(file, "%s%s = \"%s\";\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_TPHEADER)),
                    EV_NS(buf.GetEncodeString(header)));
        if (comment != NULL)
            fprintf(file, "%s%s = \"%s\";\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_COMMENT)),
                    EV_NS(buf.GetEncodeString(comment)));
        fprintf(file, "%s}\n", EV_NS(Indent(indent)));
    }
    comment = GetInitComment();
    header  = GetInitHeader();
    if (header != NULL || comment != NULL)
    {
        fprintf(file, "%s%s {\n", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_TPINITIALIZATION)));
        if (header != NULL)
            fprintf(file, "%s%s = \"%s\";\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_TPHEADER)),
                    EV_NS(buf.GetEncodeString(header)));
        if (comment != NULL)
            fprintf(file, "%s%s = \"%s\";\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_COMMENT)),
                    EV_NS(buf.GetEncodeString(comment)));
        fprintf(file, "%s}\n", EV_NS(Indent(indent)));
    }

    if ((GetDevice() != NULL) && (*(GetDevice()) != '\0'))
        fprintf(file, "%s%s = \"%s\";\n",
                EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_DEVICE)),
                EV_NS(buf.GetEncodeString(GetDevice())));
    if (GetParamCheck() >= 0)
        fprintf(file, "%s%s = %d;\n",
                EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_PARAM_CHECK)), GetParamCheck());
    if (DiagProg != EV_DEVICE_PROG && DiagProg != UDSHeadlinePresent)
        fprintf(file, "%s%s = %s;\n", EV_NS(Indent(indent)),
                EV_NS(MAKE_KEYWORD(EVA_MODE)), EV_NS(ev_EV_DIAG_PROG_MODE_toName(DiagProg)));
    if (GetTpaLoadFlag() == LOAD_ON_EVA_LOAD)
        fprintf(file, "%s%s %s;\n", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_TPA_LOAD)), EV_NS(MAKE_KEYWORD(EVA_ON_LOAD)));

    int size = TestOptions.LargestDefined() + 1;
    for (int oo = 0; oo < size; oo++)
    {
        EVO_Option* option = TestOptions[oo].dref();
        if (option != NULL)
        {
            if (option->GetName() != NULL)
                fprintf(file, "%s%s[%d] = %s;\n", EV_NS(Indent(indent + 1)), EV_NS(ev_GetAsciiTypeStr(EV_TEST_OPTIONS)), oo, EV_NS(option->GetName()));
            else
            {
                fprintf(file, "%s%s[%d] = \n", EV_NS(Indent(indent + 1)), EV_NS(ev_GetAsciiTypeStr(EV_TEST_OPTIONS)), oo);
                TestOptions[oo]->Save(file, indent);
            }
        }
    }

    BaseSymbol* loadboard = DefaultLoadboard.dref();

    if (loadboard != NULL)
    {
        if (EV_CURTP->IsUDSProgram()) // UDS program, save empty adapterboard
            fprintf(file, "%s%s = %s { }\n", EV_NS(Indent(indent + 1)), EV_NS(ev_GetAsciiTypeStr(EV_LOADBOARD)), EV_NS(ev_GetAsciiTypeStr(EV_LOADBOARD)));
        else if (loadboard->GetName() != NULL)
            fprintf(file, "%s%s = %s;\n", EV_NS(Indent(indent + 1)), EV_NS(ev_GetAsciiTypeStr(EV_LOADBOARD)), EV_NS(loadboard->GetName()));
        else
        {
            fprintf(file, "%s%s = ", EV_NS(Indent(indent + 1)), EV_NS(ev_GetAsciiTypeStr(EV_LOADBOARD)));
            loadboard->Save(file, indent + 1);
        }
        // SPR LTXun17344 [dls] bintool site config saved into EVA file.
        //         int sites = (( Loadboard* )loadboard )->GetMaxSite();
        //         if( SelectedSites.NumberOfSites() < sites ) // Saved only if there is unselected.
        //         {
        //            fprintf( file, "%s%s = ( ", EV_NS( Indent( indent + 1 )),
        //                     EV_NS( MAKE_KEYWORD( EVA_SELECTED_SITES )));
        //            int comma = 0;
        //            for( int ii = 1; ii <= sites; ii++ )
        //               if( SelectedSites.IsSiteSet( ii ))
        //               {
        //                  if( comma ) fprintf( file, ", " );
        //                  fprintf( file, "%d", ii );
        //                  comma = 1;
        //               }
        //            fprintf( file, " );\n" );
        //         }
        // end SPR LTXun17344 [dls]
    }
    BaseSymbol* flow = DefaultNewFlow.dref();
    if (flow != NULL)
    {
        if (flow->GetName() != NULL)
            fprintf(file, "%s%s = %s;\n", EV_NS(Indent(indent + 1)), EV_NS(ev_GetAsciiTypeStr(EV_NEW_FLOW)), EV_NS(flow->GetName()));
        else
        {
            fprintf(file, "%s%s = ", EV_NS(Indent(indent + 1)), EV_NS(ev_GetAsciiTypeStr(EV_NEW_FLOW)));
            flow->Save(file, indent + 1);
        }
    }

    BaseSymbol* wafer_desc = DefaultWaferMap.dref();
    if (wafer_desc != NULL)
    {
        if (wafer_desc->GetName() != NULL)
            fprintf(file, "%s%s = %s;\n", EV_NS(Indent(indent + 1)), EV_NS(ev_GetAsciiTypeStr(EV_WAFER_DESCRIPTOR)), EV_NS(wafer_desc->GetName()));
        else
        {
            fprintf(file, "%s%s = ", EV_NS(Indent(indent + 1)), EV_NS(ev_GetAsciiTypeStr(EV_WAFER_DESCRIPTOR)));
            wafer_desc->Save(file, indent + 1);
        }
    }

    BaseSymbol* binmap = DefaultBinMap.dref();
    if (binmap != NULL)
    {
        if (binmap->GetName() != NULL)
            fprintf(file, "%s%s = %s;\n", EV_NS(Indent(indent + 1)), EV_NS(ev_GetAsciiTypeStr(EV_BIN_MAP)), EV_NS(binmap->GetName()));
        else
        {
            fprintf(file, "%s%s = ", EV_NS(Indent(indent + 1)), EV_NS(ev_GetAsciiTypeStr(EV_BIN_MAP)));
            binmap->Save(file, indent + 1);
        }
    }
    BaseSymbol* trig = ActiveTrigger.dref();
    if (trig != NULL)
    {
        if (trig->GetName() != NULL)
            fprintf(file, "%s%s = %s;\n", EV_NS(Indent(indent + 1)), EV_NS(ev_GetAsciiTypeStr(EV_TRIGGER)), EV_NS(trig->GetName()));
        else
        {
            fprintf(file, "%s%s = ", EV_NS(Indent(indent + 1)), EV_NS(ev_GetAsciiTypeStr(EV_TRIGGER)));
            trig->Save(file, indent + 1);
        }
    }

    unsigned32 md_defs, md_force, md_mask;
    if (GetModeControlFlags(md_defs, md_force, md_mask))
        fprintf(file, "%s%s = 0x%08x, 0x%08x, 0x%08x;\n", EV_NS(Indent(indent + 1)),
                EV_NS(MAKE_KEYWORD(EVA_MODE)), md_defs, md_force, md_mask);

    BaseSymbol* limit_table = DefaultLimitTable.dref();
    if (limit_table != NULL)
        if (limit_table->GetName() != NULL)
            fprintf(file, "%s%s = %s;\n", EV_NS(Indent(indent + 1)),
                    EV_NS(ev_GetAsciiTypeStr(EV_LIMIT_TABLE)),
                    EV_NS(limit_table->GetName()));
        else
        {
            fprintf(file, "%s%s = ", EV_NS(Indent(indent + 1)),
                    EV_NS(ev_GetAsciiTypeStr(EV_LIMIT_TABLE)));
            limit_table->Save(file, indent + 1);
        }

    SaveDatalogObject(file, indent + 1); // in aio_datalog_object.cxx


    fprintf(file, "%s%s = %s;\n", EV_NS(Indent(indent + 1)),
            EV_NS(MAKE_KEYWORD(EVA_COLLECT_TEST_SUMMARY_INFO)),
            MAKE_BOOL_STR(GetCollectTestSummaryInfo()));

    fprintf(file, "%s%s = %d;\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_FUNCTIONAL_FAILS)), GetDlgFuncFails());
    if (GetDlgScanFails() > 1) // if default do not write it out so to keep program compatible with older releases. This can be changed at major release
        fprintf(file, "%s%s = %d;\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_SCAN_FAILS)), GetDlgScanFails());

    // LTXun0215 -- take the output stream section out because R10.0 doesn't use
    // this section anymore, it uses EVXIO stuff for the IOStream.


    BaseSymbol* ext_int = GetActiveExtIntf();

    if (ext_int != NULL)
    {
        if (ext_int->GetName() != NULL && strcmp(ext_int->GetName(), ""))
            fprintf(file, "%s%s = %s;\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_ACT_EXT_INT)), EV_NS(ext_int->GetName()));
    }

    /* Save the TestId info. */
    TestId.Save(file, indent + 1);

    UTL_PlotDefaults* plotDefaults = PlotDefaults.dref();
    if (plotDefaults)
        plotDefaults->Save(file, indent + 1);

    // Save the TestProgData stuff
    EVO_TestProgData* tpdata = (EVO_TestProgData*)TR_FindSymbol(EVO_TestProgData::TestProgDataName,
                                                                EV_TEST_PROG);
    tr_assert(tpdata != NULL);
    const Expr* ee = tpdata->GetCalMethodExpr();
    if ((ee != NULL)
        && (!ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE)))
    {
        fprintf(file, "%s%s = ", EV_NS(Indent(indent + 1)),
                EV_NS(MAKE_KEYWORD(EVA_CAL_METHOD)));
        ee->Save(file, indent + 1);
    }

    const char* anIndent = EV_NS(Indent(indent + 1));
    extern int  save_iostreams(FILE*, const char*);
    save_iostreams(file, Indent(indent + 1));

    // Save the Summary Update Final States only if it is not the default value (TRUE)
    if (GetUpdateBreakout() == TRUE)
        fprintf(file, "%s%s = %s;\n", anIndent,
                EV_NS(MAKE_KEYWORD(EVA_SUMMARY_BY_SITE)), MAKE_BOOL_STR(true));

    fprintf(file, "%s%s = \"%s\";\n", anIndent,
            EV_NS(MAKE_KEYWORD(EVA_LOT_TYPE_SUMMARY)),
            GetLotTypeSummary());

    fprintf(file, "%s%s = \"%s\";\n", anIndent,
            EV_NS(MAKE_KEYWORD(EVA_REPORT_SUMMARY)),
            GetReportSummary());

    if (tpdata->GetFastBinning())
        fprintf(file, "%s%s = %s;\n", EV_NS(Indent(indent)),
                EV_NS(MAKE_KEYWORD(EVA_FAST_BINNING)), MAKE_BOOL_STR(true));

    if (!isShowAllExecTime())
        fprintf(file, "%s%s = %s;\n", anIndent,
                MAKE_KEYWORD(EVA_SHOW_ALL_EXEC_TIME), MAKE_BOOL_STR(false));

    if (GetPrivacyDefault() != BaseSymbol::Privacy::Public)
        fprintf(file, "%s%s = %s;\n", anIndent,
                MAKE_KEYWORD(UNA_PRIVACY_DEFAULT), BaseSymbol::to_string(GetPrivacyDefault()).c_str());

    UTL_ApplLibSearchPath* utl = my_utlPaths.dref();
    if (utl)
    {
        if (utl->siteConfigNameString().hasString())
            fprintf(file, "%s%s = %s;\n", anIndent,
                    MAKE_KEYWORD(EVA_UTL_SITE_CONFIG),
                    utl->siteConfigName());

        if (utl->getNumSearchPaths())
        {
            fprintf(file, "%s%s {\n", anIndent, MAKE_KEYWORD(EVA_UTL_SEARCH_PATH));
            for (unsigned ii = 0; ii < utl->getNumSearchPaths(); ++ii)
            {
                const char* path = utl->getSearchPath(ii);
                if (path && *path)
                    fprintf(file, "%s  \"%s\";\n", anIndent, path);
            }
            fprintf(file, "%s}\n", anIndent);
        }
    }

    indent--;
    fprintf(file, "%s}\n", EV_NS(Indent(indent)));
    TR_DEBUG0(EV_OBJLOAD, BIT_0, FALSE, "EXIT  EV_TestProg::Save()");
}


void EVO_TestProgData::Save__vtl(FILE* fp, int indent)
{
    EV_CURTP->Save(fp, indent);
}

void UNA_PlotDefaults::
    Load()
{
    UTL_PlotDefaults* ptr = EV_CURTP->GetPlotDefaults();
    if (ptr)
    {
        ptr->SetBackgroundColor(BackgroundColor);
        ptr->SetVerticalGrid(VerticalGrid);
        ptr->SetHorizontalGrid(HorizontalGrid);
        ptr->SetLegendSetting(LegendSetting);
        ptr->SetAxisDefaults_Mode(AxisDefaults_Mode);
        ptr->SetAxisDefaults_TotalTicks(AxisDefaults_TotalTicks);
        ptr->SetAxisDefaults_MajorTicks(AxisDefaults_MajorTicks);
        ptr->SetAxisDefaults_Width(AxisDefaults_Width);
        ptr->SetAxisDefaults_Precision(AxisDefaults_Precision);
        ptr->SetDataDefaults_Width(DataDefaults_Width);
        ptr->SetDataDefaults_Precision(DataDefaults_Precision);
    }
}

void UTL_PlotDefaults::Save(FILE* file, int indent)
{

    tr_check_shm_sem_c CheckSem(__FILE__, __LINE__);
    /*
        __PlotDefaults {
            __BackgroundColor = <#>;
            __VerticalGrid = <True or False>;
            __HorizontalGrid = <True or False>;
            __LegendSetting = <string>;
            __AxisDefaults {
                __Mode = <string>;
                __TotalTicks = <#>;
                __MajorTicks = <#>;
                __Width = <#>;
                __Precision = <#>;
            }
            __DataDefaults {
                __Width = <#>;
                __Precision = <#>;
            }
        }
    */

    TR_DEBUG0(EV_OBJLOAD, BIT_0, FALSE, "ENTER UTL_PlotDefaults::Save()");
    EVResource KeyWord(EV_KEYWORD);


    std::stringstream strm;

    // EV_NS(Indent (indent)), EV_NS(MAKE_KEYWORD (EVA_NAME))

    strm
        // __PlotDefaults {
        << EV_NS(Indent(indent)) << EV_NS(MAKE_KEYWORD(UNA_PLOTDEFAULTS)) << " {" << std::endl
        // __BackgroundColor = <#>;
        << EV_NS(Indent(indent + 1)) << EV_NS(MAKE_KEYWORD(UNA_BACKGROUNDCOLOR)) << " = " << BackgroundColor << ";" << std::endl
        // __VerticalGrid = <True or False>;
        << EV_NS(Indent(indent + 1)) << EV_NS(MAKE_KEYWORD(UNA_VERTICALGRID)) << " = " << (VerticalGrid ? "__True" : "__False") << ";" << std::endl
        // __HorizontalGrid = <True or False>;
        << EV_NS(Indent(indent + 1)) << EV_NS(MAKE_KEYWORD(UNA_HORIZONTALGRID)) << " = " << (HorizontalGrid ? "__True" : "__False") << ";" << std::endl
        // __LegendSetting = <string>;
        << EV_NS(Indent(indent + 1)) << EV_NS(MAKE_KEYWORD(UNA_LEGENDSETTING)) << " = \"" << EV_NS((char*)LegendSetting) << "\";" << std::endl
        // __AxisDefaults {
        << EV_NS(Indent(indent + 1)) << EV_NS(MAKE_KEYWORD(UNA_AXISDEFAULTS)) << " {" << std::endl
        // __Mode = <string>;
        << EV_NS(Indent(indent + 2)) << EV_NS(MAKE_KEYWORD(EVA_MODE)) << " = \"" << EV_NS((char*)AxisDefaults_Mode) << "\";" << std::endl
        // __TotalTicks = <#>;
        << EV_NS(Indent(indent + 2)) << EV_NS(MAKE_KEYWORD(UNA_TOTALTICKS)) << " = " << AxisDefaults_TotalTicks << ";" << std::endl
        // __MajorTicks = <#>;
        << EV_NS(Indent(indent + 2)) << EV_NS(MAKE_KEYWORD(UNA_MAJORTICKS)) << " = " << AxisDefaults_MajorTicks << ";" << std::endl
        // __Width = <#>;
        << EV_NS(Indent(indent + 2)) << EV_NS(MAKE_KEYWORD(EVA_WIDTH)) << " = " << AxisDefaults_Width << ";" << std::endl
        // __Precision = <#>;
        << EV_NS(Indent(indent + 2)) << EV_NS(MAKE_KEYWORD(UNA_PRECISION)) << " = " << AxisDefaults_Precision << ";" << std::endl
        // }
        << EV_NS(Indent(indent + 1)) << "}" << std::endl
        // __DataDefaults {
        << EV_NS(Indent(indent + 1)) << EV_NS(MAKE_KEYWORD(UNA_DATADEFAULTS)) << " {" << std::endl
        // __Width = <#>;
        << EV_NS(Indent(indent + 2)) << EV_NS(MAKE_KEYWORD(EVA_WIDTH)) << " = " << DataDefaults_Width << ";" << std::endl
        // __Precision = <#>;
        << EV_NS(Indent(indent + 2)) << EV_NS(MAKE_KEYWORD(UNA_PRECISION)) << " = " << DataDefaults_Precision << ";" << std::endl
        // }
        << EV_NS(Indent(indent + 1)) << "}" << std::endl
        // }
        << EV_NS(Indent(indent)) << "}" << std::endl;

    std::string str = strm.str();

    fwrite(str.c_str(), 1, str.size(), file);


    TR_DEBUG0(EV_OBJLOAD, BIT_0, FALSE, "EXIT  UTL_PlotDefaults::Save()");
}
#endif
