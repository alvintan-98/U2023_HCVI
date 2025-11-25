//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
// #include "aio_memory_descriptor.hxx"
// #include <aio.tab.h>
#include "BaseSymbolLoadVisitor.h"
#include "ObjectProcessorUtils.h"
#include "ProgramDataObjectFactory.h"
#include "program_data/MemoryDescriptor.h"
#include "program_data/MemoryBitMap.h"
#include "converters/convertMemoryDescriptor.h"
#include "include/MemoryBitMap.hxx"

using namespace std;
using namespace stgcore;
using namespace stgcore::ObjectProcessor;

// Register the GetMemoryBitMap function (which takes a MemoryBitMap BaseSymbol object as input and
// outputs a ProgramData::MemoryBitMap object) with the central dispatcher.
std::shared_ptr<ProgramData::MemoryBitMap>     GetMemoryBitMap(const BaseSymbol* object);
std::shared_ptr<ProgramData::MemoryDescriptor> GetMemoryDescriptor(const BaseSymbol* object);
namespace {
    RegisterFactoryFunction registerMemoryBitMap(EV_MEMORY_BITMAP, GetMemoryBitMap);
    RegisterFactoryFunction registerMemoryDescriptor(EV_MEMORY_DESCRIPTOR, GetMemoryDescriptor);
}

EV_BitMapFlipRule convertFlipRuleToEnum(string flipRule)
{
    if (flipRule == "NoFlipping")
        return EV_BitMapFlipRule::EVM_NoFlipping;
    else if (flipRule == "Horizontal")
        return EV_BitMapFlipRule::EVM_FlipHorizontal;
    else if (flipRule == "Vertical")
        return EV_BitMapFlipRule::EVM_FlipVertical;
    else if (flipRule == "Complete")
        return EV_BitMapFlipRule::EVM_FullFlip;

    return EV_BitMapFlipRule::EVM_MaxFlipRule;
}

EV_BitMapRotateRule convertRotationRule(string rotationRule)
{
    if (rotationRule == "NoRotation")
        return EV_BitMapRotateRule::EVM_NoRotation;
    else if (rotationRule == "Right90")
        return EV_BitMapRotateRule::EVM_Rotate90;
    else if (rotationRule == "Right180")
        return EV_BitMapRotateRule::EVM_Rotate180;
    else if (rotationRule == "Left90")
        return EV_BitMapRotateRule::EVM_Rotate270;

    return EV_BitMapRotateRule::EVM_MaxRotateRule;
}

void BaseSymbolLoadVisitor::visit(const ProgramData::MemoryBitMap& programDataBitMap)
{
    if (object->GetType() != EV_MEMORY_BITMAP)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    EV_BitMapContainer* binMap = static_cast<EV_BitMapContainer*>(object);

    if (binMap == nullptr || binMap->IsLoaded())
        return;

    binMap->SetLoaded();

    // Transfer base object properties to base symbol
    LoadBaseSymbol(programDataBitMap, binMap);

    if (programDataBitMap.numRows)
        binMap->SetNumRows(programDataBitMap.numRows.value());

    if (programDataBitMap.numCols)
        binMap->SetNumCols(programDataBitMap.numCols.value());

    int index = 0;
    for (auto&& global : programDataBitMap.globals)
    {
        EVM_GlobalCoords& globalCoords = binMap->InsertGlobalCoords(index);

        EVM_Coord coords;

        if (global->sourceBitmap)
        {
            EV_BitMapContainer* bitMapContainer = static_cast<EV_BitMapContainer*>(GetReferencedObject(*global->sourceBitmap));
            if (bitMapContainer != NULL)
                globalCoords.SetSourceBM(*bitMapContainer);
        }

        if (global->sourceTop && global->sourceTop.value() >= 0 && global->sourceLeft && global->sourceLeft.value() >= 0)
        {
            coords.Set(global->sourceTop.value(), global->sourceLeft.value());
            globalCoords.SetSourceTopLeft(coords);
        }

        if (global->sourceBottom && global->sourceBottom.value() >= 0 && global->sourceRight && global->sourceRight.value() >= 0)
        {
            coords.Set(global->sourceBottom.value(), global->sourceRight.value());
            globalCoords.SetSourceBotRight(coords);
        }

        if (global->destinationTop && global->destinationTop.value() >= 0 && global->destinationLeft && global->destinationLeft.value() >= 0)
        {
            coords.Set(global->destinationTop.value(), global->destinationLeft.value());
            globalCoords.SetDestTopLeft(coords);
        }

        if (global->flip)
        {
            EV_BitMapFlipRule flip = convertFlipRuleToEnum(global->flip.value());
            if (flip != EV_BitMapFlipRule::EVM_MaxFlipRule)
                globalCoords.SetFlipRule(flip);
        }

        if (global->rotation)
        {
            EV_BitMapRotateRule rotation = convertRotationRule(global->rotation.value());
            if (rotation != EV_BitMapRotateRule::EVM_MaxRotateRule)
                globalCoords.SetRotateRule(rotation);
        }

        ++index;
    }
}

std::shared_ptr<ProgramData::MemoryBitMap> GetMemoryBitMap(const BaseSymbol* object)
{
    tr_check_shm_sem_c                         CheckShm(__FILE__, __LINE__);
    std::shared_ptr<ProgramData::MemoryBitMap> rval = std::shared_ptr<ProgramData::MemoryBitMap>(new ProgramData::MemoryBitMap());

    // verify passed in object is expected type
    if (!object || object->GetType() != EV_MEMORY_BITMAP)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    SaveBaseSymbol(object, *rval); // transfer base object fields from BaseSymbol to ProgramData object

    const EV_BitMapContainer* bitMap = static_cast<const EV_BitMapContainer*>(object);

    int numRow = const_cast<EV_BitMapContainer*>(bitMap)->GetNumRows();
    if (numRow > 0)
        rval->numRows = numRow;

    int numCol = const_cast<EV_BitMapContainer*>(bitMap)->GetNumCols();
    if (numCol > 0)
        rval->numCols = numCol;

    int numGlobals = const_cast<EV_BitMapContainer*>(bitMap)->NumGlobalCoords();
    for (int ii = 0; ii < numGlobals; ++ii)
    {
        const EVM_GlobalCoords* globalCoords = const_cast<EV_BitMapContainer*>(bitMap)->GetGlobalCoords(ii);

        if (globalCoords != NULL)
        {
            ProgramData::MemoryBitMap_CoordinateData pdCoords;
            const EV_BitMapContainer*                sbm = globalCoords->GetSourceBM();
            if ((sbm != NULL) && (sbm->GetName() != NULL))
            {
                auto reference        = GetReferenceToBaseSymbol(sbm);
                pdCoords.sourceBitmap = static_cast<ProgramData::MemoryBitMap_Reference*>(&reference);

                EVM_Coord topLeft   = globalCoords->GetSourceTopLeft();
                pdCoords.sourceTop  = topLeft.GetRow();
                pdCoords.sourceLeft = topLeft.GetCol();

                EVM_Coord bottomRight = globalCoords->GetSourceBotRight();
                pdCoords.sourceBottom = bottomRight.GetRow();
                pdCoords.sourceRight  = bottomRight.GetCol();
            }

            EVM_Coord dTopLeft = globalCoords->GetDestTopLeft();
            if (dTopLeft.GetRow() >= 0)
            {
                pdCoords.destinationTop  = dTopLeft.GetRow();
                pdCoords.destinationLeft = dTopLeft.GetCol();
            }

            EV_BitMapFlipRule flipRule = globalCoords->GetFlipRule();
            if (flipRule != EV_BitMapFlipRule::EVM_NoFlipping)
                pdCoords.flip = EV_BitMapFlipRuleToName(flipRule);

            EV_BitMapRotateRule rotationRule = globalCoords->GetRotateRule();
            if (rotationRule != EV_BitMapRotateRule::EVM_NoRotation)
                pdCoords.rotation = EV_BitMapRotateRuleToName(rotationRule);

            rval->globals.push_back(pdCoords);
        }
    }

    return rval;
}

