//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
#include "Device.hxx"
#include "UTL_SerMap.h"
#include "TestProg.hxx"
#include "UTLErrorHandlerSA.hxx"
#include <memory.h>
#include <stdlib.h>
#include <ctype.h>
#include <vector>
#include <sstream>

PackagePin::
PackagePin(BaseSymbol *parent, int index)
   : BaseSharedObject(),
     my_comment(),
     PPID(),
     Pin(),
     Xpos(0),
     Ypos(0),
     ShapeNumber(0),
     Index(index),
     Parent(*parent),
     Pgid(-1), // This is unused as it used the connection Pgid?
     PackagePinIndex(-1)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);

    connection = new(BASE_SHARED_SHMINFO) Connection();
    connection->PutPgid(-1); // Set the default value as without this its 9999
}

PackagePin::
PackagePin(const PackagePin& package_pin, BaseSymbolPtr parent)
   : BaseSharedObject(),
     PPID(package_pin.PPID.GetString(), BASE_SHARED_SHMINFO),
     Pin(package_pin.Pin),
     Pgid(package_pin.Pgid),
     Xpos(package_pin.Xpos),
     Ypos(package_pin.Ypos),
     ShapeNumber(package_pin.ShapeNumber),
     Parent(parent),
     Index(package_pin.Index),
     PackagePinIndex(package_pin.PackagePinIndex)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);

    PutPinType((BaseSymbol *)package_pin.Type.dref());
    connection = new(BASE_SHARED_SHMINFO) Connection();
}

PackagePin::
~PackagePin()
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);
    if (!PPID.IsNull())
        PPID.free();

    if (!my_comment.IsNull())
        my_comment.free();

    EVO_Pin *pin = (EVO_Pin *)Pin.dref();
    if (pin != NULL)
    {
        Loadboard *parent = (Loadboard *)Parent.dref();
        parent->SetevPG(GetPgid(), Loadboard::PG_DIFF);
        parent->SetPackagePinPgid(GetPgid(), NULL);
    }
    EVO_PinType *type = Type.IsNull() ? NULL : static_cast<EVO_PinType *>(Type.dref());
    if (type)
        type->DelAncestor(GetParent());
    
}

void PackagePin::
PutPgid(int pgid, int which)
{
    GetConnection()->PutPgid(pgid);
}


void PackagePin::
PutPPID(const char *p)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);
    if (p != NULL)
        PPID.strcpy(p, BASE_SHARED_SHMINFO);
    else
        PPID.strcpy("", BASE_SHARED_SHMINFO);
}

void PackagePin::
PutXYpos(int xpos, int ypos)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);
    Xpos = std::max(xpos, 0); // make sure these values are positive
    Ypos = std::max(ypos, 0);
}

void PackagePin::
PutShapeNumber(int sn)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);
    ShapeNumber = std::max(sn, 0);
}

int PackagePin::
GetPgid(int which) const
{
    return (GetConnection()->GetPgid());
}

int PackagePin::
GetPackagePinIndex() const
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);
    return (PackagePinIndex);
}

const char* PackagePin::
GetPPID() const
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);
    return (PPID.GetString());
}

bool PackagePin::PutComment(const char *the_str)
{
    tr_check_shm_sem_c CheckSem(__FILE__, __LINE__);
    my_comment.strcpy(the_str, BASE_SHMINFO);
    return (true);
}

const char* PackagePin::GetComment(void) const
{
    tr_check_shm_sem_c CheckSem(__FILE__, __LINE__);
    return (my_comment.dref());
}

bool PackagePin::
ValidateTCInput(bool ShowErrors)
{
    return (GetConnection()->ValidateTCInput(Parent.dref(), GetPinName(), ShowErrors));
}

int PackagePin::
GetTC(ev_SiteNumber site) const
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);
    if (ValidSite(site))
        return (GetConnection()->GetTC(site));

    return (NO_TESTER_CHANNEL);
}


const char* PackagePin::
GetTCStr(ev_SiteNumber site) const
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);
    if (ValidSite(site))
        return (GetConnection()->GetTCStr(site));

    return (NULL);
}

void PackagePin::GetSlotAndChannel(int& slot, int& channel, ev_SiteNumber site) const
{
    if (ValidSite(site))
    {
        GetConnection()->GetSlotAndChannel(slot, channel, site);
        return;
    }
    slot    = UTL_INVALID_BOARD_SLOT;
    channel = NO_TESTER_CHANNEL;
}

int PackagePin::
GetXpos() const
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);
    return (Xpos);
}

int PackagePin::
GetYpos() const
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);
    return (Ypos);
}

int PackagePin::
GetShapeNumber() const
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);
    return (ShapeNumber);
}


