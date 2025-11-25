// #include "CodedString.hxx"

#include <stdio.h>
// #include "aio.hxx"
// #include "include/object_load.hxx"
// #include "aio.tab.h"
#include "UTL_SerMap.h"
#include <sstream>
#include <algorithm>    // std::find
#include <set>
#include "BaseSymbolLoadVisitor.h"
#include "ObjectProcessorUtils.h"
#include "ProgramDataObjectFactory.h"
#include "program_data/AdapterBoard.h"
#include "include/Device.hxx"
#include "include/EVResource.hxx"
#include "include/TestProg.hxx"
#include <boost/algorithm/string.hpp>

using namespace std;
using namespace stgcore;
using namespace stgcore::ObjectProcessor;

// Serial maps for post processing
vector<pair<ProgramData::AdapterBoard_SerialMap, Loadboard*>> serMapsToLoad;

// Register the GetAdapterBoard function (which takes a AdapterBoard BaseSymbol object as input and
// outputs a ProgramData::AdapterBoard object) with the central dispatcher.
std::shared_ptr<ProgramData::AdapterBoard> GetAdapterBoard(const BaseSymbol* object);
void                                       PostLoadAdapterBoard();

namespace {
    RegisterFactoryFunction  registerAdapterBoard(EV_LOADBOARD, GetAdapterBoard);
    RegisterPostLoadFunction registerAdapterBoardPostLoad(EV_LOADBOARD, PostLoadAdapterBoard);
}

ProgramData::PinConnection_Resource convert(res_per_site input)
{
    switch (input)
    {
    case RESOURCE_PER_SITE: return ProgramData::PinConnection_Resource::PerSite;
    case RESOURCE_RELAYED: return ProgramData::PinConnection_Resource::Relayed;
    case RESOURCE_SHARED: return ProgramData::PinConnection_Resource::Shared;
    }
    return ProgramData::PinConnection_Resource::PerSite; // should never happen
}

res_per_site convert(ProgramData::PinConnection_Resource input)
{
    switch (input)
    {
    case ProgramData::PinConnection_Resource::PerSite: return RESOURCE_PER_SITE;
    case ProgramData::PinConnection_Resource::Relayed: return RESOURCE_RELAYED;
    case ProgramData::PinConnection_Resource::Shared: return RESOURCE_SHARED;
    }
    return RESOURCE_PER_SITE; // should never happen
}

ProgramData::AdapterBoard_SerialMapType convert(UTL_SerMap::SerMapType input)
{
    switch (input)
    {
    case UTL_SerMap::SITES_ONLY: return ProgramData::AdapterBoard_SerialMapType::SitesOnly;
    case UTL_SerMap::PINS_AND_SITES: return ProgramData::AdapterBoard_SerialMapType::PinsAndSites;
    case UTL_SerMap::REFERENCE: return ProgramData::AdapterBoard_SerialMapType::Reference;
    };
    throw runtime_error("Serial Map undefined type");
}

UTL_SerMap::SerMapType convert(ProgramData::AdapterBoard_SerialMapType input)
{
    switch (input)
    {
    case ProgramData::AdapterBoard_SerialMapType::SitesOnly: return UTL_SerMap::SITES_ONLY;
    case ProgramData::AdapterBoard_SerialMapType::PinsAndSites: return UTL_SerMap::PINS_AND_SITES;
    case ProgramData::AdapterBoard_SerialMapType::Reference: return UTL_SerMap::REFERENCE;
    };
    throw runtime_error("Serial Map unknown type");
}

void LoadPinConnection(const ProgramData::AdapterBoard_PinConnection& pinConnection, Connection* con)
{
    if (!con)
        return;

    if (pinConnection.name)
        con->PutName(pinConnection.name->c_str());

    if (pinConnection.resource)
        con->SetResource(convert(*pinConnection.resource));

    for (auto siteField : pinConnection.sites)
    {
        if (!siteField || !siteField->site)
            continue;

        const ProgramData::AdapterBoard_SiteInfo& siteInfo(*siteField);
        int                                       site(*siteInfo.site);

        TsCh* tsch = con->GetTsCh(site);
        if (!tsch)
        {
            con->InsertTsCh(site);
            tsch = con->GetTsCh(site);
        }
        if (siteInfo.slotChannel)
            tsch->PutTC(siteInfo.slotChannel->c_str());
    }

    if (pinConnection.instrument)
        con->SetInstrumentNames(pinConnection.instrument->c_str(), false);
}

