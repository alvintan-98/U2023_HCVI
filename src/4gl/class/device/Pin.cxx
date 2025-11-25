//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney
// Module: Pin.cxx
// Created: Mar 06, 1995
// Description:
//
#include <sstream>
#include <Device.hxx>
#include "string"
#include "TestProg.hxx"
#include "dev/PinSupport.h"
#include "dev/UTLResourceManager.h" // /vobs/idriver/include/dev  impl in idrivers/common

extern void StripSpaces(const char *old_name,  char *new_name);

namespace
{
typedef std::vector<std::string> NameList;

inline bool emptyStr(const char *str) { return (!str || !*str); }
inline bool validRsrc(int rsrc) { return (rsrc != EV_NULL_RESOURCE &&
                                          rsrc != UTL_UNAVAILABLE_RESOURCE_INSTANCE); }
}

//
// keep track of the slots loaded with each instrument type.
// this allows us to do @slot substitutions
class TesterSlotsPerInstrumentType
{
public:
    static TesterSlotsPerInstrumentType* Instance();
    string substituteSlot (string slot, vector<string> instrumentTypes);

private:
    TesterSlotsPerInstrumentType();
    map<string, set<int> > testerSlotsPerInstrumentType;
    vector<string> parseInstrumentString (string);
};

TesterSlotsPerInstrumentType* TesterSlotsPerInstrumentType::Instance()
{
    static TesterSlotsPerInstrumentType *instance = new TesterSlotsPerInstrumentType();
    return instance;
}

TesterSlotsPerInstrumentType::TesterSlotsPerInstrumentType()
{
    UTL_RESOURCE_MANAGER *UtlResourceManager = UTL_RESOURCE_MANAGER::instance();
    int descNum = UtlResourceManager->GetDescriptorNum();
    for (int descIdx = 0; descIdx < descNum; descIdx++)
    {
        UTL_RESOURCE_DESCRIPTOR	*rsrcDesc = UtlResourceManager->GetDescriptorByIndex(descIdx);
        string instrumentName = rsrcDesc->GetResourceTypeName();
        for(auto sItr(rsrcDesc->GetInstalledSlots().begin()); !sItr.atEnd(); ++sItr)
        {
            int slot = *sItr;
            testerSlotsPerInstrumentType[instrumentName].insert(slot);
        }
    }
}

//
// resource_name is in the form Slot<SlotNum>.<PinResource> or @Slot<SlotNum>.<PinResource>
// if the resource name has the @, we are going to use SlotNum to index into the list of 
// slots that are of types in instrumentType and replace SlotNum with the resulting slot.
string 
TesterSlotsPerInstrumentType::
substituteSlot (string resource_name, vector<string> instrumentTypes)
{
    if (resource_name.empty() || resource_name[0] != '@') 
        return resource_name; // no substitution required

    try  // stoi can throw exceptions on bad input
    {
        if (resource_name.substr(0, 5) == "@Slot")
        {
            int inputSlot = stoi(resource_name.substr(5, resource_name.find("."))); 
            //
            // loop over the instrument types and merge the slot list for each instrument type
            set<int> mergedSlots;
            for (auto instrumentTypesIter = instrumentTypes.begin(); instrumentTypesIter != instrumentTypes.end(); 
                  instrumentTypesIter++)
            {
                auto instrumentSlotsIter = testerSlotsPerInstrumentType.find (*instrumentTypesIter);
                if (instrumentSlotsIter != testerSlotsPerInstrumentType.end())
                {
                    set<int> &instrumentSlots = instrumentSlotsIter->second;
                    for (auto instrumentSlotsIter = instrumentSlots.begin(); 
                          instrumentSlotsIter != instrumentSlots.end(); instrumentSlotsIter++)
                        mergedSlots.insert(*instrumentSlotsIter);
                }
            }
            //
            // Take the number from the input slot, (e.g. 1 for @Slot1) and find that index
            // into the merged slot list
            if (inputSlot < mergedSlots.size())
            {
                int index = 0;
                for (auto mergedSlotsIter = mergedSlots.begin(); mergedSlotsIter != mergedSlots.end(); 
                      mergedSlotsIter++, index++)
                {
                    if (inputSlot == index)
                    {
                        // build the new resource string with the substituted slot number
                        ostringstream output;
                        output << "Slot" << *mergedSlotsIter << resource_name.substr(resource_name.find("."));
                        return output.str();
                    }
                }
            }
        }
        else // non-slot-based resources
        {
            UTL_RESOURCE_MANAGER *UtlResourceManager = UTL_RESOURCE_MANAGER::instance();
            string resource_name_no_at = resource_name.substr(1);
            int substitute_tc = UtlResourceManager->GetResource( resource_name_no_at.c_str() );
            if( substitute_tc != UTL_NULL_RESOURCE )
		return UtlResourceManager->GetResourceName( substitute_tc );
        }
    }
    catch (...)
    {
    }
    return string();
}


