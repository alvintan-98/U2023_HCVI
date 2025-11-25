////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Julie Techasaratoole (juliet)
// Module:      utl_Expression.cpp
// Created:     Apr 15, 2008
//
// Description:
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2008/04/15       Initial implementation by juliet
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <iostream>
using namespace std;

// IMPORT -- ENVISION LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <utl_Expression.h>

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

bool utl_Expression::my_shmInit = false;

// CLASS IMPLEMENTATION ********************************************************

void utl_Expression::SetInitDone()
{
   my_shmInit = true;
   vector_type::iterator it = ExprVector().begin(), end = ExprVector().end();
   for(; it != end; ++it)
   {
       try
       {
           if ((*it).IsActive)
               (*it).Verify();
       }
       catch(std::exception & e)
       {
       }
   }
}

//------------------------------------------------------------------------------

size_t utl_Expression::FindExprPos(Expr * ptr, bool copy)
{
    if (!ptr)
        return 0;

    // If we're not copying, see if the Expr already has an index
    if (!copy)
    {
        size_t pos = ptr->GetExprRefPosition();
        if (pos)
            return pos;
    }

    if (!FreeExprList().empty())
    {
        size_t pos = FreeExprList().front();
        FreeExprList().pop();
        ExprStruct & data = ExprVector()[pos];
        data.IsActive = true;
        data.IsLocal = false;
        data.Str = "";
        data.NumRefs = 0;

        if (data.Ptr)
            delete data.Ptr;

        data.Ptr = copy ? new(BASE_SHMINFO) Expr(*ptr) : ptr;
        ptr->SetExprRefPosition(pos);

        return pos;
    }
    else
    {
        size_t pos = ExprVector().size();
        ExprStruct data = { pos, true, false, static_cast<bool>(ptr->IsStatusFlagSet( OUTPUT_EXPR )), ptr, "", 0 };
        ExprVector().push_back( data );
        ptr->SetExprRefPosition(pos);
        return pos;
    }
}

//------------------------------------------------------------------------------

size_t utl_Expression::FindExprPos(const std::string & name, bool isFind)
{
    if (name.size() && name[0] != '\0')
    {
        bool IsLocalUnison = (name.compare(0, 7, "Unison.") == 0);

        map_type::iterator it = ExprMap().find(name);
        if (it != ExprMap().end())
            return it->second;
        else if (my_shmInit)
        {
            const char * str = name.c_str();
            Expr * expr = BaseSymbol::ExprLookup( str ) ? : Expr::ExprLookup( str );
    
            if (expr)
            {
                size_t rpos = expr->GetExprRefPosition();
                if (rpos != 0)
                {
                    ExprMap().insert( it, std::make_pair(name, rpos) );
                    return rpos;
                }
                else
                {
                    size_t pos = ExprVector().size();
                    ExprStruct data = { pos, true, IsLocalUnison, IsLocalUnison ? true : static_cast<bool>(expr->IsStatusFlagSet( OUTPUT_EXPR )), expr, name, 0 };
                    ExprVector().push_back( data );
                    ExprMap().insert( it, std::make_pair(name, pos) );
                    expr->SetExprRefPosition(pos);
                    return pos;
                }
            }
            else if (isFind)
            {
                // We've been asked to find an expression that does not exist.  The calling code
                // (utl_Expression::SetupFindExpression) returns a UTL_VOID when a std::runtime_error
                // is thrown, which is what we want.
                throw std::runtime_error("Request for non-existent expression.");
            }
            return 0;
        }
        // If shared memory isn't initialized yet, store the name so the expression,
        // if one exists, can be looked up later.
        else
        {
            size_t pos = ExprVector().size();
            ExprStruct data = { pos, true, IsLocalUnison, false, NULL, name, 0 };
            ExprVector().push_back( data );
            ExprMap().insert( it, std::make_pair(name, pos) );
            return pos;
        }
    }
    throw std::exception();
}

//------------------------------------------------------------------------------

size_t utl_Expression::GetLocalExprPos(const std::string & value)
{
    const char * tempStr = value.c_str();
    if (FreeExprList().empty())
    {
        size_t pos = ExprVector().size();
        ExprStruct data = { pos, true, true, false, MakeLocalExpr(tempStr), value, 0 };
        ExprVector().push_back(data);
        return pos;
    }
    else
    {
        size_t pos = FreeExprList().front();
        FreeExprList().pop();
        ExprStruct & data = ExprVector()[pos];
        data.IsActive = true;
        data.Str = value;
        data.NumRefs = 0;

        if (data.Ptr)
        {
            data.Ptr->ResetRunTimeVariant();
            ErrorMgmt errorMgmt( "Change input expression" );
            errorMgmt.off();
            if (data.Ptr->Change(tempStr) == false)
            {
                char temp[256] = "";
                sprintf( temp, "Cannot set expression.  Expression given is \'%s\'.",
                         tempStr );
                UTL_ReportError( UTL_ERR_GENERIC_WARNING, temp, NULL, __FILE__,
                                 __LINE__ );
            }
        }
        else
            data.Ptr = MakeLocalExpr(tempStr);

        return pos;
    }
}

size_t utl_Expression::GetLocalExprPos(const Expr * oexpr)
{
    if (FreeExprList().empty())
    {
        size_t pos = ExprVector().size();
        ExprStruct data = { pos, true, true, false, MakeLocalExpr(oexpr), oexpr ? oexpr->GetString() : "", 0 };
        ExprVector().push_back(data);
        return pos;
    }
    else
    {
        size_t pos = FreeExprList().front();
        FreeExprList().pop();
        ExprStruct & data = ExprVector()[pos];
        data.IsActive = true;
        data.Str = oexpr ? oexpr->GetString() : "";
        data.NumRefs = 0;

        if (data.Ptr)
        {
            data.Ptr->ResetRunTimeVariant();

            ErrorMgmt errorMgmt( "Change input expression" );
            errorMgmt.off();

            if (oexpr)
                *(data.Ptr) = *oexpr;
            else
                data.Ptr->Change("");
        }
        else
            data.Ptr = MakeLocalExpr(oexpr);

        return pos;
    }
}


//------------------------------------------------------------------------------
void updateUTLExpression()
{
   utl_Expression::SetInitDone();
}
   
//==============================================================================
