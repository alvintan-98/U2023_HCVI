////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2003
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Brian D.Paulson (brianp)
// Module:      aio_PatternDebug.cxx
// Created:     4 23, 2003
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              04/23/03       Initial implementation by brianp
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

// #include "aio.hxx"
// #include "include/object_load.hxx"
// #include "aio.tab.h"
#include "BaseSymbolLoadVisitor.h"
#include "ObjectProcessorUtils.h"
#include "ProgramDataObjectFactory.h"
#include "program_data/PatternDebug.h"
#include "include/PatternDebug.hxx"
using namespace std;
using namespace stgcore;
using namespace stgcore::ObjectProcessor;

// Register the GetPatternDebug function (which takes a PatternDebug BaseSymbol object as input and
// outputs a ProgramData::PatternDebug object) with the central dispatcher.
std::shared_ptr<ProgramData::PatternDebug> GetPatternDebug(const BaseSymbol* object);
namespace {
    RegisterFactoryFunction registerPatternDebug(EV_PATTERN_DEBUG, GetPatternDebug);
}


static char evAttrStrBuff[128];
// static int  evPrintAttr(EVD_SetupAttribute attr, boolean Space = FALSE)
// {
//     int offs = 0;
//     if (Space)
//         evAttrStrBuff[offs++] = 'S';
//     const char* pattr = EVD_SetupAttributeToName(attr, TRUE);
//     int         len   = (pattr != NULL) ? strlen(pattr) : 0;
//     if (len > 1)
//     {
//         for (int ii = 1; ii < len; ii++)
//             evAttrStrBuff[offs++] = pattr[ii];
//     }
//     evAttrStrBuff[offs++] = '\0';
//     return offs - 1;
// }


EVD_SetupAttribute getAttributes(std::string attributes, bool& precedingSpece)
{
    int attrs      = EVD_AttrNone;
    precedingSpece = false;

    std::vector<std::string> tokens;
    std::stringstream        check1(attributes);
    std::string              intermediate;

    while (getline(check1, intermediate, ':'))
    {
        tokens.push_back(intermediate);
    }

    for (std::vector<std::string>::iterator attrIter = tokens.begin(); attrIter != tokens.end(); attrIter++)
    {
        switch (attrIter->c_str()[0])
        {
        case 'H': attrs |= EVD_AttrHidden; break;
        case 'F': attrs |= EVD_AttrOnFail; break;
        case 'S': precedingSpece = true; break;
        case 'B': attrs |= EVD_AttrBus; break;
        }
    }
    return (EVD_SetupAttribute)attrs;
}

