
/************************************************************
     FileName: aio_waferdescriptor.cxx
     Used by: ObjectProcessorXS
     ************** History List **********************
     05-17-95   Jerry Yeung    Init
     07-16-97   Shirley T.     Adding Region Timer.

*************************************************************/


#include <stdio.h>

// #include "CodedString.hxx"

// #include "aio.hxx"
// #include "include/object_load.hxx"
// #include "aio.tab.h"
#include "BaseSymbolLoadVisitor.h"
#include "ObjectProcessorUtils.h"
#include "ProgramDataObjectFactory.h"
#include "program_data/WaferDescriptor.h"
#include "include/WaferDescriptor.hxx"

using namespace std;
using namespace stgcore;
using namespace stgcore::ObjectProcessor;

// Register the GetWaferDescriptor function (which takes a WaferDescriptor BaseSymbol object as input and
// outputs a ProgramData::WaferDescriptor object) with the central dispatcher.
std::shared_ptr<ProgramData::WaferDescriptor> GetWaferDescriptor(const BaseSymbol* object);
namespace {
    RegisterFactoryFunction registerWaferDescriptor(EV_WAFER_DESCRIPTOR, GetWaferDescriptor);
}

ev_wfr_Direction convertDirection(ProgramData::WaferDirection direction)
{
    switch (direction)
    {
    case ProgramData::WaferDirection::Left: return ev_wfr_Direction::Left;
    case ProgramData::WaferDirection::Right: return ev_wfr_Direction::Right;
    case ProgramData::WaferDirection::Top: return ev_wfr_Direction::Top;
    case ProgramData::WaferDirection::Bottom: return ev_wfr_Direction::Bottom;
    }
    return ev_wfr_Direction::Undefined_direction;
}

ProgramData::WaferDirection convertDirection(ev_wfr_Direction direction)
{
    switch (direction)
    {
    case ev_wfr_Direction::Left: return ProgramData::WaferDirection::Left;
    case ev_wfr_Direction::Right: return ProgramData::WaferDirection::Right;
    case ev_wfr_Direction::Top: return ProgramData::WaferDirection::Top;
    default: return ProgramData::WaferDirection::Bottom;
    }
}

ev_wfr_Indicator convertIndicator(ProgramData::WaferIndicator indicator)
{
    switch (indicator)
    {
    case ProgramData::WaferIndicator::Flat: return ev_wfr_Indicator::Flat;
    case ProgramData::WaferIndicator::Notch: return ev_wfr_Indicator::Notch;
    }
    return ev_wfr_Indicator::Undefined_indicator;
}

ProgramData::WaferIndicator convertIndicator(ev_wfr_Indicator indicator)
{
    switch (indicator)
    {
    case ev_wfr_Indicator::Flat: return ProgramData::WaferIndicator::Flat;
    default: return ProgramData::WaferIndicator::Notch;
    }
}

const char* convertSubstrateType(ProgramData::SubstrateType type)
{
    switch (type)
    {
    case ProgramData::SubstrateType::Wafer: return "Wafer";
    case ProgramData::SubstrateType::Strip: return "Strip";
    case ProgramData::SubstrateType::Tray: return "Tray";
    }
    return "";
}

const char* convertOriginLocation(ProgramData::WaferOriginLocation origin)
{
    switch (origin)
    {
    case ProgramData::WaferOriginLocation::LowerLeft: return "LowerLeft";
    case ProgramData::WaferOriginLocation::UpperRight: return "UpperRight";
    case ProgramData::WaferOriginLocation::LowerRight: return "LowerRight";
    case ProgramData::WaferOriginLocation::UpperLeft: return "UpperLeft";
    case ProgramData::WaferOriginLocation::Center: return "Center";
    }
    return "";
}