void LoadPin(const ProgramData::AdapterBoard_Pin& pin, Loadboard* loadboard)
{
    if (!pin.name)
        return;

    const char* name    = pin.name->c_str();
    PackagePin* lp      = NULL;
    EVO_Pin*    evo_pin = (EVO_Pin*)TR_FindSymbol(name, EV_PIN);
    if (evo_pin != NULL)
    {
        if (!loadboard->PinIsInLoadboard(evo_pin))
        {
            lp = loadboard->AllocPin();
            lp->PutPin(name);
        }
        else // This indicates that the pin is some sort of associated pin.
        {
            char buf_inner[256] = "";
            sprintf(buf_inner, "Duplicate pin name, %s.  Only one got created"
                               " for AdapterBoard, %s.",
                    name,
                    loadboard->GetName());
            tr_error_handler(CONTINUE, EV_OBJLOAD, TR, "ERROR_1_STR", 0,
                             __FILE__, __LINE__, buf_inner);
            lp = loadboard->GetPin(evo_pin);
        }
    }
    else
    {
        lp = loadboard->AllocPin();
        if (name != NULL)
            lp->PutPin(name);
    }

    lp->PutXYpos(pin.x.value_or(INT_MIN), pin.y.value_or(INT_MIN));
    if (pin.shape)
        lp->PutShapeNumber(*pin.shape);

    if (pin.type)
    {
        BaseSymbol* sym = GetReferencedObject(*pin.type);
        if (sym)
            lp->PutPinType(sym);
    }
    if (pin.ppid)
        lp->PutPPID(pin.ppid->c_str());

    if (pin.comment)
        lp->PutComment(pin.comment->c_str());

    int connectionIndex = 0;
    for (auto connectionField : pin.connections)
        if (connectionField)
            LoadPinConnection(*connectionField, lp->GetConnection(connectionIndex));
}

void LoadCalibrationRTD(const ProgramData::AdapterBoard_CalibrationRTD& calibrationRTD, Loadboard* loadboard)
{
    if (!calibrationRTD.slotChannel)
        return;
    const string& slotChannel(*calibrationRTD.slotChannel);

    std::set<int>    channelsAlreadySeen;
    std::set<string> namesAlreadySeen;

    int tc = EV_NULL_RESOURCE;

    // Convert the name to actual tester channel number
    ev_TesterResource resource = evX_GetResource(slotChannel.c_str());
    if (resource != EV_NULL_RESOURCE && resource != UTL_UNAVAILABLE_RESOURCE_INSTANCE)
        tc = evX_ActualTesterResource(resource);

    if (tc >= 0 && calibrationRTD.rtd)
    {
        if (namesAlreadySeen.count(slotChannel) || channelsAlreadySeen.count(tc))
        {
            ObjectProcessorError("Tester channel %s already has SlotChannelCal", slotChannel.c_str());
            return;
        }
        int row = loadboard->AllocTCCalRow();
        loadboard->SetTCCalRowChan(row, tc, slotChannel.c_str());
        Expr* ee = loadboard->AllocTCCalRowExpr(row);
        if (ee)
            LoadExpression(ee, *calibrationRTD.rtd);

        namesAlreadySeen.insert(slotChannel);
        if (tc != EV_NULL_RESOURCE)
            channelsAlreadySeen.insert(tc);
    }
}

void BaseSymbolLoadVisitor::visit(const ProgramData::AdapterBoard& programDataObject)
{
    if (object->GetType() != EV_LOADBOARD)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    Loadboard* loadboard = static_cast<Loadboard*>(object);

    if (loadboard == nullptr)
        return;

    loadboard->SetLoaded();

    // Transfer base object properties to base symbol
    LoadBaseSymbol(programDataObject, loadboard);

    for (auto pinField : programDataObject.pins)
    {
        const ProgramData::AdapterBoard_Pin& pin(*pinField);
        LoadPin(*pinField, loadboard);
    }

    if (programDataObject.maxSiteNumber)
        loadboard->SetMaxSite(*programDataObject.maxSiteNumber);

    int max_site = programDataObject.maxSiteNumber.value_or(1);
    if (max_site > 1)
    {
        /* do multi site settings */
        ev_SiteInfo loaded_site_info(EV_CURTP->GetOverallLoadedSites());
        for (int jj = 1; jj <= max_site; jj++)
        {
            if (jj == 1)
                loaded_site_info.SetSite(jj);
            else
                loaded_site_info.AddSite(jj);
        }
        EV_CURTP->GetOverallLoadedSites().SetSite(loaded_site_info);
    }

    loadboard->SetSyncToConfig(programDataObject.syncToConfig.value_or(false));

    for (auto backgroundField : programDataObject.backgrounds)
    {
        const ProgramData::Background& background(*backgroundField);
        if (!backgroundField)
            continue;

        int which = loadboard->AllocBack();
        if (background.string)
            loadboard->ChangeBackStr(which, background.string->c_str());
        int valueIndex = 0;
        for (auto valueField : background.values)
            if (valueField)
                loadboard->ChangeBackInt(which, valueIndex++, *valueField);
        loadboard->ChangeBackInt(0, which, which); /* update table of contents */
    }

    for (auto calibrationField : programDataObject.calibrationRTD)
    {
        if (calibrationField)
            LoadCalibrationRTD(*calibrationField, loadboard);
    }

    for (auto serMapField : programDataObject.serialMap)
    {
        if (serMapField)
            serMapsToLoad.push_back(make_pair(*serMapField, loadboard));
    }

    for (auto instance : programDataObject.instanceMap)
    {
        if (instance)
        {
            int nextInstance = loadboard->GetInstanceCount();
            for (auto siteRange : instance->siteRanges)
            {
                if (siteRange)
                    loadboard->AddSiteRange(nextInstance, siteRange.value());
            }
        }
    }
}