EVO_Pin::
EVO_Pin(const char *name, PackagePin *package_pin, SharedString *ss)
   : BaseSymbol(EV_PIN, name),
     Pin()
{
    tr_check_shm_sem_c CheckShm(__FILE__, __LINE__);

    Expr *cell = new(BASE_SYMBOL_SHMINFO) Expr(*this, ss);
    cell->SetJamOnly();
    cell->FixType(EXPR_PIN);
    cell->Jam(TR_NULL_PIN);
    Pin = *cell;
    int pgid = EV_CURTP->InsertPin(this);
    PutPinNumber(pgid);
}

EVO_Pin::
EVO_Pin(const EVO_Pin& pin, PackagePin *package_pin)
   : BaseSymbol(pin),
     Pin()
{
    Expr *pp = pin.Pin.dref();
    if (pp != NULL)
    {
        Pin = *new(BASE_SYMBOL_SHMINFO) Expr(*pp);
        Pin->Jam(TR_NULL_PIN);
        Pin->SetBasePointer(*this);
    }
    else
    {
        Expr *cell = new(BASE_SYMBOL_SHMINFO) Expr(*this);
        cell->SetJamOnly();
        cell->FixType(EXPR_PIN);
        cell->Jam(TR_NULL_PIN);
        Pin = *cell;
    }

    int pgid = EV_CURTP->InsertPin(this);
    PutPinNumber(pgid);
}

EVO_Pin::
~EVO_Pin()
{
    tr_check_shm_sem_c CheckShm(__FILE__, __LINE__);

    // This makes sure that all the pintype information is properly removed,
    // including related, but internal only pins.
    Expr *cell = Pin.dref();
    if (cell)
    {
        int pgid = cell->GetIntValue();
        EV_CURTP->DeletePin(pgid);
        delete cell;
    }
    // clear entries for this pgid from all loadboards
    int pgid = GetPinNumber();
    std::vector<BaseSymbol *> lbVector = EV_GetObjectPtrVector(EV_LOADBOARD, NULL, TRUE);
    for (auto lbVectorIter = lbVector.begin(); lbVectorIter != lbVector.end(); lbVectorIter++)
        static_cast<Loadboard*>(*lbVectorIter)->SetPackagePinPgid (pgid, NULL);
}

int EVO_Pin::
GetPinNumber(int) const
{
    tr_check_shm_sem_c CheckShm(__FILE__, __LINE__);

    Expr *cell = Pin.dref();
    return ((int)(cell ? cell->GetValue() : -1));
}


bool EVO_Pin::
PutPinNumber(int pin)
{
    tr_check_shm_sem_c CheckShm(__FILE__, __LINE__);

    Expr *cell = Pin.dref();
    if (cell)
        cell->JamLazy((double)pin);
    return (TRUE);
}

