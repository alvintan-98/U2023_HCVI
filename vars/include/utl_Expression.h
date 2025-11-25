////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Julie Techasaratoole (juliet)
// Module:      utl_Expression.h
// Created:     Apr 08, 2008
//
// Description:
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2008/04/08       Initial implementation by juliet
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/objects/object_access/expression/Expression.cpp
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(UTL_EXPRESSION_H)
#define UTL_EXPRESSION_H

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <UTLErrorHandler.hxx>
#include <ErrorMgmt.hxx>
#include <TestProg.hxx>
#include <symtab.hxx>
#include <BaseObjSupport.h>
#include <vector>
#include <map>
#include <queue>

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************
class Expr;
namespace UTL {
    class Expression;
}

// Internal variable class for Expression
class utl_Expression
{
    public:
        static void SetInitDone();
        static bool InitDone() { return my_shmInit; }
    private:
        static Expr * MakeLocalExpr(const char * value)
        {
            if (my_shmInit && value && value[0] != '\0')
            {
                ErrorMgmt errorMgmt( "Change input expression" );
                errorMgmt.off();
                Expr * expr = new(BASE_SHMINFO) Expr();
                if (expr->Change(value) == false)
                {
                    char temp[256] = "";
                    sprintf( temp, "Cannot set expression.  Expression given is \'%s\'.",
                             value );
                    UTL_ReportError( UTL_ERR_GENERIC_WARNING, temp, NULL, __FILE__,
                                     __LINE__ );
                }

                return expr;
            }
            return NULL;
        }
        static Expr * MakeLocalExpr(const Expr * oexpr)
        {
            if (my_shmInit)
                return oexpr ? new(BASE_SHMINFO) Expr(*oexpr) : new(BASE_SHMINFO) Expr();
            return NULL;
        }
    public: // Expression Map/Vector
        struct ExprStruct
        {
            size_t Pos;
            bool IsActive; // Is not in the free std::list
            bool IsLocal;
            bool IsOutput;
            Expr * Ptr;
            std::string Str;

            size_t NumRefs;

            bool Verify()
            {
                // If the pointer is NULL, attempt to initialize it
                // Any failure will throw an exception
                if (Ptr) return true;

                // If shared memory isn't up yet, short-circuit
                if (!my_shmInit)
                    throw std::exception();

                if (Str.size() && Str[0] != '\0')
                {
                    if (IsLocal == false || NumRefs == 0)
                    {
                        const char * name = Str.c_str();
                        Expr * expr = BaseSymbol::ExprLookup( name ) ? : Expr::ExprLookup( name );
                        if (expr)
                        {
                            Ptr = expr;

                            IsOutput = IsLocal ? true : expr->IsStatusFlagSet( OUTPUT_EXPR );

                            expr->SetExprRefPosition(Pos);
                            return true;
                        }
                    }
                    else
                    {
                        const char * value = Str.c_str();
                        Expr * expr = new(BASE_SHMINFO) Expr();
                        if (value && value[0] != '\0')
                            expr->Change(value);
                        Ptr = expr;
                        return true;
                    }
                }
                throw std::exception();
            }
        };
    private:
        utl_Expression() :
            _ExprMap(), _ExprVector(), _FreeExprList()
        {
            _ExprVector.reserve(1000);
            ExprStruct nullExpr = {0};
            _ExprVector.push_back(nullExpr);

        }
        static utl_Expression * _instance;
        static utl_Expression * instance()
        {
            return _instance ? _instance : (_instance = new utl_Expression());
        }
        typedef std::map<const std::string, size_t> map_type;
        typedef std::queue<size_t> queue_type;
        typedef std::vector<ExprStruct> vector_type;
        map_type _ExprMap;
        vector_type _ExprVector;
        queue_type _FreeExprList;

        inline static map_type & ExprMap()
        {
            return instance()->_ExprMap;
        }
        inline static vector_type & ExprVector()
        {
            return instance()->_ExprVector;
        }
        inline static queue_type & FreeExprList()
        {
            return instance()->_FreeExprList;
        }

    public:
        inline static void CheckFreedExprs()
        {
            if (!(EV_CURTP && EV_CURTP->isSetUTLFreedExpressions()))
                return;

            IntArray & arr = EV_CURTP->getUTLFreedExpressionIds();
            int size = arr.LargestDefined() + 1;
            const int * start = arr.GetArray();
            const int * end = start + size;
            for(; start < end; ++start)
            {
                size_t pos = *start;
                ExprStruct & data = GetExprStruct(pos);
                data.Ptr = NULL;
                if (data.Str.empty())
                {
                    data.IsActive = false;
                    data.IsLocal = true;
                    FreeExprList().push(pos);
                }
            }
            EV_CURTP->clearUTLFreedExpressions();
            arr.Zap();
        }