ProgramData::AdapterBoard_PinConnection GetPinConnection(const Connection* pinConnection, int maxSite)
{
    ProgramData::AdapterBoard_PinConnection rval;

    if (pinConnection)
    {
        const char* connectionName = pinConnection->GetName();
        if (connectionName && connectionName[0])
            rval.name = connectionName;
        
        auto resource = convert(static_cast<res_per_site>(pinConnection->GetResource()));
        // don't stuff default into ProgramData structure for file save
        if (resource != ProgramData::PinConnection_Resource::PerSite)
            rval.resource = resource;            
        std::string instrumentNames = pinConnection->GetInstrumentNames();
        if (!instrumentNames.empty())
            rval.instrument = instrumentNames;

        string instrument = pinConnection->GetInstrumentNames();
        if (!instrument.empty())
            rval.instrument = instrument;

        for (int site_index = 1; site_index <= maxSite; site_index++)
        {
            ProgramData::AdapterBoard_SiteInfo siteInfo;
            siteInfo.site        = site_index;
            siteInfo.slotChannel = pinConnection->GetAsciiTCStr(site_index);
            if (siteInfo.slotChannel)
                rval.sites.push_back(siteInfo);
        }
    }
    return rval;
}


ProgramData::AdapterBoard_Pin GetPin(int pinIndex, const Loadboard* loadboard)
{
    ProgramData::AdapterBoard_Pin rval;
    if (loadboard)
    {
        int               maxSite = loadboard->GetMaxSite();
        const PackagePin* lp      = loadboard->GetPin(pinIndex);
        if (lp != NULL)
        {
            EVO_Pin* pp = lp->GetPinPtr();
            if ((pp == 0) || !(pp->Is_Reserved()))
            {
                rval.name    = lp->GetPinName();
                rval.comment = lp->GetComment();
                rval.ppid    = lp->GetPPID();
                rval.x       = lp->GetXpos();
                rval.y       = lp->GetYpos();
                rval.shape   = lp->GetShapeNumber();

                const BaseSymbol* type = lp->GetPinTypePtr();
                if (type && type->GetType() == EV_PIN_TYPE)
                {
                    ProgramData::ObjectReference reference = GetReferenceToBaseSymbol(type);
                    rval.type                              = static_cast<ProgramData::PinType_Reference*>(&reference);
                }
                int num_connections = lp->GetNumConnections();
                for (int jj = 0; jj < num_connections; jj++)
                    rval.connections.push_back(GetPinConnection(lp->GetConnection(jj), maxSite));
            }
        }
    }
    return rval;
}

ProgramData::Background GetBackground(int backgroundIndex, const Loadboard* loadboard)
{
    ProgramData::Background rval;
    if (loadboard)
    {
        rval.string = loadboard->GetBackStr(backgroundIndex);

        int numBackgroundInts = loadboard->GetNumBackInt(backgroundIndex);
        for (int backgroundIntIndex = 0; backgroundIntIndex < numBackgroundInts; backgroundIntIndex++)
        {
            int backgroundInt = loadboard->GetBackInt(backgroundIndex, backgroundIntIndex);
            rval.values.push_back(backgroundInt);
        }
    }
    return rval;
}

ProgramData::AdapterBoard_CalibrationRTD GetCalibrationRTD(int index, const Loadboard* loadboard)
{
    ProgramData::AdapterBoard_CalibrationRTD rval;
    if (loadboard)
    {
        const Expr* ee = loadboard->GetTCCalRow(index);
        if (ee)
            rval.rtd = GetExpression(ee);
        const char* slotChannel = loadboard->GetTCCalRowChanName(index);
        if (slotChannel)
            rval.slotChannel = slotChannel;
    }
    return rval;
}

ProgramData::AdapterBoard_MapRowSite GetMapRowSite(int mapRowIndex, const UTL_MapRowSite* mapRowSite)
{
    ProgramData::AdapterBoard_MapRowSite rval;
    if (mapRowSite)
    {
        rval.site = mapRowIndex + 1;

        int numInts = mapRowSite->NumOfInts();
        for (int index = 0; index < numInts; ++index)
            rval.values.push_back(mapRowSite->GetValueAt(index));
    }
    return rval;
}

ProgramData::AdapterBoard_PinGroupMap GetPinGroupMap(const UTL_PinGroupMap* pinGroupMap)
{
    ProgramData::AdapterBoard_PinGroupMap rval;

    if (pinGroupMap)
    {
        Expr* ee = pinGroupMap->GetPinGroupExpr();
        if (ee)
            rval.pinGroup = GetExpression(ee);

        int numPinsMapRows = pinGroupMap->NumPinMapRows();
        for (int j = 0; j < numPinsMapRows; j++)
        {
            ProgramData::AdapterBoard_PinMapRow pinMapRow;
            const UTL_PinMapRow*                PMR = const_cast<UTL_PinGroupMap*>(pinGroupMap)->GetPinMapRow(j);
            if (PMR)
            {
                pinMapRow.name           = PMR->GetPinName();
                const UTL_MapRow* mapRow = PMR->GetMapRow();
                if (mapRow)
                {
                    int numSites = mapRow->NumMapRowSites();
                    for (int mapRowIndex = 0; mapRowIndex < numSites; ++mapRowIndex)
                        pinMapRow.sites.push_back(GetMapRowSite(mapRowIndex, mapRow->GetMapRowSite(mapRowIndex)));
                }
            }
            rval.pinMapRows.push_back(pinMapRow);
        }
    }
    return rval;
}