void PackagePin::
PutPin(const char *name)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);
    Loadboard* loadboard = static_cast<Loadboard*>(Parent.dref());
    if (name && name[0] == '\0')
    {
        // Name is being cleared so remove it so pin can be reused
        loadboard->SetevPG(GetPgid(), Loadboard::PG_DIFF);
        loadboard->SetPackagePinPgid(GetPgid(), nullptr);
        PutPgid(-1);
        Pin = nullptr;
        return;
    }
    EVO_Pin *old_pin = static_cast<EVO_Pin*>(Pin.dref());
    EVO_Pin *new_pin = static_cast<EVO_Pin*>(TR_FindSymbol(name, EV_PIN));
    // No pin by that name so make a new pin
    if (new_pin == NULL)
        new_pin = new(BASE_SHARED_SHMINFO) EVO_Pin(name, this, GetNameSharedString());
    
    // If we get the same pin was is already assined to the package then dont do anything
    if (new_pin == old_pin)
        return;
    // The pin name is already used in this loadboard so error out
    if (loadboard->PinIsInLoadboard(new_pin))
    {
        ostringstream errMsg;
        errMsg << "Pin " << EV_NS(new_pin->GetName()) << " is already named to pin at position " << new_pin->GetPinNumber() 
        << " on this AdapterBoard. " << "It cannot be mapped to two pins at the same time.";
        UTL_ReportError (UTL_ERR_GENERIC_OK_DIALOG, errMsg.str().c_str());
        return;
    }
    // Remove the old pgid from the loadboard so the name can be reused
    loadboard->SetevPG(GetPgid(), Loadboard::PG_DIFF); // old Pgid
    // Assign the new pin to the loadboard
    new_pin->AddAncestor(loadboard);
    int pin_pgid = new_pin->GetPinNumber(); 
    loadboard->SetPackagePinPgid(pin_pgid, this);
    PutPgid(pin_pgid); // Update the Pgid to the new one
    // Add the new pgid to the loadboard so PinIsInLoadboard works properly
    loadboard->SetevPG(pin_pgid, Loadboard::PG_UNION);
    Pin = *new_pin;
}

const char* PackagePin::
GetPinName(int) const
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);

    BaseSymbol *pin = Pin.dref();
    return (pin ? pin->GetName() : NULL);
}

EVO_Pin* PackagePin::
GetPinPtr() const
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);
    return ((EVO_Pin *)Pin.dref());
}

bool PackagePin::
PutPinType(const char *name)
{
    BaseSymbol *type = NULL;

    string nameStr = name ? name : "";
    size_t endpos = nameStr.find_last_not_of(" \t"); // trim trailing spaces
    if( string::npos != endpos )
        nameStr = nameStr.substr( 0, endpos+1 );
    if (!nameStr.empty())
    {
        type = TR_FindSymbol(nameStr.c_str(), EV_PIN_TYPE);
        if (type == NULL)
            type = new(BASE_SHARED_SHMINFO) EVO_PinType(nameStr.c_str());
    }
    return PutPinType(type);
}

bool PackagePin::
PutPinType(BaseSymbol *type)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);
    bool rval = TRUE;
    EVO_PinType *oldType = Type.IsNull() ? NULL : static_cast<EVO_PinType *>(Type.dref());

    /*
    // SPR(193225) This error is frustrating when you're still entering data and plan to fill in the pin name last.
    // If it's important to flag, highlighting the cell in red instead of showing a blocking error.
    if (Pin.dref() == NULL)
    {
        ostringstream errMsg;
        errMsg << "This pin has not been assigned a name yet." << " One must be assigned before setting the Pin Type.";
        UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str());
        return (FALSE);
    }*/
    bool updateStat = TRUE;
    if (type != oldType)
    {
        Loadboard *lb = static_cast<Loadboard *>(Parent.dref());
        EV_CURTP->SetChangeFlags(EVG_LB_NEEDS_RESOLVE);
        if (oldType)
            oldType->DelAncestor(lb);
        if (type)
            type->AddAncestor(lb);
    }

    if (type == NULL)
        Type.SetNull();
    else 
        Type = *type;

    return (rval);
}

const BaseSymbol* PackagePin::
GetPinTypePtr() const
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);

    return (Type.dref());
}

const char* PackagePin::
GetPinType() const
{
    tr_check_shm_sem_c Check(__FILE__, __LINE__);
    const BaseSymbol *pinTypePtr = GetPinTypePtr();
    return (pinTypePtr ? pinTypePtr->GetName() : NULL);
}

int PackagePin::
GetIndex() const
{
    tr_check_shm_sem_c Check(__FILE__, __LINE__);
    return (Index);
}

