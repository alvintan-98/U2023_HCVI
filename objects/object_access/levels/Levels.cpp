////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Sean Hunter (shunter)
// Module:  Levels.cpp
// Created: Friday August 10, 2007
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2007/08/10       Initial implementation, shunter_UTL_115521
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <Levels.hxx>
#include <UTLErrorHandler.hxx>

// IMPORT -- LOCAL LIBRARIES ***************************************************
#include <Unison.h>
#include <UTL_TracerExtensions.h>

#include <BaseObjSupport.h>
#include <dev/PinSupport.h>
#include <BasicVarInterface.h>
#include <UTL_UTest.h>
#include <RunTimeData.hxx>
#include "UTL_ModelInterface.h"

// UTL NAMESPACE
namespace UTL
{
// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

// STRUCT DECLARATION

typedef std::map<std::string, FloatM> utl_LevelInfoMap;
typedef utl_LevelInfoMap::value_type utl_LevelInfoMapPair;

// CLASS IMPLEMENTATION ********************************************************

Levels::Levels()
   : Object( OBJ_LEVELS, 0 )
{ UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO( OBJ_LEVELS );
}

//------------------------------------------------------------------------------
Levels::Levels( const Object& the_ot )
   : Object( OBJ_LEVELS, 0 )
{ UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO( OBJ_LEVELS );

          utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
    const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( Levels * ) &the_ot ) ).HD );

    if( ohd.EO.IsLocal )
    {
       UTL_ErrorTrace trace( "Levels::Levels( const Object& )" );
       UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                        "Invalid Parameter: The pass in object is local.",
                        NULL, __FILE__, __LINE__ );
       return;
    }

    // Directly assign in the constructor
    // This is safe and required for lazy lookup
    hd = ohd;

    hd.EO.TypeUL = false;
    // Set the type locked to OBJ_LEVELS
    // CheckHandle will make sure the type matches when the lookup is finally completed
    hd.EO.Type   = OBJ_LEVELS;

    utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_LEVELS, the_ot );
}

//------------------------------------------------------------------------------
Levels::Levels( const Levels& the_ot )
   : Object( OBJ_LEVELS, 0 )
{ UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO( OBJ_LEVELS );

          utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
    const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

    if( ohd.EO.IsLocal )
    {
       UTL_ErrorTrace trace( "Levels::Levels( const Level& )" );
       UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                        "Invalid Parameter: The pass in object is local.",
                        NULL, __FILE__, __LINE__ );
       return;
    }

    // Directly assign in the constructor
    // This is safe and required for lazy lookup
    hd = ohd;

    hd.EO.TypeUL = false;
    // Set the type locked to OBJ_LEVELS
    // CheckHandle will make sure the type matches when the lookup is finally completed
    hd.EO.Type   = OBJ_LEVELS;

    utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_LEVELS, the_ot );
}

//--------------------------------------------------------------------------
Levels::Levels(const MagicVar & ot)
    : Object(OBJ_LEVELS,0)
{ UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO( OBJ_LEVELS );

    utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((const Levels *)&ot) -> HD);
    hd.EO.MType = ohd.EO.MType;
    hd.EO.PtrIndex = ohd.EO.PtrIndex;
    hd.EO.TypeUL = false;
}

//------------------------------------------------------------------------------
Levels::Levels( const StringS& the_name )
   : Object( OBJ_LEVELS, 0 )
{ UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO( OBJ_LEVELS );
    utl_ObjectAccessor::instance().SetupGetHandle( HD, the_name );
}

//------------------------------------------------------------------------------
Levels::Levels( const char* the_name )
   : Object( OBJ_LEVELS, 0 )
{ UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO( OBJ_LEVELS );
    utl_ObjectAccessor::instance().SetupGetHandle( HD, the_name );
}

//------------------------------------------------------------------------------
Levels::~Levels()
{ UTL_TRACE_OBJECTS_NONCONST();
}