ProgramData::AdapterBoard_SerialMap GetSerialMap(const UTL_SerMap* serialMap)
{
    ProgramData::AdapterBoard_SerialMap rval;
    if (!serialMap)
        return rval;

    rval.name = serialMap->GetName();
    try
    {
        rval.type = convert(serialMap->GetType());
    }
    catch (exception&)
    {
    }

    const Expr* refExpr = serialMap->GetReferenceExpr();
    if ((serialMap->GetType() == UTL_SerMap::REFERENCE) && refExpr)
    {
        rval.reference = GetExpression(refExpr);
    }
    else
    {
        for (int i = 0; i < serialMap->NumOfUserExpressions(); i++)
        {
            const UTL_UserExpression*                uexpr = serialMap->GetUserExpression(i);
            ProgramData::AdapterBoard_UserExpression userExpression;
            if (uexpr)
            {
                userExpression.name = uexpr->GetName();
                if (uexpr->GetExpression())
                    userExpression.expression = GetExpression(uexpr->GetExpression());
            }
            rval.userExpressions.push_back(userExpression);
        }

        const UTL_MapRow* mapRow = serialMap->GetMapRow();
        if ((serialMap->GetType() == UTL_SerMap::SITES_ONLY) && mapRow)
        {
            int numSites = mapRow->NumMapRowSites();
            for (int mapRowIndex = 0; mapRowIndex < numSites; ++mapRowIndex)
                rval.mapRowSites.push_back(GetMapRowSite(mapRowIndex, mapRow->GetMapRowSite(mapRowIndex)));
        }
        else
        {
            int numPGM = serialMap->NumOfPinGroupMaps();
            for (int i = 0; i < numPGM; i++)
            {
                const UTL_PinGroupMap* pgm = serialMap->GetPinGroupMap(i);
                rval.pinGroupMap.push_back(GetPinGroupMap(pgm));
            }
        }
    }
    return rval;
}

std::shared_ptr<ProgramData::AdapterBoard> GetAdapterBoard(const BaseSymbol* object)
{
    tr_check_shm_sem_c                         CheckShm(__FILE__, __LINE__);
    std::shared_ptr<ProgramData::AdapterBoard> rval = std::shared_ptr<ProgramData::AdapterBoard>(new ProgramData::AdapterBoard());

    // verify passed in object is expected type
    if (!object || object->GetType() != EV_LOADBOARD)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    SaveBaseSymbol(object, *rval); // transfer base object fields from BaseSymbol to ProgramData object

    const Loadboard* loadboard = static_cast<const Loadboard*>(object);

    int numPins = loadboard->NumOfPins();
    for (int pinIndex = 0; pinIndex < numPins; pinIndex++)
    {
        if (loadboard->GetPin(pinIndex))
            rval->pins.push_back(GetPin(pinIndex, loadboard));
    }

    // index 0 is the table of contents
    int numBackgrounds = loadboard->GetNumBackInt(0);
    for (int ii = 0; ii < numBackgrounds; ++ii)
    {
        int which = loadboard->GetBackInt(0, ii);
        if (which > 0)
            rval->backgrounds.push_back(GetBackground(which, loadboard));
    }

    int max_site = loadboard->GetMaxSite();
    if (max_site > 1)
        rval->maxSiteNumber = max_site;

    int num_cal = loadboard->NumTCCalRow();
    for (int ii = 0; ii < num_cal; ii++)
        rval->calibrationRTD.push_back(GetCalibrationRTD(ii, loadboard));

    if (loadboard->IsSyncToConfig())
        rval->syncToConfig = true;

    // save the SerMaps
    int numSerMaps = loadboard->NumOfSerMaps();
    for (int ii = 0; ii < numSerMaps; ii++)
        rval->serialMap.push_back(GetSerialMap(loadboard->GetSerMap(ii)));

    std::vector<std::vector<std::string>> instanceMapStrings = loadboard->GetInstanceMapAsStrings();
    for (auto instanceStrings : instanceMapStrings)
    {
        stgcore::ProgramData::AdapterBoard_InstanceMap aim;
        bool parseError = false;
        for (auto instanceString : instanceStrings)
        {
            std::string temp(instanceString);
            boost::trim(temp);
            if(loadboard->ValidInstance(temp))
                aim.siteRanges.push_back(temp);
            else
            {
                parseError = true;
                break;
            }
        }
        if (!parseError)
            rval->instanceMap.push_back(aim);
    }

    return rval;
}
void LoadMapRowSite(const vector<ProgramData::Field<ProgramData::AdapterBoard_MapRowSite>>& mapRowSites, UTL_MapRow* pmrObj)
{
    if (pmrObj != NULL)
    {
        for (auto mapRowSiteField : mapRowSites)
        {
            if (!mapRowSiteField)
                continue;

            const ProgramData::AdapterBoard_MapRowSite& mapRowSite(*mapRowSiteField);

            vector<int> data;
            for (auto valueField : mapRowSite.values)
                data.push_back(valueField.value_or(-1));

            pmrObj->AddMapRowSite(mapRowSite.site.value_or(0) - 1, &data.front(), data.size());
        }
    }
}

void LoadPinMapRowSite(const vector<ProgramData::Field<ProgramData::AdapterBoard_MapRowSite>>& mapRowSites, UTL_PinMapRow* pmrObj)
{
    if (pmrObj != NULL)
    {
        for (auto mapRowSiteField : mapRowSites)
        {
            if (!mapRowSiteField)
                continue;

            const ProgramData::AdapterBoard_MapRowSite& mapRowSite(*mapRowSiteField);

            vector<int> data;
            for (auto valueField : mapRowSite.values)
                data.push_back(valueField.value_or(-1));

            pmrObj->AddMapRowSite(mapRowSite.site.value_or(0) - 1, &data.front(), data.size());
        }
    }
}