Connection* PackagePin::
GetConnection(int dummy) const
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);
    return (connection.dref());

}

SharedString* PackagePin::
GetNameSharedString(int which)
{
    return (GetConnection()->GetNameSharedString());
}

Loadboard::
Loadboard(const char *n)
   : BaseSymbol(n, EV_LOADBOARD),
     Pin(BASE_SYMBOL_SHMINFO, 32, 64),
     PgidPin(BASE_SYMBOL_SHMINFO, 32, 64),
     FreePin(BASE_SYMBOL_SHMINFO),
     LoadBack(BASE_SYMBOL_SHMINFO),
     FreeBack(BASE_SYMBOL_SHMINFO),
     AllPins(),
     NumberOfPins(0),
     NumberOfBacks(0),
     CalTesterChan(BASE_SYMBOL_SHMINFO, -1),
     CalTesterChanNames(BASE_SYMBOL_SHMINFO),
     CalRTD(BASE_SYMBOL_SHMINFO),
     MaxSite(1),
     SyncToConfig(FALSE),
     SerMaps(BASE_SYMBOL_SHMINFO),
     InstanceMap(BASE_SHARED_SHMINFO)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);

    EVO_PinGroupExpr *group = new(BASE_SYMBOL_SHMINFO) EVO_PinGroupExpr(this);
    group->GetJamPGID();
    AllPins = *group;

    AllocBack();

    EV_CURTP->SetChangeFlags(EVG_LB_CHANGED_AND_NEEDS_RESOLVE);

    // If this object was created to overlay an existing one,
    // then an EV_NULL_SYMBOL was created as a place holder for the original object.
    // This function tells the ancestors to replace that EV_NULL_SYMBOL with this one.
    CheckNullReplace();
}

Loadboard::
Loadboard()
   : BaseSymbol(EV_LOADBOARD),
     Pin(BASE_SYMBOL_SHMINFO, 32, 64),
     PgidPin(BASE_SYMBOL_SHMINFO, 32, 64),
     FreePin(BASE_SYMBOL_SHMINFO),
     LoadBack(BASE_SYMBOL_SHMINFO),
     FreeBack(BASE_SYMBOL_SHMINFO),
     AllPins(),
     NumberOfPins(0),
     NumberOfBacks(0),
     CalTesterChan(BASE_SYMBOL_SHMINFO, -1),
     CalTesterChanNames(BASE_SYMBOL_SHMINFO),
     CalRTD(BASE_SYMBOL_SHMINFO),
     MaxSite(1),
     SyncToConfig(FALSE),
     SerMaps(BASE_SYMBOL_SHMINFO),
     InstanceMap(BASE_SHARED_SHMINFO)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);

    EVO_PinGroupExpr *group = new(BASE_SYMBOL_SHMINFO) EVO_PinGroupExpr(this);
    group->GetJamPGID();
    AllPins = *group;

    AllocBack();
    /* used by the user interface as a table of contents of background objects */

    EV_CURTP->SetChangeFlags(EVG_LB_CHANGED_AND_NEEDS_RESOLVE);
}

Loadboard::
Loadboard(const Loadboard& lb)
   : BaseSymbol(lb),
     Pin(lb.Pin, this, BASE_SYMBOL_SHMINFO),
     PgidPin(BASE_SYMBOL_SHMINFO, 32, 64),
     FreePin(lb.FreePin, BASE_SYMBOL_SHMINFO),
     LoadBack(lb.LoadBack, BASE_SYMBOL_SHMINFO),
     FreeBack(lb.FreeBack, BASE_SYMBOL_SHMINFO),
     AllPins(),
     NumberOfPins(lb.NumberOfPins),
     NumberOfBacks(lb.NumberOfBacks),
     CalTesterChan(lb.CalTesterChan, BASE_SYMBOL_SHMINFO),
     CalTesterChanNames(lb.CalTesterChanNames, BASE_SYMBOL_SHMINFO),
     CalRTD(lb.CalRTD, BASE_SYMBOL_SHMINFO),
     MaxSite(lb.MaxSite),
     SyncToConfig(lb.SyncToConfig),
     SerMaps(lb.SerMaps, BASE_SYMBOL_SHMINFO),
     InstanceMap(BASE_SHARED_SHMINFO)
{
    // Copy the contents of the loadboard's all pins group expression
    EVO_PinGroupExpr *pge = ((Loadboard&)lb).AllPins.dref();
    if (pge != NULL)
    {
        AllPins = *new(BASE_SYMBOL_SHMINFO) EVO_PinGroupExpr(*pge, this);
        AllPins->GetJamPGID();
        for (int ii = 0; ii <= Pin.LargestDefined(); ii++)
        {
            PackagePin *lp = Pin[ii].dref();
            if (lp != NULL)
            {
                int allpins = GetGroupID();
                int pgid = lp->GetPgid();
                ev_PG_Union_Equals(allpins, pgid);
            }
        }
    }
    // copy the instance map
    int num_instances = lb.InstanceMap.GetSize();
    for (int instanceIdx = 0; instanceIdx < num_instances; ++ instanceIdx)
    {
        int num_site_ranges = lb.InstanceMap[instanceIdx].GetSize();
        for (int siteRangeIdx = 0; siteRangeIdx < num_site_ranges; ++siteRangeIdx)
            InstanceMap.Submit(instanceIdx, siteRangeIdx, lb.InstanceMap.Get(instanceIdx, siteRangeIdx));
    }
}