void BaseSymbolLoadVisitor::visit(const ProgramData::PatternDebug& programDataPatternDebug)
{
    if (object->GetType() != EV_PATTERN_DEBUG)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    EVO_PatternDebug* patternDebug = static_cast<EVO_PatternDebug*>(object);

    if (patternDebug == nullptr)
        return;

    patternDebug->SetLoaded();

    std::map<ProgramData::PatternDebug_ColumnType, EVD_SetupColTypes> colTypes;
    colTypes[ProgramData::PatternDebug_ColumnType::Count]            = EVD_ShowCount;
    colTypes[ProgramData::PatternDebug_ColumnType::Vector]           = EVD_ShowVector;
    colTypes[ProgramData::PatternDebug_ColumnType::LineNo]           = EVD_ShowEVOLine;
    colTypes[ProgramData::PatternDebug_ColumnType::Label]            = EVD_ShowLabel;
    colTypes[ProgramData::PatternDebug_ColumnType::Pins]             = EVD_ShowPins;
    colTypes[ProgramData::PatternDebug_ColumnType::WFTRef]           = EVD_ShowWFTRef;
    colTypes[ProgramData::PatternDebug_ColumnType::MicroInstruction] = EVD_ShowUInst;
    colTypes[ProgramData::PatternDebug_ColumnType::PinReferencs]     = EVD_ShowPinRefs;
    colTypes[ProgramData::PatternDebug_ColumnType::SyncRefs]         = EVD_ShowEvent;
    colTypes[ProgramData::PatternDebug_ColumnType::Comment]          = EVD_ShowComment;
    colTypes[ProgramData::PatternDebug_ColumnType::Period]           = EVD_ShowPeriod;
    colTypes[ProgramData::PatternDebug_ColumnType::Pattern]          = EVD_ShowPatName;
    colTypes[ProgramData::PatternDebug_ColumnType::Time]             = EVD_ShowCTime;

    // Transfer base object properties to base symbol
    LoadBaseSymbol(programDataPatternDebug, patternDebug);


    for (auto&& setup : programDataPatternDebug.setups)
    {
        std::string setupName;
        if (setup->name)
            setupName = *setup->name;
        EVD_SMSetupDef* SMsetup = patternDebug->AllocSetup(setupName.c_str());
        if (SMsetup != NULL)
        {
            int numColumns = 0;
            for (auto&& blockC : setup->blocks)
                numColumns += blockC->displayColumns.size();
            int columnIndex = 0;
            SMsetup->createColmuns(numColumns);
            SMsetup->SetHeaderHeight(*setup->headerHeight);
            int numSegments = setup->blocks.size();
            SMsetup->setNumSegments(numSegments);
            int segmentIndex = 0;
            for (auto&& block : setup->blocks)
            {
                int         segmentId = 0;
                std::string segmentName;
                if (block->segmentName)
                {
                    segmentName = *block->segmentName;
                    segmentId   = EV_CURTP->Stage2()->GetDomainId(segmentName.c_str(), -1);
                }
                for (auto&& dispColumn : block->displayColumns)
                {
                    EVD_SMSetupColumn_t columnData;
                    columnData.Type           = colTypes[*dispColumn->type];
                    columnData.Seg            = segmentId;
                    columnData.Width          = *dispColumn->width;
                    columnData.ScrollPosition = 0;
                    if (dispColumn->scrollPosition)
                        columnData.ScrollPosition = *dispColumn->scrollPosition;
                    bool        precedingSpace = false;
                    std::string attributes;
                    if (dispColumn->attributes)
                        attributes = *dispColumn->attributes;

                    columnData.Attribute = getAttributes(attributes, precedingSpace);
                    columnData.PinId     = segmentIndex;
                    SMsetup->setColumnData(columnIndex, segmentId, columnData);
                    columnIndex++;
                }

                int numPins  = 0;
                int numBuses = 0;
                for (auto&& dispPinInfoNP : block->pinsUsed)
                {
                    int pinsPerRec = 1;
                    if (dispPinInfoNP->busPins.size() > 0)
                    {
                        pinsPerRec = dispPinInfoNP->busPins.size();
                        numBuses++;
                    }
                    numPins += pinsPerRec;
                }
                SMsetup->defineNumPins(segmentIndex, numPins);

                int pinIndex = 0;
                int busIndex = 0;
                for (auto&& dispPinInfo : block->pinsUsed)
                {
                    int numPins = 1;
                    if (dispPinInfo->busPins.size() > 0)
                    {
                        // add bus pins
                        std::string busName;
                        busName = *dispPinInfo->name;
                        SMsetup->addBusName(segmentIndex, busIndex, busName.c_str());
                        bool precedingSpace = false;

                        int         numBusPins = dispPinInfo->busPins.size();
                        int         busPinBit  = numBusPins - 1;
                        std::string attributes;
                        if (dispPinInfo->attributes)
                            attributes = *dispPinInfo->attributes;
                        EVD_SetupAttribute attribute = getAttributes(attributes, precedingSpace);

                        for (auto&& busPin : dispPinInfo->busPins)
                        {

                            EVD_SetupPinrec_t busPinData;
                            busPinData.Init();
                            std::string pinName;
                            pinName                    = *busPin->name;
                            EV_Pgid pgid               = EV_Pgid::NameToPin(pinName.c_str());
                            busPinData.Pgid            = (int)pgid;
                            busPinData.BusWord         = busPinBit >> 2;
                            busPinData.BusBit          = busPinBit;
                            busPinData.BusNum          = busIndex + 1;
                            busPinData.PreceedingSpace = precedingSpace;
                            std::string attributes;
                            if (busPin->attributes)
                                attributes = *busPin->attributes;

                            busPinData.Attribute = getAttributes(attributes, precedingSpace);

                            SMsetup->setPinData(segmentIndex, pinIndex, busPinData);
                            pinIndex++;
                            precedingSpace = false;
                            busPinBit--;
                        }
                    }
                    else
                    {
                        EVD_SetupPinrec_t pinData;
                        pinData.Init();
                        bool        precedingSpace = false;
                        std::string pinName;
                        pinName = *dispPinInfo->name;

                        EV_Pgid pgid = EV_Pgid::NameToPin(pinName.c_str());
                        pinData.Pgid = (int)pgid;
                        std::string attributes;
                        if (dispPinInfo->attributes)
                            attributes = *dispPinInfo->attributes;
                        pinData.Attribute       = getAttributes(attributes, precedingSpace);
                        pinData.PreceedingSpace = precedingSpace;
                        SMsetup->setPinData(segmentIndex, pinIndex, pinData);
                        pinIndex++;
                    }
                }
                segmentIndex++;
            }
        }
    }
}


std::string getSMAttributes(EVD_SetupAttribute attr, boolean Space = FALSE)
{
    std::string attrs;
    if (Space)
        attrs += std::string("S");
    if ((attr & EVD_AttrHidden) == EVD_AttrHidden)
        attrs += std::string("H");
    if ((attr & EVD_AttrOnFail) == EVD_AttrOnFail)
        attrs += std::string("F");
    if ((attr & EVD_AttrBus) == EVD_AttrBus)
        attrs += std::string("B");
    return attrs;
}