void LoadPinGroupMap(int index, const ProgramData::AdapterBoard_PinGroupMap& pinGroupMap, UTL_SerMap* serMap)
{
    if (pinGroupMap.pinGroup && pinGroupMap.pinGroup->inputString)
    {
        Expr* ee = new (BASE_SHMINFO) Expr(pinGroupMap.pinGroup->inputString->c_str());
        if (ee)
        {
            ee->FixType(EXPR_PIN);
            if (serMap->InsertPinGroupMap(index, ee, false) == true)
            {
                UTL_PinGroupMap* pgMapObj       = serMap->GetPinGroupMap(index);
                int              pinMapRowIndex = 0;
                for (auto pinMapRowField : pinGroupMap.pinMapRows)
                {
                    const ProgramData::AdapterBoard_PinMapRow& pinMapRow(*pinMapRowField);
                    if (pinMapRow.name)
                    {
                        if (pgMapObj->InsertPinMapRow(pinMapRowIndex, pinMapRow.name->c_str(), false) == true)
                            LoadPinMapRowSite(pinMapRow.sites, pgMapObj->GetPinMapRow(pinMapRowIndex));
                    }
                    ++pinMapRowIndex;
                }
            }
        }
    }
}

void LoadSerialMap(const ProgramData::AdapterBoard_SerialMap& programDataSerMap, Loadboard* loadboard)
{
    if (!loadboard)
        return;

    UTL_SerMap* serMap = loadboard->InsertSerMap(loadboard->NumOfSerMaps());

    if (!serMap)
        return;

    if (programDataSerMap.name)
        serMap->SetName(programDataSerMap.name->c_str());

    if (programDataSerMap.type)
        serMap->SetType(convert(*programDataSerMap.type));

    if (programDataSerMap.reference && programDataSerMap.reference->inputString)
        serMap->SetReferenceExpr(programDataSerMap.reference->inputString->c_str());

    for (auto userExpressionField : programDataSerMap.userExpressions)
    {
        if (userExpressionField)
        {
            const ProgramData::AdapterBoard_UserExpression& userExpression(*userExpressionField);
            if (userExpression.name && userExpression.expression && userExpression.expression->inputString)
                serMap->AppendUserExpression(userExpression.name->c_str(), userExpression.expression->inputString->c_str());
        }
    }

    if (!programDataSerMap.mapRowSites.empty())
        LoadMapRowSite(programDataSerMap.mapRowSites, serMap->AddMapRow());

    int index = 0;
    for (auto pinGroupMapField : programDataSerMap.pinGroupMap)
        if (pinGroupMapField)
            LoadPinGroupMap(index++, *pinGroupMapField, serMap);
}

void PostLoadAdapterBoard()
{
    for (auto serMapToLoad : serMapsToLoad)
        LoadSerialMap(serMapToLoad.first, serMapToLoad.second);
    serMapsToLoad.clear();
}