void BaseSymbolLoadVisitor::visit(const ProgramData::WaferDescriptor& programDataWaferDescriptor)
{
    if (object->GetType() != EV_WAFER_DESCRIPTOR)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    EVO_WaferDescriptor* waferDescriptor = static_cast<EVO_WaferDescriptor*>(object);

    if (waferDescriptor == nullptr || waferDescriptor->IsLoaded())
        return;

    waferDescriptor->SetLoaded();

    // Transfer base object properties to base symbol
    LoadBaseSymbol(programDataWaferDescriptor, waferDescriptor);

    if (programDataWaferDescriptor.diameter)
    {
        Expr* diameter = waferDescriptor->GetDiamterExpr();
        if (diameter == NULL)
            ObjectProcessorError("Bad Diameter expr");
        else
            LoadExpression(diameter, *programDataWaferDescriptor.diameter);
    }

    if (programDataWaferDescriptor.dieXLength)
    {
        Expr* dieXLength = waferDescriptor->GetDieXExpr();
        if (dieXLength == NULL)
            ObjectProcessorError("Bad DieXLength expr");
        else
            LoadExpression(dieXLength, *programDataWaferDescriptor.dieXLength);
    }

    if (programDataWaferDescriptor.dieYLength)
    {
        Expr* dieYLength = waferDescriptor->GetDieYExpr();
        if (dieYLength == NULL)
            ObjectProcessorError("Bad DieYLength expr");
        else
            LoadExpression(dieYLength, *programDataWaferDescriptor.dieYLength);
    }

    if (programDataWaferDescriptor.orientation)
        waferDescriptor->Orientation(convertDirection(*programDataWaferDescriptor.orientation));

    if (programDataWaferDescriptor.indicator)
        waferDescriptor->Indicator(convertIndicator(*programDataWaferDescriptor.indicator));

    if (programDataWaferDescriptor.numberOfDie)
        waferDescriptor->NumberOfDie(*programDataWaferDescriptor.numberOfDie);

    if (programDataWaferDescriptor.xCoordinateFirstDie)
        waferDescriptor->XCoord1stDie(*programDataWaferDescriptor.xCoordinateFirstDie);

    if (programDataWaferDescriptor.yCoordinateFirstDie)
        waferDescriptor->YCoord1stDie(*programDataWaferDescriptor.yCoordinateFirstDie);

    if (programDataWaferDescriptor.xPositionFirstDie)
        waferDescriptor->XPosition1stDie(*programDataWaferDescriptor.xPositionFirstDie);

    if (programDataWaferDescriptor.yPositionFirstDie)
        waferDescriptor->YPosition1stDie(*programDataWaferDescriptor.yPositionFirstDie);

    if (programDataWaferDescriptor.increasingXDirection)
        waferDescriptor->IncreasingXDirection(convertDirection(*programDataWaferDescriptor.increasingXDirection));

    if (programDataWaferDescriptor.increasingYDirection)
        waferDescriptor->IncreasingYDirection(convertDirection(*programDataWaferDescriptor.increasingYDirection));

    if (programDataWaferDescriptor.autoSaveEnable)
    {
        Expr* autoSaveExpr = waferDescriptor->GetAutoSaveEnableExpr();
        LoadExpression(autoSaveExpr, *programDataWaferDescriptor.autoSaveEnable);
    }

    if (programDataWaferDescriptor.saveDestination)
        waferDescriptor->SaveDestination(programDataWaferDescriptor.saveDestination->c_str());

    if (programDataWaferDescriptor.substrateType)
        waferDescriptor->SetSubstrateType(convertSubstrateType(*programDataWaferDescriptor.substrateType));

    if (programDataWaferDescriptor.originLocation)
        waferDescriptor->SetOriginLocation(convertOriginLocation(*programDataWaferDescriptor.originLocation));

    if (programDataWaferDescriptor.numXDie)
    {
        Expr* numXDie = waferDescriptor->GetNumXDieExpr();
        if (numXDie == NULL)
            ObjectProcessorError("Bad NumXDie expr");
        else
            LoadExpression(numXDie, *programDataWaferDescriptor.numXDie);
    }

    if (programDataWaferDescriptor.numYDie)
    {
        Expr* numYDie = waferDescriptor->GetNumYDieExpr();
        if (numYDie == NULL)
            ObjectProcessorError("Bad NumYDie expr");
        else
            LoadExpression(numYDie, *programDataWaferDescriptor.numYDie);
    }


    // BaseSymbol* active_wafer_map = EV_CURTP->GetActiveWaferMap();

    // if (active_wafer_map->GetType() == EV_WAFER_DESCRIPTOR && active_wafer_map->GetName() == programDataWaferDescriptor.name.value())
    //     EV_CURTP->SetActiveWaferMap(waferDescriptor);
}