Loadboard::
~Loadboard()
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);

    int size = NumOfPins();
    for (int ii = 0; ii < size; ii++) // Delete all the pagkage pins in the loadboard
        delete Pin[ii].dref();
    Pin.Zap();
    PgidPin.Zap();

    size = NumOfBacks();
    for (int ii = 0; ii < size; ii++) // Delete all the background objects
        delete LoadBack[ii].dref();

    size = CalRTD.LargestDefined();   // Delete cal factors
    for (int ii = 0; ii < size; ii++)
    {
        Expr *ee = CalRTD[ii].dref();
        if (ee != NULL)
        {
            delete ee;
            CalRTD.Zap(ii);
        }
    }
    // free the shared memory strings.
    size = CalTesterChanNames.LargestDefined() + 1;
    for (int ii = 0; ii < size; ii++)
        CalTesterChanNames[ii].free();

    // Delete all serialMaps
    size = NumOfSerMaps();
    for (int ii = 0; ii < size; ii++)
        delete SerMaps[ii].dref();

    EVO_PinGroupExpr *group = AllPins.dref(); // Delete the AllPins pin group
    delete group;

    EV_CURTP->SetChangeFlags(EVG_LB_CHANGED_AND_NEEDS_RESOLVE);

    // if this is the active or default loadboard, clear it
    if (EV_CURTP->GetActiveLoadboard() == this)
        EV_CURTP->ClearActiveLoadboard();
    if (EV_CURTP->GetDefaultLoadboard() == this)
        EV_CURTP->ClearDefaultLoadboard();

}

//
// Return the Loadboard's AllPins group pgid
int Loadboard::
GetGroupID() const
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);
    return (static_cast<EVO_PinGroupExpr *>(AllPins.dref())->GetPGID());
}

//
// Add or remove the pgid from the Loadboard's allPin group
void Loadboard::
SetevPG(int pgid, pg_type type)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);
    int allpins = GetGroupID();

    if (type == PG_UNION)
        ev_PG_Union_Equals(allpins, pgid);
    else
        ev_PG_Difference_Equals(allpins, pgid);
}

PackagePin* Loadboard::
AllocPin()
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);
    int where = FreePin.Pop();
    if (where == INT_MIN)
    // No pins on the FreePin stack, so use one at the next
    // available position
    {
        where = NumberOfPins++;
    }
    PackagePin *pin = new(BASE_SYMBOL_SHMINFO) PackagePin(this, where);
    Pin[where] = *pin;

    EV_CURTP->SetChangeFlags(EVG_LB_CHANGED_AND_NEEDS_RESOLVE);
    return (pin);
}

void Loadboard::
DelPin(int which)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);
    int size = Pin.GetSize();
    if ((which >= 0) && (which < size))
    {
        PackagePin *p = Pin[which].dref();
        if (p != NULL)
        {
            delete p;
            Pin[which].SetNull();
            FreePin.Push(which);
            EV_CURTP->SetChangeFlags(EVG_LB_CHANGED_AND_NEEDS_RESOLVE);
        }
    }
}

const PackagePin* Loadboard::
GetPin(int index) const
{
    return (Pin[index].dref());
}

PackagePin* Loadboard::
GetPin(int index, bool is_pgid) 
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);
    if (is_pgid)
    {
        return (PgidPin[index].dref());
    }
    else
        return (Pin[index].dref());

    return NULL;
}

bool Loadboard::
PinIsInLoadboard(EVO_Pin *pin) const
{
    if (!pin) return false;
    int pin_pgid = pin->GetPinNumber();
    return PinIsInLoadboard(pin_pgid);
}

bool Loadboard::
PinIsInLoadboard(int pin_pgid) const
{
    return (!PgidPin[pin_pgid].IsNull());
}

PackagePin* Loadboard::
GetPin(EVO_Pin *pin)
{
    if (!pin) return NULL;
    int pin_pgid = pin->GetPinNumber();
    return GetPin(pin_pgid, true);
}