Connection::
Connection(const char *name)
   : BaseSharedObject(),
     Resource(RESOURCE_PER_SITE),
     Pgid(TR_NULL_PIN),  // LTXun09182 pin selection problems in packageTool 3-6-00 VG
     Name(name, BASE_SHARED_SHMINFO),
     tsch(BASE_SHARED_SHMINFO),
     instrumentNames(BASE_SHARED_SHMINFO),
     instrumentIDs(BASE_SHARED_SHMINFO, UTL_INVALID_RESOURCE_TYPE)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);

    EV_CURTP->SetChangeFlags(EVG_LB_CHANGED_AND_NEEDS_RESOLVE);
}

Connection::
Connection(const Connection& con)
   : BaseSharedObject(),
     Resource(con.Resource),
     Pgid(TR_NULL_PIN),  // LTXun09182 pin selection problems in packageTool 3-6-00 VG
     Name("", BASE_SHARED_SHMINFO),
     tsch(BASE_SHARED_SHMINFO),
     instrumentNames(BASE_SHARED_SHMINFO),
     instrumentIDs(BASE_SHARED_SHMINFO, UTL_INVALID_RESOURCE_TYPE)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);
    EV_CURTP->SetChangeFlags(EVG_LB_CHANGED_AND_NEEDS_RESOLVE);
}

Connection::
~Connection()
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);
    EV_CURTP->SetChangeFlags(EVG_LB_CHANGED_AND_NEEDS_RESOLVE);
}

// One of these types:
// RESOURCE_PER_SITE, RESOURCE_RELAYED, RESOURCE_SHARED
int Connection::
GetResource() const
{
    return (Resource);
}

void Connection::
SetResource(int which)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);
    Resource = which;
    EV_CURTP->SetChangeFlags(EVG_LB_CHANGED_AND_NEEDS_RESOLVE);
}

void Connection::
PutName(const char *name)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);
    if (name == NULL)
    {
        Name.SetString(name, BASE_SHARED_SHMINFO);
        return;
    }
    char *stripped_name = new char[strlen(name) + 1];
    memset(stripped_name, 0, sizeof(char) * (strlen(name) + 1));
    StripSpaces(name, stripped_name);

    Name.SetString(stripped_name, BASE_SHARED_SHMINFO);

    if (stripped_name)
        delete[] stripped_name;
    stripped_name = NULL;
}

void Connection::
PutPgid(int pgid)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);
    Pgid = pgid;
}

int Connection::
GetPgid() const
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);
    return (Pgid);
}

void Connection::
PutSetup(EVO_SetupConnection *setup)
{
}

const char* Connection::
GetSetup()
{
    return NULL;
}

TsCh *Connection::
ObtainTsCh (int which)
{
    InsertTsCh(which);
    return GetTsCh(which);
}

TsCh* Connection::
GetTsCh(int which) const
{
    TsCh *chan = ((Connection *)this)->tsch[which].dref();
    return (chan);
}

void Connection::
InsertTsCh(int which)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);

    if (which > tsch.LargestDefined())
    {
        TsCh *chan = new(BASE_SHARED_SHMINFO) TsCh();
        tsch[which] = *chan;
    }
    TsCh *cc = tsch[which].dref();
    if (cc == NULL)
    {
        cc = new(BASE_SHARED_SHMINFO) TsCh();
        tsch[which] = *cc;
    }
}

bool Connection::
DeleteTsCh(int which)
{

    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);
    bool return_value = FALSE;

    if (which >= 0)
    {
        /* is there a Tester Channel at column[con]? */
        TsCh *c = tsch[which].dref();
        if (c)
        {
            delete c;
            tsch[which].SetNull();
            EV_CURTP->SetChangeFlags(EVG_LB_CHANGED_AND_NEEDS_RESOLVE);
            return_value = TRUE;
        }
    }
    return (return_value);

}