std::shared_ptr<ProgramData::WaferDescriptor> GetWaferDescriptor(const BaseSymbol* object)
{
    tr_check_shm_sem_c                            CheckShm(__FILE__, __LINE__);
    std::shared_ptr<ProgramData::WaferDescriptor> rval = std::shared_ptr<ProgramData::WaferDescriptor>(new ProgramData::WaferDescriptor());

    // verify passed in object is expected type
    if (!object || object->GetType() != EV_WAFER_DESCRIPTOR)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    SaveBaseSymbol(object, *rval); // transfer base object fields from BaseSymbol to ProgramData object

    const EVO_WaferDescriptor* waferDescriptor = static_cast<const EVO_WaferDescriptor*>(object);

    const Expr* expr = const_cast<EVO_WaferDescriptor*>(waferDescriptor)->GetDiamterExpr();
    if (expr && !expr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
        rval->diameter = GetExpression(expr);

    expr = const_cast<EVO_WaferDescriptor*>(waferDescriptor)->GetDieXExpr();
    if (expr && !expr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
        rval->dieXLength = GetExpression(expr);

    expr = const_cast<EVO_WaferDescriptor*>(waferDescriptor)->GetDieYExpr();
    if (expr && !expr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
        rval->dieYLength = GetExpression(expr);

    ev_wfr_Direction orientation = const_cast<EVO_WaferDescriptor*>(waferDescriptor)->Orientation();
    if (orientation != ev_wfr_Direction::Undefined_direction)
        rval->orientation = convertDirection(orientation);

    ev_wfr_Indicator indicator = const_cast<EVO_WaferDescriptor*>(waferDescriptor)->GetIndicator();
    if (indicator != ev_wfr_Indicator::Undefined_indicator)
        rval->indicator = indicator == ev_wfr_Indicator::Flat ? ProgramData::WaferIndicator::Flat : ProgramData::WaferIndicator::Notch;

    rval->numberOfDie = const_cast<EVO_WaferDescriptor*>(waferDescriptor)->NumberOfDie();

    auto coord = const_cast<EVO_WaferDescriptor*>(waferDescriptor)->XCoord1stDie();
    if (coord != 0)
        rval->xCoordinateFirstDie = coord;

    coord = const_cast<EVO_WaferDescriptor*>(waferDescriptor)->YCoord1stDie();
    if (coord != 0)
        rval->yCoordinateFirstDie = coord;

    auto pos = const_cast<EVO_WaferDescriptor*>(waferDescriptor)->XPosition1stDie();
    if (pos != 0)
        rval->xPositionFirstDie = pos;

    pos = const_cast<EVO_WaferDescriptor*>(waferDescriptor)->YPosition1stDie();
    if (pos != 0)
        rval->yPositionFirstDie = pos;

    ev_wfr_Direction direction = const_cast<EVO_WaferDescriptor*>(waferDescriptor)->IncreasingXDirection();
    if (direction != ev_wfr_Direction::Undefined_direction)
        rval->increasingXDirection = convertDirection(direction);

    direction = const_cast<EVO_WaferDescriptor*>(waferDescriptor)->IncreasingYDirection();
    if (direction != ev_wfr_Direction::Undefined_direction)
        rval->increasingYDirection = convertDirection(direction);

    const Expr* autoSaveExpr = const_cast<EVO_WaferDescriptor*>(waferDescriptor)->GetAutoSaveEnableExpr();
    if (autoSaveExpr && !autoSaveExpr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
        rval->autoSaveEnable = GetExpression(autoSaveExpr);

    const char* destination = const_cast<EVO_WaferDescriptor*>(waferDescriptor)->SaveDestination();
    if (destination && *destination)
        rval->saveDestination = destination;

    const char* substrate_type = const_cast<EVO_WaferDescriptor*>(waferDescriptor)->GetSubstrateType();
    if (substrate_type != NULL && strcmp(substrate_type, "Wafer"))
        rval->substrateType = substrate_type;

    const char* origin = const_cast<EVO_WaferDescriptor*>(waferDescriptor)->GetOriginLocation();
    if (origin != NULL && strcmp(origin, "LowerLeft"))
        rval->originLocation = origin;

    expr = const_cast<EVO_WaferDescriptor*>(waferDescriptor)->GetNumXDieExpr();
    if (expr && !expr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
        rval->numXDie = GetExpression(expr);

    expr = const_cast<EVO_WaferDescriptor*>(waferDescriptor)->GetNumYDieExpr();
    if (expr && !expr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
        rval->numYDie = GetExpression(expr);

    return rval;
}
#ifdef LEGACY_ASCII


boolean EVA_WaferDescriptor::
Load()
{

    throw std::runtime_error(__PRETTY_FUNCTION__);

    if (GetShmAddr() != NULL)
        return TRUE;

    EVO_WaferDescriptor* wfd                  = NULL;
    boolean set_active_wafer_map = FALSE;
    EVResource evr(EV_WAFER_DESCRIPTOR);

    if (GetName() != NULL)
    {
        EVO_WaferDescriptor* an_obj = (EVO_WaferDescriptor*)TR_FindSymbol(GetName(), GetObjType());
        if (an_obj == NULL)
            return FALSE;

       boolean request = FALSE;
       boolean overlay = FALSE;
       InternalObjectValue* iov
            = ObjectProcess::RequestOverlay(an_obj, request, overlay);
        if (request && overlay)
       {
  	 // reset the Active WaferMap if overlaying it.
	  BaseSymbol* active_wafer_map = EV_CURTP->GetActiveWaferMap();
	  if (active_wafer_map == an_obj)
	    set_active_wafer_map = TRUE;

            an_obj->Destruct(TRUE); // LTXtr11686 - add new overlay flag
            an_obj = new (BASE_SHMINFO) EVO_WaferDescriptor(GetName());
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
       wfd = an_obj;
    }
    else
    {
        wfd = new (BASE_SHMINFO) EVO_WaferDescriptor();
    }
    SetShmAddr(wfd);

    if (GetAioPath() != NULL)
        wfd->PutAioPathName(GetAioPath());
    if (GetAioFile() != NULL)
        wfd->PutAioFileName(GetAioFile());

    CodedString	buf;
    if (GetComment() != NULL)
    {
        wfd->PutComment(buf.GetDecodeString(GetComment()));
    }
    if (GetFlavorFilter() != NULL)
        wfd->PutFlavorFilter(GetFlavorFilter());

    wfd -> SetUserPrivacy(GetPrivacy());   

    if (SubstrateType != NULL) 	  // This should be before the rest of the fields
        wfd->SetSubstrateType(SubstrateType);

    if (OriginLocation != NULL)
        wfd->SetOriginLocation(OriginLocation);

    Expr* ee = NULL;
    if (Diameter != NULL)
    {
        ee = wfd->GetDiamterExpr();
        if (ee == NULL)
        {
            ObjectProcessorError("Bad %s expr", evr.GetResourceLabel(WFD_Diameter));
            return FALSE;
        }
        Diameter->Load(ee);
    }

    if (NumXDie != NULL)
    {
        ee = wfd->GetNumXDieExpr();
        if (ee == NULL)
        {
            ObjectProcessorError("Bad %s expr", evr.GetResourceLabel(WFD_NumXDie));
            return FALSE;
        }
        NumXDie->Load(ee);
    }

    if (NumYDie != NULL)
    {
        ee = wfd->GetNumYDieExpr();
        if (ee == NULL)
        {
            ObjectProcessorError("Bad %s expr", evr.GetResourceLabel(WFD_NumYDie));
            return FALSE;
        }
        NumYDie->Load(ee);
    }

    if (DieXLength != NULL)
    {
        ee = wfd->GetDieXExpr();
        if (ee == NULL)
        {
            ObjectProcessorError("Bad %s expr", evr.GetResourceLabel(WFD_DieXLength));
            return FALSE;
        }
        DieXLength->Load(ee);
    }

    if (DieYLength != NULL)
    {
        ee = wfd->GetDieYExpr();
        if (ee == NULL)
        {
            ObjectProcessorError("Bad %s expr", evr.GetResourceLabel(WFD_DieYLength));
            return FALSE;
        }
        DieYLength->Load(ee);
    }

    if (Orientation != -1)
        wfd->Orientation(ev_wfr_Direction(Orientation));
    if (Indicator != -1)
        wfd->Indicator(ev_wfr_Indicator(Indicator));
    if (IncreasingXDirection != -1)
        wfd->IncreasingXDirection(ev_wfr_Direction(IncreasingXDirection));
    if (IncreasingYDirection != -1)
        wfd->IncreasingYDirection(ev_wfr_Direction(IncreasingYDirection));

    if (NumberOfDie > 0)
        wfd->NumberOfDie((unsigned)NumberOfDie);
    if (XCoord1stDie != INT_MIN)
        wfd->XCoord1stDie(XCoord1stDie);
    if (YCoord1stDie != INT_MIN)
        wfd->YCoord1stDie(YCoord1stDie);
    if (XPosition1stDie != INT_MIN)
        wfd->XPosition1stDie(XPosition1stDie);
    if (YPosition1stDie != INT_MIN)
        wfd->YPosition1stDie(YPosition1stDie);

	if (AutoSaveEnable)
        AutoSaveEnable->Load(wfd->GetAutoSaveEnableExpr());

    if (SaveDestination)
        wfd->SaveDestination(SaveDestination);

    // overlaying the active WaferMap, reset the pointer to the new object.
    if (set_active_wafer_map)
      EV_CURTP->SetActiveWaferMap(wfd);

    return TRUE;
}


void EVO_WaferDescriptor::
Save__vtl(FILE* parent_file_ptr, int indent)
{

    tr_check_shm_sem_c CheckShm(__FILE__, __LINE__);

    EVResource KeyWord(EV_KEYWORD);
    EVResource WaferDescKey(EV_WAFER_DESCRIPTOR);

    const char* name_str     = GetName();
    FILE*       obj_file_ptr = NULL;
/* first, save the fields associated with base symbol */
    SaveCommonFields(parent_file_ptr, indent, &obj_file_ptr);

    if (obj_file_ptr == NULL)
        return;

                                  /* second, save the specific object fields */
    fprintf(obj_file_ptr, "%s%s %s {\n",
            EV_NS(Indent(indent)), EV_NS(ev_GetAsciiTypeStr(GetType())), EV_NS((name_str != NULL ? name_str : "")));
    if (GetFlavorFilter() != NULL)
        fprintf(obj_file_ptr, "%s%s = \"%s\";\n", EV_NS(Indent(indent + 1)),
        EV_NS(MAKE_KEYWORD(EVA_FLAVOR_FILTER)), EV_NS(GetFlavorFilter()));


    CodedString	buf;
    const char* comment = BaseSymbol::GetComment();
    if (comment != NULL)
        fprintf(obj_file_ptr, "%s%s = \"%s\";\n", EV_NS(Indent(indent + 1)),
        EV_NS(MAKE_KEYWORD(EVA_COMMENT)), EV_NS(buf.GetEncodeString(comment)));

    const char* substrate_type = GetSubstrateType();
    if ((substrate_type != NULL) && (strcmp(substrate_type, "Wafer")))  // "Wafer" is the default
        fprintf(obj_file_ptr, "%s%s = \"%s\";\n", EV_NS(Indent(indent + 1)), EV_NS(WaferDescKey.GetResourceLabel(WFD_SubstrateType)), substrate_type);

    if (!Diameter_.IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
    {
        fprintf(obj_file_ptr, "%s%s = ", EV_NS(Indent(indent + 1)), EV_NS(WaferDescKey.GetResourceLabel(WFD_Diameter)));
        Diameter_.Save(obj_file_ptr);
    }

    if (!DieXLength_.IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
    {
        fprintf(obj_file_ptr, "%s%s = ", EV_NS(Indent(indent + 1)), EV_NS(WaferDescKey.GetResourceLabel(WFD_DieXLength)));
        DieXLength_.Save(obj_file_ptr);
    }

    if (!DieYLength_.IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
    {
        fprintf(obj_file_ptr, "%s%s = ", EV_NS(Indent(indent + 1)), EV_NS(WaferDescKey.GetResourceLabel(WFD_DieYLength)));
        DieYLength_.Save(obj_file_ptr);
    }

    if (!NumXDie_.IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
    {
        fprintf(obj_file_ptr, "%s%s = ", EV_NS(Indent(indent + 1)), EV_NS(WaferDescKey.GetResourceLabel(WFD_NumXDie)));
        NumXDie_.Save(obj_file_ptr);
    }

    if (!NumYDie_.IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
    {
        fprintf(obj_file_ptr, "%s%s = ", EV_NS(Indent(indent + 1)), EV_NS(WaferDescKey.GetResourceLabel(WFD_NumYDie)));
        NumYDie_.Save(obj_file_ptr);
    }

    const char* origin = GetOriginLocation();
    if ((origin != NULL) && (strcmp(origin, "LowerLeft")))  // "LowerLeft" is the default
        fprintf(obj_file_ptr, "%s%s = %s;\n", EV_NS(Indent(indent + 1)), EV_NS(WaferDescKey.GetResourceLabel(WFD_OriginLocation)), origin);

    if (Orientation_ != Undefined_direction)
        fprintf(obj_file_ptr, "%s%s = %s;\n", EV_NS(Indent(indent + 1)), EV_NS(WaferDescKey.GetResourceLabel(WFD_Orientation)), EV_NS(::Name(Orientation_)));

    if ((int)Indicator_ != (int)Undefined_direction)
        fprintf(obj_file_ptr, "%s%s = %s;\n", EV_NS(Indent(indent + 1)), EV_NS(WaferDescKey.GetResourceLabel(WFD_Indicator)), EV_NS(::Name(Indicator_)));

    if (NumberOfDie_ > 0)
        fprintf(obj_file_ptr, "%s%s = %d;\n", EV_NS(Indent(indent + 1)), EV_NS(WaferDescKey.GetResourceLabel(WFD_NumberOfDie)), (int)NumberOfDie_);

    if (XCoord1stDie_ != 0)
        fprintf(obj_file_ptr, "%s%s = %d;\n", EV_NS(Indent(indent + 1)), EV_NS(WaferDescKey.GetResourceLabel(WFD_XCoord1stDie)), XCoord1stDie_);

    if (YCoord1stDie_ != 0)
        fprintf(obj_file_ptr, "%s%s = %d;\n", EV_NS(Indent(indent + 1)), EV_NS(WaferDescKey.GetResourceLabel(WFD_YCoord1stDie)), YCoord1stDie_);

    if (XPosition1stDie_ != 0)
        fprintf(obj_file_ptr, "%s%s = %d;\n", EV_NS(Indent(indent + 1)), EV_NS(WaferDescKey.GetResourceLabel(WFD_XPosition1stDie)), XPosition1stDie_);

    if (YPosition1stDie_ != 0)
        fprintf(obj_file_ptr, "%s%s = %d;\n", EV_NS(Indent(indent + 1)), EV_NS(WaferDescKey.GetResourceLabel(WFD_YPosition1stDie)), YPosition1stDie_);

    if (IncreasingXDirection_ != Undefined_direction)
        fprintf(obj_file_ptr, "%s%s = %s;\n", EV_NS(Indent(indent + 1)), EV_NS(WaferDescKey.GetResourceLabel(WFD_IncreasingXDirection)), EV_NS(::Name(IncreasingXDirection_)));

    if (IncreasingYDirection_ != Undefined_direction)
        fprintf(obj_file_ptr, "%s%s = %s;\n", EV_NS(Indent(indent + 1)), EV_NS(WaferDescKey.GetResourceLabel(WFD_IncreasingYDirection)), EV_NS(::Name(IncreasingYDirection_)));

    if (!AutoSaveEnable_.IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
    {
        fprintf(obj_file_ptr, "%s%s = ", EV_NS(Indent(indent + 1)),
                EV_NS(WaferDescKey.GetResourceLabel(WFD_AutoSaveEnable)));
        AutoSaveEnable_.Save(obj_file_ptr);
    }

    const char* path = SaveDestination();
    if (path && *path)
    {
        const char* format = "%s%s = \"'%s'\";\n";
        if (*path == '\'' && path[strlen(path) - 1] == '\'')
            format = "%s%s = \"%s\";\n";
        fprintf(obj_file_ptr, format, EV_NS(Indent(indent + 1)),
                EV_NS(WaferDescKey.GetResourceLabel(WFD_SaveDestination)), path);
    }

    fprintf(obj_file_ptr, "%s}\n", EV_NS(Indent(indent)));
}
#endif