std::shared_ptr<ProgramData::PatternDebug> GetPatternDebug(const BaseSymbol* object)
{
    tr_check_shm_sem_c                         CheckShm(__FILE__, __LINE__);
    std::shared_ptr<ProgramData::PatternDebug> rval = std::shared_ptr<ProgramData::PatternDebug>(new ProgramData::PatternDebug());

    // verify passed in object is expected type
    if (!object || object->GetType() != EV_PATTERN_DEBUG)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    SaveBaseSymbol(object, *rval); // transfer base object fields from BaseSymbol to ProgramData object
    const EVO_PatternDebug* SMpatDebug = static_cast<const EVO_PatternDebug*>(object);

    // Add get code here

    std::map<EVD_SetupColTypes, ProgramData::PatternDebug_ColumnType> convertColTypes;
    convertColTypes[EVD_ShowCount]   = ProgramData::PatternDebug_ColumnType::Count;
    convertColTypes[EVD_ShowVector]  = ProgramData::PatternDebug_ColumnType::Vector;
    convertColTypes[EVD_ShowEVOLine] = ProgramData::PatternDebug_ColumnType::LineNo;
    convertColTypes[EVD_ShowLabel]   = ProgramData::PatternDebug_ColumnType::Label;
    convertColTypes[EVD_ShowPins]    = ProgramData::PatternDebug_ColumnType::Pins;
    convertColTypes[EVD_ShowWFTRef]  = ProgramData::PatternDebug_ColumnType::WFTRef;
    convertColTypes[EVD_ShowUInst]   = ProgramData::PatternDebug_ColumnType::MicroInstruction;
    convertColTypes[EVD_ShowPinRefs] = ProgramData::PatternDebug_ColumnType::PinReferencs;
    convertColTypes[EVD_ShowEvent]   = ProgramData::PatternDebug_ColumnType::SyncRefs;
    convertColTypes[EVD_ShowComment] = ProgramData::PatternDebug_ColumnType::Comment;
    convertColTypes[EVD_ShowPeriod]  = ProgramData::PatternDebug_ColumnType::Period;
    convertColTypes[EVD_ShowPatName] = ProgramData::PatternDebug_ColumnType::Pattern;
    convertColTypes[EVD_ShowCTime]   = ProgramData::PatternDebug_ColumnType::Time;

    int num_setups = SMpatDebug->NumSetups();
    for (int ii = 0; ii < num_setups; ii++)
    {
        const EVD_SMSetupDef* Def = SMpatDebug->GetSetup(ii);
        if (Def != NULL)
        {
            ProgramData::PatternDebug_Setup setup;
            const char*                     name = Def->GetName();
            if (name != NULL)
                setup.name = std::string(name);
            int hdrHeight = Def->GetHeaderHeight();
            if (hdrHeight > 0)
                setup.headerHeight = hdrHeight;

            int                              ncols     = Def->NumColumns();
            EVD_SMSetupColumn_t*             Cols      = (EVD_SMSetupColumn_t*)Def->GetColumns().GetArray();
            int                              ref_seg   = -1;
            int                              st_len    = 0;
            int                              num_pinfo = 0;
            int                              pinfo_index = 0;
            std::vector<EVD_SMSetupPinDef*>  pinfo_array;
            ProgramData::PatternDebug_Block* block = NULL;

            for (int col = 0; col <= ncols; col++)
            {
                ProgramData::PatternDebug_Column column;

                // if all colmuns done for single segment, or moving to next segment add pins for the segment
                if ((col == ncols) || (ref_seg != Cols[col].Seg))
                {
                    if (block == NULL)
                        block = new ProgramData::PatternDebug_Block();

                    while (pinfo_index < num_pinfo)
                    {
                        EVD_SMSetupPinDef* pinfo = pinfo_array[pinfo_index++];
                        if (pinfo != NULL)
                        {
                            int npins = pinfo->NumPins();
                            if (npins > 0)
                            {
                                boolean                             NoComma    = TRUE;
                                EVD_SetupPinrec_t*                  PP         = (EVD_SetupPinrec_t*)pinfo->GetPinInfo().GetArray();
                                int                                 pn_len     = 0;
                                int                                 ref_bus    = 0;
                                ProgramData::PatternDebug_PinOrBus* pinBusData = NULL;

                                for (int pin = 0; pin <= npins; pin++)
                                {

                                    int new_bus = (pin < npins) ? PP[pin].BusNum : 0;
                                    if (new_bus != ref_bus)
                                    {
                                        if (pinBusData != NULL)
                                        {
                                            block->pinsUsed.push_back(*pinBusData);
                                            delete pinBusData;
                                            pinBusData = NULL;
                                        }
                                        // this is a bus
                                        ref_bus              = new_bus;
                                        const char* bus_name = (ref_bus > 0) ? pinfo->GetBusNames().GetName(ref_bus-1) : NULL;
                                        if (bus_name != NULL)
                                        {
                                            pinBusData             = new ProgramData::PatternDebug_PinOrBus();
                                            pinBusData->name       = std::string(bus_name);
                                            std::string attributes = getSMAttributes(PP[pin].Attribute, PP[pin].PreceedingSpace);
                                            if (!attributes.empty())
                                                pinBusData->attributes = attributes;
                                        }
                                        else
                                            ref_bus = 0;
                                    }
                                    EV_Pgid pgid = (pin < npins) ? EV_Pgid(PP[pin].Pgid) : EV_Pgid();
                                    if (pgid.IsPin())
                                    {
                                        const char* pname = pgid.GetName();
                                        if (pname != NULL)
                                        {
                                            std::string attributes = getSMAttributes(PP[pin].Attribute, PP[pin].PreceedingSpace);
                                            if (ref_bus < 1)
                                            {
                                                ProgramData::PatternDebug_PinOrBus pinOrBus;
                                                pinOrBus.name = std::string(pname);

                                                // this is a stand alone pin (not part of a bus)
                                                if (!attributes.empty())
                                                    pinOrBus.attributes = attributes;
                                                block->pinsUsed.push_back(pinOrBus);
                                            }
                                            else
                                            {
                                                // this is a bus pin
                                                ProgramData::PatternDebug_Pin patBusPin;
                                                patBusPin.name = std::string(pname);
                                                if (!attributes.empty())
                                                    pinBusData->attributes = attributes;
                                                pinBusData->busPins.push_back(patBusPin);
                                            }
                                        }
                                    }
                                }

                                if (block != NULL)
                                {
                                    setup.blocks.push_back(block);
                                    delete block;
                                    block = NULL;
                                }
                            }
                        }
                    }

                    if (col < ncols)
                    {

                        ref_seg = Cols[col].Seg;
                        if (ref_seg > 0)
                        {
                            if (block == NULL)
                                block = new ProgramData::PatternDebug_Block();

                            EVP_DomainId domainId(ref_seg);
                            const char*  seg_name = domainId.GetDomainName();
                            if ((seg_name != NULL) && (strlen(seg_name)))
                                block->segmentName = std::string(seg_name);
                        }
                    }
                }
                if (col < ncols)
                {

                    ProgramData::PatternDebug_ColumnType colType = convertColTypes[Cols[col].Type];
                    column.type                                  = colType;
                    if (Cols[col].Type == EVD_ShowPins)
                    {
                        int pin_loc = Cols[col].PinId;
                        if ((pin_loc >= 0) && (pin_loc < Def->GetPins().GetSize()))
                        {
                            EVD_SMSetupPinDef* pinfo = Def->GetPins()[pin_loc].dref();
                            if (pinfo != NULL)
                            {
                                pinfo_array.push_back(pinfo);
                                num_pinfo++;
                            }
                        }
                    }
                    std::string attributes = getSMAttributes(Cols[col].Attribute);
                    if (!attributes.empty())
                        column.attributes = attributes;
                    if (Cols[col].Width > 0)
                        column.width = Cols[col].Width;
                    if (Cols[col].ScrollPosition > 0)
                        column.scrollPosition = Cols[col].ScrollPosition;
                    block->displayColumns.push_back(column);
                }
            }
            rval->setups.push_back(setup);
        }
    }

    return rval;
}
#ifdef LEGACY_ASCII