//
// Set the tester resource name and resource into the connection.
// This is called from package tool and includes error checking
bool Connection::
PutTC(const char *tc, ev_SiteNumber site, BaseSymbol *lb)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);
    if (tc == NULL)
    {
        DeleteTsCh(site);
        return (TRUE);
    }
    int len = strlen(tc);
    bool atSlotSyntax = (tc[0] == '@');
    string instrName;

    bool syncToConfig = (lb && ((Loadboard *)lb)->IsSyncToConfig());
    if (!syncToConfig && atSlotSyntax)
    {
        ostringstream errMsg;
        errMsg << "Adapterboard " << (lb ? lb->GetName() : "")       
        << ": Pin '" << EV_NS(GetName())
        << "'  Site " << site << " :: Invalid resource entered: >> " << tc << " << "
        << " @ syntax is no allowed when SyncToConfig is not set.";
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str());
        return false;
    }
    // validate only if not using the @syntax. Since this is executed from the tool, we don't
    // have access to the tester inventory to do @slot substitution. @syntax is only for internal
    // use anyway.
    if (!atSlotSyntax)
    {
        // validate that we have a valid resource
        ev_TesterResource res = EV_NULL_RESOURCE;
        res = evX_GetResource(tc);

        if ((len > 0) && !validRsrc(res))
        {
            ostringstream errMsg;
            errMsg << "Invalid or unknown resource. Please use the PackageTool resource finder to pick an appropriate resource.";
            UTL_ReportError (UTL_ERR_GENERIC_OK_DIALOG, errMsg.str().c_str());
            return (FALSE);
        }

        // validate that the resource is not already in use
        if ((len > 0) && (strcmp(tc,  "GND") != 0))
        {
            ostringstream clist;
            int usage_count = lb ? ((Loadboard *)lb)->IsTCUsed(tc, clist) : 0;
            // If its marked as shared the pin can be used more then once
            if (usage_count > 0 && GetResource() != RESOURCE_SHARED)
            {
                ostringstream errMsg;
                errMsg << "Adapterboard " << (lb ? lb->GetName() : "")       
                << ": Pin '" << EV_NS(GetName())
                << "'  Site " << site << " :: Attempt to set resource: >> " << tc << " << "
                << " which is already used by " << clist.str() << endl << "Do you really want to set?";
                if (UTL_ReportError (UTL_ERR_GENERIC_YES_NO_DIALOG, errMsg.str().c_str()) == 0)
                    return false;
            }
        }

        // check if tc is compatible with existing instruments
        instrName = evX_ResourceTypeName(evX_GetResourceType(res));
        if (!instrName.empty())
        {
            std::string instr;
            int num = GetNumInstruments();
            for (int idx = 0; idx < num; ++idx)
            {
                std::string name(GetInstrumentName(idx));
                if (!name.empty() && GetInstrumentType(idx) != UTL_INVALID_RESOURCE_TYPE &&
                    !evX_CompatibleInstruments(instrName, name))
                {
                    if (!instr.empty())
                        instr += ",";
                    instr += name;
                }
            }

            if (!instr.empty())
            {
                ostringstream errMsg;
                errMsg << tc << " is incompatible with Instrument " << instr;
                UTL_ReportError (UTL_ERR_GENERIC_OK_DIALOG, errMsg.str().c_str());
                return (false);
            }
        }
    }
    ObtainTsCh(site)->PutTC(tc);
    if (!instrName.empty())
        AddInstrument(instrName.c_str()); // add the instrument of the tc

    return (true);
}

const char* Connection::
GetTCStr(ev_SiteNumber site) const
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);
    TsCh *tt = GetTsCh(site);
    return (tt ? tt->GetTCStr() : NULL);
}

int Connection::
GetTC(ev_SiteNumber site) const
{
    TsCh *tt = GetTsCh(site);
    return (tt ? tt->GetTC() : NO_TESTER_CHANNEL);
}