        static  int  GetNumFreeExprs() { return FreeExprList().size(); }
        static  int  GetNumExprs() { return ExprVector().size(); }
        static  int  GetNumActiveExprs() { return GetNumExprs() - GetNumFreeExprs() - 1; }
    public: // Expression Map/Vector accessors
        static size_t FindExprPos(Expr * ptr, bool copy = false);
        static size_t FindExprPos(const std::string & name, bool isFind = false);
        // If the pos is invalid, throw as to avoid needing to keep a staic ExprStruct to return
        static ExprStruct & GetExprStruct(size_t pos)
        {
            ExprStruct & data = ExprVector()[pos];
            data.Verify();
            return data;
        }
        static ExprStruct & GetExprStruct(const utl_ObjHdr & ohd)
        {
            return GetExprStruct(ohd.EO.PtrIndex);
        }

        static ExprStruct & FindExprStruct(const std::string & name)
        {
            size_t pos = FindExprPos(name);
            ExprStruct & data = ExprVector()[pos];
            data.Verify();
            return data;
        }

        static Expr * GetExprPtr(size_t pos)
        {
            CheckFreedExprs();
            ExprStruct & data = ExprVector()[pos];
            data.Verify();
            return data.Ptr;
        }
        static Expr * GetExprPtr(utl_ObjHdr & ohd)
        {
            CheckFreedExprs();
            return GetExprStruct(ohd.EO.PtrIndex).Ptr;
        }
        static const Expr * GetExprPtr(const utl_ObjHdr & ohd)
        {
            CheckFreedExprs();
            return GetExprStruct(ohd.EO.PtrIndex).Ptr;
        }
        static Expr * FindExprPtr(const std::string & name)
        {
            CheckFreedExprs();
            return FindExprStruct(name).Ptr;
        }
        static bool SmartCopy(utl_ObjHdr & hd)
        {
            if (hd.EO.IsTemp)
            {
                ExprStruct & data = GetExprStruct(hd);
                if (data.NumRefs > 1)
                {
                    hd.EO.PtrIndex = GetLocalExprPos(data.Ptr);
                    data.NumRefs--;
                    return true;
                }
            }
            return false;
        }