#ifdef LEGACY_ASCII
boolean EVA_Loadboard::Load()
{
    throw std::runtime_error(__PRETTY_FUNCTION__);

	if (GetShmAddr() != NULL)
		return TRUE;

    Loadboard* temp = (Loadboard*)EV_CURTP->GetActiveLoadboard();

    Loadboard* loadboard = 0;

    if (GetName() != NULL)
    {
        Loadboard* an_obj = (Loadboard*)TR_FindSymbol(GetName(), GetObjType());
        if (an_obj == NULL)
            return FALSE;

           boolean request = FALSE;
           boolean overlay = FALSE;
           InternalObjectValue* iov
            = ObjectProcess::RequestOverlay(an_obj, request, overlay);
        if (request && overlay)
           {
            if (temp && (temp == an_obj))
                temp = 0;
            an_obj->Destruct(TRUE); // LTXtr11686 - add new overlay flag
            an_obj = new (BASE_SHMINFO) Loadboard(GetName());
            if (iov)
                iov->set_internal_value(an_obj);
           } // if request overlay and do overlay

        if (iov)
            delete iov;
           an_obj->ResetOverlay();
        if (an_obj->IsLoaded())
            return TRUE;
           an_obj->SetLoaded();
        if (request && !overlay)
            return TRUE;
           loadboard = an_obj;
	}
    else
    {
        loadboard = new (BASE_SHMINFO) Loadboard();
    }

	SetShmAddr(loadboard);

	if (GetAioPath() != NULL)
        loadboard->PutAioPathName(GetAioPath());
	if (GetAioFile() != NULL)
        loadboard->PutAioFileName(GetAioFile());

	CodedString	buf;
    if (GetComment() != NULL)
        loadboard->PutComment(buf.GetDecodeString(GetComment()));
    if (GetFlavorFilter() != NULL)
        loadboard->PutFlavorFilter(GetFlavorFilter());
	int max_site = GetMaxSite();
	if (max_site != 1)
        loadboard->SetMaxSite(max_site);

        int max_y_offset = 0;
	int max_index = 0;	//	CHANGE THIS!!!!!!!	(11/16/94)
				// use max_index to set that many loaded sites for now. After
				// the changes are put in the tool to set the value, this
				// (max_index and its associated code) should be taken out.
				// When stuff are being "loaded" down in the hardware the value
				// set by the tool should be used!!!!!!!!
				//
	int ii = 0;
    for (ii = 0; ii <= last_pin; ii++)
        {
        EVA_Pin*    pin     = Pin[ii];
            const char* name = pin->GetName();
            PackagePin* lp      = NULL; 
            EVO_Pin* evo_pin = NULL;
            if (name != NULL)
                evo_pin = (EVO_Pin*)TR_FindSymbol(name, EV_PIN);
            if (evo_pin != NULL)
            {
                if (!loadboard->PinIsInLoadboard(evo_pin))
                {
                lp = loadboard->AllocPin();
                    lp->PutPin(name);
                }
                else // This indicates that the pin is some sort of associated pin.
                {
                   char buf_inner[256] = "";
                sprintf(buf_inner, "Duplicate pin name, %s.  Only one got created"
                                   " for AdapterBoard, %s.",
                        name,
                        loadboard->GetName());
                tr_error_handler(CONTINUE, EV_OBJLOAD, TR, "ERROR_1_STR", 0,
                                 __FILE__, __LINE__, buf_inner);
                   lp = loadboard->GetPin(evo_pin);
                }
            }
            else
            {
                lp = loadboard->AllocPin();
                if (name != NULL)
                    lp->PutPin(name);
            }
            
        lp->PutXYpos(pin->GetX(), pin->GetY());
        if (pin->GetY() > max_y_offset)
            max_y_offset = pin->GetY();
        if (pin->GetShape() >= 0)
            lp->PutShapeNumber(pin->GetShape());

        if (pin->GetType().IsValid())
        {
                pin->GetType().SetOperationFlag();   /*mark the object to be loaded */
            BaseSymbol* sym = pin->GetType().GetObjAndLoad();

		// LTXsj22817 - Change if test and remove one line.
                //                                    TSM - 11/3/99	    
                if (sym != NULL)
		  lp->PutPinType(sym);
            }
        if (pin->GetPpid() != NULL)
                lp->PutPPID(buf.GetDecodeString(pin->GetPpid()));

        EVA_PinConnection* pin_con = pin->GetConn(0); // first connection
        if (pin_con != NULL)
                pin_con->Load(lp->GetConnection(0), max_index, SyncToConfig);

        const char* str = pin->GetComment();
            if (str != NULL)
            lp->PutComment(buf.GetDecodeString(str));

        if (lp != NULL)
        {
            for (int conn_num = 1; conn_num < pin->GetNumConn(); conn_num++)
            {
                lp->InsertConnection(conn_num);
                EVA_PinConnection* pin_con_inner = pin->GetConn(conn_num);
                if (pin_con_inner != NULL)
                     pin_con_inner->Load(lp->GetConnection(conn_num), max_index, SyncToConfig);
	       }
	    }
	}

	if (max_index > max_site)
	    EV_AIO_ERR_2("Maximum number of tester channels %d exceeds maximum sites %d specified.", 
	        max_index, max_site);
    if (max_site > 1)
    {
        /* do multi site settings */
        ev_SiteInfo loaded_site_info(EV_CURTP->GetOverallLoadedSites());
        for (int jj = 1; jj <= max_site; jj++)
        {
            if (jj == 1)
                loaded_site_info.SetSite(jj);
            else
                loaded_site_info.AddSite(jj);
        }
        EV_CURTP->GetOverallLoadedSites().SetSite(loaded_site_info);
    }

    loadboard->SetSyncToConfig(SyncToConfig);

    for (ii = 0; ii <= Back.get_last(); ii++)
        if (Back[ii])
        {
            int which = loadboard->AllocBack();
            if (Back[ii]->GetStr() != NULL)
                loadboard->ChangeBackStr(which, Back[ii]->GetStr());
            for (int jj = (Back[ii]->GetNumOfVals() - 1); jj >= 0; jj--)
                loadboard->ChangeBackInt(which, jj, Back[ii]->GetVal(jj));
            loadboard->ChangeBackInt(0, which, which); /* update table of contents */
        }


  	int counter = 0;
    for (ii = 0; ii < cal_tchName.size(); ii++)
    {
        std::set<int>    channelsAlreadySeen;
        std::set<string> namesAlreadySeen;

        int tc = EV_NULL_RESOURCE;

        // Convert the name to actual tester channel number
        ev_TesterResource resource = evX_GetResource(cal_tchName[ii].c_str());
        if (resource != EV_NULL_RESOURCE && resource != UTL_UNAVAILABLE_RESOURCE_INSTANCE)
            tc = evX_ActualTesterResource(resource);

        if ((tc >= 0) && (cal_rtd[ii] != NULL))
        {
            if (namesAlreadySeen.count(cal_tchName[ii]) || channelsAlreadySeen.count(tc))
            {
                EV_AIO_ERR_1("Tester channel %s already has SlotChannelCal", cal_tchName[ii].c_str());
                continue;
            }
            loadboard->SetTCCalRowChan(counter, tc, cal_tchName[ii].c_str());
            Expr* ee = loadboard->AllocTCCalRowExpr(counter);
		if (ee != NULL)
                cal_rtd[ii]->Load(ee);
            namesAlreadySeen.insert(cal_tchName[ii]);
            if (tc != EV_NULL_RESOURCE)
                channelsAlreadySeen.insert(tc);
		counter++;
	    }
	}

        // add for post processing to load sermap after app libraries are loaded
        // because they have expressions that can call functions in the libraries
        if (SerialMap.get_last() >= 0)
            ObjectProcess::add_for_PostLoadProcess(loadboard, this);

	return TRUE;
}

