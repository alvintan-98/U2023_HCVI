////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  Search.h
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
    // ENUM DECLARATIONS *******************************************************
    enum SEARCH_ALGORITHM
    {
      SEARCH_BINARY,            /* Standard binary search.*/
      SEARCH_LINEAR,            /* Standard linear search.*/
      SEARCH_BIN_LIN,           /* Coarse binary - fine linear search.*/
      SEARCH_LIN_LIN,           /* Coarse linear - fine linear search.*/
      SEARCH_PASS_TO_FAIL,      /* Linear pass to fail search.*/
      SEARCH_FAIL_TO_PASS       /* Linear fail to pass search.*/
    };
    typedef EnumS<SEARCH_ALGORITHM>      SearchAlgorithmS;
    typedef EnumM<SEARCH_ALGORITHM>      SearchAlgorithmM;

    //--------------------------------------------------------------------------
    enum SEARCH_ERRORS
    {
      SEARCH_NO_ERRORS,         /* No errors.*/
      SEARCH_NO_EXEC,           /* This site was not executed.*/
      SEARCH_NO_FAIL,           /* No failing transition found.*/
      SEARCH_NO_PASS,           /* No passing transition found.*/
      SEARCH_MULTIPLE,          /* Multiple transitions found.*/
      SEARCH_BAD_INPUT,         /* Bad input parameters.*/
      SEARCH_BAD_AXIS,          /* Axis incomplete or undefined.*/
      SEARCH_BAD_MEASURE,       /* Bad measure callback.*/
      SEARCH_NO_HARDWARE        /* No affected hardware.*/
    };
    typedef EnumS<SEARCH_ERRORS>         SearchErrorsS;
    typedef EnumM<SEARCH_ERRORS>         SearchErrorsM;

    //--------------------------------------------------------------------------
    enum SEARCH_MODE
    {
      SEARCH_STANDARD,          /* Standard input / output search.*/
      SEARCH_OUTPUT             /* DUT output search.*/
    };
    typedef EnumS<SEARCH_MODE>           SearchModeS;
    typedef EnumM<SEARCH_MODE>           SearchModeM;

    // CLASS DECLARATION *******************************************************

    class Search : public Object
    {
        public:
            Search();
            Search( const Object & );
            Search( const Search & );
            explicit Search( const MagicVar & );
            Search( const StringS & );
            Search( const char * );
            ~Search();

            Search & operator= ( const Object & );
            Search & operator= ( const Search & );
            OA_INHERIT_ASSIGN(Object);


            Axis GetAxis() const;


            void SetAxis( const Axis& axis );


            void Restore( bool AxisOnly );


            StringS GetErrorString( const SearchErrorsS& Err ) const;


            int GetNumberOfDependants() const;


            int GetNumberOfSteps() const;


            SearchErrorsM Execute( const SearchAlgorithmS& Alg );


            SearchErrorsS ExecuteStep( int Step );
            SearchErrorsM ExecuteStep( const IntM &Step );


            int GetPresentStep( SITE Site ) const;

            IntM GetPresentStep() const;


            FloatM GetValue() const;


            FloatM GetLastPass() const;


            FloatM GetLastFail() const;


            IntM GetLastPassStep() const;


            IntM GetLastFailStep() const;


            static Search Find( const StringS & ); // finds an object by name
            static Search Find( const char * );    // finds an object by name

            static Search Create(); // create an anonymous object
            static Search Create( const StringS & ); // create a named object
            static Search Create( const char * );    // create a named object


        private:
    };

    // FUNCTION DECLARATION ****************************************************
    Search CreateSearch();
    Search CreateSearch( const StringS & );
    Search CreateSearch( const char* );

} // namespace UTL
//------------------------------------------------------------------------------