        static bool IsValid(const utl_ObjHdr & hd)
        {
            if (hd.EO.PtrIndex > 0)
            {
                CheckFreedExprs();
                try
                {
                    ExprStruct & data = GetExprStruct(hd);
                    data.Verify();
                    return true;
                }
                catch(std::exception & e)
                {
                    return false;
                }
            }
            return false;
        }
    public: // Local Expression support
        static size_t GetLocalExprPos(const std::string & str = "");
        static size_t GetLocalExprPos(const Expr * oexpr);
        static void FreeLocalExpr(size_t pos)
        {
            ExprStruct & data = ExprVector()[pos];
            // 0 denotes a Local Unison expression that should not be freed
            if (data.NumRefs != 0)
            {
                data.NumRefs--;
                if (data.NumRefs == 0 && data.IsLocal)
                {
                    data.IsActive = false;
                    if (data.Ptr->IsStatusFlagSet( MULTI_VALUED ))
                    {
                        delete data.Ptr;
                        data.Ptr = NULL;
                    }
                    FreeExprList().push(pos);
                }
            }
            return;
        }
    public: // Expression class support
        static void SetupExpression(utl_ObjHdr & hd, const std::string & name)
        {
            hd.EO.IsLocal = true;
            size_t pos = 0;
            try
            {
                pos = !name.empty() ? FindExprPos(name) : 0;
                if (pos == 0)
                {
                    pos = GetLocalExprPos(name);
                    hd.EO.IsTemp = true;
                    // Ref count only matters for local expr's
                    // Changes to external Output Expr's do not cause any SmartCopy effect
                    GetExprStruct(pos).NumRefs++;
                }
                else
                    hd.EO.IsTemp = false;

                hd.EO.PtrIndex = pos;
            }
            catch(std::exception & e)
            {
                // name is an invalid name, Expression should become UTL_VOID
                UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                                 "Invalid name.",
                                 NULL, __FILE__, __LINE__ );
                hd.EO.PtrIndex = 0;
            }
        }
        static void SetupExpression(utl_ObjHdr & hd, Expr * ptr, bool copy = false)
        {
            hd.EO.IsLocal = true;
            size_t pos = 0;
            try
            {
                pos = ptr != NULL ? FindExprPos(ptr, copy) : 0;
                if (pos != 0 && GetExprStruct(pos).IsLocal)
                {
                    hd.EO.IsTemp = true;
                    // Ref count only matters for local expr's
                    // Changes to external Output Expr's do not cause any SmartCopy effect
                    GetExprStruct(pos).NumRefs++;
                }
                else
                    hd.EO.IsTemp = false;

                hd.EO.PtrIndex = pos;
            }
            catch(std::exception & e)
            {
                // name is an invalid name, Expression should become UTL_VOID
                UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                                 "Invalid name.",
                                 NULL, __FILE__, __LINE__ );
                hd.EO.PtrIndex = 0;
            }
        }
        static void SetupFindExpression(utl_ObjHdr & hd, const std::string & name)
        {
            hd.EO.IsLocal = true;
            hd.EO.IsFind = true;
            size_t pos = 0;
            try
            {
                pos = !name.empty() ? FindExprPos(name,true) : 0;
                hd.EO.IsTemp = false;
                hd.EO.PtrIndex = pos;
            }
            catch(std::runtime_error &e)
            {
                // Request for unknown Expression.  Do nothing.
            }
            catch(std::exception & e)
            {
                // name is an invalid name, Expression should become UTL_VOID
                UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                                 "Invalid name.",
                                 NULL, __FILE__, __LINE__ );
                hd.EO.PtrIndex = 0;
            }
        }
        static void SetupLocalExpression(utl_ObjHdr & hd, const std::string & name)
        {
            hd.EO.IsLocal = true;
            try
            {
                size_t pos = GetLocalExprPos(name);
                hd.EO.IsTemp = true;
                GetExprStruct(pos).NumRefs++;

                hd.EO.PtrIndex = pos;
            }
            catch(std::exception & e)
            {
                // name is an invalid name, Expression should become UTL_VOID
                UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                                 "Invalid name.",
                                 NULL, __FILE__, __LINE__ );
                hd.EO.PtrIndex = 0;
            }
        }
        static void SetupExpression(utl_ObjHdr & hd, const utl_ObjHdr & ohd)
        {
            hd.EO.IsLocal = true;
            size_t pos = ohd.EO.PtrIndex;

            if (ohd.EO.IsTemp && pos)
                GetExprStruct(pos).NumRefs++;

            hd.EO.PtrIndex = pos;
            hd.EO.IsTemp = ohd.EO.IsTemp;
        }

        static void AssignExpression(utl_ObjHdr & hd, const utl_ObjHdr & ohd)
        {
            hd.EO.IsLocal = true;
            size_t pos = ohd.EO.PtrIndex;

            if (hd.EO.IsTemp && hd.EO.PtrIndex != 0 && hd.EO.PtrIndex != pos)
                FreeLocalExpr(hd.EO.PtrIndex);

            if (ohd.EO.IsTemp && pos)
                GetExprStruct(pos).NumRefs++;

            hd.EO.PtrIndex = pos;
            hd.EO.IsTemp = ohd.EO.IsTemp;
        }

        static void AssignExpression(utl_ObjHdr & hd, const std::string & name)
        {
            hd.EO.IsLocal = true;

            if (hd.EO.IsTemp && hd.EO.PtrIndex != 0)
                FreeLocalExpr(hd.EO.PtrIndex);

            SetupExpression(hd, name);
        }

        static void AssignExpression(utl_ObjHdr & hd, Expr * ptr)
        {
            if (hd.EO.IsTemp && hd.EO.PtrIndex != 0)
                FreeLocalExpr(hd.EO.PtrIndex);

            SetupExpression(hd, ptr);
        }

        static void CreateUnisonExpr(utl_ObjHdr & hd, const std::string & name)
        {
            hd.EO.IsLocal = true;
            if (!name.empty() && EV_CURTP)
            {
                std::string fullname = "Unison." + name;

                size_t pos = FindExprPos(fullname);
                if (pos != 0)
                {
                    ExprStruct & data = GetExprStruct(pos);
                    data.IsLocal = true;
                    data.NumRefs = 0;
                    hd.EO.PtrIndex = pos;
                }
                else
                {
                    Expr * expr = EV_CURTP->CreateUnisonExpr(BASE_SHMINFO, name.c_str());
    
                    if (expr)
                    {
                        // This is a special case of a Local expression
                        // It has a name and will not be free'd
                        size_t pos = ExprVector().size();
                        ExprStruct data = {pos, true, true, true, expr, name, 0};
                        ExprVector().push_back( data );
                        ExprMap().insert( ExprMap().end(), std::make_pair(name, pos) );
                        expr->SetExprRefPosition(pos);
    
                        hd.EO.PtrIndex = pos;
                        hd.EO.IsTemp = false;
                    }
                }

                return;
            }
            throw std::exception();
        }
    private:
        static bool my_shmInit;
};


// FUNCTION & PROCEUDRE DECLARATION ********************************************

// if copy is true, it copies the passed in Expr (using the copy constructor)
// Otherwise it creates a UTL::Expression pointing at the Expr.
UTL::Expression ObtainUTLExpression(Expr * ptr);
UTL::Expression CopyUTLExpression(Expr const * ptr);
// INLINE DEFINITIONS **********************************************************
//------------------------------------------------------------------------------

#endif // UTL_EXPRESSION_H

// Local Variables:
// c-file-style: "ltx"
// End:
