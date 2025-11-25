////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Shirley Techasaratoole (rajanee)
// Module:  Expression.cpp
// Created: Tuesday January 29, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/01/29       Initial implementation, rajanee_UTL_118594
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- ENVISION LIBRARIES ************************************************
#include <expr.hxx>
#include <Pgid.hxx>
#include <UTLErrorHandler.hxx>
#include <ErrorMgmt.hxx>
#include <TestProg.hxx>
#include <UTL_MidData.h>

// IMPORT -- UNISON LIBRARIES **************************************************
// enVision header files must be included before Unison.h
#include <Unison.h>
#include <UTL_TracerExtensions.h>
#include <BaseObjSupport.h>
#include <utl_Expression.h>
#include <BasicVarInterface.h>
#include <VarSupport.h>

const PinML UTL_GetPinMLFromPgid(int pgid);
int UTL_GetPgidFromPinML(const PinML &pins);

// UTL namespace
namespace UTL
{
// CONSTANT DECLARATION ****************************************************


// FUNCTION DECLARATION ****************************************************
// CLASS IMPLEMENTATION ****************************************************

Expression::
Expression() : Object( OBJ_EXPR, 0 )
{ UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO( OBJ_EXPR );
}

//--------------------------------------------------------------------------

Expression::
Expression( const Object& ot ) : Object( OBJ_EXPR, 0 )
{ UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO( OBJ_EXPR );
    utl_ObjHdr&       hd  = utl_ObjHdr::GetHdr( HD );
    const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( Expression * ) &ot ) ).HD );
    if (ot.Valid())
    {
        if ( ohd.EO.Type != OBJ_EXPR )
        {
            UTL_ErrorTrace trace( "Expression::Expression( const Object& )" );
            UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                             "Invalid Parameter: The pass in object is not expression.",
                             NULL, __FILE__, __LINE__ );
            return;
        }
    
        utl_Expression::SetupExpression(hd, ohd);
    }
    else
    {
        hd.EO.MType = ohd.EO.MType;
        hd.EO.PtrIndex = ohd.EO.PtrIndex;
        hd.EO.TypeUL = false;
    }
}

//--------------------------------------------------------------------------

Expression::
Expression( const Expression& ot ) : Object( OBJ_EXPR, 0 )
{ UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO( OBJ_EXPR );

    utl_ObjHdr&       hd  = utl_ObjHdr::GetHdr( HD );
    const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( ot.HD );

    if (ot.Valid())
    {
        if ( ohd.EO.Type != OBJ_EXPR )
        {
            UTL_ErrorTrace trace( "Expression::Expression( const Expression& )" );
            UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                             "Invalid Parameter: The pass in object is not expression.",
                             NULL, __FILE__, __LINE__ );
            return;
        }
    
        utl_Expression::SetupExpression(hd, ohd);
    }
    else
    {
        hd.EO.MType = ohd.EO.MType;
        hd.EO.PtrIndex = ohd.EO.PtrIndex;
        hd.EO.TypeUL = false;
    }
}

//--------------------------------------------------------------------------

Expression::
Expression( const MagicVar & ot ) : Object( OBJ_EXPR, 0 )
{ UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO( OBJ_EXPR );

    utl_ObjHdr &hd = utl_ObjHdr::GetHdr( HD );
    const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr( ((const Expression *)&ot) -> HD );
    hd.EO.MType = ohd.EO.MType;
    hd.EO.PtrIndex = ohd.EO.PtrIndex;
    hd.EO.TypeUL = false;
}

//--------------------------------------------------------------------------

Expression::
Expression( const StringS& the_name ) : Object( OBJ_EXPR, 0 )
{ UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO( OBJ_EXPR );
    utl_ObjHdr& hd = utl_ObjHdr::GetHdr( HD );
    utl_Expression::SetupExpression(hd, (const char*)the_name);
}

//--------------------------------------------------------------------------

Expression::
Expression( const char* the_name ) : Object( OBJ_EXPR, 0 )
{ UTL_TRACE_OBJECTS_NONCONST();
    HD = utl_ObjHdr::DerivedGetEO( OBJ_EXPR );
    utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
    utl_Expression::SetupExpression(hd, the_name);
}

//--------------------------------------------------------------------------

Expression::
~Expression()
{ UTL_TRACE_OBJECTS_NONCONST();
    utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
    if (hd.EO.IsTemp && hd.EO.PtrIndex)
    {
        try
        {
            // Return the Expr* to the free expression list or reduce the ref count if there are other references
            utl_Expression::FreeLocalExpr(hd.EO.PtrIndex);
            hd.EO.PtrIndex = 0;
        }
        catch(std::exception & except)
        {
            UTL_ErrorTrace trace( "Expression::~Expression()" );
            UTL_ReportError( UTL_ERR_INVALID_OBJECT,
                             "Invalid Object.",
                             NULL, __FILE__, __LINE__ );
        }
    }
    HD = UTL_HDVOID;
}

//--------------------------------------------------------------------------

