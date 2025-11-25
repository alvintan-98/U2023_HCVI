////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- ENVISION LIBRARIES ************************************************
#include "UNO_Margin.h"
#include "UTLErrorHandler.hxx"

// IMPORT -- UNISON LIBRARIES **************************************************
// enVision header files must be included before Unison.h
#include "Unison.h"
#include "UTL_TracerExtensions.h"
#include "UTL_ShmooAlgorithm.h"
#include "BaseObjSupport.h"

// Local functions
namespace {
  //--------------------------------------------------------------------------
  inline UNO_Margin *getMarginObj(const hdr_handle &HD)
  {
    BaseSymbol *ptr = utl_ObjectAccessor::instance().GetSymbol(utl_ObjHdr::GetHdr(HD));
    if (!ptr)
      UTL_ReportError(UTL_ERR_INVALID_OBJECT, "No Object", 0, __FILE__, __LINE__);
    return static_cast<UNO_Margin *>(ptr);
  }

  //--------------------------------------------------------------------------
  bool validRow(int row, const UNO_Margin *margin, char *buf, bool set = false)
  {
    int numRows = margin->GetNumRows() + (set ? 1 : 0);
    if (row < 0 || row >= numRows) {
      sprintf(buf, "Invalid Parameter Row %d, should be between 0 and %d", row, numRows - 1);
      return false;
    }
    return true;
  }
}


// UTL namespace
namespace UTL
{
    //--------------------------------------------------------------------------
    Margin::Margin()
        : Object( OBJ_MARGIN, 0)
    { UTL_TRACE_OBJECTS_NONCONST();
        HD = utl_ObjHdr::DerivedGetEO( OBJ_MARGIN);
    }

    //--------------------------------------------------------------------------
    Margin::Margin( const Object& ot)
        : Object( OBJ_MARGIN, 0)
    { UTL_TRACE_OBJECTS_NONCONST();
        HD = utl_ObjHdr::DerivedGetEO( OBJ_MARGIN);

        utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD);
        const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( Margin *) &ot)).HD);

        if( ohd.EO.IsLocal)
        {
            UTL_ErrorTrace trace( "Margin::Margin( const Object&)");
            UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                    "Invalid Parameter: The pass in object is local.",
                    NULL, __FILE__, __LINE__);
            return;
        }

        // Directly assign in the constructor
        // This is safe and required for lazy lookup
        hd = ohd;

        hd.EO.TypeUL = false;
        // Set the type locked to OBJ_MARGIN
        // CheckHandle will make sure the type matches when the lookup is 
        // finally completed
        hd.EO.Type   = OBJ_MARGIN;

        utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_MARGIN,
                ot);
    }

    //--------------------------------------------------------------------------
    Margin::Margin( const Margin& ot)
        : Object( OBJ_MARGIN, 0)
    { UTL_TRACE_OBJECTS_NONCONST();
        HD = utl_ObjHdr::DerivedGetEO( OBJ_MARGIN);

        utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD);
        const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( ot.HD);

        if( ohd.EO.IsLocal)
        {
            UTL_ErrorTrace trace( "Margin::Margin( const Margin&)");
            UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                    "Invalid Parameter: The pass in object is local.",
                    NULL, __FILE__, __LINE__);
            return;
        }

        // Directly assign in the constructor
        // This is safe and required for lazy lookup
        hd = ohd;

        hd.EO.TypeUL = false;
        // Set the type locked to OBJ_MARGIN
        // CheckHandle will make sure the type matches when the lookup is 
        // finally completed
        hd.EO.Type   = OBJ_MARGIN;

        utl_ObjectAccessor::instance().CheckHandle_Constructor( *this, OBJ_MARGIN,
                ot);
    }

    //--------------------------------------------------------------------------
    Margin::Margin(const MagicVar & ot)
        : Object(OBJ_MARGIN,0)
    { UTL_TRACE_OBJECTS_NONCONST();
        HD = utl_ObjHdr::DerivedGetEO( OBJ_MARGIN);

        utl_ObjHdr &hd = utl_ObjHdr::GetHdr(HD);
        const utl_ObjHdr &ohd = utl_ObjHdr::GetHdr(((const Margin *)&ot) -> HD);
        HD = utl_ObjHdr::DerivedGetEO( OBJ_MARGIN);
        hd.EO.MType  = ohd.EO.MType;
        hd.EO.TypeUL = false;
    }

    //--------------------------------------------------------------------------
    Margin::Margin( const StringS& name)
        : Object( OBJ_MARGIN, 0)
    { UTL_TRACE_OBJECTS_NONCONST();
        HD = utl_ObjHdr::DerivedGetEO( OBJ_MARGIN);
        utl_ObjectAccessor::instance().SetupGetHandle( HD, name);
    }

    //--------------------------------------------------------------------------
    Margin::Margin( const char* name)
        : Object( OBJ_MARGIN, 0)
    { UTL_TRACE_OBJECTS_NONCONST();
        HD = utl_ObjHdr::DerivedGetEO( OBJ_MARGIN);
        utl_ObjectAccessor::instance().SetupGetHandle( HD, name);
    }

    //--------------------------------------------------------------------------
    Margin::~Margin()
    { UTL_TRACE_OBJECTS_NONCONST();
    }

    //--------------------------------------------------------------------------
    Margin& Margin::operator=( const Object& ot)
    { UTL_TRACE_OBJECTS_NONCONST();
        utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD);
        const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr(( *(( Margin *) &ot)).HD);

        if( hd.EO.IsLocal || ohd.EO.IsLocal)
        {
            UTL_ErrorTrace trace( "Margin::operator=( const Object&)");
            UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                    "Invalid Parameter: The pass in object is local.",
                    NULL, __FILE__, __LINE__);
            return( *this);
        }

        const bool isBasic = hd.EO.IsBasic;
        const bool typeUL  = hd.EO.TypeUL;

        // Clear the BaseSymbol pointer
        // If the assignment fails, the object should be UTL_VOID
        hd.EO.PtrIndex = 0;

        utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_MARGIN,
                ot);

        // Safe to to a direct assignment here because if the object was
        // invalid and not a lazy lookup, the above CheckHandle would have thrown
        hd = ohd;

        hd.EO.IsBasic = isBasic;
        hd.EO.TypeUL  = typeUL;
        hd.EO.Type    = OBJ_MARGIN;
        return( *this);
    }

    //--------------------------------------------------------------------------
    Margin& Margin::operator=( const Margin& ot)
    { UTL_TRACE_OBJECTS_NONCONST();
        utl_ObjHdr&  hd = utl_ObjHdr::GetHdr( HD);
        const utl_ObjHdr& ohd = utl_ObjHdr::GetHdr( ot.HD);

        if( hd.EO.IsLocal || ohd.EO.IsLocal)
        {
            UTL_ErrorTrace trace( "Margin::operator=( const Margint&)");
            UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                    "Invalid Parameter: The pass in object is local.",
                    NULL, __FILE__, __LINE__);
            return( *this);
        }

        const bool isBasic = hd.EO.IsBasic;
        const bool typeUL  = hd.EO.TypeUL;

        // Clear the BaseSymbol pointer
        // If the assignment fails, the object should be UTL_VOID
        hd.EO.PtrIndex = 0;

        utl_ObjectAccessor::instance().CheckHandle_Assignment( *this, OBJ_MARGIN,
                ot);

        // Safe to to a direct assignment here because if the object was
        // invalid and not a lazy lookup, the above CheckHandle would have thrown
        hd = ohd;

        hd.EO.IsBasic = isBasic;
        hd.EO.TypeUL  = typeUL;
        hd.EO.Type    = OBJ_MARGIN;
        return( *this);
    }

    //--------------------------------------------------------------------------
    Margin Margin::Create(const StringS &name)
    { UTL_TRACE_OBJECTS_NONCONST();
        return Object::Create((const char *)name, OBJ_MARGIN);
    }

    //--------------------------------------------------------------------------
    Margin Margin::Create(const char *name)
    { UTL_TRACE_OBJECTS_NONCONST();
        return Object::Create(name, OBJ_MARGIN);
    }

    //--------------------------------------------------------------------------
    Margin Margin::Find( const StringS& name)
    { UTL_TRACE_OBJECTS_NONCONST();
        return(( Margin)Object::Find( name, OBJ_MARGIN));
    }

    //--------------------------------------------------------------------------
    Margin Margin::Find( const char* name)
    { UTL_TRACE_OBJECTS_NONCONST();
        return(( Margin)Object::Find( name, OBJ_MARGIN));
    }

    //--------------------------------------------------------------------------
    MarginModeS Margin::GetMarginMode() const
    { UTL_TRACE_OBJECTS_CONST();
        UTL_ErrorTrace trace( "Margin::GetMarginMode()");
        const UNO_Margin *obj   = getMarginObj(HD);
        const UNO_Shmoo  *shmoo = (obj ? obj->GetShmoo(0) : 0); // first shmoo
        if (!shmoo)
            return MARGIN_NO_ALGORITHM;

        const char *algorithm = shmoo->GetAlgorithm();
        if (!algorithm)
            return MARGIN_SCAN; // default

        if (strcmp(ShmooAlgorithmName::Scan, algorithm) == 0)
            return MARGIN_SCAN;

        if (strcmp(ShmooAlgorithmName::Binary,       algorithm) == 0 ||
            strcmp(ShmooAlgorithmName::SerialBinary, algorithm) == 0)
            return MARGIN_BINARY_SEARCH;

        if (strcmp(ShmooAlgorithmName::Linear,       algorithm) == 0 ||
            strcmp(ShmooAlgorithmName::SerialLinear, algorithm) == 0)
            return MARGIN_LINEAR_SEARCH;

        if (strcmp(ShmooAlgorithmName::BinLin,       algorithm) == 0 ||
            strcmp(ShmooAlgorithmName::SerialBinLin, algorithm) == 0)
            return MARGIN_BINLIN_SEARCH;

        if (strcmp(ShmooAlgorithmName::LinLin,       algorithm) == 0 ||
            strcmp(ShmooAlgorithmName::SerialLinLin, algorithm) == 0)
            return MARGIN_LINLIN_SEARCH;
        
        return MARGIN_CUSTOM_ALGORITHM;
    }

    //--------------------------------------------------------------------------
    void Margin::SetMarginMode(const MarginModeS& mode)
    { UTL_TRACE_OBJECTS_NONCONST();
        UTL_ErrorTrace trace("Margin::SetMarginMode(const MarginModeS&)");
        UNO_Margin *obj = getMarginObj(HD);
        if (!obj)
            return;

        if (!mode.Valid()) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter Mode",
                            NULL, __FILE__, __LINE__);
            return;
        }

        const char *algorithm;
        switch (mode) {
            case MARGIN_SCAN:          algorithm = ShmooAlgorithmName::Scan;         break;
            case MARGIN_BINARY_SEARCH: algorithm = ShmooAlgorithmName::SerialBinary; break;
            case MARGIN_LINEAR_SEARCH: algorithm = ShmooAlgorithmName::SerialLinear; break;
            case MARGIN_BINLIN_SEARCH: algorithm = ShmooAlgorithmName::SerialBinLin; break;
            case MARGIN_LINLIN_SEARCH: algorithm = ShmooAlgorithmName::SerialLinLin; break;
            default: return;
        }

        // change all rows
        int numRows = obj->GetNumRows();
        for (int idx = 0; idx < numRows; ++idx) {
            UNO_Shmoo *shmoo = obj->GetShmoo(idx);
            if (shmoo)
                shmoo->SetAlgorithm(algorithm);
        }
    }

    //--------------------------------------------------------------------------
    bool Margin::GetMarginByPin() const
    { UTL_TRACE_OBJECTS_CONST();
        UTL_ErrorTrace trace("Margin::GetMarginByPin()");
        const UNO_Margin *obj = getMarginObj(HD);
        const UNO_Shmoo  *shmoo = (obj ? obj->GetShmoo(0) : 0); // first shmoo
        return (shmoo ? shmoo->GetByPin() : false);
    }

    //--------------------------------------------------------------------------
    void Margin::SetMarginByPin(bool byPin)
    { UTL_TRACE_OBJECTS_NONCONST();
        UTL_ErrorTrace trace("Margin::SetMarginByPin(bool)");
        UNO_Margin *obj = getMarginObj(HD);
        if (!obj)
            return;

        // change all rows
        int numRows = obj->GetNumRows();
        for (int idx = 0; idx < numRows; ++idx) {
            UNO_Shmoo *shmoo = obj->GetShmoo(idx);
            if (shmoo)
                shmoo->SetByPin(byPin);
        }
    }

    //--------------------------------------------------------------------------
    int Margin::GetNumberOfRows() const
    { UTL_TRACE_OBJECTS_CONST();
        UTL_ErrorTrace trace("Margin::GetNumberOfRows()");
        const UNO_Margin *obj = getMarginObj(HD);
        return (obj ? obj->GetNumRows() : 0);
    }

    //--------------------------------------------------------------------------
    bool Margin::GetRowEnable(int row) const
    { UTL_TRACE_OBJECTS_CONST();
        UTL_ErrorTrace trace("Margin::GetRowEnable(int)");
        const UNO_Margin *obj = getMarginObj(HD);
        if (!obj)
            return false;

        char buf[256];
        if (!validRow(row, obj, buf)) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
            return false;
        }

        return obj->GetRowEnable(row);
    }

    //--------------------------------------------------------------------------
    void Margin::SetRowEnable(int row, bool enable)
    { UTL_TRACE_OBJECTS_NONCONST();
        UTL_ErrorTrace trace("Margin::SetRowEnable(int, bool)");
        UNO_Margin *obj = getMarginObj(HD);
        if (!obj)
            return;

        char buf[256];
        if (validRow(row, obj, buf))
            obj->SetRowEnable(row, enable);
        else
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
    }

    //--------------------------------------------------------------------------
    Axis Margin::GetAxis(int row) const
    { UTL_TRACE_OBJECTS_CONST();
        UTL_ErrorTrace trace("Margin::GetAxis(int)");
        const UNO_Margin *obj = getMarginObj(HD);
        if (!obj)
            return UTL_VOID;

        char buf[256];
        if (!validRow(row, obj, buf)) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
            return UTL_VOID;
        }

        EVO_Axis *axis = obj->GetAxis(row);
        if (axis)
            return Axis(axis->GetFullName());

        return UTL_VOID;
    }

    //--------------------------------------------------------------------------
    void Margin::SetAxis(int row, const Axis &axis)
    { UTL_TRACE_OBJECTS_NONCONST();
        UTL_ErrorTrace trace("Margin::SetAxis(int, const Axis&)");
        UNO_Margin *obj = getMarginObj(HD);
        if (!obj)
            return;

        char buf[256];
        if (!validRow(row, obj, buf, true)) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
            return;
        }

        utl_ObjHdr&  axisHd = utl_ObjHdr::GetHdr(((Margin &)axis).HD);
        BaseSymbol* axisPtr = utl_ObjectAccessor::instance().GetSymbol(axisHd);
        if (axisPtr)
            obj->SetAxis(row, static_cast<EVO_Axis *>(axisPtr));
        else
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "No Axis Object",
                            NULL, __FILE__, __LINE__);
    }

    //--------------------------------------------------------------------------
    BoolM Margin::Execute()
    { UTL_TRACE_OBJECTS_NONCONST();
        UTL_ErrorTrace trace("Margin::Execute()");
        UNO_Margin *obj = getMarginObj(HD);
        return (obj ? obj->Execute() : false);
    }

    //--------------------------------------------------------------------------
    Shmoo Margin::GetShmoo(int Row) const
    { UTL_TRACE_OBJECTS_CONST();
        UTL_ErrorTrace trace("Margin::GetShmoo(int)");
        const UNO_Margin *obj = getMarginObj(HD);
        if (!obj)
            return UTL_VOID;

        char buf[256];
        if (!validRow(Row, obj, buf)) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
            return UTL_VOID;
        }

        UNO_Shmoo *shmoo = obj->GetShmoo(Row);
        if (shmoo)
            return Shmoo(shmoo->GetFullName());

        return UTL_VOID;
    }

    //--------------------------------------------------------------------------
    void Margin::SetShmoo(int Row, const Shmoo &shmoo)
    { UTL_TRACE_OBJECTS_NONCONST();
        UTL_ErrorTrace trace("Margin::SetShmoo(int, const Shmoo &)");
        UNO_Margin *obj = getMarginObj(HD);
        if (!obj)
            return;

        char buf[256];
        if (!validRow(Row, obj, buf, true)) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
            return;
        }

        utl_ObjHdr&  shmooHd = utl_ObjHdr::GetHdr(((Margin &)shmoo).HD);
        BaseSymbol* shmooObj = utl_ObjectAccessor::instance().GetSymbol(shmooHd);
        if (shmooObj)
            obj->SetShmoo(Row, static_cast<UNO_Shmoo *>(shmooObj));
        else
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "No Shmoo Object",
                            NULL, __FILE__, __LINE__);
    }

    //--------------------------------------------------------------------------
    Expression Margin::GetRowEnableExpression(int Row) const
    { UTL_TRACE_OBJECTS_CONST();
        UTL_ErrorTrace trace("Margin::GetRowEnableExpression(int)");
        const UNO_Margin *obj = getMarginObj(HD);
        if (!obj)
            return UTL_VOID;

        char buf[256];
        if (!validRow(Row, obj, buf)) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
            return UTL_VOID;
        }

        const Expr *expr = obj->GetEnable(Row);
        if (expr)
          return Expression::Find(expr->GetName());

        return UTL_VOID;
    }

    //--------------------------------------------------------------------------
    void Margin::SetRowEnableExpression(int Row, const Expression &Expr)
    { UTL_TRACE_OBJECTS_NONCONST();
        UTL_ErrorTrace trace("Margin::SetRowEnableExpression(int, const Expression &)");
        UNO_Margin *obj = getMarginObj(HD);
        if (!obj)
            return;

        char buf[256];
        if (validRow(Row, obj, buf))
            obj->SetEnable(Row, Expr.GetInputString());
        else
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, NULL, __FILE__, __LINE__);
    }

    //--------------------------------------------------------------------------
    ShmooExecTypeS Margin::GetExecType() const
    { UTL_TRACE_OBJECTS_CONST();
        UTL_ErrorTrace trace("Margin::GetExecType()");
        const UNO_Margin *obj   = getMarginObj(HD);
        const UNO_Shmoo  *shmoo = (obj ? obj->GetShmoo(0) : 0);
        if (shmoo) // first shmoo
            return (shmoo->GetTestGroupEnable() ? SHMOO_TESTGROUP : SHMOO_CALLBACK);

        return UTL_VOID;
    }
    
    //--------------------------------------------------------------------------
    void Margin::SetExecType(const ShmooExecTypeS &Mode)
    { UTL_TRACE_OBJECTS_CONST();
        UTL_ErrorTrace trace("Margin::SetExecType(const ShmooExecTypeS &)");
        UNO_Margin *obj = getMarginObj(HD);
        if (!obj)
            return;

        if (!Mode.Valid()) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter Mode",
                            NULL, __FILE__, __LINE__);
            return;
        }

        // change all rows
        bool testGrpEnable = (Mode == SHMOO_TESTGROUP);
        int  numRows       = obj->GetNumRows();
        for (int idx = 0; idx < numRows; ++idx) {
            UNO_Shmoo *shmoo = obj->GetShmoo(idx);
            if (shmoo)
                shmoo->SetTestGroupEnable(testGrpEnable);
        }
    }

    //--------------------------------------------------------------------------
    StringS Margin::GetTestGroup() const
    { UTL_TRACE_OBJECTS_CONST();
        UTL_ErrorTrace trace("Margin::GetTestGroup()");
        const UNO_Margin *obj   = getMarginObj(HD);
        const UNO_Shmoo  *shmoo = (obj ? obj->GetShmoo(0) : 0);
        if (shmoo) // first shmoo
            return shmoo->GetTestGroupName().c_str();
        return UTL_VOID;
    }
    
    //--------------------------------------------------------------------------
    void Margin::SetTestGroup(const StringS &GroupName)
    { UTL_TRACE_OBJECTS_CONST();
        UTL_ErrorTrace trace("Margin::SetTestGroup(const StringS &)");
        UNO_Margin *obj = getMarginObj(HD);
        if (!obj)
            return;

        // change all rows
        const char *testGrp = (GroupName.Valid() ? (const char *)GroupName : 0);
        int         numRows = obj->GetNumRows();
        for (int idx = 0; idx < numRows; ++idx) {
            UNO_Shmoo *shmoo = obj->GetShmoo(idx);
            if (shmoo)
                shmoo->SetTestGroupName(testGrp);
        }
    }

    //--------------------------------------------------------------------------
    StringS Margin::GetAlgorithm() const
    { UTL_TRACE_OBJECTS_CONST();
        UTL_ErrorTrace trace("Margin::GetAlgorithm()");
        const UNO_Margin *obj   = getMarginObj(HD);
        const UNO_Shmoo  *shmoo = (obj ? obj->GetShmoo(0) : 0);
        if (shmoo) { // first shmoo
            const char *algorithm = shmoo->GetAlgorithm(true);
            return (algorithm ? algorithm : "");
        }
        return UTL_VOID;
    }
    
    //--------------------------------------------------------------------------
    void Margin::SetAlgorithm(const StringS &Algorithm)
    { UTL_TRACE_OBJECTS_CONST();
        UTL_ErrorTrace trace("Margin::SetAlgorithm(const StringS &)");
        UNO_Margin *obj = getMarginObj(HD);
        if (!obj)
            return;

        // change all rows
        const char *algorithm = (Algorithm.Valid() ? (const char *)Algorithm : 0);
        int         numRows   = obj->GetNumRows();
        for (int idx = 0; idx < numRows; ++idx) {
            UNO_Shmoo *shmoo = obj->GetShmoo(idx);
            if (shmoo)
                shmoo->SetAlgorithm(algorithm);
        }
    }

    //--------------------------------------------------------------------------
    StringS Margin::GetFormatter() const
    { UTL_TRACE_OBJECTS_CONST();
        UTL_ErrorTrace trace("Margin::GetFormatter()");
        const UNO_Margin *obj   = getMarginObj(HD);
        const UNO_Shmoo  *shmoo = (obj ? obj->GetShmoo(0) : 0);
        if (shmoo) { // first shmoo
            const char *algorithm = shmoo->GetFormatter(true);
            return (algorithm ? algorithm : "");
        }
        return UTL_VOID;
    }
    
    //--------------------------------------------------------------------------
    void Margin::SetFormatter(const StringS &Formatter)
    { UTL_TRACE_OBJECTS_CONST();
        UTL_ErrorTrace trace("Margin::SetFormatter(const StringS &)");
        UNO_Margin *obj = getMarginObj(HD);
        if (!obj)
            return;

        // change all rows
        const char *formatter = (Formatter.Valid() ? (const char *)Formatter : 0);
        int         numRows   = obj->GetNumRows();
        for (int idx = 0; idx < numRows; ++idx) {
            UNO_Shmoo *shmoo = obj->GetShmoo(idx);
            if (shmoo)
                shmoo->SetFormatter(formatter);
        }
    }

    //--------------------------------------------------------------------------
    StringS Margin::GetComment() const
    { UTL_TRACE_OBJECTS_NONCONST();
        UTL_ErrorTrace trace("Margin::GetComment()");
        UNO_Margin *obj = getMarginObj(HD);
        if (obj) {
            const char *comment = obj->GetComment();
            return (comment ? comment : "");
        }

        return UTL_VOID;
    }
    
    //--------------------------------------------------------------------------
    void Margin::SetComment(const StringS &Comment)
    { UTL_TRACE_OBJECTS_CONST();
        UTL_ErrorTrace trace("Margin::SetComment(const StringS &)");
        UNO_Margin *obj = getMarginObj(HD);
        if (obj)
            obj->PutComment(Comment.Valid() ? Comment : 0);
    }

} // namespace UTL
//==============================================================================