//------------------------------------------------------------------------------
Levels& Levels::operator=( const Object& the_ot )
{ UTL_TRACE_OBJECTS_NONCONST();
          utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
    const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( Levels * ) &the_ot ) ).HD );

    if( hd.EO.IsLocal || ohd.EO.IsLocal )
    {
       UTL_ErrorTrace trace( "Levels::operator=( const Object& )" );
       UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                        "Invalid Parameter: One of the object is local.",
                        NULL, __FILE__, __LINE__ );
       return( *this );
    }

    const bool isBasic = hd.EO.IsBasic;
    const bool typeUL  = hd.EO.TypeUL;

    // Clear the BaseSymbol pointer
    // If the assignment fails, the object should be UTL_VOID
    hd.EO.PtrIndex = 0;

    utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_LEVELS, the_ot );

    // Safe to to a direct assignment here because if the object was
    // invalid and not a lazy lookup, the above CheckHandle would have thrown
    hd = ohd;

    hd.EO.IsBasic = isBasic;
    hd.EO.TypeUL  = typeUL;
    hd.EO.Type    = OBJ_LEVELS;
    return( *this );
}

//------------------------------------------------------------------------------
Levels& Levels::operator=( const Levels& the_ot )
{ UTL_TRACE_OBJECTS_NONCONST();
          utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
    const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( the_ot.HD );

    if( hd.EO.IsLocal || ohd.EO.IsLocal )
    {
       UTL_ErrorTrace trace( "Levels::operator=( const Levels& )" );
       UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                        "Invalid Parameter: One of the object is local.",
                        NULL, __FILE__, __LINE__ );
       return( *this );
    }

    const bool isBasic = hd.EO.IsBasic;
    const bool typeUL  = hd.EO.TypeUL;

    // Clear the BaseSymbol pointer
    // If the assignment fails, the object should be UTL_VOID
    hd.EO.PtrIndex = 0;

    utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_LEVELS, the_ot );

    // Safe to to a direct assignment here because if the object was
    // invalid and not a lazy lookup, the above CheckHandle would have thrown
    hd = ohd;

    hd.EO.IsBasic = isBasic;
    hd.EO.TypeUL  = typeUL;
    hd.EO.Type    = OBJ_LEVELS;
    return( *this );
}

//------------------------------------------------------------------------------
Levels Levels::Find( const StringS& the_name )
{ UTL_TRACE_OBJECTS_NONCONST();
    return(( Levels )Object::Find(( const char* )the_name, OBJ_LEVELS ));
}

//------------------------------------------------------------------------------
Levels Levels::Find( const char* the_name )
{ UTL_TRACE_OBJECTS_NONCONST();
    return(( Levels )Object::Find( the_name, OBJ_LEVELS ));
}

//------------------------------------------------------------------------------
int Levels::FindColumn ( const StringS & ColName )
{ UTL_TRACE_OBJECTS_NONCONST();
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL)
    {
        ::Levels * level = (::Levels*)ptr;
        int ret = -1;
        int it = 0;
        for(; it < level->GetNumOfColumns(); it++)
        {
            if (ColName == level->GetColumn(it)->GetTitle())
            {
                ret = it;
                continue;
            }
        }
        return ret;
    }

    UTL_ErrorTrace trace( "Levels::FindColumn( const StringS& )" );
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object.",
                     NULL, __FILE__, __LINE__ );
    return -1;
}

//------------------------------------------------------------------------------
int Levels::FindColumn ( const PinML & pins )
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace( "Levels::FindColumn( const PinML& )" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL)
    {
        if (pins.ValidGroup())
        {
            ::Levels * level = (::Levels*)ptr;
            int ret = -1;
            int it = 0;
    
            int pgId = UTL_GetPgidFromPinML(pins);
            for(; it < level->GetNumOfColumns(); it++)
            {
                LevelsColumn *col = level->GetColumn(it);
                EVO_PinGroupExpr *exp = col->GetPinGroupExprPtr();
                if (exp != NULL)
                {
                    if (exp->GetPGID() == pgId)
                    {
                        ret = it;
                        continue;
                    }
                }
            }
            return ret;
        }
        UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Parameter", pins,
                         NO_SITES, pins, __FILE__, __LINE__ );
        return -1;
    }

    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object.",
                     NULL, __FILE__, __LINE__ );
    return -1;
}

//------------------------------------------------------------------------------
int Levels::GetNumberOfColumns ()
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace( "Levels::GetNumberOfColumns()" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL)
    {
        ::Levels * level = (::Levels*)ptr;
        return level->GetNumOfColumns();
    }

    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object.",
                     NULL, __FILE__, __LINE__ );
    return -1;
}