int Loadboard::
NumOfPins() const
{
    return (NumberOfPins);
}

void Loadboard::
SetPackagePinPgid (int pin_pgid, const PackagePin* packagePin)
{
    if (packagePin && packagePin->GetPgid() > -1)
        PgidPin[packagePin->GetPgid()] = nullptr;
    PgidPin[pin_pgid] = packagePin;
}

////////////////////////////////////////////////////////////////
// Background
void Loadboard::
DelBack(int index)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);

    int size = LoadBack.GetSize();

    Background *bb = LoadBack[index].dref();
    if (bb)
    {
        delete bb;
        LoadBack[index].SetNull();
        FreeBack.Push(index);
    }
    EV_CURTP->SetChangeFlags(EVG_LB_CHANGED_AND_NEEDS_RESOLVE);
}

void Loadboard::
ChangeBackInt(int which, int where, int data)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);

    /* is there a background at 'which' ? */
    Background *back = LoadBack[which].dref();
    if (back == NULL)
    {
        back = new(BASE_SYMBOL_SHMINFO) Background;
        LoadBack[which] = *back;
    }
    /* change one of the integers in the background array */
    back->PutInt(where, data);
}

int Loadboard::
AllocBack()
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);

    int where = FreeBack.Pop();
    if (where == INT_MIN)
    {
        where = NumOfBacks();
        NumberOfBacks++;
    }
    Background *bb = new(BASE_SYMBOL_SHMINFO) Background;
    LoadBack[where] = *bb;
    return (where);
}


int Loadboard::
GetNumBackInt(int ii) const
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);

    Background *bb = LoadBack[ii].dref();
    return (bb ? bb->NumOfBackInts() : TR_NO_INT);
}

int Loadboard::
GetBackInt(int ii, int jj) const
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);

    Background *bb = LoadBack[ii].dref();
    return (bb ? bb->GetInt(jj) : TR_NO_INT);
}

void Loadboard::
ChangeBackStr(int which, const char *str)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);

    Background *back = LoadBack[which].dref();
    if (back == NULL)
    {
        back = new(BASE_SYMBOL_SHMINFO)  Background;
        LoadBack[which] = *back;
    }
    back->PutString(str);
}

const char* Loadboard::
GetBackStr(int which) const
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);

    Background *b = LoadBack[which].dref();
    if (b)
        return (b->GetString());
    else
        return (NULL);
}

int Loadboard::
NumOfBacks() const
{
    return (NumberOfBacks);
}

void Loadboard::
SetSyncToConfig(bool do_sync)
{
    SyncToConfig = do_sync;
}


//
// Construct a list of pin/sites using this resource.
int Loadboard::IsTCUsed(const char *tc, std::ostream& out) const
{
    if (!tc || (strlen(tc) <= 0))
        return (-1); // error, no tc

    int count = 0; // number of pin/sites using this resource

    int size = Pin.GetSize();
    for (int ii = 0; ii < size; ii++)
    {
        PackagePin *pp = Pin[ii].dref();
        if (pp)
        {
            bool firstThisPin = true;
            for (ev_SiteNumber ss = 1; ss <= MaxSite; ss++)
            {
                const char* pinSiteTc = pp->GetTCStr(ss);
                if (pinSiteTc && (strcmp(tc, pinSiteTc) == 0))
                {
                    const char *pname = pp->GetPinName();
                    if (firstThisPin)
                        out << '\t' << (pname ? pname : " ") 
                        << ((pname && strlen(pname) > 7) ? "\t" : "\t\t") << " ";
                    else
                        out << ", ";
                    out << ss;
                        
                    firstThisPin = false;
                    count++;
                }
            }
        }
    }
    return (count);
} // Loadboard::IsTCUsed */


//------------------------------------------------------------------------------
void PrintHead(FILE *fp, const char *buff)
{
    fprintf(fp, "\nActive Adapterboard Name : %s\n\n", buff);
    fprintf(fp, "    Adapterboard Validation Report\n");
    fprintf(fp, "    ---------------------------------------------------------\n");
    fprintf(fp, "    %s\n\n", EV_NS(tr_gettime()));
    fprintf(fp, "    Adapterboard Validation checks for pins assigned to multiple package pins on the same or different sites.\n");
    fprintf(fp, "    If Resource Type is 'shared' or 'relayed', one package pin can have the same resource on multisites.\n\n");
}