Expression& Expression::
operator=( const Object& ot )
{ UTL_TRACE_OBJECTS_NONCONST();
    utl_ObjHdr&       hd  = utl_ObjHdr::GetHdr( HD );
    const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( Expression * ) &ot ) ).HD );

    if (ot.Valid())
    {
        if ( ohd.EO.Type != OBJ_EXPR )
        {
            UTL_ErrorTrace trace( "Expression::operator=( const Object& )" );
            UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                             "Invalid Parameter: The pass in object is not expression.",
                             NULL, __FILE__, __LINE__ );
            return( *this );
        }
    
        try
        {
            utl_Expression::AssignExpression(hd,ohd);
        }
        catch(std::exception & except)
        {
            hd.EO.PtrIndex = 0;
    
            UTL_ErrorTrace trace( "Expression::operator=( const Expression & )()" );
            UTL_ReportError( UTL_ERR_INVALID_OBJECT,
                             "Invalid Object.",
                             NULL, __FILE__, __LINE__ );
        }
    }
    else
        *this = reinterpret_cast<const MagicVar&>(ot);

    return( *this );
}

//--------------------------------------------------------------------------

Expression& Expression::
operator=( const Expression& ot )
{ UTL_TRACE_OBJECTS_NONCONST();
    utl_ObjHdr&       hd  = utl_ObjHdr::GetHdr( HD );
    const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( ot.HD );

    if (ot.Valid())
    {
        if ( ohd.EO.Type != OBJ_EXPR )
        {
            UTL_ErrorTrace trace( "Expression::operator=( const Expression& )" );
            UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                             "Invalid Parameter: The pass in object is not expression.",
                             NULL, __FILE__, __LINE__ );
            return( *this );
        }
    
        try
        {
            utl_Expression::AssignExpression(hd,ohd);
        }
        catch(std::exception & except)
        {
            hd.EO.PtrIndex = 0;
    
            UTL_ErrorTrace trace( "Expression::operator=( const Expression & )()" );
            UTL_ReportError( UTL_ERR_INVALID_OBJECT,
                             "Invalid Object.",
                             NULL, __FILE__, __LINE__ );
        }
    }
    else
        *this = reinterpret_cast<const MagicVar&>(ot);

    return( *this );
}

//--------------------------------------------------------------------------

Expression& Expression::
operator=( const char * name )
{ UTL_TRACE_OBJECTS_NONCONST();
    utl_ObjHdr&       hd  = utl_ObjHdr::GetHdr( HD );

    try
    {
        utl_Expression::AssignExpression(hd,name);
    }
    catch(std::exception & except)
    {
        hd.EO.PtrIndex = 0;

        UTL_ErrorTrace trace( "Expression::operator=( const char * )()" );
        UTL_ReportError( UTL_ERR_INVALID_OBJECT,
                         "Invalid Object.",
                         NULL, __FILE__, __LINE__ );
    }

    return( *this );
}

//--------------------------------------------------------------------------

Expression& Expression::
operator=( const StringS & ot )
{ UTL_TRACE_OBJECTS_NONCONST();
    utl_ObjHdr&       hd  = utl_ObjHdr::GetHdr( HD );

    try
    {
        utl_Expression::AssignExpression(hd,(const char *)ot);
    }
    catch(std::exception & except)
    {
        hd.EO.PtrIndex = 0;

        UTL_ErrorTrace trace( "Expression::operator=( const StringS & )()" );
        UTL_ReportError( UTL_ERR_INVALID_OBJECT,
                         "Invalid Object.",
                         NULL, __FILE__, __LINE__ );
    }

    return( *this );
}

//--------------------------------------------------------------------------

Expression& Expression::
operator = ( const MagicVar & ot )
{ UTL_TRACE_OBJECTS_NONCONST();
    utl_ObjHdr&       hd  = utl_ObjHdr::GetHdr( HD );
    const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( Expression * ) &ot ) ).HD );

    if (hd.EO.IsTemp && hd.EO.PtrIndex)
    {
        try
        {
            // Return the Expr* to the free expression list or reduce the ref count if there are other references
            utl_Expression::FreeLocalExpr(hd.EO.PtrIndex);
            hd.EO.PtrIndex = 0;
        }
        catch(std::exception & except) { }
    }

    hd.LO.MType = ohd.LO.MType;
    hd.LO.Ptr = ohd.LO.Ptr;
    hd.EO.TypeUL = false;
    hd.EO.Type   = OBJ_EXPR;

    return( *this );
}

//--------------------------------------------------------------------------

Expression Expression::
Find( const StringS& the_name )
{ UTL_TRACE_OBJECTS_NONCONST();
    return( Expression::Find( (const char*)the_name ));
}

//--------------------------------------------------------------------------

Expression Expression::
Find( const char* the_name )
{ UTL_TRACE_OBJECTS_NONCONST();
    Expression ret;
    utl_ObjHdr& hd = utl_ObjHdr::GetHdr( ret.HD );
    try
    {
        utl_Expression::SetupFindExpression(hd, the_name);
    }
    catch(std::exception & e)
    {
        UTL_ErrorTrace trace( "Expression::Find( const char*  )" );
        UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                         "Invalid Parameter: Invalid input string.",
                         NULL, __FILE__, __LINE__ );
    }
    return ret;
}

//--------------------------------------------------------------------------

Expression Expression::
Create( void )
{ UTL_TRACE_OBJECTS_NONCONST();
    return Expression();
}

//--------------------------------------------------------------------------

Expression Expression::
Create( const StringS& the_name )
{ UTL_TRACE_OBJECTS_NONCONST();
    return Expression::Create(( const char* )the_name );
}

//--------------------------------------------------------------------------

Expression Expression::
Create( const char* the_name )
{ UTL_TRACE_OBJECTS_NONCONST();
    Expression ret;
    utl_ObjHdr& hd = utl_ObjHdr::GetHdr( ret.HD );
    utl_Expression::CreateUnisonExpr(hd, the_name);
    return ret;
}

//--------------------------------------------------------------------------

Expression CreateExpression( void )
{
    return Expression::Create( );
}

//--------------------------------------------------------------------------

Expression CreateExpression( const StringS& the_name )
{
    return Expression::Create(( const char* )the_name );
}

//--------------------------------------------------------------------------

Expression CreateExpression( const char* the_name )
{
    return Expression::Create( the_name );
}

//--------------------------------------------------------------------------

StringS Expression::
GetInputString( void ) const
{ UTL_TRACE_OBJECTS_CONST();
    const utl_ObjHdr& hd   = utl_ObjHdr::GetHdr( HD );
    const Expr * expr;
    try
    {
        expr = utl_Expression::GetExprPtr( hd );
    }
    catch (std::exception & except)
    {
        UTL_ErrorTrace trace( "Expression::GetInputString()" );
        UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Expression", NULL,
                         __FILE__, __LINE__ );
        return UTL_VOID;
    }

    return( StringS( expr->GetString() ));
}

//--------------------------------------------------------------------------

StringS Expression::
GetName( void ) const
{ UTL_TRACE_OBJECTS_CONST();
    const utl_ObjHdr& hd   = utl_ObjHdr::GetHdr( HD );
    const Expr * expr;
    try
    {
        expr = utl_Expression::GetExprPtr( hd );
    }
    catch (std::exception & except)
    {
        UTL_ErrorTrace trace( "Expression::GetInputString()" );
        UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Expression", NULL,
                         __FILE__, __LINE__ );
        return UTL_VOID;
    }
    std::string name = expr->GetName(0);
    if (name.empty() || name == "<An Unnamed Expression>")
    {
        return UTL_VOID;
    }
    else if (name[name.size()-1] == '.')
    {
        name.resize(name.size()-1);
    }
    return StringS(name.c_str());
}

//--------------------------------------------------------------------------

StringS Expression::
GetDisplayString( void ) const
{ UTL_TRACE_OBJECTS_CONST();
    const utl_ObjHdr& hd   = utl_ObjHdr::GetHdr( HD );
    const Expr * expr;
    try
    {
        expr = utl_Expression::GetExprPtr( hd );
    }
    catch (std::exception & except)
    {
        UTL_ErrorTrace trace( "Expression::GetDisplayString()" );
        UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Expression", NULL,
                         __FILE__, __LINE__ );
        return UTL_VOID;
    }

    return( StringS( expr->GetValue( NATURAL_FORMAT )));
}

//--------------------------------------------------------------------------

StringS Expression::
GetDisplayString( SITE the_site ) const
{ UTL_TRACE_OBJECTS_CONST();
    const utl_ObjHdr& hd   = utl_ObjHdr::GetHdr( HD );
    const Expr * expr;
    try
    {
        expr = utl_Expression::GetExprPtr( hd );
    }
    catch (std::exception & except)
    {
        UTL_ErrorTrace trace( "Expression::GetDisplayString( SITE )" );
        UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Expression", NULL,
                         __FILE__, __LINE__ );
        return UTL_VOID;
    }
    return( StringS( expr->GetValue( NATURAL_FORMAT, 0, the_site )));
}

//--------------------------------------------------------------------------

VarTypeS Expression::
GetType( void ) const
{ UTL_TRACE_OBJECTS_CONST();
    const utl_ObjHdr& hd   = utl_ObjHdr::GetHdr( HD );
    const Expr * expr;
    try
    {
        expr = utl_Expression::GetExprPtr( hd );
    }
    catch (std::exception & except)
    {
        UTL_ErrorTrace trace( "Expression::GetType()" );
        UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Expression", NULL,
                         __FILE__, __LINE__ );
        return SV_TYPE_NONE;
    }
    // special case for reference expressions
    if (IsExprReferenceType(*expr))
    {
        const ev_SiteInfo& sites = EV_CURTP->GetActiveSites();
        BasicVar ret;
        if (ExprToBasicVar(*expr, ret, sites, NULL, false, true))
            return ret.GetType();
    }

    ExprType             type  = expr->GetExprType();
    ExprFundementalType  ftype = type.GetType();
    if ( ftype == EXPR_ARRAY )
    {
        ev_ArrayId id = expr->GetArrayId();
        type  = id.GetDataType();
        ftype = type.GetType();
    }

    switch ( ftype )
    {
///??????  Wait for Diana utility on converting from ExprFundementalType to
///SV_TYPE
    case EXPR_INTEGER:
        return SV_INT;
    case EXPR_BOOLEAN:
        return SV_BOOL;
    case EXPR_STRING:
        return SV_STRING;
    case EXPR_PIN:
        return SV_PIN;
    case EXPR_ENUM:
        return SV_ENUM;
    case EXPR_REAL:
    case EXPR_ANY_REAL:
        return SV_FLOAT;
    default:
        break;
    }
    return SV_TYPE_NONE;
}

//--------------------------------------------------------------------------

SV_CONFIG Expression::
GetConfig( void ) const
{ UTL_TRACE_OBJECTS_CONST();
    const utl_ObjHdr& hd   = utl_ObjHdr::GetHdr( HD );
    const Expr * expr;
    try
    {
        expr = utl_Expression::GetExprPtr( hd );
    }
    catch (std::exception & except)
    {
        UTL_ErrorTrace trace( "Expression::GetConfig()" );
        UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Expression", NULL,
                         __FILE__, __LINE__ );
        return SV_CONFIG_NONE;
    }

    // special case for reference expressions
    if (IsExprReferenceType(*expr))
    {
        const ev_SiteInfo& sites = EV_CURTP->GetActiveSites();
        BasicVar ret;
        if (ExprToBasicVar(*expr, ret, sites, NULL, false, true))
            return ret.GetConfig();
    }

    ExprType             type  = expr->GetExprType();
    ExprFundementalType  ftype = type.GetType();
    if ( ftype == EXPR_ARRAY )
    {
        ev_ArrayId id = expr->GetArrayId();
        if ( !id.IsValid() ) // couldn't determine anything
            return SV_CONFIG_NONE;

        int num_dim = id.GetNumDimensions();
        if ( id.MultiSiteEnabled() )
        {
            switch ( num_dim )
            {
            case 1: return SV_ARRAY_M1D;
            case 2: return SV_ARRAY_M2D;
            case 3: return SV_ARRAY_M3D;
            default: break;
            }
        }
        else
        {
            switch ( num_dim )
            {
            case 1: return SV_ARRAY_S1D;
            case 2: return SV_ARRAY_S2D;
            case 3: return SV_ARRAY_S3D;
            default: break;
            }
        }
    }
    else
    {
        if ( expr->IsStatusFlagSet( MULTI_VALUED ) )
            return SV_SCALAR_M;
        else
            return SV_SCALAR_S;
    }
    return SV_CONFIG_NONE;
}

//--------------------------------------------------------------------------

ExprAttributeInfo Expression::
GetAttributes( void ) const
{ UTL_TRACE_OBJECTS_CONST();
    const utl_ObjHdr& hd   = utl_ObjHdr::GetHdr( HD );
    const Expr * expr;
    ExprAttributeInfo ret = {0};

    try
    {
        expr = utl_Expression::GetExprPtr( hd );
    }
    catch (std::exception & except)
    {
        UTL_ErrorTrace trace( "Expression::GetAttributes()" );
        UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Expression", NULL,
                         __FILE__, __LINE__ );
        return ret;
    }
    
    ret.IsJammed          = expr->IsStatusFlagSet( JAMMED );
    ret.IsVolatile        = expr->IsStatusFlagSet( VOLATILE_EXPR );
    ret.HasBadString      = expr->IsStatusFlagSet( BAD_STRING );
    ret.IsRTV             = expr->IsStatusFlagSet( RUN_TIME_VARIANT );
    ret.IsOutput          = expr->IsStatusFlagSet( OUTPUT_EXPR );
    ret.IsSystemDefined   = expr->IsStatusFlagSet( SYSTEM_DEFINED_TYPE );
    ret.IsMultiValued     = expr->IsStatusFlagSet( MULTI_VALUED );
    ret.HasFixedType      = expr->IsStatusFlagSet( FIXED_TYPE );
    return ret;
}

//--------------------------------------------------------------------------

StringS Expression::
GetUnits( void ) const
{ UTL_TRACE_OBJECTS_CONST();
    const utl_ObjHdr& hd   = utl_ObjHdr::GetHdr( HD );
    const Expr * expr;
    try
    {
        expr = utl_Expression::GetExprPtr( hd );
    }
    catch (std::exception & except)
    {
        UTL_ErrorTrace trace( "Expression::GetUnits()" );
        UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Expression", NULL,
                         __FILE__, __LINE__ );
        return UTL_VOID;
    }
    return( StringS( expr->GetUnit() ));
}

//--------------------------------------------------------------------------

