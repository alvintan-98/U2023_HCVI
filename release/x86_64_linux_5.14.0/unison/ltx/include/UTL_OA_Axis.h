////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  Axis.h
// Created: Wednesday January 23, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/01/23       Initial implementation
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- UNISON LIBRARIES **************************************************

#include "UnisonVars.h"

// UTL namespace
namespace UTL
{


    // CONSTANT DECLARATION ****************************************************

    // Axis variance type:
    enum AXIS_VARIANCE_TYPE
    {
        // Parameter variance
        AXIS_PARAMETER_VARIANCE, 
        // Expression variance
        AXIS_EXPRESSION_VARIANCE 
    };
    typedef EnumS<AXIS_VARIANCE_TYPE> AxisVarianceTypeS;

    // CLASS DECLARATION *******************************************************

    class Axis : public Object
    {
        public:

            Axis();

            Axis( const Object & );
            Axis( const Axis & );
            explicit Axis( const MagicVar & );
            Axis( const StringS & );
            Axis( const char * );
            ~Axis();


            Axis & operator= ( const Object & );
            Axis & operator= ( const Axis & );
            OA_INHERIT_ASSIGN(Object);


            int  GetNumberOfVariances() const;

            int  GetNumberOfSteps() const;

            void SetNumberOfSteps( int NumSteps );


            int GetNumberOfParameters() const;
            int GetNumberOfParameters( int VarIndex ) const;


            Parameter GetParameter() const;
            Parameter GetParameter( int ParamIndex ) const;
            Parameter GetParameter( int VarIndex, int ParamIndex ) const;


            void SetParameter( const Parameter& Parameter );
            void SetParameter( int ParamIndex, const Parameter& Parameter );
            void SetParameter( int VarIndex, int ParamIndex, const Parameter& Parameter );


            PinML GetPinFilter() const;
            PinML GetPinFilter( int VarIndex ) const;


            void SavePinFilter() const;
            void SavePinFilter( int VarIndex ) const;


            BoolS RestorePinFilter();
            BoolS RestorePinFilter( int VarIndex );


            void ChangePinFilter( const PinML& Pin );
            void ChangePinFilter( int VarIndex, const PinML& Pin );
            void ChangePinFilter( const StringS& Str);
            void ChangePinFilter( int VarIndex, const StringS& Str );
            void ChangePinFilter( const char * Str);
            void ChangePinFilter( int VarIndex, const char * Str );


            StringS GetTitle() const;

            void    SetTitle( const char* );
            void    SetTitle( const StringS& );


            StringS GetUnits() const;
            StringS GetUnits( int VarIndex ) const;


            FloatM GetStartValue() const;
            FloatM GetStartValue( int VarIndex ) const;


            void SetStartValue( const FloatM& Value );
            void SetStartValue( int VarIndex, const FloatM& Value);
            void SetStartValue( const StringM& Str );
            void SetStartValue( int VarIndex, const StringM& Str);


            FloatM GetStopValue() const;
            FloatM GetStopValue( int VarIndex ) const;


            void SetStopValue( const FloatM& Value);
            void SetStopValue( int VarIndex, const FloatM& Value);
            void SetStopValue( const StringS& Str );
            void SetStopValue( int VarIndex, const StringS& Str );


            FloatM GetValue( const IntM& StepIndex ) const;
            FloatM GetValue( int VarIndex, const IntM& StepIndex ) const;


            int GetPresentStep() const;


            AxisVarianceTypeS GetVarianceType () const;
            AxisVarianceTypeS GetVarianceType (int VarIndex) const;


            int GetNumberOfExpressions () const;
            int GetNumberOfExpressions (int VarIndex) const;


            void SetExpression (const Expression& Expr);
            void SetExpression (int ExpressionIndex, const Expression& Expr);
            void SetExpression (int VarIndex, int ExpressionIndex, const Expression& Expr);


            Expression GetExpression () const;

            Expression GetExpression (int ExpressionIndex) const;

            Expression GetExpression (int VarIndex, int ExpressionIndex) const;


            void SetFunction (const StringS& Function);
            void SetFunction (int VarIndex, const StringS& Function);


            Expression GetFunction () const;
            Expression GetFunction (int VarIndex) const;


            FloatM GetPresentValue () const;

            FloatM GetPresentValue (int ExpressionIndex) const;

            FloatM GetPresentValue (int VarIndex, int ExpressionIndex) const;


            void SetComment (const StringS& Comment);


            StringS GetComment() const;


            static Axis Find( const StringS & ); // finds an object by name
            static Axis Find( const char * );    // finds an object by name


            static Axis Create(); // create an anonymous object
            static Axis Create( const StringS & ); // create a named object
            static Axis Create( const char * );    // create a named object


            FloatS1D GetAllValues() const;

        private:
    };

    // FUNCTION DECLARATION ****************************************************

    Axis CreateAxis();
    Axis CreateAxis( const StringS & );
    Axis CreateAxis( const char* );
} // namespace UTL
//------------------------------------------------------------------------------