//------------------------------------------------------------------------------
int Loadboard::ReportDupTC(EVC_HeaderType header_type) const
{
    std::set<string> chk_list;
    std::vector<std::string>  nullPinTypes;
    std::set<int> hwTypes;
    std::set<string> prefixes;

    int	foundError 	= 0;
    int	multHWTypes = 0;

    char buff2[1024] = "";

    FILE *fp = get_execfp(IO_TMSTDOUT, stdout);
    if (fp == NULL)
        fp = stderr;

    bool head_print = FALSE;
    int duplicates = 0;
    int num_pins = Pin.GetSize();
    for (int ii = 0; ii < num_pins; ii++)
    {
        PackagePin *pin = Pin[ii].dref();
        if (!pin)
            continue;
        
        ev_RTLS_pin_type pin_type = NULL_PIN;
        EVO_PinType *pt = (EVO_PinType *)pin->GetPinTypePtr();
        if (pt != NULL)
            pin_type = pt->GetType();

        if ((pin_type == NULL_PIN) || (pin_type == END_PIN_TYPE))
        {
            nullPinTypes.push_back(pin->GetPinName());
            foundError++;
            continue;
        }

        const char *pin_name = pin->GetPinName();
        // Check is done when Resource is "PER_SITE"
        if (pin->GetConnection()->GetResource() == RESOURCE_PER_SITE)
        {
            int max_site = pin->GetConnection()->GetMaxTCSite();
            bool	missingResource = false;
            bool	siteError 		= false;
            prefixes.clear();
            hwTypes.clear();
            for (int site = 1; site <= max_site; site++)
            {
                const char *tc = pin->GetTCStr(site);
                if (!tc || strlen(tc) == 0)
                {
                    if (!missingResource)
                        fprintf(fp, "\t   Tester Resource is Missing for  Pin  %s :   site", pin->GetPinName());
                    fprintf(fp, "%s %3d", (missingResource ? "," : ""), site);
                    missingResource = true;
                    continue;
                }
                if (strncmp(tc, "GND", 3))
                    continue; // skip checking ground pins
                if (chk_list.count(tc) != 0)
                    continue; // skip pins that we have already checked

                chk_list.insert(tc);

                string resourceName = tc;
                size_t dotPos = resourceName.find('.');
                string slotName = (dotPos != string::npos) ? resourceName.substr(0, dotPos) : string();
                string channelName = (dotPos != string::npos) ? resourceName.substr(dotPos+1) : string();
                size_t underScorePos = (!channelName.empty()) ? channelName.find('_') : string::npos;
                string prefix = (underScorePos != string::npos) ? channelName.substr(0, underScorePos) : string();
                if (slotName.substr (0, 5) == "Slot_")            //	detect a slot channel name
                    prefixes.insert (prefix);

                if (header_type == EVC_HEADER_ON && head_print == FALSE)
                {
                    PrintHead(fp, EV_NS(GetName()));
                    head_print = TRUE;
                }
                ostringstream chanlist;
                int tc_in_used = IsTCUsed(tc, chanlist);
                if (tc_in_used > 1)
                {
                    duplicates = 1;
                    if (header_type == EVC_HEADER_ON_ERROR && head_print == FALSE)
                    {
                        PrintHead(fp, EV_NS(GetName()));
                        head_print = TRUE;
                    }
                    if (header_type == EVC_HEADER_ON || header_type == EVC_HEADER_ON_ERROR)
                    {
                        ev_TesterResource resource = evX_GetResource(tc);
                        ev_TesterResourceType resourceType = evX_GetResourceType(resource);
                        std::string instrName = evX_ResourceTypeName(resourceType);

                        fprintf(fp, "\t   Slot Channel %s of instrument %s assigned to following pins at the following sites:\n"
                                "\t\t  Pin\t\t Site\n", tc, instrName.c_str());
                        fprintf(fp, "\t %s", chanlist.str().c_str());
                    }
                }
            } // check each tester channels per connection
            if (missingResource)          //	at least one missing resource previously reported
            {
                fprintf(fp, "\n");
                foundError++;
                siteError = true;
            }
            if (prefixes.size() > 1)
            {
                fprintf(fp, "\t   Multiple Tester Resource Prefixes for Pin  %s : ",
                        pin->GetPinName());
                for (auto prefixIter = prefixes.begin(); prefixIter != prefixes.end(); prefixIter++)
                {
                    if (prefixIter != prefixes.begin())
                        fprintf(fp, ",   ");
                    fprintf(fp, "%s", prefixIter->c_str());
                }
                fprintf(fp, "\n");
                foundError++;
                siteError = true;
            }
            if (siteError)                //	at least one error reported for site so new-line
            {
                fprintf(fp, "\n");
            }
        } // check only per-site
    } // each pins
    if (nullPinTypes.empty() == false)
    {
        fprintf(fp, "\n\t NULL or invalid Pin Type found for Pins :   %s",  nullPinTypes[0].c_str());
        for (int pin = 1; pin < nullPinTypes.size(); pin++)
        {
            fprintf(fp, ",  %s", nullPinTypes[pin].c_str());
        }
        fprintf(fp, "\n");
        foundError++;
    }
    int theresnull = 0;             //	ReportNullTC(header_type);

    if (multHWTypes > 0)
    {
        fprintf(fp, "\n    Warning :: Digital Pins using multiple hardware types were found.\n");
    }

    if ((header_type == EVC_HEADER_ON || header_type == EVC_HEADER_ON_ERROR) && duplicates == 0 && theresnull == 0 && foundError == 0)
    {
        fprintf(fp, "\n    Active Adapterboard Validate Utility : PASSED\n");
    }
    else if (header_type == EVC_HEADER_ON || header_type == EVC_HEADER_ON_ERROR)
    {
        fprintf(fp, "\n    Active Adapterboard Validate failed for %s\n", EV_NS(GetName()));
    }

    return (duplicates || theresnull || foundError);
} // int Loadboard::ReportDupTC() const */