#define EXPR_FLATTEN_LEN 8192
bool Expression::
SameComposition( const Expression &Other ) const
{ UTL_TRACE_OBJECTS_CONST();
    const utl_ObjHdr& hd   = utl_ObjHdr::GetHdr( HD );
    const Expr * ee1;
    try
    {
        ee1 = utl_Expression::GetExprPtr( hd );
    }
    catch (std::exception & except)
    {
        UTL_ErrorTrace trace( "Expression::SameComposition()" );
        UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Expression", NULL,
                         __FILE__, __LINE__ );
        return false;
    }
    const utl_ObjHdr& ohd   = utl_ObjHdr::GetHdr( Other.HD );
    const Expr * ee2;
    try
    {
        ee2 = utl_Expression::GetExprPtr( ohd );
    }
    catch (std::exception & except)
    {
	return false;
    }
    char from_expr_buf[EXPR_FLATTEN_LEN];
    from_expr_buf[0] = '\0';
    char to_expr_buf[EXPR_FLATTEN_LEN];
    to_expr_buf[0] = '\0';
    unsigned int cksum1 = 0, cksum2 = 0;
    int from_len = ee1->FlattenRPN(from_expr_buf, EXPR_FLATTEN_LEN, cksum1);
    int to_len = ee2->FlattenRPN (to_expr_buf, EXPR_FLATTEN_LEN, cksum2);
    if ((from_len != to_len) || (cksum1 != cksum2) || (strncmp (from_expr_buf, to_expr_buf, from_len) != 0))
	return false;
    return true;
}

//--------------------------------------------------------------------------

BoolS Expression::
GetRuntimeVariant( void ) const
{ UTL_TRACE_OBJECTS_CONST();
    const utl_ObjHdr& hd   = utl_ObjHdr::GetHdr( HD );
    const Expr * expr;
    try
    {
        expr = utl_Expression::GetExprPtr( hd );
    }
    catch (std::exception & except)
    {
        UTL_ErrorTrace trace( "Expression::GetRuntimeVariant()" );
        UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Expression", NULL,
                         __FILE__, __LINE__ );
        return false;
    }
    return( expr->IsRunTimeVariant() == TRUE );
}

//--------------------------------------------------------------------------

void Expression::
SetRuntimeVariant()
{ UTL_TRACE_OBJECTS_NONCONST();
    utl_ObjHdr& hd   = utl_ObjHdr::GetHdr( HD );


    Expr * expr;

    try
    {
        utl_Expression::SmartCopy(hd);
        expr = utl_Expression::GetExprPtr( hd );
    }
    catch (std::exception & except)
    {
        UTL_ErrorTrace trace( "Expression::SetRuntimeVariant()" );
        UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Expression", NULL,
                         __FILE__, __LINE__ );
        return;
    }

    if (expr->GetFundementalType() == EXPR_PIN)
    {
        UTL_ErrorTrace trace( "Expression::SetRuntimeVariant()" );
        UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Can not set a Pin Expression to be runtime variant", NULL,
                         __FILE__, __LINE__ );
        return;
    }

    expr->SetRunTimeVariant();
}

//--------------------------------------------------------------------------

BasicVar Expression::
GetValue( void ) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace( "Expression::GetValue()" );
    if ( *this == UTL_VOID )
        return BasicVar();

    const utl_ObjHdr& hd   = utl_ObjHdr::GetHdr( HD );
    const Expr * expr;
    try
    {
        expr = utl_Expression::GetExprPtr( hd );
    }
    catch (std::exception & except)
    {
        UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Expression", NULL,
                         __FILE__, __LINE__ );
        return BasicVar();
    }
    const ev_SiteInfo& sites = EV_CURTP->GetActiveSites();

    BasicVar ret;
    bool stt = ExprToBasicVar(*expr, ret, sites, NULL, false, true);
    if (!stt)
        ret = UTL_VOID;
    return ret;
}

//--------------------------------------------------------------------------

FloatM Expression::
GetFloatValue( void ) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace( "Expression::GetFloatValue()" );
    VarTypeS type = GetType();
    if ( type != SV_FLOAT )
    {
        char temp[256] = "";
        sprintf( temp, "Wrong Expression Type: Type should either be "
                 "SV_FLOAT, but it's %s", (const char*)type.GetText() );
        UTL_ReportError( UTL_ERR_TYPE_MISMATCH, temp, NULL,
                         __FILE__, __LINE__ );
        return UTL_VOID;
    }
    const utl_ObjHdr& hd   = utl_ObjHdr::GetHdr( HD );
    const Expr * expr;
    try
    {
        expr = utl_Expression::GetExprPtr( hd );
    }
    catch (std::exception & except)
    {
        UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Expression", NULL,
                         __FILE__, __LINE__ );
        return UTL_VOID;
    }
    if ( expr->GetExprType() == EXPR_ARRAY )
    {
        UTL_ReportError( UTL_ERR_TYPE_MISMATCH,
                         "Wrong Expression Type: Type is array", NULL,
                         __FILE__, __LINE__ );
        return UTL_VOID;
    }

    FloatM ret;
    bool stt = ExprToBasicVar( *expr, ret, EV_CURTP->GetActiveSites(), NULL );
    return ret;
}

//--------------------------------------------------------------------------