int Connection::
GetMaxTCSite() const
{
    return (tsch.LargestDefined());
}

void Connection::GetSlotAndChannel(int& slot, int& channel, ev_SiteNumber site) const
{
    TsCh *ch = GetTsCh(site);
    if (ch)
        ch->GetSlotAndChannel(slot, channel);
    else
    {
        slot    = UTL_INVALID_BOARD_SLOT;
        channel = NO_TESTER_CHANNEL;
    }
}

const char* Connection::GetAsciiTCStr(ev_SiteNumber site) const
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);

    TsCh *tt = GetTsCh(site);
    return (tt ? tt->GetAsciiTCStr() : NULL);
}

bool Connection::
ValidateTCInput(const BaseSymbol *lb, const char *pinName, bool ShowErrors)
{
    bool status = TRUE;
    int largest_site = min (EV_CURTP->GetLoadedSites().GetMaxSite(), tsch.LargestDefined());
    if (largest_site < 1) return (status);

    // Validate the instrument types as well
    instrumentIDs.Zap();
    int num = GetNumInstruments();
    for (int idx = 0; idx < num; ++idx)
    {
        instrumentIDs[num] = UTL_INVALID_RESOURCE_TYPE;
        const char *instrName = instrumentNames.Get(idx);
        if (instrName)
        {
            int typeID = (int)evX_ResourceType(instrName);
            if (typeID != ev_MaxResourceType)
                instrumentIDs[idx] = typeID;
        }
    }

    for (int site = 1; site <= largest_site; site++)
    {
        TsCh *tt = GetTsCh(site);
        if (tt && !tt->ValidateTCInput(this, lb, pinName, site, ShowErrors))
            status = FALSE;
    }
    return (status);
}

std::string Connection::GetInstrumentNames(bool installedOnly) const
{
    // return comma separated names
    std::string names;
    int         num = GetNumInstruments();
    for (int idx = 0; idx < num; ++idx)
    {
        const char *name = instrumentNames.Get(idx);
        if (name && *name && (!installedOnly ||
                              GetInstrumentType(idx) != UTL_INVALID_RESOURCE_TYPE))
        {
            if (!names.empty())
                names += ",";
            names += name;
        }
    }
    return (names);
}

bool Connection::SetInstrumentNames(const char *names, bool checkErrors)
{
    // get instrument names
    NameList namelist;
    if (!emptyStr(names))
    {
        char instrNames[strlen(names) + 1];
        strcpy(instrNames, names);

        // expect comma separated names
        char       *saveptr;
        const char *delimiters = ", ";
        char       *name       = strtok_r(instrNames, delimiters, &saveptr);
        while (name)
        {
            namelist.push_back(name);
            name = strtok_r(0, delimiters, &saveptr);
        }
    }
    // check if instruments are compatible
    if (checkErrors && !CompatibleInstruments(namelist, names))
        return (false);

    int num = GetNumInstruments();
    if (num > 0)
        EV_CURTP->SetChangeFlags(EVG_LB_CHANGED_AND_NEEDS_RESOLVE);

    // clear current names
    instrumentIDs.Zap();
    for (int idx = 0; idx < num; ++idx)
        instrumentNames.Clear(idx);

    // add instrument names
    for (NameList::iterator itr = namelist.begin(); itr != namelist.end(); ++itr)
        AddInstrument((*itr).c_str());

    return (true);
}