void LoadBus(EV_MemoryDescriptor* descriptor, const ProgramData::MemoryDescriptor_Bus& bus)
{
    EVMD_BusDescriptor* sbus = new (BASE_SHMINFO) EVMD_BusDescriptor(descriptor);
    descriptor->SetBusDescriptor(descriptor->NumBusDescriptors(), sbus);
    if (bus.fieldAttribute)
        sbus->FieldAttribute(*bus.fieldAttribute);
    if (bus.type)
        sbus->BusType(ProgramData::convert(*bus.type));

    // Deal with loading up the pins
    // TODO: is the legacy code loading the pins with a decreasing index?
    int index = 0;
    sbus->BusSize(bus.pins.size());
    for (auto pinField : bus.pins)
    {
        if (!pinField)
            continue;
        const std::string& pin(*pinField);
        sbus->SetPinList(index++, pin.c_str());
    }

    for (auto scrambleField : bus.scrambles)
    {
        if (!scrambleField || !scrambleField->bitName || scrambleField->term)
            continue;

        const std::string& bitName(*scrambleField->bitName);
        const std::string& term(*scrambleField->term);

        // find the index in the pin list corresponding to that bit
        int bitNum = std::distance(bus.pins.begin(),
                                   find_if(bus.pins.begin(), bus.pins.end(),
                                           [bitName](const ProgramData::Field<string>& pin) { return (pin && *pin == bitName); }));

        if (bitNum < bus.pins.size())
            sbus->SetScramblerTerm(bitNum, term.c_str());
    }
}

void LoadAddressTransform(EV_MemoryDescriptor* descriptor, EVMD_ROWCOL_TYPE rowCol, const ProgramData::MemoryDescriptor_AddressTransformFields& addressTransform)
{
    if (addressTransform.numberAddress)
        descriptor->GetAddressTransform().SetNumAddress(rowCol, *addressTransform.numberAddress);
    if (addressTransform.numberBits)
        descriptor->GetAddressTransform().SetNumBits(rowCol, *addressTransform.numberBits);

    if (addressTransform.numberAddress)
        descriptor->GetAddressTransform().SetNumAddress(rowCol, *addressTransform.numberAddress);
    if (addressTransform.numberBits)
        descriptor->GetAddressTransform().SetNumBits(rowCol, *addressTransform.numberBits);
    for (auto transformBitField : addressTransform.bits)
    {
        if (!transformBitField)
            continue;
        const ProgramData::MemoryDescriptor_AddressTransformBit& transformBit(*transformBitField);
        int                                                      bitIndex = *transformBit.bit;
        EVMD_BitIdentifier                                       BI;
        // This API uses the passed in string as a temporary and modifies it.
        // I don't want to refactor the function right now, so make copy of the
        // input.
        std::string fieldCopy(*transformBit.field);
        if (BI.SetBitIdentifier(const_cast<char*>(fieldCopy.c_str()), descriptor))
            descriptor->GetAddressTransform().SetBitAssignment(rowCol, bitIndex, BI);
        if (transformBit.topology)
            descriptor->GetAddressTransform().SetTopologyTerm(rowCol, bitIndex, transformBit.topology->c_str());
    }
}

void BaseSymbolLoadVisitor::visit(const ProgramData::MemoryDescriptor& programDataObject)
{
    if (object->GetType() != EV_MEMORY_DESCRIPTOR)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    EV_MemoryDescriptor* descriptor = static_cast<EV_MemoryDescriptor*>(object);

    if (descriptor == nullptr)
        return;

    object->SetLoaded();
    LoadBaseSymbol(programDataObject, object);

    for (auto busField : programDataObject.buses)
        if (busField)
            LoadBus(descriptor, *busField);

    LoadExpression(descriptor->ObtainDUTLatencyExpr(), programDataObject.dutLatency);
    LoadExpression(descriptor->ObtainTotalFailsExpr(), programDataObject.totalFails);

    int index = 0;
    for (auto xyLookupField : programDataObject.xyLookups)
    {
        if (xyLookupField)
        {
            LoadExpression(descriptor->ObtainAddressLookup(EVMD_XADDR, index), xyLookupField->xLookup);
            LoadExpression(descriptor->ObtainAddressLookup(EVMD_YADDR, index), xyLookupField->yLookup);
            LoadExpression(descriptor->ObtainAddressLookup(EVMD_ZADDR, index), xyLookupField->zLookup);
            LoadExpression(descriptor->ObtainAddressLookup(EVMD_DADDR, index), xyLookupField->dLookup);
        }
        index++;
    }

    /* Data Address */
    if (programDataObject.dataAddress)
    {
        const ProgramData::MemoryDescriptor_DataAddress& dataAddress(*programDataObject.dataAddress);
        if (dataAddress.numberAddress)
            descriptor->GetDataAddress().SetNumDataAddress(*dataAddress.numberAddress);
        if (dataAddress.numberBits)
            descriptor->GetDataAddress().SetNumDataBits(*dataAddress.numberBits);
        int index = 0;
        for (auto bitField : dataAddress.bits)
        {
            if (bitField)
            {
                EVMD_BitIdentifier BI;
                // This API uses the passed in string as a temporary and modifies it.
                // I don't want to refactor the function right now, so make copy of the
                // input.
                std::string stringCopy(*bitField->value);
                if (BI.SetBitIdentifier(const_cast<char*>(stringCopy.c_str()), descriptor))
                    descriptor->GetDataAddress().SetDecodedBit(*bitField->bit, BI);
            }
        }
    }

    /* Address Transform */
    if (programDataObject.addressTransform)
    {
        const ProgramData::MemoryDescriptor_AddressTransform& addressTransform(*programDataObject.addressTransform);
        if (addressTransform.file)
            descriptor->SetLookupFileName(addressTransform.file->c_str());
        if (addressTransform.row)
            LoadAddressTransform(descriptor, EVMD_ROW, *addressTransform.row);
        if (addressTransform.column)
            LoadAddressTransform(descriptor, EVMD_COL, *addressTransform.column);
    }

    if (programDataObject.defaultView)
        descriptor->SetDefaultView(convert(*programDataObject.defaultView));

    /* Sector Definitions */
    for (auto sectorField : programDataObject.sectors)
    {
        if (!sectorField)
            continue;
        const ProgramData::MemoryDescriptor_Sector& sector(*sectorField);

        EVM_SectorDef& SD = descriptor->ObtainSectorDef(descriptor->NumSectorDef());

        SD.SetRowSize(sector.rowSize.value_or(0));
        SD.SetColSize(sector.columnSize.value_or(0));
        if (sector.originRow && sector.originColumn)
        {
            EVM_Coord& Coord = SD.GetOrigin();
            Coord.Set(*sector.originRow, *sector.originColumn);
        }
        if (sector.numberRow)
            SD.SetNumRowSectors(*sector.numberRow);
        if (sector.numberColumn)
            SD.SetNumColSectors(*sector.numberColumn);
    }

    /* Redundancy Definitions */
    if (programDataObject.redudancyRule)
        descriptor->SetRepairSolution(ProgramData::convert(*programDataObject.redudancyRule));

    if (programDataObject.reference)
        descriptor->SetSolutionRef(ProgramData::convert(*programDataObject.reference));

    for (auto redundantCellField : programDataObject.redundantCells)
    {
        if (!redundantCellField)
            continue;
        const ProgramData::MemoryDescriptor_RedundantCell& redundantCell(*redundantCellField);

        EVM_RedundancyDef& RD = descriptor->ObtainRedundancyDef(descriptor->NumRedundancyDef());
        RD.SetRowSize(redundantCell.rowSize.value_or(0));
        RD.SetColSize(redundantCell.columnSize.value_or(0));
        if (redundantCell.top && redundantCell.left)
        {
            EVM_Coord& TL = RD.GetTopLeft();
            TL.Set(*redundantCell.top, *redundantCell.left);
        }
        if (redundantCell.bottom && redundantCell.right)
        {
            EVM_Coord& BR = RD.GetBotRight();
            BR.Set(*redundantCell.bottom, *redundantCell.right);
        }
        if (redundantCell.rowModulo && redundantCell.columnModulo)
        {
            EVM_Coord& MM = RD.GetRepairMod();
            MM.Set(*redundantCell.rowModulo, *redundantCell.columnModulo);
        }
        if (redundantCell.display)
            RD.SetSolutionDisplay(ProgramData::convert(*redundantCell.display));
    }
}

ProgramData::MemoryDescriptor_Bus GetBus(const EVMD_BusDescriptor* busDescriptor)
{
    ProgramData::MemoryDescriptor_Bus rval;
    if (!busDescriptor)
        return rval;

    rval.fieldAttribute = busDescriptor->FieldAttribute();
    rval.type           = ProgramData::convert(busDescriptor->BusType());

    int num_pins = busDescriptor->GetPinListSize();
    for (int pin = 0; pin <= num_pins; pin++)
        rval.pins.push_back(busDescriptor->GetPinListStr(pin));

    // Iterate thrugh the bus size to see if any pins have scramble terms
    int foundFirst = 0;
    for (int pin = 0; pin <= num_pins; pin++)
    {
        const char* scramble_term = busDescriptor->GetScramblerTerm(pin);
        if (scramble_term)
        {
            ProgramData::MemoryDescriptor_BusScramble scramble;
            scramble.bitName = busDescriptor->GetPinListStr(pin);
            scramble.term    = scramble_term;
            rval.scrambles.push_back(scramble);
        }
    }
    return rval;
}

ProgramData::MemoryDescriptor_AddressTransformFields GetAddressTransform(const EVMD_AddressTransform& addressTransform, EVMD_ROWCOL_TYPE rowCol)
{
    ProgramData::MemoryDescriptor_AddressTransformFields rval;

    int numberAddress  = addressTransform.GetNumAddress(rowCol);
    rval.numberAddress = numberAddress;
    if (addressTransform.GetNumBits(rowCol) != (0x1 << numberAddress))
        rval.numberBits = addressTransform.GetNumBits(rowCol);

    for (int ii = 0; ii < numberAddress; ii++)
    {
        ProgramData::MemoryDescriptor_AddressTransformBit transformBit;
        EVMD_BitIdentifier                                BI = addressTransform.GetBitAssignment(rowCol, ii);
        if (BI.Valid())
        {
            transformBit.bit      = ii;
            transformBit.field    = BI.GetBitIdentifier();
            transformBit.topology = addressTransform.GetTopologyTerm(rowCol, ii);
        }
        rval.bits.push_back(transformBit);
    }
    return rval;
}


ProgramData::MemoryDescriptor_RedundantCell GetRedundantCell(const EVM_RedundancyDef* RD)
{
    ProgramData::MemoryDescriptor_RedundantCell rval;
    rval.rowSize    = RD->GetRowSize();
    rval.columnSize = RD->GetColSize();
    EVM_Coord tl    = RD->GetTopLeft();
    if (tl.GetRow() >= 0)
        rval.top = tl.GetRow();
    if (tl.GetCol() >= 0)
        rval.left = tl.GetCol();
    EVM_Coord br = RD->GetBotRight();
    if (br.GetRow() >= 0)
        rval.bottom = br.GetRow();
    if (br.GetCol() >= 0)
        rval.right = br.GetCol();

    EVM_Coord rmod = RD->GetRepairMod();
    if (rmod.GetRow() >= 0)
        rval.rowModulo = rmod.GetRow();
    if (rmod.GetCol() >= 0)
        rval.columnModulo = rmod.GetCol();

    EVM_SolutionDisplay disp = RD->GetSolutionDisplay();
    if (disp != EVM_BothPoints)
        rval.display = ProgramData::convert(disp);
    return rval;
}

std::shared_ptr<ProgramData::MemoryDescriptor> GetMemoryDescriptor(const BaseSymbol* object)
{
    tr_check_shm_sem_c                             CheckShm(__FILE__, __LINE__);
    std::shared_ptr<ProgramData::MemoryDescriptor> rval = std::shared_ptr<ProgramData::MemoryDescriptor>(new ProgramData::MemoryDescriptor());

    // verify passed in object is expected type
    if (!object || object->GetType() != EV_MEMORY_DESCRIPTOR)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    SaveBaseSymbol(object, *rval); // transfer base object fields from BaseSymbol to ProgramData object

    const EV_MemoryDescriptor* descriptor = static_cast<const EV_MemoryDescriptor*>(object);


    int num_busses = descriptor->NumBusDescriptors();
    for (int bus = 0; bus < num_busses; bus++)
    {
        const EVMD_BusDescriptor* busDescriptor = descriptor->BusDescriptor(bus);
        if (busDescriptor)
            rval->buses.push_back(GetBus(busDescriptor));
    }
    const Expr* ee = descriptor->GetDUTLatencyExpr();
    if ((ee != NULL) && (ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) != TRUE))
        rval->dutLatency = GetExpression(ee);

    ee = descriptor->GetTotalFailsExpr();
    if ((ee != NULL) && (ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) != TRUE))
        rval->totalFails = GetExpression(ee);

    boolean NeedBlock = TRUE;
    int     num_addr  = descriptor->NumAddressLookup();
    int     ii        = 1;
    rval->xyLookups.resize(num_addr);
    for (ii = 1; ii < num_addr; ii++)
    {
        ProgramData::MemoryDescriptor_XYLookupRow xyLookup;
        const Expr*                               xLookup = descriptor->GetAddressLookup(EVMD_XADDR, ii);
        if (xLookup && xLookup->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) != TRUE)
            xyLookup.xLookup = GetExpression(xLookup);
        const Expr* yLookup = descriptor->GetAddressLookup(EVMD_YADDR, ii);
        if (yLookup && yLookup->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) != TRUE)
            xyLookup.yLookup = GetExpression(yLookup);
        const Expr* zLookup = descriptor->GetAddressLookup(EVMD_ZADDR, ii);
        if (zLookup && zLookup->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) != TRUE)
            xyLookup.zLookup = GetExpression(zLookup);
        const Expr* dLookup = descriptor->GetAddressLookup(EVMD_DADDR, ii);
        if (dLookup && dLookup->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) != TRUE)
            xyLookup.dLookup = GetExpression(dLookup);
        rval->xyLookups[ii] = xyLookup;
    }

    try
    {
        rval->defaultView = ProgramData::convert(descriptor->GetDefaultView());
    }
    catch (std::exception&)
    {
    }

    /* Save DataAddress if needed */
    const EVMD_DataAddress& dataAddress = descriptor->GetDataAddress();

    if (dataAddress.GetNumDataAddress() > 0)
    {
        rval->dataAddress->numberAddress = dataAddress.GetNumDataAddress();
        if (dataAddress.GetRealNumDataBits() != TR_NO_INT)
            rval->dataAddress->numberBits = dataAddress.GetRealNumDataBits();
        int nbits = dataAddress.GetNumDataBits();
        for (ii = 0; ii < nbits; ii++)
        {
            EVMD_BitIdentifier BI = dataAddress.GetDecodedBit(ii);
            if (BI.Valid())
            {
                ProgramData::MemoryDescriptor_DataAddressBit dataAddressBit;
                dataAddressBit.bit   = ii;
                dataAddressBit.value = BI.GetBitIdentifier();
                rval->dataAddress->bits.push_back(dataAddressBit);
            }
        }
    }
    /* Save Address Transform if needed */
    const EVMD_AddressTransform& addressTransform = descriptor->GetAddressTransform();
    int                          n_row_addr       = addressTransform.GetNumAddress(EVMD_ROW);
    int                          n_col_addr       = addressTransform.GetNumAddress(EVMD_COL);
    if (n_row_addr > 0)
        rval->addressTransform->row = GetAddressTransform(addressTransform, EVMD_ROW);
    if (n_col_addr > 0)
        rval->addressTransform->column = GetAddressTransform(addressTransform, EVMD_COL);
    const char* file = descriptor->GetLookupFileName();
    if (file != NULL && strlen(file) > 0)
        rval->addressTransform->file = file;

    /* Save Sector definition if needed */
    int num_sects = descriptor->NumSectorDef();
    if (num_sects > 0)
    {
        for (int ii = 0; ii < num_sects; ii++)
        {
            ProgramData::MemoryDescriptor_Sector sector;
            const EVM_SectorDef*                 SD = descriptor->GetSectorDef(ii);
            if (SD)
            {
                sector.rowSize    = SD->GetRowSize();
                sector.columnSize = SD->GetColSize();

                EVM_Coord coord = SD->GetOrigin();
                if (coord.GetRow() >= 0)
                    sector.originRow = coord.GetRow();
                if (coord.GetCol() >= 0)
                    sector.originColumn = coord.GetCol();

                if (SD->GetNumRowSectors() > 1)
                    sector.numberRow = SD->GetNumRowSectors();
                if (SD->GetNumColSectors() > 1)
                    sector.numberColumn = SD->GetNumColSectors();
                rval->sectors.push_back(sector);
            }
        }
    }

    /* Save Redundancy definition if needed */
    EVM_RepairSolution repairSolution = descriptor->GetRepairSolution();
    if (repairSolution != EVM_Default)
        rval->redudancyRule = ProgramData::convert(repairSolution);

    EVM_SolutionRef solutionRef = descriptor->GetSolutionRef();
    if (solutionRef != EVM_LocalCoord)
        rval->reference = ProgramData::convert(solutionRef);

    int num_reds = descriptor->NumRedundancyDef();
    for (ii = 0; ii < num_reds; ii++)
    {
        const EVM_RedundancyDef* RD = descriptor->GetRedundancyDef(ii);
        if (RD != NULL)
            rval->redundantCells.push_back(GetRedundantCell(RD));
    }
    return rval;
}
#ifdef LEGACY_ASCII