IntM Expression::
GetIntValue( void ) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace( "Expression::GetIntValue()" );
    VarTypeS type = GetType();
    if ( ( type != SV_INT ) && ( type != SV_UINT ) )
    {
        char temp[256] = "";
        sprintf( temp, "Wrong Expression Type: Type should either be SV_INT "
                 "or SV_UINT, but it's %s", (const char*)type.GetText() );
        UTL_ReportError( UTL_ERR_TYPE_MISMATCH, temp, NULL,
                         __FILE__, __LINE__ );
        return UTL_VOID;
    }

    const utl_ObjHdr& hd   = utl_ObjHdr::GetHdr( HD );
    const Expr * expr;
    try
    {
        expr = utl_Expression::GetExprPtr( hd );
    }
    catch (std::exception & except)
    {
        UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Expression", NULL,
                         __FILE__, __LINE__ );
        return UTL_VOID;
    }
    if ( expr->GetExprType() == EXPR_ARRAY )
    {
        UTL_ReportError( UTL_ERR_TYPE_MISMATCH,
                         "Wrong Expression Type: Type is array", NULL,
                         __FILE__, __LINE__ );
        return UTL_VOID;
    }

    IntM ret;
    bool stt = ExprToBasicVar( *expr, ret, EV_CURTP->GetActiveSites(), NULL );
    return ret;
}

//--------------------------------------------------------------------------

BoolM Expression::
GetBoolValue( void ) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace( "Expression::GetBoolValue()" );
    VarTypeS type = GetType();
    if ( type != SV_BOOL )
    {
        char temp[256] = "";
        sprintf( temp, "Wrong Expression Type: Type should either be "
                 "SV_BOOL, but it's %s", (const char*)type.GetText() );
        UTL_ReportError( UTL_ERR_TYPE_MISMATCH, temp, NULL,
                         __FILE__, __LINE__ );
        return UTL_VOID;
    }
    const utl_ObjHdr& hd   = utl_ObjHdr::GetHdr( HD );
    const Expr * expr;
    try
    {
        expr = utl_Expression::GetExprPtr( hd );
    }
    catch (std::exception & except)
    {
        UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Expression", NULL,
                         __FILE__, __LINE__ );
        return UTL_VOID;
    }
    BoolM ret;
    bool stt = ExprToBasicVar( *expr, ret, EV_CURTP->GetActiveSites(), NULL );
    return ret;
}

//--------------------------------------------------------------------------

PinML Expression::
GetPinValue( void ) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace( "Expression::GetPinValue()" );
    VarTypeS type = GetType();
    if ( type != SV_PIN )
    {
        char temp[256] = "";
        sprintf( temp, "Wrong Expression Type: Type should either be "
                 "SV_PIN, but it's %s", (const char*)type.GetText() );
        UTL_ReportError( UTL_ERR_TYPE_MISMATCH, temp, NULL,
                         __FILE__, __LINE__ );
        return UTL_VOID;
    }
    const utl_ObjHdr& hd   = utl_ObjHdr::GetHdr( HD );
    const Expr * expr;
    try
    {
        expr = utl_Expression::GetExprPtr( hd );
    }
    catch (std::exception & except)
    {
        UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Expression", NULL,
                         __FILE__, __LINE__ );
        return UTL_VOID;
    }
    PinML ret;
    bool stt = ExprToBasicVar( *expr, ret, EV_CURTP->GetActiveSites(), NULL );
    return ret;
}

//--------------------------------------------------------------------------

StringM Expression::
GetStringValue( void ) const
{ UTL_TRACE_OBJECTS_CONST();
    UTL_ErrorTrace trace( "Expression::GetStringValue()" );
    VarTypeS type = GetType();
    if ( type != SV_STRING )
    {
        char temp[256] = "";
        sprintf( temp, "Wrong Expression Type: Type should either be "
                 "SV_STRING, but it's %s", (const char*)type.GetText() );
        UTL_ReportError( UTL_ERR_TYPE_MISMATCH, temp, NULL,
                         __FILE__, __LINE__ );
        return UTL_VOID;
    }
    const utl_ObjHdr& hd   = utl_ObjHdr::GetHdr( HD );
    const Expr * expr;
    try
    {
        expr = utl_Expression::GetExprPtr( hd );
    }
    catch (std::exception & except)
    {
        UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Expression", NULL,
                         __FILE__, __LINE__ );
        return UTL_VOID;
    }
    StringM ret;
    bool stt = ExprToBasicVar( *expr, ret, EV_CURTP->GetActiveSites(), NULL );
    return ret;
}

//--------------------------------------------------------------------------

bool Expression::
SetValue( const StringS& the_str )
{ UTL_TRACE_OBJECTS_NONCONST();
    utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
    if (hd.EO.PtrIndex == 0)
    {
        utl_Expression::SetupLocalExpression(hd, (const char *)the_str);
        return true;
    }
    else
    {
        try
        {
            utl_Expression::ExprStruct & expr = utl_Expression::GetExprStruct( hd );
            if (expr.IsLocal)
            {
                if (utl_Expression::SmartCopy(hd))
                    utl_Expression::GetExprStruct( hd ).Ptr->Change( (const char *)the_str );
                else
                    expr.Ptr->Change( (const char *)the_str );
    
                return true;
            }
            else if (expr.IsOutput)
            {
                Expr tempExpr( (const char *)the_str );
                expr.Ptr->Jam( tempExpr, ev_AllSites );
                return true;
            }
            else
            {
                UTL_ErrorTrace trace( "Expression::SetValue( const StringS& )" );
                UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Not an output or local Expression", NULL,
                                 __FILE__, __LINE__ );
                return false;
            }
        }
        catch (std::exception & except)
        {
            UTL_ErrorTrace trace( "Expression::SetValue( const StringS& )" );
            UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Expression", NULL,
                             __FILE__, __LINE__ );
            return false;
        }
    }
}