//------------------------------------------------------------------------------
void Loadboard::
SetMaxSite(int max_site)
{
    static ev_SiteNumber old_max;

    old_max = MaxSite;
    MaxSite = max_site;

    if (MaxSite < old_max)
    // Now we need to interrogate and update the site info
    // in EV_CURTP. This affects
    {
        ev_SiteInfo loaded = EV_CURTP->GetLoadedSites();
        for (ev_SiteNumber site = MaxSite + 1; site <= old_max; site++)
            loaded.RemoveSite(site);
    }
    if (MaxSite != old_max)
        EV_CURTP->GlobalUpdate(EV_LOADED_SITE_CHANGE);
}


//////////////////////////////////////////////////////////////////////
// Loadboard cal factors
int Loadboard::
AllocTCCalRow()
{
    int NextPos = NumTCCalRow();
    CalTesterChan.PreSize(NextPos);
    CalTesterChanNames.PreSize(NextPos);
    (void)CalRTD[NextPos];
    return (NextPos);
}

void Loadboard::
SetTCCalRowChan(int row, int tester_channel, const char *str)
{
    if (row >= 0)
    {
        CalTesterChan[row] = tester_channel;
        if (str)
            CalTesterChanNames[row].strcpy(str, BASE_SHARED_SHMINFO);
    }
}

void Loadboard::
SetTCCalRow(int row, const char *str)
{
    Expr *ee = AllocTCCalRowExpr(row);
    if (ee != NULL)
        ee->Change(str);
}

int Loadboard::
GetTCCalRowChan(int row) const
{
    if ((row >= 0) && (row < CalTesterChan.GetSize()))
        return (CalTesterChan[row]);
    return (-1);
}

const char* Loadboard::GetTCCalRowChanName(int row) const
{
    if ((row >= 0) && (row < CalTesterChanNames.GetSize()))
        return (CalTesterChanNames[row].dref());
    return (NULL);
}

const Expr* Loadboard::
GetTCCalRow(int row) const
{
    if ((row >= 0) && (row < CalRTD.GetSize()))
    {
        return (CalRTD[row].dref());
    }
    return (NULL);
}

Expr* Loadboard::
AllocTCCalRowExpr(int row)
{
    if (row >= 0)
    {
        Expr *ee = CalRTD[row].dref();
        if (ee == NULL)
        {
            ee = new(BASE_SYMBOL_SHMINFO)  Expr();
            ExprType temp("S");
            ee->FixType(temp);
            CalRTD[row] = *ee;
        }
        return (ee);
    }
    return (NULL);
}

void Loadboard::
DeleteTCCalRow(int row)
{
    if (row >= 0)
    {
        if (row < CalTesterChan.GetSize())
            CalTesterChan.Squeeze(row);
        if (row < CalTesterChanNames.GetSize())
        {
            if (!CalTesterChanNames[row].IsNull())
                CalTesterChanNames[row].free();
            CalTesterChanNames.Squeeze(row);
        }
        if (row < CalRTD.GetSize())
        {
            ZapTCCalRow(row);
            CalRTD.Squeeze(row);
        }
    }
}

void Loadboard::
ZapTCCalRowChan(int row)
{
    if ((row >= 0) && (row < CalTesterChan.GetSize()))
        CalTesterChan.Zap(row);
    if ((row >= 0) && row < CalTesterChanNames.GetSize())
    {
        if (!CalTesterChanNames[row].IsNull())
            CalTesterChanNames[row].free();
        CalTesterChanNames.Zap(row);
    }
}

void Loadboard::
ZapTCCalRow(int row)
{
    if ((row >= 0) && (row < CalRTD.GetSize()))
    {
        Expr *ee = CalRTD[row].dref();
        if (ee != NULL)
            delete ee;
        CalRTD.Zap(row);
    }
}