struct EVA_SectorStruct
{
    int RSize;
    int CSize;
    int NSects;
    int OriginR;
    int OriginC;
    int NumR;
    int NumC;

    void Init();
};

#define EVA_SectorStructSize (sizeof(EVA_SectorStruct) / sizeof(int32))

void EVA_SectorStruct::
    Init()
{
    RSize = CSize = NumR = NumC = 0;
    NSects = 1;
    OriginR = OriginC = -1;
}

struct EVA_RedundancyStruct
{
    int RSize;
    int CSize;
    int Top;
    int Left;
    int Bottom;
    int Right;
    int RMod;
    int CMod;
    EVM_SolutionDisplay Disp;
    char DispAsciiStr[64];

    void Init();
};

#define EVA_RedundancyStructSize (sizeof(EVA_RedundancyStruct) / sizeof(int32))

void EVA_RedundancyStruct::
    Init()
{
    RSize = CSize = RMod = CMod = 0;
    Top = Left = Bottom = Right = -1;
    Disp = EVM_NumSolutionDisplay;
    DispAsciiStr[0] = '\0';
}


boolean EVA_MemoryDescriptor::
Load()
{
    throw std::runtime_error(__PRETTY_FUNCTION__);


   if (GetShmAddr() != NULL)
      return TRUE;

   EV_MemoryDescriptor* md = NULL;

    if (GetName() != NULL)
   {
        EV_MemoryDescriptor* an_obj = (EV_MemoryDescriptor*)TR_FindSymbol(GetName(), GetObjType());
        if (an_obj == NULL)
            return FALSE;

        boolean              request = FALSE;
        boolean              overlay = FALSE;
        InternalObjectValue* iov
            = ObjectProcess::RequestOverlay(an_obj, request, overlay);
        if (request && overlay)
        {
            an_obj->Destruct(TRUE); // LTXtr11686 - add new overlay flag
            an_obj = new (BASE_SHMINFO) EV_MemoryDescriptor(GetName());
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
      md = an_obj;
   }
   else
   {
        md = new (BASE_SHMINFO) EV_MemoryDescriptor;
    }

   SetShmAddr(md);

   if (GetAioPath() != NULL)
      md->PutAioPathName(GetAioPath());
   if (GetAioFile() != NULL)
      md->PutAioFileName(GetAioFile());

    if (GetComment() != NULL)
   {
        md->PutComment(GetComment());
    }

    if (GetFlavorFilter() != NULL)
        md->PutFlavorFilter((const char*)GetFlavorFilter());

    md->SetUserPrivacy(GetPrivacy());
    
   for (Bus_c* bus = Bus; bus != NULL; bus = bus->GetNext())
   {
        EVMD_BusDescriptor* sbus = new (BASE_SHMINFO) EVMD_BusDescriptor(md);
        md->SetBusDescriptor(bus->GetNumElements() - 1, sbus);
      sbus->FieldAttribute(bus->GetFattr());
      if (bus->GetBusType() != 0)
         sbus->BusType(bus->GetBusType());

      // Deal with loading up the pins
      EVA_StringList* list = bus->GetPinList();
        for (list = bus->GetPinList();
           list != NULL;
           list = list->GetNext())
      {
         if (list == bus->GetPinList())
            // i.e. I'm at the head of the list
         {
            sbus->BusSize(list->GetNumElements());
         }
         const char* pin = list->GetString();
         if (pin != NULL)
         {
            int index = list->GetNumElements() - 1;
                sbus->SetPinList(index, pin);
         }
      }

      for (list = bus->GetUseForLogging();
           list != NULL;
           list = list->GetNext())
      {
         const char* bit = list->GetString();
         if (bit != NULL)
         {
	    if (bit[0] == 'Q')
            {
                    char* dummy;
                    int   index = (int)strtol(&bit[1], &dummy, 10);
		if ((dummy != &bit[1]) || (index != 0))
                {
                        md->Logging(index, TRUE);
                }
            }
         }
      }

      /* Add loading of terms here. */
      EVA_StringList* scramble_term = bus->GetScrambleTerms();
      for (EVA_StringList* scramble_bit = bus->GetScrambleBits();
	   scramble_bit != NULL;
	   scramble_bit = scramble_bit->GetNext(),
	     scramble_term = scramble_term->GetNext())
      {
	// have a valid scramble term bit
	// find the index corresponding to that bit
            const char* bit_name = scramble_bit->GetString();
	int bus_size = sbus->BusSize();
            for (int bit_num = 0; bit_num < bus_size; bit_num++)
	{
                if (strcmp(sbus->GetPinListStr(bit_num), bit_name) == 0)
	  {
                    const char* term_string = scramble_term->GetString();
	    sbus->SetScramblerTerm(bit_num, term_string);
	    break;
	  }
	}
      }

        if (sbus->BusType() & EVMD_AddressMask)
      {
         Topology_c* topology = bus->GetTopology();
         if (topology != NULL)
         {
                EVMD_Topology& stopology = sbus->Topology();
            stopology.SetFileName(topology->GetFile());
            stopology.SetPathName(topology->GetPath());
         }
      }
    }

    if (DUTLatency != NULL)
    {
        Expr* ee = md->ObtainDUTLatencyExpr();
        DUTLatency->Load(ee);
    }
    if (TotalFails != NULL)
    {
        Expr* ee = md->ObtainTotalFailsExpr();
        TotalFails->Load(ee);
   }
   int max_xlookup = XLookup.get_last() + 1;
   int max_ylookup = YLookup.get_last() + 1;
    int max_xyrow   = ((max_xlookup > max_ylookup) ? max_xlookup : max_ylookup);
   int ii = 1;
    for (ii = 1; ii < max_xyrow; ii++)
    {
        if (XLookup[ii] != NULL)
        {
            Expr* ee = md->ObtainAddressLookup(EVMD_XADDR, ii);
            XLookup[ii]->Load(ee);
        }
        if (YLookup[ii] != NULL)
        {
            Expr* ee = md->ObtainAddressLookup(EVMD_YADDR, ii);
            YLookup[ii]->Load(ee);
        }
        if (ZLookup[ii] != NULL)
        {
            Expr* ee = md->ObtainAddressLookup(EVMD_ZADDR, ii);
            ZLookup[ii]->Load(ee);
        }
        if (DLookup[ii] != NULL)
        {
            Expr* ee = md->ObtainAddressLookup(EVMD_DADDR, ii);
            DLookup[ii]->Load(ee);
        }
   }
					/* Data Address */
   if (DA_naddr != TR_NO_INT)
        md->GetDataAddress().SetNumDataAddress(DA_naddr);
   if (DA_nbits != TR_NO_INT)
        md->GetDataAddress().SetNumDataBits(DA_nbits);
    for (ii = 0; ii < DA_index; ii++)
    {
        EVMD_BitIdentifier BI;
        if (BI.SetBitIdentifier(DA_assignments[ii], md))
            md->GetDataAddress().SetDecodedBit(DA_bits[ii], BI);
   }

					/* Address Transform */
   if (AT_FileName != NULL)
        md->SetLookupFileName(AT_FileName);
					/* Do the row */
    if (AT_Row.GetNAddr() != TR_NO_INT)
        md->GetAddressTransform().SetNumAddress(EVMD_ROW, AT_Row.GetNAddr());
    if (AT_Row.GetNBits() != TR_NO_INT)
        md->GetAddressTransform().SetNumBits(EVMD_ROW, AT_Row.GetNBits());
    int nbits = AT_Row.GetNBitVals();
    for (ii = 0; ii < nbits; ii++)
    {
        EVMD_BitIdentifier BI;
        if (BI.SetBitIdentifier(AT_Row.GetBusValue(ii), md))
            md->GetAddressTransform().SetBitAssignment(EVMD_ROW, ii, BI);
        if (AT_Row.GetTopology(ii) != NULL)
            md->GetAddressTransform().SetTopologyTerm(EVMD_ROW, ii, AT_Row.GetTopology(ii));
   }
					/* Do the column */
    if (AT_Col.GetNAddr() != TR_NO_INT)
        md->GetAddressTransform().SetNumAddress(EVMD_COL, AT_Col.GetNAddr());
    if (AT_Col.GetNBits() != TR_NO_INT)
        md->GetAddressTransform().SetNumBits(EVMD_COL, AT_Col.GetNBits());
    nbits = AT_Col.GetNBitVals();
    for (ii = 0; ii < nbits; ii++)
    {
        EVMD_BitIdentifier BI;
        if (BI.SetBitIdentifier(AT_Col.GetBusValue(ii), md))
            md->GetAddressTransform().SetBitAssignment(EVMD_COL, ii, BI);
        if (AT_Col.GetTopology(ii) != NULL)
            md->GetAddressTransform().SetTopologyTerm(EVMD_COL, ii, AT_Col.GetTopology(ii));
   }

   if (DefView != EVM_NumBitMapViews)
        md->SetDefaultView(DefView);

					/* Sector Definitions */
    EVA_SectorStruct* Sects = (EVA_SectorStruct*)SectData.GetArray();
    for (ii = 0; ii <= SectNum; ii++)
    {
        EVM_SectorDef& SD = md->ObtainSectorDef(ii);
        SD.SetRowSize(Sects[ii].RSize);
        SD.SetColSize(Sects[ii].CSize);
	if (Sects[ii].NSects > 1)
            SD.SetNumSects(Sects[ii].NSects);
        if (Sects[ii].OriginR >= 0)
        {
            EVM_Coord& Coord = SD.GetOrigin();
            Coord.Set(Sects[ii].OriginR, Sects[ii].OriginC);
	}
	if (Sects[ii].NumR > 0)
            SD.SetNumRowSectors(Sects[ii].NumR);
	if (Sects[ii].NumC > 0)
            SD.SetNumColSectors(Sects[ii].NumC);
   }

					/* Redundancy Definitions */
    for (int solution = 0; solution < EVM_NumRepairSolutions; solution++)
        if (EVM_RepairSolutionToName(EVM_RepairSolution(solution)) == RedundancyAsciiStr)
        {
            md->SetRepairSolution(EVM_RepairSolution(solution));
            break;
        }

    for (int sref = 0; sref < EVM_NumSolutionRef; sref++)
        if (EVM_SolutionRefToName(EVM_SolutionRef(sref)) == SRefAsciiStr)
        {
            md->SetSolutionRef(SRef);
            break;
        }


    EVA_RedundancyStruct* Reds = (EVA_RedundancyStruct*)RedData.GetArray();
    for (ii = 0; ii <= RedNum; ii++)
    {
        EVM_RedundancyDef& RD = md->ObtainRedundancyDef(ii);
        RD.SetRowSize(Reds[ii].RSize);
        RD.SetColSize(Reds[ii].CSize);
        if (Reds[ii].Top >= 0)
        {
            EVM_Coord& TL = RD.GetTopLeft();
            TL.Set(Reds[ii].Top, Reds[ii].Left);
            EVM_Coord& BR = RD.GetBotRight();
            BR.Set(Reds[ii].Bottom, Reds[ii].Right);
        }
        if (Reds[ii].RMod > 0)
        {
            EVM_Coord& MM = RD.GetRepairMod();
            MM.Set(Reds[ii].RMod, Reds[ii].CMod);
        }
        for (int disp = 0; disp < EVM_NumSolutionDisplay; disp++)
            if (strcmp(EVM_SolutionDisplayToName(EVM_SolutionDisplay(disp)), Reds[ii].DispAsciiStr) == 0)
            {
                RD.SetSolutionDisplay(EVM_SolutionDisplay(disp));
                break;
            }
    }


    return TRUE;
}


void EV_MemoryDescriptor::
    Save__vtl(FILE* parent_file_ptr, int indent)
{

    tr_check_shm_sem_c CheckShm(__FILE__, __LINE__);

    EVResource  KeyWord(EV_KEYWORD);
    const char* name_str     = GetName();
    FILE*       obj_file_ptr = NULL;
    /* first, save the fields associated with base symbol */
    SaveCommonFields(parent_file_ptr, indent, &obj_file_ptr);

    if (obj_file_ptr == NULL)
        return;

    fprintf(obj_file_ptr, "%s%s %s {\n",
            EV_NS(Indent(indent)),
            EV_NS(ev_GetAsciiTypeStr(GetType())),
            EV_NS((name_str != NULL ? name_str : "")));

    {
        indent++;
        const char* comment = BaseSymbol::GetComment();
        if (comment != NULL)
        {
            fprintf(obj_file_ptr,
                    "%s%s = \"%s\";\n",
                    EV_NS(Indent(indent)),
                    EV_NS(MAKE_KEYWORD(EVA_COMMENT)),
                    EV_NS(comment));
        }

        if (GetFlavorFilter() != NULL)
        {
            fprintf(obj_file_ptr,
                    "%s%s = \"%s\";\n",
                    EV_NS(Indent(indent)),
                    EV_NS(MAKE_KEYWORD(EVA_FLAVOR_FILTER)),
                    EV_NS(GetFlavorFilter()));
        }

        int num_busses = NumBusDescriptors();
      for (int bus = 0; bus < num_busses; bus++)
      {
         EVMD_BusDescriptor* descript = BusDescriptor(bus);
         if (descript != NULL)
         {
            fprintf(obj_file_ptr,
                    "%s%s %c {\n",
                    EV_NS(Indent(indent)),
                    EV_NS(MAKE_KEYWORD(EVA_BUS)),
                    descript->FieldAttribute());
            {
               indent++;
               fprintf(obj_file_ptr,
                       "%s%s %s;\n",
                       EV_NS(Indent(indent)),
                       EV_NS(MAKE_KEYWORD(EVA_BUS_TYPE)),
                       EV_NS(descript->BusTypeString()));

               int num_pins = descript->GetPinListSize();
               if (num_pins >= 0)
               {
                  fprintf(obj_file_ptr,
                          "%s%s %s",
                          EV_NS(Indent(indent)),
                          EV_NS(ev_GetAsciiTypeStr(EV_PIN)),
                          EV_NS(descript->GetPinListStr(0)));
                  for (int pin = 1; pin <= num_pins; pin++)
                  {
                     fprintf(obj_file_ptr, ", %s", EV_NS(descript->GetPinListStr(pin)));
                  }
                        fprintf(obj_file_ptr, ";\n");
               }
               indent--;

	       // Iterate thrugh the bus size to see if any pins have scramble terms
	       int foundFirst = 0;
	       for (int pin = 0; pin <= num_pins; pin++)
	       {
                        const char* scramble_term = descript->GetScramblerTerm(pin);
                        if (scramble_term != NULL)
		 {
                            if (!foundFirst)
		   {
		     fprintf(obj_file_ptr, "%s%s {\n",
                                        EV_NS(Indent(indent + 1)),
			     EV_NS(MAKE_KEYWORD(EVA_TOPOLOGY)));
		     foundFirst = 1;
		   }
		   fprintf(obj_file_ptr, "%s%s = \"%s\";\n",
                                    EV_NS(Indent(indent + 2)),
			   EV_NS(descript->GetPinListStr(pin)),
			   EV_NS(scramble_term));
		 }
	       }
                    if (foundFirst)
	       {
		 fprintf(obj_file_ptr, "%s}\n",
                                EV_NS(Indent(indent + 1)));
	       }
            }
            fprintf(obj_file_ptr,
                    "%s}\n",
                    EV_NS(Indent(indent)));
         }
      }
        const Expr* ee = GetDUTLatencyExpr();
        if ((ee != NULL) && (ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) != TRUE))
        {
         fprintf(obj_file_ptr, "%s%s = ", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_DUT_LATENCY)));
            ee->Save(obj_file_ptr, indent);
      }
        ee = GetTotalFailsExpr();
        if ((ee != NULL) && (ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) != TRUE))
        {
         fprintf(obj_file_ptr, "%s%s = ", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_TOTAL_FAILS)));
            ee->Save(obj_file_ptr, indent);
      }
      boolean NeedBlock = TRUE;
        int     num_addr  = NumAddressLookup();
      int ii = 1;
        for (ii = 1; ii < num_addr; ii++)
        {
	 boolean NeedRow = TRUE;
            for (int zz = 0; zz < EVMD_NO_ADDR; zz++)
            {
                ee = GetAddressLookup(EVMD_ADDRESS_TYPE(zz), ii);
                if ((ee != NULL) && (ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) != TRUE))
                {
                    if (NeedBlock)
                    {
		   fprintf(obj_file_ptr, "%s%s {\n", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_XYLOOKUP)));
		   indent++;
		   NeedBlock = FALSE;
		}
                    if (NeedRow)
                    {
		   fprintf(obj_file_ptr, "%s%s %d {\n", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_ROW)), ii);
		   indent++;
		   NeedRow = FALSE;
		}
		int keyword_ident = -1;
                    switch (zz)
                    {
    		    case EVMD_XADDR:	keyword_ident = EVA_XAXIS; break;
    		    case EVMD_YADDR:	keyword_ident = EVA_YAXIS; break;
    		    case EVMD_ZADDR:	keyword_ident = EVA_ZAXIS; break;
    		    case EVMD_DADDR:	keyword_ident = EVA_DAAXIS; break;
		    default:		break;
		}
                    if (keyword_ident >= 0)
                    {
		    fprintf(obj_file_ptr, "%s%s = ", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(keyword_ident)));
                        ee->Save(obj_file_ptr, indent);
		}
	    }
         }
            if (NeedRow == FALSE)
            {
	    indent--;
	    fprintf(obj_file_ptr, "%s}\n", EV_NS(Indent(indent)));
	 }
      }
        if (NeedBlock == FALSE)
        {
	 indent--;
	 fprintf(obj_file_ptr, "%s}\n", EV_NS(Indent(indent)));
      }

        switch (DefaultView)
        {
    	case EVM_Logical:
	    fprintf(obj_file_ptr, "%s%s = %s;\n", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_DEFVIEW)),
			EV_NS(MAKE_KEYWORD(EVA_LOGICAL)));
	    break;
    	case EVM_Physical:
	    fprintf(obj_file_ptr, "%s%s = %s;\n", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_DEFVIEW)),
			EV_NS(MAKE_KEYWORD(EVA_PHYSICAL)));
	    break;
    	case EVM_AsDefined:
    	case EVM_NumBitMapViews:
	default:
	    break;
      }
				/* Save DataAddress if needed */
        if (DataAddress.GetNumDataAddress() > 0)
        {
            fprintf(obj_file_ptr, "%s%s {\n", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_DATA_ADDRESS)));
            fprintf(obj_file_ptr, "%s%s = %d;\n", EV_NS(Indent(indent + 1)),
                    EV_NS(MAKE_KEYWORD(EVA_NUM_ADDRESS)), DataAddress.GetNumDataAddress());
            if (DataAddress.GetRealNumDataBits() != TR_NO_INT)
                fprintf(obj_file_ptr, "%s%s = %d;\n", EV_NS(Indent(indent + 1)),
                        EV_NS(MAKE_KEYWORD(EVA_NUM_BITS)), DataAddress.GetRealNumDataBits());
            int nbits = DataAddress.GetNumDataBits();
            for (ii = 0; ii < nbits; ii++)
            {
                EVMD_BitIdentifier BI = DataAddress.GetDecodedBit(ii);
                if (BI.Valid())
                    fprintf(obj_file_ptr, "%s%s %d = %s;\n", EV_NS(Indent(indent + 1)),
                            EV_NS(MAKE_KEYWORD(EVA_BIT)), ii, EV_NS(BI.GetBitIdentifier()));
            }
            fprintf(obj_file_ptr, "%s}\n", EV_NS(Indent(indent)));
        }
        /* Save Address Transform if needed */
        int n_row_addr = AddrTransform.GetNumAddress(EVMD_ROW);
        int n_col_addr = AddrTransform.GetNumAddress(EVMD_COL);
        if ((n_row_addr > 0) || (n_col_addr > 0))
        {
            fprintf(obj_file_ptr, "%s%s {\n", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_ADDRESS_TRANS)));
            if (n_row_addr > 0)
            {
                fprintf(obj_file_ptr, "%s%s {\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_ROW)));
                fprintf(obj_file_ptr, "%s%s = %d;\n", EV_NS(Indent(indent + 2)),
			EV_NS(MAKE_KEYWORD(EVA_NUM_ADDRESS)), n_row_addr);
                if (AddrTransform.GetNumBits(EVMD_ROW) != (1 << n_row_addr))
                    fprintf(obj_file_ptr, "%s%s = %d;\n", EV_NS(Indent(indent + 2)),
                            EV_NS(MAKE_KEYWORD(EVA_NUM_BITS)), AddrTransform.GetNumBits(EVMD_ROW));
                for (ii = 0; ii < n_row_addr; ii++)
                {
                    EVMD_BitIdentifier BI = AddrTransform.GetBitAssignment(EVMD_ROW, ii);
                    if (BI.Valid())
                    {
                        const char* topology = AddrTransform.GetTopologyTerm(EVMD_ROW, ii);
                        if (topology == NULL)
                            fprintf(obj_file_ptr, "%s%s %d = %s;\n", EV_NS(Indent(indent + 2)),
                                    EV_NS(MAKE_KEYWORD(EVA_BIT)), ii, EV_NS(BI.GetBitIdentifier()));
                        else
                            fprintf(obj_file_ptr, "%s%s %d = %s \"%s\";\n", EV_NS(Indent(indent + 2)),
                                    EV_NS(MAKE_KEYWORD(EVA_BIT)), ii, EV_NS(BI.GetBitIdentifier()), EV_NS(topology));
                    }
                }
                fprintf(obj_file_ptr, "%s}\n", EV_NS(Indent(indent + 1)));
            }
            if (n_col_addr > 0)
            {
                fprintf(obj_file_ptr, "%s%s {\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_COLUMN)));
                fprintf(obj_file_ptr, "%s%s = %d;\n", EV_NS(Indent(indent + 2)),
			EV_NS(MAKE_KEYWORD(EVA_NUM_ADDRESS)), n_col_addr);
                if (AddrTransform.GetNumBits(EVMD_COL) != (1 << n_col_addr))
                    fprintf(obj_file_ptr, "%s%s = %d;\n", EV_NS(Indent(indent + 2)),
                            EV_NS(MAKE_KEYWORD(EVA_NUM_BITS)), AddrTransform.GetNumBits(EVMD_COL));
                for (ii = 0; ii < n_col_addr; ii++)
                {
                    EVMD_BitIdentifier BI = AddrTransform.GetBitAssignment(EVMD_COL, ii);
                    if (BI.Valid())
                    {
                        const char* topology = AddrTransform.GetTopologyTerm(EVMD_COL, ii);
                        if (topology == NULL)
                            fprintf(obj_file_ptr, "%s%s %d = %s;\n", EV_NS(Indent(indent + 2)),
                                    EV_NS(MAKE_KEYWORD(EVA_BIT)), ii, EV_NS(BI.GetBitIdentifier()));
                        else
                            fprintf(obj_file_ptr, "%s%s %d = %s \"%s\";\n", EV_NS(Indent(indent + 2)),
                                    EV_NS(MAKE_KEYWORD(EVA_BIT)), ii, EV_NS(BI.GetBitIdentifier()), EV_NS(topology));
                    }
                }
                fprintf(obj_file_ptr, "%s}\n", EV_NS(Indent(indent + 1)));
            }
            const char* file_str = LookupFile.GetStringSafe();
            if ((file_str != NULL) && (strlen(file_str) > 0))
                fprintf(obj_file_ptr, "%s%s = \"%s\";\n", EV_NS(Indent(indent + 1)),
                        EV_NS(MAKE_KEYWORD(EVA_FILE)), EV_NS(file_str));
            fprintf(obj_file_ptr, "%s}\n", EV_NS(Indent(indent)));
        }
    }

    /* Save Sector definition if needed */
    int num_sects = NumSectorDef();
    int ii = 0;
    for (ii = 0; ii < num_sects; ii++)
    {
        const EVM_SectorDef* SD = GetSectorDef(ii);
        if (SD != NULL)
        {
            fprintf(obj_file_ptr, "%s%s {\n", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_SECTOR)));
            fprintf(obj_file_ptr, "%s%s = %d:%d;\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_SIZE)),
                    SD->GetRowSize(), SD->GetColSize());
            EVM_Coord coord = SD->GetOrigin();
            if (coord.GetRow() >= 0)
                fprintf(obj_file_ptr, "%s%s = %d:%d;\n", EV_NS(Indent(indent + 1)),
                        EV_NS(MAKE_KEYWORD(EVA_ORIGIN)), coord.GetRow(), coord.GetCol());
            if (SD->GetNumRowSectors() > 1)
                fprintf(obj_file_ptr, "%s%s = %d;\n", EV_NS(Indent(indent + 1)),
                        EV_NS(MAKE_KEYWORD(EVA_NUMROW)), SD->GetNumRowSectors());
            if (SD->GetNumColSectors() > 1)
                fprintf(obj_file_ptr, "%s%s = %d;\n", EV_NS(Indent(indent + 1)),
                        EV_NS(MAKE_KEYWORD(EVA_NUMCOL)), SD->GetNumColSectors());
            fprintf(obj_file_ptr, "%s}\n", EV_NS(Indent(indent)));
	}
    }
					/* Save Redundancy definition if needed */
    if ((RepairSolution != EVM_Default) && (RepairSolution < EVM_NumRepairSolutions))
        fprintf(obj_file_ptr, "%s%s = %s;\n", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_REDUNDANCY_RULE)),
                EV_NS(EVM_RepairSolutionToName(RepairSolution)));
    if ((SolutionRef != EVM_LocalCoord) && (SolutionRef < EVM_NumSolutionRef))
        fprintf(obj_file_ptr, "%s%s = %s;\n", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_REFERENCE)),
                EV_NS(EVM_SolutionRefToName(SolutionRef)));

    int num_reds = NumRedundancyDef();
    for (ii = 0; ii < num_reds; ii++)
    {
        const EVM_RedundancyDef* RD = GetRedundancyDef(ii);
        if (RD != NULL)
        {
            fprintf(obj_file_ptr, "%s%s {\n", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_REDUNDANCY)));
            fprintf(obj_file_ptr, "%s%s = %d:%d;\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_SIZE)),
                    RD->GetRowSize(), RD->GetColSize());
            EVM_Coord tl = RD->GetTopLeft();
            EVM_Coord br = RD->GetBotRight();
            if (tl.GetRow() >= 0)
                fprintf(obj_file_ptr, "%s%s = %d:%d , %d:%d;\n", EV_NS(Indent(indent + 1)),
                        EV_NS(MAKE_KEYWORD(EVA_AREA)), tl.GetRow(), tl.GetCol(), br.GetRow(), br.GetCol());
            EVM_Coord rmod = RD->GetRepairMod();
            if (rmod.GetRow() >= 0)
                fprintf(obj_file_ptr, "%s%s = %d:%d;\n", EV_NS(Indent(indent + 1)),
                        EV_NS(MAKE_KEYWORD(EVA_MODULO)), rmod.GetRow(), rmod.GetCol());
            EVM_SolutionDisplay disp = RD->GetSolutionDisplay();
    	    if ((disp != EVM_BothPoints) && (disp < EVM_NumSolutionDisplay))
                fprintf(obj_file_ptr, "%s%s = %s;\n", EV_NS(Indent(indent + 1)),
					EV_NS(MAKE_KEYWORD(EVA_DISPLAY)),
                        EV_NS(EVM_SolutionDisplayToName(disp)));

            fprintf(obj_file_ptr, "%s}\n", EV_NS(Indent(indent)));
	}
    }

   fprintf(obj_file_ptr,
           "}\n");
}