bool Expression::
SetValue(const char *the_str)
{
    return SetValue(StringS(the_str));
}

//--------------------------------------------------------------------------

static std::string convertToExprStr(const StringM &str)
{
    // find the first valid value to use if site value is empty.
    // this behavior is consistent with EAL_set_expression() when the expr type is not output.
    std::string firstVal;
    for (auto itr = LoadedSites.Begin(); !itr.End(); ++itr) 
    {
        const StringS siteVal = str[*itr];
        if (siteVal.Length() > 0)
        {
            firstVal = (const char *)siteVal;
            break;
        }
    }

    if (firstVal.empty())
        return firstVal;

    // build the expr multi-site string
    std::ostringstream strm;
    strm << "Site(";
    for (auto itr = LoadedSites.Begin(); !itr.End(); ) 
    {
        const StringS siteVal = str[*itr];
        if (siteVal.Length() <= 0) // use the first value if not defined
            strm << firstVal;
        else
            strm << siteVal;

        if (!(++itr).End())
            strm << ",";
    }
    strm << ")";

    return strm.str();
}

bool Expression::
SetValue( const StringM& the_str )
{ UTL_TRACE_OBJECTS_NONCONST();
    if (the_str == UTL_VOID) {
        UTL_ErrorTrace trace("Expression::SetValue( const StringM& )");
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter", 0, __FILE__, __LINE__);
        return false;
    }

    utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD );
    if (hd.EO.PtrIndex == 0)
    {
        utl_Expression::SetupLocalExpression(hd, convertToExprStr(the_str));
        return true;
    }
    else
    {
        try
        {
            utl_Expression::ExprStruct & expr = utl_Expression::GetExprStruct( hd );
            if (expr.IsLocal)
            {
                const std::string exprStr = convertToExprStr(the_str);
                if (utl_Expression::SmartCopy(hd))
                    utl_Expression::GetExprStruct( hd ).Ptr->Change(exprStr.c_str());
                else
                    expr.Ptr->Change(exprStr.c_str());
    
                return true;
            }
            else if (expr.IsOutput)
            {
                for (auto itr = LoadedSites.Begin(); !itr.End(); ++itr) 
                {
                    const StringS siteVal = the_str[*itr];
                    if (siteVal.Length() <= 0)
                        continue;

                    Expr tempExpr((const char *)siteVal);
                    if (tempExpr.GetFundementalType() == EXPR_STRING)
                        expr.Ptr->JamString(tempExpr.GetStringValue(), *itr);
                    else
                        expr.Ptr->Jam(tempExpr.GetValue(NATURAL_FORMAT), *itr);
                }
                return true;
            }
            else
            {
                UTL_ErrorTrace trace( "Expression::SetValue( const StringM& )" );
                UTL_ReportError( UTL_ERR_INVALID_OBJECT, "Not an output or local Expression", NULL,
                                 __FILE__, __LINE__ );
                return false;
            }
        }
        catch (std::exception & except)
        {
            UTL_ErrorTrace trace( "Expression::SetValue( const StringM& )" );
            UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Expression", NULL,
                             __FILE__, __LINE__ );
            return false;
        }
    }
}

//--------------------------------------------------------------------------

int Expression::
GetNumberOfDescendants( void ) const
{ UTL_TRACE_OBJECTS_CONST();
    const utl_ObjHdr&   hd = utl_ObjHdr::GetHdr( HD );

    try
    {
        return utl_Expression::GetExprPtr( hd )->NumberDirectDescendents();
    }
    catch (std::exception & except)
    {
        UTL_ErrorTrace trace( "Expression::GetNumberOfDescendants()" );
        UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Expression", NULL,
                         __FILE__, __LINE__ );
        return 0;
    }
}

//--------------------------------------------------------------------------

Expression Expression::
GetDescendant( int the_index ) const
{ UTL_TRACE_OBJECTS_CONST();
    if ( ( the_index < 0 ) || ( the_index >= GetNumberOfDescendants() ) )
        return UTL_VOID;

    const utl_ObjHdr& hd   = utl_ObjHdr::GetHdr( HD );
    const Expr * expr;
    try
    {
        expr = utl_Expression::GetExprPtr( hd );
    }
    catch (std::exception & except)
    {
        UTL_ErrorTrace trace( "Expression::GetDescendant()" );
        UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Expression", NULL,
                         __FILE__, __LINE__ );
        return UTL_VOID;
    }

    const Expr* d_expr = expr->GetDirectDescendent( the_index );
    if ( d_expr )
    {
        Expression des( d_expr->GetName() );
        return des;
    }
    return UTL_VOID;
}

//--------------------------------------------------------------------------

int Expression::
GetNumberOfAncestors( void ) const
{ UTL_TRACE_OBJECTS_CONST();
    const utl_ObjHdr& hd   = utl_ObjHdr::GetHdr( HD );
    try
    {
        return utl_Expression::GetExprPtr( hd )->NumberDirectAncestors();
    }
    catch (std::exception & except)
    {
        UTL_ErrorTrace trace( "Expression::GetNumberOfAncestors()" );
        UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Expression", NULL,
                         __FILE__, __LINE__ );
        return 0;
    }
}