int Loadboard::
NumTCCalRow() const
{
    int num_tc = CalTesterChan.LargestDefined() + 1;
    int num_ee = CalRTD.LargestDefined() + 1;
    return ((num_ee > num_tc) ? num_ee : num_tc);
}

bool Loadboard::
GetValidCalFactor(int tc, double& offset) const
{
    int row = CalTesterChan.FindValue(tc);
    if ((row >= 0) && (row < CalRTD.GetSize()) && (row < CalTesterChan.GetSize()))
    {
        Expr *ee = CalRTD[row].dref();
        if (ee != NULL)
        {
            offset = ee->GetValue();
            return (true);
        }
    }
    offset = 0.0;
    return (false);
}

void Loadboard::
SetCalFactors(const int tc, const float offset)
{
    int row = CalTesterChan.FindValue(tc);
    std::string pinName;
    if (row < 0)
    {
        row = AllocTCCalRow();
        pinName = evX_ResourceName((ev_TesterResource)tc);
    }
    char val[100];
    snprintf(val, 100, "%gS", offset);
    SetTCCalRowChan(row, tc, pinName.c_str());
    SetTCCalRow(row, val);
}

//////////////////////////////////////////////////////////////////////
// Serialization maps
UTL_SerMap* Loadboard::GetSerMap(int index) const
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);
    if (index >= 0 && index < NumOfSerMaps())
        return (SerMaps[index].dref());
    return (NULL);
}


UTL_SerMap* Loadboard::GetSerMap(const char *sermapName) const
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);
    int numSerMaps = NumOfSerMaps();
    for (int index = 0; index < numSerMaps; index++)
    {
        UTL_SerMap *sermap = SerMaps[index].dref();
        if (sermap)
        {
            const char *name = sermap->GetName();
            if (sermapName && name)
            {
                if (strcmp(sermapName, name) == 0)
                    return (sermap);
            }
        }
    }
    return (NULL);
}

UTL_SerMap* Loadboard::GetSerMapAndId(const char *sermapName, int& id) const
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);
    int numSerMaps = NumOfSerMaps();
    for (int index = 0; index < numSerMaps; index++)
    {
        UTL_SerMap *sermap = SerMaps[index].dref();
        if (sermap)
        {
            if (strcmp(sermapName, sermap->GetName()) == 0)
            {
                id = index;
                return (sermap);
            }
        }
    }
    id = -1;
    return (NULL);
}



UTL_SerMap* Loadboard::InsertSerMap(int index, UTL_SerMap *sermap)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);

    UTL_SerMap *newSerMap = NULL;
    if (index >= 0)
    {
        if (sermap == NULL)
        {
            // create a new SerMap
            newSerMap = new(BASE_SYMBOL_SHMINFO) UTL_SerMap(*this);
        }
        else
        {
            // we were handed a sermap; this mean it was created it from
            // tool, or handed over from copy/cut/paste
            Loadboard *parentSM = (Loadboard *)sermap->GetParent();
            // if Copy,cut or create from new then sermap is already construct
            if (this == parentSM)
            {
                newSerMap = sermap;
            }
            else // if paste, need to construct the same sermap obj with newName
            {
                // Search if *this object have any sermap with same sermap name
                const char *smName = sermap->GetName();
                EV_String newName(smName);
                int counter = 1;
                bool found = false;
                while (!found)
                {
                    // sermap name not found in lbObj
                    if (this->GetSerMap(newName) == NULL)
                    {
                        found = true;
                        break;
                    }
                    newName.sprintf("%s_%d", smName, counter++);
                }
                // Make a copy before insert
                newSerMap = new(BASE_SYMBOL_SHMINFO) UTL_SerMap(*sermap, *this, newName);
            }
        }
        if (newSerMap)
        {
            if (index < NumOfSerMaps())
                SerMaps.Skootch(index);
            SerMaps[index] = newSerMap;
            Notify(EV_INTERTOOL, STRUCTURE_CHANGED);
        }
    }
    return (newSerMap);

}

UTL_SerMap* Loadboard::AppendSerMap(UTL_SerMap *sermap)
{
    return (InsertSerMap(NumOfSerMaps(), sermap));
}

void Loadboard::DeleteSerMap(int index)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);

    UTL_SerMap *sermap = GetSerMap(index);
    if (sermap)
    {
        SerMaps.Squeeze(index);
        delete sermap;
        Notify(EV_INTERTOOL, STRUCTURE_CHANGED);
    }
}


int Loadboard::NumOfSerMaps() const
{
    return (SerMaps.LargestDefined() + 1);
}