// TODO: We are going to need to rewrite this object because it does not properly parse
// into a simple container object
// #ifdef ASC1II_READER
#if ASCII_READER
// #include "PatternDebug.h"
EVA_PatternDebug::EVA_PatternDebug()
    : EVA_Object(EV_PATTERN_DEBUG)
{
    // createMetaPointer<LTXC::Meta::Objects::PatternDebug>();
}
EVA_PatternDebug::~EVA_PatternDebug() {}
#endif

// #include "CodedString.hxx"


#if 0
void EVA_PatternDebug::SetType(EVD_SetupColTypes type)
{
    Type = type;
}

//------------------------------------------------------------------------------

void EVA_PatternDebug::
    AddSetup(char* name)
{
    if (name != NULL)
    {
        SetupNames.insert_pointer_address(NumSetups, name);
        Setups.insert_pointer_address(NumSetups, new EVD_SetupDef);
        OpenBus = CurrentSeg = NumPinColSetup = CurrentPinColPerSetupIndex = 0; // Init the PinColPerSetup from start
        CurrentPinCol                                                      = -1;
        OpenBusAttribute                                                   = EVD_AttrNone;
        NumSetups++;
    }
}

void EVA_PatternDebug::
    StartOfPins()
{
    if (CurrentPinColPerSetupIndex < NumPinColSetup)
    {
        CurrentPinCol = PinColPerSetup[CurrentPinColPerSetupIndex++];
    }
    else
    {
        CurrentPinCol = -1;
    }
}

static EVD_SetupAttribute evMakeAttr(const char* str, boolean* Space = NULL)
{
    EVD_SetupAttribute ret = EVD_AttrNone;
    if (Space != NULL)
        *Space = FALSE;
    if (str != NULL)
    {
        int len = strlen(str);
        for (int ii = 0; ii < len; ii++)
        {
            if (str[ii] == 'S')
            {
                if (Space != NULL)
                    *Space = TRUE;
            }
            else
            {
                for (int zz = 1; zz <= EVD_AttrGUI11; zz <<= 1)
                {
                    char CH = EVD_GetSetupAttributeName(EVD_SetupAttribute(zz), TRUE);
                    if (str[ii] == CH)
                    {
                        ret = EVD_SetupAttribute(ret | zz);
                        break;
                    }
                }
            }
        }
    }
    return ret;
}


/* This is a hack to deal with the enum rules in the parser. These
   rules will gulp up the colon and possibly the attr field into
   the name field. The yacc rules were put together to put the
   combination of both name and attr in a signle field into the
   attr field and to NULL the name field. The yacc will also put
   a combination of the name and colon into the name field but
   the attr field will be NULL under that condition. */

static boolean evFixParseHack(char*& name, char*& attr)
{
    if (name == NULL)
    {
        if (attr != NULL)
        {
            char* colon = strchr(attr, ':');
            if (colon != NULL)
            {
                *colon = '\0';
                name   = attr;
                attr   = colon + 1;
                return TRUE;
            }
        }
    }
    else if (attr == NULL)
    {
        char* colon = strchr(name, ':');
        if (colon != NULL)
            *colon = '\0';
    }
    return FALSE;
}

void EVA_PatternDebug::
    SetHeaderHeight(int num)
{
    if (NumSetups > 0)
    {
        EVD_SetupDef* Def = Setups[NumSetups - 1];
        if (Def != NULL)
            Def->SetHeaderHeight(num);
    }
}

void EVA_PatternDebug::
    AddColumn(char* tname, char* attr, int width, int scroll_pos)
{
    boolean HackFix = evFixParseHack(tname, attr);
    if ((NumSetups > 0) && (tname != NULL))
    {
        EVD_SetupDef* Def = Setups[NumSetups - 1];
        if (Def != NULL)
        {
            int ii   = 0;
            int pick = -1;
            for (ii = 0; ii < EVD_MaxSetupType; ii++)
            {
                if (strcmp(EVD_SetupColTypesToAsciiName(EVD_SetupColTypes(ii)), tname) == 0)
                {
                    pick = ii;
                    break;
                }
            }
            if (pick >= 0)
            {
                int pos = Def->InsertColumn(EVD_SetupColTypes(pick), CurrentSeg);
                if (pick == EVD_ShowPins)
                    PinColPerSetup[NumPinColSetup++] = pos;
                EVD_SetupColumn_t* Cols = Def->GetColumns(FALSE);
                if ((pos >= 0) && (Cols != NULL))
                {
                    if (attr != NULL)
                    {
                        Cols[pos].Attribute = evMakeAttr(attr);
                        if (HackFix == FALSE)
                            delete attr;
                    }
                    if (width > 0)
                        Cols[pos].Width = width;
                    if (scroll_pos > 0)
                        Cols[pos].ScrollPosition = scroll_pos;
                }
            }
        }
        delete[] tname;
    }
}

void EVA_PatternDebug::
    AddColumn(char* attr, int width, int scroll_pos)
{
    char buf[128];
    strcpy(buf, EVD_SetupColTypesToAsciiName(Type));
    AddColumn(buf, attr, width, scroll_pos);
}

int EVA_PatternDebug::
    AddPin(char* name, char* attr)
{
    int     pos     = -1;
    boolean HackFix = evFixParseHack(name, attr);
    if ((NumSetups > 0) && (name != NULL))
    {
        EVD_SetupDef* Def = Setups[NumSetups - 1];
        if (Def != NULL)
        {
            int                ncols = Def->NumColumns(FALSE);
            EVD_SetupColumn_t* Cols  = Def->GetColumns(FALSE);
            if ((Cols != NULL) && (CurrentPinCol > 0) && (CurrentPinCol < ncols) && (Cols[CurrentPinCol].PinDef != NULL))
            {
                EVD_SetupPinDef* PD  = Cols[CurrentPinCol].PinDef;
                EVO_Pin*         Pin = (EVO_Pin*)TR_FindSymbol(name, EV_PIN);
                if (Pin != NULL)
                {
                    EV_Pgid pgid = Pin->GetPinNumber();
                    if (pgid.IsPin())
                    {
                        pos = PD->InsertPin(pgid);
                        if (pos >= 0)
                        {
                            EVD_SetupPinrec_t* Pins = PD->GetPins(FALSE);
                            if ((attr != NULL) && (Pins != NULL))
                            {
                                boolean Space       = FALSE;
                                Pins[pos].Attribute = evMakeAttr(attr, &Space);
                                if (Space)
                                    Pins[pos].PreceedingSpace = TRUE;
                                if (HackFix == FALSE)
                                    delete attr;
                            }
                        }
                    }
                }
            }
        }
        delete[] name;
    }
    return (pos);
}

void EVA_PatternDebug::
    SetSegment(char* seg)
{
    if (seg != NULL)
    {
        // CurrentSeg = seg;
        CurrentSeg = EV_CURTP->Stage2()->GetDomainId(seg, 0);
        delete seg;
    }
}

void EVA_PatternDebug::
    AddBus(char* name, char* attr)
{
    boolean HackFix = evFixParseHack(name, attr);
    if ((NumSetups > 0) && (name != NULL))
    {
        EVD_SetupDef* Def = Setups[NumSetups - 1];
        if (Def != NULL)
        {
            int                ncols = Def->NumColumns(FALSE);
            EVD_SetupColumn_t* Cols  = Def->GetColumns(FALSE);
            if ((Cols != NULL) && (CurrentPinCol > 0) && (CurrentPinCol < ncols) && (Cols[CurrentPinCol].PinDef != NULL))
            {
                EVD_SetupPinDef* PD = Cols[CurrentPinCol].PinDef;
                OpenBus             = PD->AllocateBus(name);
                if (OpenBus > 0)
                {
                    if (attr != NULL)
                    {
                        boolean Space    = FALSE;
                        OpenBusAttribute = evMakeAttr(attr, &Space);
                        if (HackFix == FALSE)
                            delete attr;
                    }
                }
            }
        }
        delete name;
    }
}

int EVA_PatternDebug::
    AddBusPin(char* name, char* attr)
{
    int pos = AddPin(name, attr);
    if ((pos >= 0) && (OpenBus > 0))
    {
        if (NumSetups > 0)
        {
            EVD_SetupDef* Def = Setups[NumSetups - 1];
            if (Def != NULL)
            {
                int                ncols = Def->NumColumns(FALSE);
                EVD_SetupColumn_t* Cols  = Def->GetColumns(FALSE);
                if ((Cols != NULL) && (CurrentPinCol > 0) && (CurrentPinCol < ncols) && (Cols[CurrentPinCol].PinDef != NULL))
                {
                    EVD_SetupPinDef* PD = Cols[CurrentPinCol].PinDef;
                    PD->InsertBusPin(pos, OpenBus, 9999); // 9999 is arbit number, to always add pins at end
                    if (OpenBusAttribute != EVD_AttrNone)
                    {
                        PD->SetBusBits(pos, OpenBusAttribute);
                    }
                }
            }
        }
    }
    return (pos);
}

void EVA_PatternDebug::
    CloseBus()
{
    if (OpenBus > 0)
    {
        OpenBus          = 0;
        OpenBusAttribute = EVD_AttrNone;
    }
}
#endif

boolean EVA_PatternDebug::
    Load(void)
{


    if (GetShmAddr() != NULL)
        return TRUE;

    EVO_PatternDebug* dbg = NULL;

    if (GetName() != NULL)
    {
        EVO_PatternDebug* an_obj = (EVO_PatternDebug*)TR_FindSymbol(GetName(), GetObjType());
        if (an_obj == NULL)
            return FALSE;

        boolean              request = FALSE;
        boolean              overlay = FALSE;
        InternalObjectValue* iov
            = ObjectProcess::RequestOverlay(an_obj, request, overlay);
        if (request && overlay)
        {
            an_obj->Destruct(TRUE); // LTXtr11686 - add new overlay flag
            an_obj = new (BASE_SHMINFO) EVO_PatternDebug(GetName());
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
        dbg = an_obj;
    }
    else
    {
        TR_DEBUG0(EV_OBJLOAD, BIT_13, FALSE, "\tMaking new EVO_PatternDebug");
        dbg = new (BASE_SHMINFO) EVO_PatternDebug();
        TR_DEBUG1(EV_OBJLOAD, BIT_13, FALSE, "\tNew name is %s", GetName());
    }

    tr_assert(dbg != NULL);
    SetShmAddr(dbg);

    if (GetAioPath() != NULL)
        dbg->PutAioPathName(GetAioPath());
    if (GetAioFile() != NULL)
        dbg->PutAioFileName(GetAioFile());

    CodedString buf;
    if (GetComment() != NULL)
    {
        TR_DEBUG1(EV_OBJLOAD, BIT_13, FALSE, "\tPuting in comment %s", GetComment());
        dbg->PutComment(buf.GetDecodeString(GetComment()));
    }
    if (GetFlavorFilter() != NULL)
        dbg->PutFlavorFilter(GetFlavorFilter());

    // Implement on the loading of the rest of member data.
    // Please revise the above on the creation

    // for (int ii = 0; ii < NumSetups; ii++)
    // {
    //     if (SetupNames[ii] != NULL)
    //     {
    //         EVD_SMSetupDef* Def = dbg->AllocSetup(SetupNames[ii]);
    //         if (Def != NULL)
    //         {
    //             Def->SetName(SetupNames[ii]);
    //             if (Setups[ii] != NULL)
    //                 Def->Init(*Setups[ii]);
    //         }
    //     }
    // }

    return TRUE;
} // EVA_PatternDebug::Load */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~


static int evNumLen(int num)
{
    int abs_num = (num < 0) ? -num : num;
    int comp    = 1000000000;
    for (int ii = 10; ii > 1; ii--)
    {
        if (comp < abs_num)
            return (num < 0) ? ii + 1 : ii;
        comp /= 10;
    }
    return 1;
}


void EVO_PatternDebug::
    Save__vtl(FILE* fp, int indent)
{

    if ((fp == NULL) && (Status_NeedSave() == FALSE))
        return;

    EVResource KeyWord(EV_KEYWORD);

    fprintf(fp, "%s %s {\n", EV_NS(ev_GetAsciiTypeStr(GetType())),
            EV_NS(GetName()));

    const char* comment = BaseSymbol::GetComment();
    if (comment && comment[0])
    {
        CodedString buf;
        fprintf(fp, "%s%s = \"%s\";\n",
                EV_NS(Indent(indent)),
                EV_NS(MAKE_KEYWORD(EVA_COMMENT)),
                EV_NS(buf.GetEncodeString(comment)));
    } // if

    int num_setups = NumSetups();
    for (int ii = 0; ii < num_setups; ii++)
    {
        EVD_SMSetupDef* Def = GetSetup(ii);
        if (Def != NULL)
        {
            const char* name = Def->GetName();
            if ((name != NULL) && (strlen(name)))
            {
                fprintf(fp, "%s%s %s {\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_SETUP)), name);
                int hdr = Def->HdrHeight;
                if (hdr > 0)
                    fprintf(fp, "%s%s = %d;\n", EV_NS(Indent(indent + 2)), EV_NS(MAKE_KEYWORD(EVA_HDR_HEIGHT)), hdr);
                int                  ncols     = Def->NumColumns();
                EVD_SMSetupColumn_t* Cols      = (EVD_SMSetupColumn_t*)Def->Columns.GetArray();
                int                  ref_seg   = -1;
                int                  st_len    = 0;
                int                  num_pinfo = 0;
                int                  pinfo_index = 0;
                EVD_SMSetupPinDef*   pinfo_array[MAX_PINFO_PER_BLOCK];
                for (int col = 0; col <= ncols; col++)
                {
                    if ((col == ncols) || (ref_seg != Cols[col].Seg))
                    {
                        if (st_len > 0)
                            fprintf(fp, ";\n");
                        while (pinfo_index < num_pinfo)
                        {
                            EVD_SMSetupPinDef* pinfo = pinfo_array[pinfo_index++];
                            if (pinfo != NULL)
                            {
                                int npins = pinfo->NumPins();
                                if (npins > 0)
                                {
                                    boolean            NoComma = TRUE;
                                    EVD_SetupPinrec_t* PP      = (EVD_SetupPinrec_t*)pinfo->PinInfo.GetArray();
                                    int                pn_len  = 0;
                                    fprintf(fp, "%s%s ", EV_NS(Indent(indent + 3)), EV_NS(MAKE_KEYWORD(EVA_PINS_USED)));
                                    int ref_bus = 0;
                                    for (int pin = 0; pin <= npins; pin++)
                                    {
                                        int new_bus = (pin < npins) ? PP[pin].BusNum : 0;
                                        if (new_bus != ref_bus)
                                        {
                                            if (ref_bus > 0)
                                                fprintf(fp, " }");
                                            ref_bus              = new_bus;
                                            const char* bus_name = (ref_bus > 0) ? pinfo->BusNames.GetName(ref_bus) : NULL;
                                            int         blen     = (bus_name != NULL) ? strlen(bus_name) : 0;
                                            if (blen > 0)
                                            {
                                                int fplen = evPrintAttr(PP[pin].Attribute, PP[pin].PreceedingSpace);
                                                if (fplen > 0)
                                                {
                                                    if (pn_len < 1)
                                                        fprintf(fp, "%s:%s { ", bus_name, evAttrStrBuff);
                                                    else
                                                        fprintf(fp, ", %s:%s { ", bus_name, evAttrStrBuff);
                                                    pn_len += (blen + fplen + 5);
                                                }
                                                else
                                                {
                                                    if (pn_len < 1)
                                                        fprintf(fp, "%s { ", bus_name);
                                                    else
                                                        fprintf(fp, ", %s { ", bus_name);
                                                    pn_len += (blen + 4);
                                                }
                                                NoComma = TRUE;
                                            }
                                            else
                                                ref_bus = 0;
                                        }
                                        EV_Pgid pgid = (pin < npins) ? EV_Pgid(PP[pin].Pgid) : EV_Pgid();
                                        if (pgid.IsPin())
                                        {
                                            const char* pname = pgid.GetName();
                                            int         len   = (pname != NULL) ? strlen(pname) : 0;
                                            if (len > 0)
                                            {
                                                if (NoComma)
                                                    fprintf(fp, "%s", pname);
                                                else
                                                {
                                                    if (pn_len > 90)
                                                    {
                                                        fprintf(fp, ",\n%s%s", EV_NS(Indent(indent + 5)), pname);
                                                        pn_len = 4;
                                                    }
                                                    else
                                                        fprintf(fp, ", %s", pname);
                                                }
                                                pn_len += (len + 2);
                                                NoComma = FALSE;
                                                if (ref_bus < 1)
                                                {
                                                    int alen = evPrintAttr(PP[pin].Attribute, PP[pin].PreceedingSpace);
                                                    if (alen > 0)
                                                    {
                                                        fprintf(fp, ":%s", evAttrStrBuff);
                                                        pn_len += (alen + 1);
                                                    }
                                                }
                                            }
                                        }
                                    }
                                    fprintf(fp, ";\n");
                                }
                            }
                        }
                        if (ref_seg >= 0)
                            fprintf(fp, "%s}\n", EV_NS(Indent(indent + 2)));
                        if (col < ncols)
                        {
                            fprintf(fp, "%s%s {\n", EV_NS(Indent(indent + 2)), EV_NS(MAKE_KEYWORD(EVA_BLOCK)));
                            ref_seg = Cols[col].Seg;
                            st_len  = 0;
                            if (ref_seg > 0)
                            {
                                EVP_DomainId domainId(ref_seg);
                                const char*  seg_name = domainId.GetDomainName();
                                if ((seg_name != NULL) && (strlen(seg_name)))
                                    fprintf(fp, "%s%s = %s;\n", EV_NS(Indent(indent + 3)), EV_NS(MAKE_KEYWORD(EVA_SEGMENT_NAME)), seg_name);
                            }
                            fprintf(fp, "%s%s ", EV_NS(Indent(indent + 3)), EV_NS(MAKE_KEYWORD(EVA_DISPLAY)));
                        }
                    }
                    const char* ctype = (col < ncols) ? EVD_SetupColTypesToAsciiName(Cols[col].Type) : NULL;
                    if (ctype != NULL)
                    {
                        if (Cols[col].Type == EVD_ShowPins)
                        {
                            int pin_loc = Cols[col].PinId;
                            if ((pin_loc >= 0) && (pin_loc < Def->Pins.GetSize()))
                            {
                                EVD_SMSetupPinDef* pinfo = Def->Pins[pin_loc].dref();
                                if (pinfo != NULL)
                                {
                                    pinfo_array[num_pinfo++] = pinfo;
                                }
                            }
                        }
                        if (st_len < 1)
                            fprintf(fp, "%s", ctype);
                        else
                        {
                            if (st_len + (strlen(ctype)) > 90)
                            {
                                fprintf(fp, ",\n%s", EV_NS(Indent(indent + 5)));
                                st_len = 1;
                                fprintf(fp, "%s", ctype);
                            }
                            else
                                fprintf(fp, ", %s", ctype);
                        }
                        st_len += (strlen(ctype) + 2);
                        int alen = evPrintAttr(Cols[col].Attribute);
                        if (alen > 0)
                        {
                            fprintf(fp, ":%s", evAttrStrBuff);
                            st_len += (alen + 1);
                        }
                        if (Cols[col].Width > 0)
                        {
                            fprintf(fp, ":%d", Cols[col].Width);
                            st_len += (evNumLen(Cols[col].Width) + 1);
                            if (Cols[col].ScrollPosition > 0)
                            {
                                fprintf(fp, ":%d", Cols[col].ScrollPosition);
                                st_len += (evNumLen(Cols[col].ScrollPosition) + 1);
                            }
                        }
                    }
                }
                fprintf(fp, "%s}\n", EV_NS(Indent(indent + 1)));
            }
        }
    }

    fprintf(fp, "}\n");
} // EVO_PatternDebug::Save__vtl */
#endif