bool EVA_Loadboard::LoadSerialMap(Loadboard* loadboard)
{
    // this is be called after app libraries are loaded
    // because they have expressions that can call functions in the libraries
    for (int i = 0; i <= SerialMap.get_last(); ++i)
    {
        if (SerialMap[i])
            SerialMap[i]->Load(loadboard->InsertSerMap(i));
    }
    return true;
}

/* Loadboard object Save routine */

void Loadboard::
    Save__vtl(FILE* parent_file_ptr, int indent)
{

    EVResource KeyWord(EV_KEYWORD);

    const char* name_str     = GetName();
    FILE*       obj_file_ptr = NULL;
    /* first, save the fields associated with base symbol */
    SaveCommonFields(parent_file_ptr, indent, &obj_file_ptr);

    if (obj_file_ptr == NULL)
      return;

    /* second, save the specific object's fields */
    fprintf(obj_file_ptr, "%s%s %s {\n", EV_NS(Indent(indent)), EV_NS(ev_GetAsciiTypeStr(GetType())), EV_NS((name_str != NULL ? name_str : "")));
        CodedString	buf;
    const char* comment = BaseSymbol::GetComment();
	if (comment != NULL)
        fprintf(obj_file_ptr, "%s%s = \"%s\";\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_COMMENT)),
		    EV_NS(buf.GetEncodeString(comment)));
	if (GetFlavorFilter() != NULL)
        fprintf(obj_file_ptr, "%s%s = \"%s\";\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_FLAVOR_FILTER)), EV_NS(GetFlavorFilter()));
	int ii = 0;
    for (ii = 0; ii < NumberOfPins; ii++)
    {
        PackagePin* lp = Pin[ii].dref();
        if (lp != NULL)
        {
            EVO_Pin* pp = lp->GetPinPtr();
            if ((pp == 0) || !(pp->Is_Reserved()))
            {
                fprintf(obj_file_ptr, "%s%s { ", EV_NS(Indent(indent + 1)), EV_NS(ev_GetAsciiTypeStr(EV_PIN)));
                const char* temp = lp->GetPinName();
                if (temp != NULL)
                    fprintf(obj_file_ptr, "%s = %s; ", EV_NS(MAKE_KEYWORD(EVA_NAME)), EV_NS(temp));
                            temp = lp->GetComment();
                            if (temp != NULL)
                    fprintf(obj_file_ptr, "%s = \"%s\"; ", EV_NS(MAKE_KEYWORD(EVA_COMMENT)),
				     EV_NS(buf.GetEncodeString(temp)));

                temp = lp->GetPPID();
			if (temp != NULL)
                    fprintf(obj_file_ptr, "%s = \"%s\"; ", EV_NS(MAKE_KEYWORD(EVA_PPID)),
				   EV_NS(buf.GetEncodeString(temp)));
                fprintf(obj_file_ptr, "%s = (%d,%d); ", EV_NS(MAKE_KEYWORD(EVA_XCOORD)), lp->GetXpos(), lp->GetYpos());
                fprintf(obj_file_ptr, "%s = %d; ", EV_NS(MAKE_KEYWORD(EVA_SHAPE)), lp->GetShapeNumber());
                const BaseSymbol* type = lp->GetPinTypePtr();
                if (type != NULL)
                {
                    fprintf(obj_file_ptr, "%s = ", EV_NS(ev_GetAsciiTypeStr(EV_PIN_TYPE)));
                    if (type->GetName() != NULL)
                        fprintf(obj_file_ptr, "%s; ", EV_NS(type->GetName()));
                    else
                        const_cast<BaseSymbol*>(type)->Save(obj_file_ptr, indent + 1);
                }
                fprintf(obj_file_ptr, "\n");

                int num_connections = lp->GetNumConnections();
                for (int jj = 0; jj < num_connections; jj++)
                {
                    fprintf(obj_file_ptr, "%s%s[%d] { ", EV_NS(Indent(indent + 2)), EV_NS(MAKE_KEYWORD(EVA_CONNECTION)), jj);
                    Connection* con = lp->GetConnection(jj);
                    if (con)
                    {
                        if (con->GetName())
                        {
			         char buf_inner[1024];
			         sprintf(buf_inner, "%s", EV_NS(con->GetName()));
                            if (buf_inner[0] != '\0' && strcmp(buf_inner, "") != 0)
                            {
                                fprintf(obj_file_ptr, "%s = %s; ", EV_NS(MAKE_KEYWORD(EVA_NAME)), con->GetName());
                            }
                        }
                        if (con->GetResource() == RESOURCE_SHARED)
                        {
                            fprintf(obj_file_ptr, "%s = %s; ", EV_NS(MAKE_KEYWORD(EVA_RESOURCE)), "shared");
                        }
                        if (con->GetResource() == RESOURCE_RELAYED)
                        {
                            fprintf(obj_file_ptr, "%s = %s; ", EV_NS(MAKE_KEYWORD(EVA_RESOURCE)), "relayed");
                        }
                        if (con->GetSetup())
                        {
			         char buf_inner[1024];
			         sprintf(buf_inner, "%s", EV_NS(con->GetSetup()));
                            if (buf_inner[0] != '\0' && strcmp(buf_inner, "") != 0)
                            {
                                fprintf(obj_file_ptr, "%s = %s; ", EV_NS(MAKE_KEYWORD(EVA_SETUP)), con->GetSetup());
				 }
			      }
                              std::string instrument = con->GetInstrumentNames();
                              if (!instrument.empty())
			         fprintf(obj_file_ptr, "%s { \"%s\" }; ", EV_NS(MAKE_KEYWORD(UNA_INSTRUMENT)), instrument.c_str());

			      int max_site = GetMaxSite();
                        for (int site_index = 1; site_index <= max_site; site_index++)
                        {
                            temp = con->GetAsciiTCStr(site_index);
                            if (temp != NULL)
                            {
			              fprintf(obj_file_ptr, "%s[%d] = %s; ", EV_NS(MAKE_KEYWORD(UNA_SLOTCHANNEL)), site_index, EV_NS(temp));
			          }
			      }
			   }
                    fprintf(obj_file_ptr, "}\n");
			}

                fprintf(obj_file_ptr, "%s}\n", EV_NS(Indent(indent + 1)));
                   }
                }
	}
    Background* bb  = LoadBack[0].dref(); /* get the table of contents */
    int         num = bb->NumOfBackInts();
    for (ii = 0; ii < num; ii++)
    {
        int which = bb->GetInt(ii);
        if (which > 0)
        {
            Background* back = LoadBack[which].dref();
            if (back != NULL)
            {
                fprintf(obj_file_ptr, "%s%s {\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_BACKGROUND)));
                const char* string = back->GetPrintString();
				if (string != NULL)
                    fprintf(obj_file_ptr, "%s%s = \"%s\";\n", EV_NS(Indent(indent + 2)), EV_NS(MAKE_KEYWORD(EVA_KW_STRING)), EV_NS(string));
                int num_back_ints = back->NumOfBackInts();
                fprintf(obj_file_ptr, "%s%s = (%d", EV_NS(Indent(indent + 2)), EV_NS(MAKE_KEYWORD(EVA_DATA)), back->GetInt(0));
				for (int jj = 1; jj < num_back_ints; jj++)
                    fprintf(obj_file_ptr, ",%d", back->GetInt(jj));
                fprintf(obj_file_ptr, ");\n");
                fprintf(obj_file_ptr, "%s}\n", EV_NS(Indent(indent + 1)));
			}
		}
	}
	int max_site = GetMaxSite();
	if (max_site > 1)
        fprintf(obj_file_ptr, "%s%s = %d;\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_MAXSITE)), max_site);
	
    int num_cal = NumTCCalRow();
    for (ii = 0; ii < num_cal; ii++)
    {
        const Expr* ee = GetTCCalRow(ii);
        if (ee)
        {
            fprintf(obj_file_ptr, "%s%s %s = ", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(UNA_SLOTCHANNEL_CAL)), EV_NS(GetTCCalRowChanName(ii)));
            ee->Save(obj_file_ptr);
	    }
	}
  	if (SyncToConfig)
        fprintf(obj_file_ptr, "%s%s = %s;\n", EV_NS(Indent(indent + 1)),
                EV_NS(MAKE_KEYWORD(EVA_SYNC_TO_CONFIG)),
                     MAKE_BOOL_STR(true));
    // save the SerMaps
    int numSerMaps = NumOfSerMaps();
    for (ii = 0; ii < numSerMaps; ii++)
    {
        SerMaps[ii]->Save(obj_file_ptr, indent + 2);
    }

    fprintf(obj_file_ptr, "%s}\n", EV_NS(Indent(indent)));
}

void EVA_PinConnection::Load(Connection* con, int& max_index, bool syncToConfig)
{
   if (!con)
      return;

   if (GetName())
      con->PutName(GetName());

    if (GetResource())
    {
      char string[2048];
      sprintf(string, "%s", GetResource());
      if (strcasecmp(string, "per_site") == 0)
         con->SetResource(int(RESOURCE_PER_SITE));
      else if (strcasecmp(string, "relayed") == 0)
         con->SetResource(int(RESOURCE_RELAYED));
      else if (strcasecmp(string, "shared") == 0)
         con->SetResource(int(RESOURCE_SHARED));
   }

    if (GetSetup().IsValid())
    {
      GetSetup().SetOperationFlag(); // mark the object to be loaded
        BaseSymbol* sym = GetSetup().GetObjAndLoad();
      if (!sym)
          sym = GetSetup().GetForwardRef();
        con->PutSetup((EVO_SetupConnection*)sym);
   }

    for (int site = GetMaxSiteNum(); site >= 1; --site)
    {
        EVA_SiteInfo* siteInfo = GetSite(site);
      if (!siteInfo || !siteInfo->SlotChanDefined())
         continue;

      if (max_index < 1)
         max_index = 1;

        TsCh* tsch = con->GetTsCh(site);
        if (!tsch)
        {
            con->InsertTsCh(site);
            tsch = con->GetTsCh(site);
        }
        tsch->PutTC((char*)siteInfo->GetSlotChan());
   }

   if (instrument)
      con->SetInstrumentNames(instrument);
}
#endif
