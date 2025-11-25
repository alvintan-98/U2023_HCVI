////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  Margin.h
// Created: Friday February 01, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/02/01       Initial implementation
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- UNISON LIBRARIES **************************************************
#include "UnisonVars.h"
#include "UTL_OA_Shmoo.h"

// UTL namespace
typedef  void (*Callback)();
namespace UTL
{


    // CONSTANT DECLARATION ****************************************************

    // ENUM DECLARATIONS *******************************************************
    enum MARGIN_MODE
    {
      MARGIN_SCAN,              /*Scan algorithm.*/
      MARGIN_BINARY_SEARCH,     /*Binary search algorithm.*/
      MARGIN_LINEAR_SEARCH,     /*Linear search algorithm.*/
      MARGIN_BINLIN_SEARCH,     /*Binary to Linear search algorithm.*/
      MARGIN_LINLIN_SEARCH,     /*2 pass Linear search algorithm.*/
      MARGIN_CUSTOM_ALGORITHM,  /*Custom algorithm.*/
      MARGIN_NO_ALGORITHM       /*Unspecified algorithm.*/
    };
    typedef EnumS<MARGIN_MODE>    MarginModeS;

    // CLASS DECLARATION *******************************************************
    class Margin : public Object
    {
        public:

            Margin();
            Margin( const Object & );
            Margin( const Margin & );
            explicit Margin( const MagicVar & );
            Margin( const StringS & );
            Margin( const char * );
            ~Margin();

            Margin & operator= ( const Object & );
            Margin & operator= ( const Margin & );
            OA_INHERIT_ASSIGN(Object);


            MarginModeS GetMarginMode() const;


            void        SetMarginMode( const MarginModeS& );


            bool GetMarginByPin() const;


            void SetMarginByPin( bool ByPin );


            int GetNumberOfRows() const;


            bool GetRowEnable( int Row ) const;


            void SetRowEnable( int Row, bool Enable );


            Axis GetAxis( int Row ) const;


            void SetAxis( int Row, const Axis& );


            BoolM Execute();


            static Margin Find( const StringS & ); // finds an object by name
            static Margin Find( const char * );    // finds an object by name


            static Margin Create(const StringS &);
            static Margin Create(const char *);


            void SetComment(const StringS &Comment);


            StringS GetComment() const;


            void SetShmoo(int Row, const Shmoo &ShmooObj);


            Shmoo GetShmoo(int Row) const;


            void SetRowEnableExpression(int Row, const Expression &Expr);


            Expression GetRowEnableExpression(int Row) const;


            void SetExecType(const ShmooExecTypeS &Mode);


            ShmooExecTypeS GetExecType() const;


            void SetTestGroup(const StringS &GroupName);


            StringS GetTestGroup() const;


            void SetAlgorithm(const StringS &Algorithm);


            StringS GetAlgorithm() const;


            void SetFormatter(const StringS &Formatter);


            StringS GetFormatter() const;

        private:
    };
} // namespace UTL
//------------------------------------------------------------------------------