//------------------------------------------------------------------------------
BoolS Levels::GetRuntimeVariant ()
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace( "Levels::GetRuntimeVariant()" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL)
    {
        ::Levels * level = (::Levels*)ptr;
        int it = 0;
        for(; it < level->GetNumOfColumns(); it++)
        {
            if (GetRuntimeVariant(it))
                return true;
        }
        return false;
    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object.",
                     NULL, __FILE__, __LINE__ );
    return false;
}

//------------------------------------------------------------------------------
BoolS Levels::GetRuntimeVariant ( const int ColIndex )
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace( "Levels::GetRuntimeVariant( const int )" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL)
    {
        ::Levels * level = (::Levels*)ptr;
        if (ColIndex >= 0 && ColIndex < level->GetNumOfColumns())
        {
            LevelsColumn * column = level->GetColumn(ColIndex);
            if (column != NULL)
            {
                int it = 0;
                for(;it < column->NumLabels(); it++)
                {
                    const ::Expr *expr = column->GetCell(it);
                    if (expr != NULL)
                    {
                        if (expr->IsRunTimeVariant(true))
                            return true;
                    }
                }
            }
            return false;
        }
        else
        {
           UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Column Index Parameter", NULL, __FILE__, __LINE__ );
           return false;
        }
    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object.", NULL, __FILE__, __LINE__ );
    return false;
}

//------------------------------------------------------------------------------
LevelsColTypeS Levels::GetColumnType ( const int ColIndex )
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace( "Levels::GetColumnType( const int )" );
    LevelsColTypeS type(UTL_VOID);
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL)
    {
        ::Levels * level = (::Levels*)ptr;
        if (ColIndex >= 0 && ColIndex < level->GetNumOfColumns())
        {
            LevelsColumnType ctype = level->GetColumnType(ColIndex);
            switch(ctype)
            {

            case evDigitalType:
                type = DIGITAL_COLUMN;
                break;
            case evSeqPowerType:
                type = SEQ_POWER_COLUMN;
                break;
            case evDCTestType:
                type = DCTEST_COLUMN;
                break;
            case evDCRefType:
                type = VI_COLUMN;
                break;
            case evSerDesType:
                type = SERDES_COLUMN;
                break;

            // Unused: evCalibrationType
            // Unused: MAX_LEVELS_COL_TYPE
            default: break;
            }
            return type;
        }
        else
        {
           UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Column Index Parameter", NULL, __FILE__, __LINE__ );
           return type;
        }
    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object.", NULL, __FILE__, __LINE__ );
    return type;
}

//------------------------------------------------------------------------------
LevelsDigitalInfo Levels::GetDigitalInfo ( const int ColIndex )
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace( "Levels::GetDigitalInfo ( const int )" );
    LevelsDigitalInfo ret = {UTL_VOID,UTL_VOID,UTL_VOID,UTL_VOID, UTL_VOID,UTL_VOID,UTL_VOID,UTL_VOID, UTL_VOID,UTL_VOID,UTL_VOID,UTL_VOID};
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        ::Levels * level = (::Levels*)ptr;
        if (ColIndex >= 0 && ColIndex < level->GetNumOfColumns()) {
            LevelsColumn * column = level->GetColumn(ColIndex);
            if (column != NULL && column->GetColumnType() == evDigitalType)
            {
                utl_LevelInfoMap labels;
                int num_labels = column->NumLabels();
                for(int it = 0;it < num_labels; it++)
                {
                    const Expr * expr = column->GetCell(it);
                    FloatM fm = UTL_VOID;

                    if (expr)
                        ExprToBasicVar(*expr, fm);

                    labels.insert(labels.end(), utl_LevelInfoMapPair(column->GetLabel(it), fm));
                }
                ret.Name    = column->GetTitle();
                ret.Pins    = column->GetPinGroupStr();
                ret.Vil     = labels["Vil"];
                ret.Vih     = labels["Vih"];
                ret.Vol     = labels["Vol"];
                ret.Voh     = labels["Voh"];
                ret.Voc     = labels["Voc"];
                ret.Iol     = labels["Iol"];
                ret.Ioh     = labels["Ioh"];
                ret.Vref    = labels["Vref"];
                ret.ClampLo = labels["ClampLo"];
                ret.ClampHi = labels["ClampHi"];
            }
            return ret;
        }
        else
        {
           UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Column Index Parameter", NULL, __FILE__, __LINE__ );
           return ret;
        }
    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object.", NULL, __FILE__, __LINE__ );
    return ret;
}