//--------------------------------------------------------------------------

Expression Expression::
GetAncestor( int the_index ) const
{ UTL_TRACE_OBJECTS_CONST();
    if ( ( the_index < 0 ) || ( the_index >= GetNumberOfAncestors() ) )
        return UTL_VOID;

    const utl_ObjHdr& hd   = utl_ObjHdr::GetHdr( HD );
    const Expr * expr;
    try
    {
        expr = utl_Expression::GetExprPtr( hd );
    }
    catch (std::exception & except)
    {
        UTL_ErrorTrace trace( "Expression::GetAncestor()" );
        UTL_ReportError( UTL_ERR_INVALID_OBJECT, "No Expression", NULL,
                         __FILE__, __LINE__ );
        return UTL_VOID;
    }

    const Expr* a_expr = expr->GetDirectAncestor( the_index );
    if ( a_expr )
    {
        Expression anc( a_expr->GetName() );
        return anc;
    }
    return UTL_VOID;
}

//--------------------------------------------------------------------------
bool Expression::
IsEnumTypeDefined(const StringS &Name)
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace( "Expression::IsEnumTypeDefined(Name)" );
    if (Name.Length() < 1) {
        UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Name Parameter", NULL, __FILE__, __LINE__ );
        return false;
    }
    char buff[512];
    sprintf(buff, "%s:", (const char *)Name);
    int index = ev_EnumTypeLookup(buff);
    return (index >= 0) ? true : false;
}

//--------------------------------------------------------------------------
int Expression::
GetEnumValue(const StringS &EnumStr)
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace( "Expression::GetEnumValue(EnumStr)" );
    int len = EnumStr.Length();
    if (len < 3) {
        UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid EnumStr Parameter", NULL, __FILE__, __LINE__ );
        return -1;
    }
    const char *estr = (const char *)EnumStr;
    const char *colon = strstr(estr, ":");
    if ((colon == NULL) || ((colon - estr) < 1) || ((colon - estr) >= len)) {
        UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid EnumStr Parameter", NULL, __FILE__, __LINE__ );
        return -1;
    }
    int elem_index = 0;
    return ev_EnumLookup(estr, elem_index);
}

//--------------------------------------------------------------------------
bool Expression::
CreateEnumType(const StringS &Name, int NumElems)
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace( "Expression::CreateEnumType(Name, NumElems)" );
    if (Name.Length() < 1) {
        UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Name Parameter", NULL, __FILE__, __LINE__ );
        return false;
    }
    if (NumElems < 1) {
        UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid NumElems Parameter", NULL, __FILE__, __LINE__ );
        return false;
    }
    char buff[512];
    sprintf(buff, "%s:", (const char *)Name);
    int index = ev_EnumCreateType(buff, (int)NumElems, UserDefined);
    return (index >= 0) ? true : false;
}

//--------------------------------------------------------------------------
bool Expression::
AddEnumValue(const StringS &Name, const StringS &ElemName, const IntS &Value)
{ UTL_TRACE_OBJECTS_NONCONST();
    UTL_ErrorTrace trace( "Expression::AddEnumValue(Name, ElemName, Value)" );
    int nlen = Name.Length();
    char buff[512];
    sprintf(buff, "%s:", (nlen > 0) ? (const char *)Name : " ");
    int index = (nlen > 0) ? ev_EnumTypeLookup(buff) : -1;
    if (index < 0) {
        UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid Name Parameter", NULL, __FILE__, __LINE__ );
        return false;
    }
    ev_ExprEnumType type = ev_EnumGetType(index);
    if (type != UserDefined) {
        UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Attempt to modify system defined Enumeration", NULL, __FILE__, __LINE__ );
        return false;
    }
    if (ElemName.Length() < 1) {
        UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid ElemName Parameter", NULL, __FILE__, __LINE__ );
        return false;
    }
    int elem_index = -1;
    int elem_val = ev_EnumElementLookup(index, (const char *)ElemName, elem_index);
    if (elem_index < 0) {
        ev_EnumAddElement(index, (const char *)ElemName, (int)Value);
        return true;
    }
    return false;
}

} // namespace UTL

//------------------------------------------------------------------------------
// Support function declared in utl_Expression.h
UTL::Expression ObtainUTLExpression(Expr * ptr)
{
    UTL::Expression temp(UTL_VOID);
    if (ptr != NULL)
    {
        utl_StdHdr &hd = reinterpret_cast<utl_StdHdr&>(temp);
        utl_Expression::SetupExpression(hd, ptr);
    }
    return temp;
}

UTL::Expression CopyUTLExpression(const Expr * ptr)
{
    UTL::Expression temp(UTL_VOID);
    if (ptr != NULL)
    {
        utl_StdHdr &hd = reinterpret_cast<utl_StdHdr&>(temp);
        utl_Expression::SetupExpression(hd, const_cast<Expr*>(ptr), true);
    }
    return temp;
}
//==============================================================================