bool Connection::CompatibleInstruments(const NameList& namelist, const char *names)
{
    // check if clearing instruments when site channels are defined
    if (namelist.empty())
    {
        int maxSite = GetMaxTCSite();
        for (int site = 1; site <= maxSite; ++site)
        {
            const char *tc = GetTCStr(site);
            if (!emptyStr(tc))
            {
                ostringstream errMsg;
                errMsg << "Please remove all Site channels of Pin " << EV_NS(EV_Pgid(Pgid).GetName()) << " first to clear Instruments";
                UTL_ReportError (UTL_ERR_GENERIC_OK_DIALOG, errMsg.str().c_str());
                return (false);
            }
        }

        return (true);
    }
    // check if instruments are compatible with each other
    NameList::const_iterator itr   = namelist.begin();
    const std::string& first = *itr;
    for (++itr; itr != namelist.end(); ++itr)
    {
        if (!evX_CompatibleInstruments(first, *itr))
        {
            ostringstream errMsg;
            errMsg << names << ": Instrument " << first << " is incompatible with " << *itr;
            UTL_ReportError (UTL_ERR_GENERIC_OK_DIALOG, errMsg.str().c_str());
            return (false);
        }
    }


    // check if instruments are compatible with each site channel
    int maxSite = GetMaxTCSite();
    for (NameList::const_iterator itr = namelist.begin(); itr != namelist.end(); ++itr)
    {
        std::string chans;
        for (int site = 1; site <= maxSite; ++site)
        {
            ev_TesterResource rsrc = static_cast<ev_TesterResource>(GetTC(site));
            std::string type = evX_ResourceTypeName(evX_GetResourceType(rsrc));
            if (type.empty())
                continue;

            if (!evX_CompatibleInstruments(type, *itr))
            {
                if (!chans.empty())
                    chans += ",";
                chans += GetTCStr(site);
            }
        }

        if (!chans.empty())
        {
            ostringstream errMsg;
            errMsg << names << ": Instrument " << *itr << " is incompatible with SlotChannel " << chans;
            UTL_ReportError (UTL_ERR_GENERIC_OK_DIALOG, errMsg.str().c_str());
            return (false);
        }
    }

    return (true);
}

int Connection::GetInstrumentType(int index) const
{
    return (instrumentIDs.GetData(index));
}

const char* Connection::GetInstrumentName(int index) const
{
    return (instrumentNames.Get(index));
}

bool Connection::ValidateInstrument(int rsrc, const char *tc, const BaseSymbol *lb) const
{
    // check if rsrc's type is one of defined instruments
    int typeID = (int)evX_GetResourceType((ev_TesterResource)rsrc);
    if (typeID == ev_MaxResourceType)
        typeID = UTL_INVALID_RESOURCE_TYPE; //ugh
    if (typeID != UTL_INVALID_RESOURCE_TYPE)
    {
        // check for same instrument
        int num = GetNumInstruments();
        for (int idx = 0; idx < num; ++idx)
        {
            if (GetInstrumentType(idx) == typeID) // found
                return (true);
        }
        for (int idx = 0; idx < num; ++idx)
        {
            int type = GetInstrumentType(idx);
            if (evX_CompatibleInstruments(typeID, type))
                return (true);
        }
    }

    ostringstream errMsg;
    char buf[1024];
    if (typeID == UTL_INVALID_RESOURCE_TYPE)
        errMsg << "Adapterboard " << (lb ? lb->GetName() : "") << ": " << tc << " has invalid instrument/resource type";
    else
    {
        // get installed instruments
        std::string instruments = GetInstrumentNames(true);

        if (instruments.empty())
            errMsg << "Adapterboard " << (lb ? lb->GetName() : "") << ": Connection of " << tc << " has no valid Instruments defined";
        else
            errMsg << "Adapterboard " << (lb ? lb->GetName() : "") << ": Instrument type of " << tc 
                   << " is " << evX_ResourceTypeName((ev_TesterResourceType)typeID)
                   << " which is not in list of defined Instruments " << EV_NS2(instruments);
    }
    UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str());
    return (false);
}