boolean EVA_BitMap::
Load()
{
    throw std::runtime_error(__PRETTY_FUNCTION__);

   if (GetShmAddr() != NULL)
      return TRUE;

   EV_BitMapContainer* bm = NULL;

    if (GetName() != NULL)
   {
        bm = (EV_BitMapContainer*)TR_FindSymbol(GetName(), GetObjType());
        if (bm == NULL)
            return FALSE;


        boolean              request = FALSE;
        boolean              overlay = FALSE;
        InternalObjectValue* iov
            = ObjectProcess::RequestOverlay(bm, request, overlay);
        if (request && overlay)
        {
            bm->Destruct(TRUE); // LTXtr11686 - add new overlay flag
            bm = new (BASE_SHMINFO) EV_BitMapContainer(GetName());
            if (iov)
                iov->set_internal_value(bm);
        } // if request overlay and do overlay

        if (iov)
            delete iov;
      bm->ResetOverlay();
        if (bm->IsLoaded())
            return TRUE;
      bm->SetLoaded();
        if (request && !overlay)
            return TRUE;
   }
   else
   {
        bm = new (BASE_SHMINFO) EV_BitMapContainer;
    }

   SetShmAddr(bm);

   if (GetAioPath() != NULL)
      bm->PutAioPathName(GetAioPath());
   if (GetAioFile() != NULL)
      bm->PutAioFileName(GetAioFile());

    if (GetComment() != NULL)
   {
        bm->PutComment(GetComment());
    }

    if (GetFlavorFilter() != NULL)
        bm->PutFlavorFilter((const char*)GetFlavorFilter());

    bm->SetUserPrivacy(GetPrivacy());
    
   if (NRows > 0)
        bm->SetNumRows(NRows);

   if (NCols > 0)
        bm->SetNumCols(NCols);

//   evB_coord_data *Arr = (evB_coord_data *) CoordData.GetArray ();
    for (int ii = 0; ii <= CoordNum; ii++)
    {
        EVM_GlobalCoords& GC = bm->ObtainGlobalCoords(ii);
        if (CoordData[ii]->BitMap != NULL)
        {
            EVA_ObjectRef       ref(CoordData[ii]->BitMap);
            EV_BitMapContainer* source_bm = (EV_BitMapContainer*)ref.GetObjAndLoad();
	 if (source_bm != NULL)
                GC.SetSourceBM(*source_bm);
      }
      EVM_Coord temp;
        if (CoordData[ii]->STop >= 0)
        {
            temp.Set(CoordData[ii]->STop, CoordData[ii]->SLeft);
            GC.SetSourceTopLeft(temp);
        }
        if (CoordData[ii]->SBot >= 0)
        {
            temp.Set(CoordData[ii]->SBot, CoordData[ii]->SRight);
            GC.SetSourceBotRight(temp);
        }
        if (CoordData[ii]->DTop >= 0)
        {
            temp.Set(CoordData[ii]->DTop, CoordData[ii]->DLeft);
            GC.SetDestTopLeft(temp);
        }
        for (int flipRule = 0; flipRule < EVM_MaxFlipRule; flipRule++)
        {
            if (EV_BitMapFlipRuleToName((EV_BitMapFlipRule)flipRule) == CoordData[ii]->FlipAsciiStr)
            {
                GC.SetFlipRule((EV_BitMapFlipRule)flipRule);
                break;
            }
        }
        for (int rotateRule = 0; rotateRule < EVM_MaxRotateRule; rotateRule++)
        {
            if (EV_BitMapRotateRuleToName((EV_BitMapRotateRule)rotateRule) == CoordData[ii]->RotateAsciiStr)
            {
                GC.SetRotateRule((EV_BitMapRotateRule)rotateRule);
                break;
            }
        }
    }


    return TRUE;
}


void EV_BitMapContainer::
    Save__vtl(FILE* parent_file_ptr, int indent)
{
    tr_check_shm_sem_c CheckShm(__FILE__, __LINE__);

    EVResource  KeyWord(EV_KEYWORD);
    const char* name_str     = GetName();
    FILE*       obj_file_ptr = NULL;
    /* first, save the fields associated with base symbol */
    SaveCommonFields(parent_file_ptr, indent, &obj_file_ptr);

    if (obj_file_ptr == NULL)
        return;

    fprintf(obj_file_ptr, "%s%s %s {\n",
            EV_NS(Indent(indent)),
            EV_NS(ev_GetAsciiTypeStr(GetType())),
            EV_NS((name_str != NULL ? name_str : "")));

    {
        indent++;
        const char* comment = BaseSymbol::GetComment();
        if (comment != NULL)
        {
            fprintf(obj_file_ptr,
                    "%s%s = \"%s\";\n",
                    EV_NS(Indent(indent)),
                    EV_NS(MAKE_KEYWORD(EVA_COMMENT)),
                    EV_NS(comment));
        }

        if (GetFlavorFilter() != NULL)
        {
            fprintf(obj_file_ptr,
                    "%s%s = \"%s\";\n",
                    EV_NS(Indent(indent)),
                    EV_NS(MAKE_KEYWORD(EVA_FLAVOR_FILTER)),
                    EV_NS(GetFlavorFilter()));
        }

        if (GetNumRows() > 0)
        {
            fprintf(obj_file_ptr, "%s%s = %d;\n", EV_NS(Indent(indent)),
                    EV_NS(MAKE_KEYWORD(EVA_NUMROW)), GetNumRows());
        }
        if (GetNumCols() > 0)
        {
            fprintf(obj_file_ptr, "%s%s = %d;\n", EV_NS(Indent(indent)),
                    EV_NS(MAKE_KEYWORD(EVA_NUMCOL)), GetNumCols());
        }
        int ncoords = NumGlobalCoords();
        for (int ii = 0; ii < ncoords; ii++)
        {
            const EVM_GlobalCoords* GC = GetGlobalCoords(ii);
            if (GC != NULL)
            {
                fprintf(obj_file_ptr, "%s%s {\n", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_GLOBAL)));
                indent++;
                const EV_BitMapContainer* sbm = GC->GetSourceBM();
                if ((sbm != NULL) && (sbm->GetName() != NULL))
                {
                    EVM_Coord tl = GC->GetSourceTopLeft();
                    EVM_Coord br = GC->GetSourceBotRight();
                    fprintf(obj_file_ptr, "%s%s = %s, %d:%d, %d:%d;\n", EV_NS(Indent(indent)),
                            EV_NS(MAKE_KEYWORD(EVA_SOURCE)), EV_NS(sbm->GetName()), tl.GetRow(),
                            tl.GetCol(), br.GetRow(), br.GetCol());
                }
                EVM_Coord tl = GC->GetDestTopLeft();
                if (tl.GetRow() >= 0)
                {
                    fprintf(obj_file_ptr, "%s%s = %d:%d;\n", EV_NS(Indent(indent)),
                            EV_NS(MAKE_KEYWORD(EVA_DESTINATION)), tl.GetRow(), tl.GetCol());
                }
                if (GC->GetFlipRule() != EVM_NoFlipping)
                    fprintf(obj_file_ptr, "%s%s = %s;\n", EV_NS(Indent(indent)),
                            EV_NS(MAKE_KEYWORD(EVA_FLIP)),
                            EV_NS(EV_BitMapFlipRuleToName(GC->GetFlipRule())));
                if (GC->GetRotateRule() != EVM_NoRotation)
                    fprintf(obj_file_ptr, "%s%s = %s;\n", EV_NS(Indent(indent)),
                            EV_NS(MAKE_KEYWORD(EVA_ROTATION)),
                            EV_NS(EV_BitMapRotateRuleToName(GC->GetRotateRule())));
                indent--;
                fprintf(obj_file_ptr, "%s}\n", EV_NS(Indent(indent)));
            }
        }
    }

    fprintf(obj_file_ptr,
            "}\n");
}
#endif