//------------------------------------------------------------------------------
LevelsDigitalCalInfo Levels::GetDigitalCalInfo ( const int ColIndex )
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace( "Levels::GetDigitalCalInfo ( const int )" );
    LevelsDigitalCalInfo ret = {UTL_VOID,UTL_VOID,UTL_VOID,UTL_VOID, UTL_VOID,UTL_VOID,UTL_VOID,UTL_VOID};
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL) {
        ::Levels * level = (::Levels*)ptr;
        if (ColIndex >= 0 && ColIndex < level->GetNumOfColumns()) {
            LevelsColumn * column = level->GetColumn(ColIndex);
            if (column != NULL && column->GetColumnType() == evCalibrationType) {
                utl_LevelInfoMap labels;
                int num_labels = column->NumLabels();
                for(int it = 0;it < num_labels; it++)
                {
                    const Expr * expr = column->GetCell(it);
                    FloatM fm = UTL_VOID;

                    if (expr)
                        ExprToBasicVar(*expr, fm);

                    labels.insert(labels.end(), utl_LevelInfoMapPair(column->GetLabel(it), fm));
                }
                ret.Name    = column->GetTitle();
                ret.Pins    = column->GetPinGroupStr();
                ret.VrefVih     = labels["Cal_Vref_Vih"];
                ret.VrefVil     = labels["Cal_Vref_Vil"];
                ret.VihVref     = labels["Cal_Vih_Vref"];
                ret.VilVref     = labels["Cal_Vil_Vref"];
                ret.VilVih     = labels["Cal_Vil_Vih"];
                ret.VihVil     = labels["Cal_Vih_Vil"];
            }
            return ret;
        }
        else
        {
           UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Column Index Parameter", NULL, __FILE__, __LINE__ );
           return ret;
        }
    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object.", NULL, __FILE__, __LINE__ );
    return ret;
}

//------------------------------------------------------------------------------
LevelsSeqPowerInfo Levels::GetSequencedPowerInfo ( const int ColIndex )
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace( "Levels::GetSequencedPowerInfo( const int )" );
    LevelsSeqPowerInfo ret = {UTL_VOID,UTL_VOID,UTL_VOID,UTL_VOID,UTL_VOID,UTL_VOID};
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL)
    {
        ::Levels * level = (::Levels*)ptr;
        if (ColIndex >= 0 && ColIndex < level->GetNumOfColumns())
        {
            LevelsColumn * column = level->GetColumn(ColIndex);
            if (column != NULL && column->GetColumnType() == evSeqPowerType)
            {
                utl_LevelInfoMap labels;
                int num_labels = column->NumLabels();
                for(int it = 0;it < num_labels; it++)
                {
                    const Expr * expr = column->GetCell(it);
                    FloatM fm = UTL_VOID;

                    if (expr)
                        ExprToBasicVar(*expr, fm);

                    labels.insert(labels.end(), utl_LevelInfoMapPair(column->GetLabel(it), fm));
                }

                FloatM delay    = labels["Delay"];

                ret.Name        = column->GetTitle();
                ret.Pins        = column->GetPinGroupStr();
                ret.PowerSupply = labels["PowerSupply"];
                ret.StepSize    = labels["StepSize"];
                ret.StepDelay   = labels["StepDelay"];
                if (delay.Valid())
                {
                    if (delay.GetDataConfig() == SV_SCALAR_S)
                        ret.Delay = delay.GetScalarValue();
                    else
                        ret.Delay = delay[ActiveSites.Begin().GetValue()];
                }
                else
                    ret.Delay = UTL_VOID;
            }
            return ret;
        }
        else
        {
           UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Column Index Parameter", NULL, __FILE__, __LINE__ );
           return ret;
        }
    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object.", NULL, __FILE__,
                     __LINE__ );
    return ret;
}

//------------------------------------------------------------------------------
LevelsDCTestInfo Levels::GetDCTestInfo ( const int ColIndex )
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace( "Levels::GetDCTestInfo( const int )" );
    LevelsDCTestInfo ret = {UTL_VOID,UTL_VOID,UTL_VOID,UTL_VOID,UTL_VOID,
                            UTL_VOID,UTL_VOID,UTL_VOID,UTL_VOID,UTL_VOID,UTL_VOID};
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL)
    {
        ::Levels * level = (::Levels*)ptr;
        if (ColIndex >= 0 && ColIndex < level->GetNumOfColumns())
        {
            LevelsColumn * column = level->GetColumn(ColIndex);
            if (column != NULL && column->GetColumnType() == evDCTestType)
            {
                utl_LevelInfoMap labels;
                int num_labels = column->NumLabels();
                for(int it = 0;it < num_labels; it++)
                {
                    const Expr * expr = column->GetCell(it);
                    FloatM fm = UTL_VOID;

                    if (expr)
                        ExprToBasicVar(*expr, fm);

                    labels.insert(labels.end(), utl_LevelInfoMapPair(column->GetLabel(it), fm));
                }
                ret.Name            = column->GetTitle();
                ret.Pins            = column->GetPinGroupStr();

                const FloatM & forceValue   = labels["ForceValue"],
                             & forceRange   = labels["ForceRange"],
                             & measureRange = labels["MeasureRange"];

                StringS forceUnits = forceRange.GetUnits(), measureUnits = measureRange.GetUnits();
                if (!forceUnits.Length())
                    forceUnits = forceValue.GetUnits();

                ret.Meas = UTL_VOID;
                ret.Force = UTL_VOID;
                if (forceUnits.Length())
                    switch(forceUnits[0])
                    {
                    case 'V':
                        ret.Force = VI_FORCE_V;
                        break;
                    case 'A':
                        ret.Force = VI_FORCE_I;
                        break;
                    }

                if (measureUnits.Length())
                    switch(measureUnits[0])
                    {
                    case 'V':
                        ret.Meas = VI_MEASURE_V;
                        break;
                    case 'A':
                        ret.Meas = VI_MEASURE_I;
                        break;
                    }
                // If no valid units, set to the opposite of the force
                else if (ret.Force.Valid())
                    ret.Meas = (ret.Force == VI_FORCE_V) ? VI_MEASURE_I : VI_MEASURE_V;

                ret.ForceValue      = forceValue;
                ret.ForceRange      = forceRange;
                ret.MeasureRange    = measureRange;
                ret.LowClamp        = labels["LowClamp"];
                ret.HighClamp       = labels["HighClamp"];
                ret.LowLimit        = labels["LowLimit"];
                ret.HighLimit       = labels["HighLimit"];
            }
            return ret;
        }
        else
        {
           UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Column Index Parameter", NULL, __FILE__, __LINE__ );
           return ret;
        }
    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object.", NULL, __FILE__,
                     __LINE__ );
    return ret;
}

//------------------------------------------------------------------------------
LevelsVIInfo Levels::GetVIInfo ( const int ColIndex )
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace( "Levels::GetVIInfo( const int )" );
    LevelsVIInfo ret = {UTL_VOID,UTL_VOID,UTL_VOID,UTL_VOID,UTL_VOID,UTL_VOID,UTL_VOID,UTL_VOID,UTL_VOID,UTL_VOID};
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL)
    {
        ::Levels * level = (::Levels*)ptr;
        if (ColIndex >= 0 && ColIndex < level->GetNumOfColumns())
        {
            LevelsColumn * column = level->GetColumn(ColIndex);
            if (column != NULL && column->GetColumnType() == evDCRefType)
            {
                utl_LevelInfoMap labels;
                int num_labels = column->NumLabels();
                for(int it = 0;it < num_labels; it++)
                {
                    const Expr * expr = column->GetCell(it);
                    FloatM fm = UTL_VOID;

                    if (expr)
                        ExprToBasicVar(*expr, fm);

                    labels.insert(labels.end(), utl_LevelInfoMapPair(column->GetLabel(it), fm));
                }

                const FloatM & forceValue   = labels["ForceValue"],
                             & forceRange   = labels["ForceRange"],
                             & measureRange = labels["MeasureRange"];

                StringS forceUnits = forceRange.GetUnits(), measureUnits = measureRange.GetUnits();
                if (!forceUnits.Length())
                    forceUnits = forceValue.GetUnits();

                ret.Force = UTL_VOID;
                if (forceUnits.Length())
                    switch(forceUnits[0])
                    {
                    case 'V':
                        ret.Force = VI_FORCE_V;
                        break;
                    case 'A':
                        ret.Force = VI_FORCE_I;
                        break;
                    }

                if (measureUnits.Length())
                    switch(measureUnits[0])
                    {
                    case 'V':
                        ret.Meas = VI_MEASURE_V;
                        break;
                    case 'A':
                        ret.Meas = VI_MEASURE_I;
                        break;
                    }
                // If no valid units, set to the opposite of the force
                else if (ret.Force.Valid())
                    ret.Meas = (ret.Force == VI_FORCE_V) ? VI_MEASURE_I : VI_MEASURE_V;

                ret.Name         = column->GetTitle();
                ret.Pins         = column->GetPinGroupStr();
                ret.ForceValue   = labels["ForceValue"];
                ret.ForceRange   = labels["ForceRange"];
                ret.MeasureRange = labels["MeasureRange"];
                ret.LowClamp     = labels["LowClamp"];
                ret.HighClamp    = labels["HighClamp"];
                ret.Delay        = labels["Delay"];
            }
            return ret;
        }
        else
        {
           UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Column Index Parameter", NULL, __FILE__, __LINE__ );
           return ret;
        }
    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object.", NULL, __FILE__, __LINE__ );
    return ret;
}

//------------------------------------------------------------------------------
LevelsSerdesInfo Levels::GetSerdesInfo ( const int ColIndex )
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace( "Levels::GetSerdesInfo ( const int )" );
    LevelsSerdesInfo ret = { UTL_VOID,          // Name
                             UTL_VOID,          // Pins
                             UTL_VOID,          // Vswing
                             UTL_VOID,          // Vil
                             UTL_VOID,          // Vih
                             UTL_VOID,          // Vob
                             UTL_VOID,          // Vod
                             UTL_VOID,          // Vcom
                             UTL_VOID,          // Vref
                             UTL_VOID,          // Emphasis
                             UTL_VOID };        // Equalization
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL)
    {
        ::Levels * level = (::Levels*)ptr;
        if (ColIndex >= 0 && ColIndex < level->GetNumOfColumns())
        {
            LevelsColumn * column = level->GetColumn(ColIndex);
            if (column != NULL && column->GetColumnType() == evSerDesType)
            {
                utl_LevelInfoMap labels;
                int num_labels = column->NumLabels();
                for(int it = 0;it < num_labels; it++)
                {
                    const Expr * expr = column->GetCell(it);
                    FloatM fm = UTL_VOID;

                    if (expr)
                        ExprToBasicVar(*expr, fm);

                    labels.insert(labels.end(), utl_LevelInfoMapPair(column->GetLabel(it), fm));
                }
                ret.Name         = column->GetTitle();
                ret.Pins         = column->GetPinGroupStr();
                ret.Vswing       = labels["Vswing"];
                ret.Vil          = labels["Vil"];
                ret.Vih          = labels["Vih"];
                ret.Vob          = labels["Vob"];
                ret.Vod          = labels["Vod"];
                ret.Vcom         = labels["Vcom"];
                ret.Vref         = labels["Vref"];
                ret.Emphasis     = labels["Emphasis"];
                ret.Equalization = labels["Equalization"];
            }
            return ret;
        }
        else
        {
           UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Column Index Parameter", NULL, __FILE__, __LINE__ );
           return ret;
        }
    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object.", NULL, __FILE__, __LINE__ );
    return ret;
}

//------------------------------------------------------------------------------
void Levels::Execute ()
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace( "Levels::Execute()" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL)
    {
       ::Levels * level = (::Levels*)ptr;
       UUT_Block *blk = ev_RunTime.GetActiveTestBlock();
       if (blk)
          ev_RunTime.ExecuteColumnSetup(blk->GetBlockNumber(), level);
       else {
          UTL_OptimizeLevels(level -> GetLevelsID(), true); 
          level->Execute();
       }
       return;
    }

    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object.", NULL, __FILE__,
                     __LINE__ );
}

//------------------------------------------------------------------------------
void Levels::ExecuteInReverse ()
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace( "Levels::ExecuteInReverse()" );
    const utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(hd);
    if (ptr != NULL)
    {
        ::Levels * level = (::Levels*)ptr;
        // Help! Not complete, needs enVision method
        UTL_OptimizeLevels(level -> GetLevelsID(), true); 
	level -> Execute();
    }
    UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No object.", NULL, __FILE__,
                     __LINE__ );
}

//==============================================================================
}