void Connection::AddInstrument(const char *name)
{
    if (emptyStr(name))
        return;

    // check if the name already exists
    int num = GetNumInstruments();
    for (int idx = 0; idx < num; ++idx)
    {
        const char *instrName = instrumentNames.Get(idx);
        if (instrName && strcmp(instrName, name) == 0) // found same instrument
            return;
    }
    instrumentNames.Submit(num, name); // save name

    // Note: this lookup could give invalid data on program load if the
    // resource manage isn't loaded yet. We are going to redo the lookup
    // in validateTCInput which will be called during adapterboard resolve.
    int typeID = (int)evX_ResourceType(name);
    if (typeID == ev_MaxResourceType)
        typeID = UTL_INVALID_RESOURCE_TYPE;
    instrumentIDs[num] = typeID;       // save id
    
    EV_CURTP->SetChangeFlags(EVG_LB_CHANGED_AND_NEEDS_RESOLVE);
}


TsCh::TsCh()
   : BaseSharedObject(),
     TesterChannel(NO_TESTER_CHANNEL)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);
}

TsCh::~TsCh()
{
    TesterChannelStr.free();
}

//
// Return the tester resource assigned to this channel
int TsCh::GetTC() const
{
    return (TesterChannel);
}

//
// Return the name of the resource assigned to this channel. This will be the same as 
// the ascii syntax used to specify the channel unless the @syntax was used, in which
// case it will be the resource name that was substituted in.
const char* TsCh::GetTCStr() const
{
    static string rval;
    rval =  ((TesterChannel != NO_TESTER_CHANNEL) ? 
            evX_ResourceName( (ev_TesterResource)TesterChannel ) : GetAsciiTCStr());
    return rval.c_str();
}

//
// Return the ascii string that was used to specify the tester resource
const char* TsCh::GetAsciiTCStr() const
{
    static string rval;
    rval = TesterChannelStr.GetStringSafe();
    return (rval.c_str());
}

void TsCh::GetSlotAndChannel(int& slot, int& channel) const
{
    if (!evX_GetConfigInfo(TesterChannel, slot, channel))
    {
        slot    = UTL_INVALID_BOARD_SLOT;
        channel = NO_TESTER_CHANNEL;
    }
}

//
// This is called from loadboard load and does not include any error checking
bool TsCh::PutTC(const char *tc)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);
    if ((tc != NULL) && (*tc != '\0'))
    // If 'tc' is non-null, determine whether or not it is a
    // valid representation of a tester channel.
    // Otherwise, don't bother.
    {
        const char *old_tc = GetAsciiTCStr();
        if ((old_tc == NULL) || (strcmp(old_tc, tc) != 0))
        // Only need to update things if the value is actually
        // different
        {
            // Note: This could give invalid results if the resource manager is not yet
            // populated. We will do this lookup again in ValidateTCInput
            ev_TesterResource Res = evX_GetResource(tc);
            TesterChannel = validRsrc(Res) ? (int)Res : NO_TESTER_CHANNEL;
            SetTCStr(tc);
            EV_CURTP->SetChangeFlags(EVG_LB_CHANGED_AND_NEEDS_RESOLVE);
        }
        return (TRUE);
    }
    else                // invalid tester channel
        return (FALSE);
}

void TsCh::SetTCStr(const char *str)
{
    if (str)
        TesterChannelStr.strcpy(str, BASE_SHARED_SHMINFO);
}

//
// This function is taking the strings from the user's adapterboard and looking up resources in the
// resource manage to match each one. This is where this operation normally happens on a program load
bool TsCh::
ValidateTCInput(const Connection *conn, const BaseSymbol *parent, const char *pinName, ev_SiteNumber site, bool ShowErrors)
{
    TesterChannel = NO_TESTER_CHANNEL; // initialize

    const char *tc = GetAsciiTCStr();
    if (!conn || !tc || !*tc)
        return (false);

    vector<string> instrumentTypes;
    bool syncToConfig = static_cast<const Loadboard*>(parent)->IsSyncToConfig();

   for (int idx = 0; idx < conn->GetNumInstruments(); idx++)
       instrumentTypes.push_back(conn->GetInstrumentName(idx));

   string resource_name = tc;
   if (syncToConfig)
       resource_name = TesterSlotsPerInstrumentType::Instance()->substituteSlot (tc, instrumentTypes);
   else if (resource_name[0] == '@')
   {
       ostringstream errMsg;
       errMsg << "Adapterboard " << (parent ? parent->GetName() : "")       
       << ": Pin '" << (pinName ? pinName : "")
       << "'  Site " << site << " :: Invalid resource entered: >> " << tc << " << "
       << " @ syntax is no allowed when SyncToConfig is not set.";
       UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str());
   }
   
   // determine whether or not it is a valid representation of a tester channel.
    //	search the listed instruments first to find the desired resource
    //	validating after finding the resource does not work in the case of resource descriptors which
    //	share the same hardware and slot/channel syntax. For example AWGHSB and SWGHSB
    int	 rsrc = UTL_NULL_RESOURCE;
    UTL_RESOURCE_MANAGER *rsrcMgr = UTL_RESOURCE_MANAGER::instance();
    for (int idx = 0; idx < conn->GetNumInstruments(); idx++)
    {
        const char 	*instrName 	= conn->GetInstrumentName(idx);
        int		rType 		= rsrcMgr->GetResourceType(instrName);
        if (rType == UTL_INVALID_RESOURCE_TYPE) continue;

        UTL_RESOURCE_DESCRIPTOR	*resDescr = rsrcMgr->GetDescriptorByResourceType(rType);
        if (!resDescr) continue;

        int currRsrc = resDescr->GetResource(resource_name.c_str());
        if (currRsrc < 0)
        {   // < 0 means that GetResource() returned an error code, not just UTL_NULL_RESOURCE
            rsrc = currRsrc;
        }
        else if ((currRsrc >= 0) && (currRsrc < UTL_NULL_RESOURCE))
        { // GetResource() returned a legit resource
            rsrc = currRsrc;
            break;
        }
    }
//    cout << "ValidateTCInput() PinName = " << EV_NS(pinName) << " Site=" << site << " tc=" << tc << " Resource="<< resource_name << "(" << static_cast<int>(rsrc) << ")" << endl;
    TR_DEBUG4(DEVICE_SUPPORT, BIT_8, FALSE,
              "\tValidateTCInput() PinName = %s, Site = %d, ResourceName = %s -> ResourceId = %d",
              EV_NS(pinName), static_cast<int>(site), EV_NS(tc), static_cast<int>(rsrc));

    switch (static_cast<int>(rsrc))
    {
    case UTL_NULL_RESOURCE:
        if (ShowErrors && (!tr_sp->InMIMAMode() || tr_sp->IsMIMAHost()))
        {
            ostringstream errMsg;
            errMsg << "Adapterboard " << (parent ? parent->GetName() : "")
               << ": Pin '" << (pinName ? pinName : "")
               << "'  Site " << site << " :: Invalid resource entered: >> " << tc << " << " << endl
               << "      ==>>  Slot or channel specified is not valid, or Instrument specified not in tester <<==";
            UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str());
        }
        break;

    case UTL_UNAVAILABLE_RESOURCE_INSTANCE:
        if (ShowErrors && (!tr_sp->InMIMAMode() || tr_sp->IsMIMAHost()))
        {
            ostringstream errMsg;
            errMsg << "Adapterboard " << (parent ? parent->GetName() : "")
               << ": Pin '" << (pinName ? pinName : "")
               << "'  Site " << site << " :: Unavailable resource entered: >> " << tc << " << " << endl
               << "      ==>>  Specified instrument not found in specified slot  <<==";
            UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, errMsg.str().c_str());
        }
        break;

    default:
        // check rsrc's resource type ID is one of the defined instruments
        if (conn && conn->ValidateInstrument(rsrc, resource_name.c_str(), parent))
        {
            TesterChannel = rsrc; // Set the TestChannel to the found resource
            return (true);
        }
        break;
    }
    return (false);
}
