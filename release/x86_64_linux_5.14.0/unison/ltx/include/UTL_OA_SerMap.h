////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  SerMap.h
// Created: Monday. June 07, 2010
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2010/06/07       Initial implementation
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include "BasicVars.h"
#include "ObjectBase.h"

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************
namespace UTL
{


    enum SERIALMAP_TYPE 
    {
        SER_MAP_UNDEFINED = -1,
        SER_MAP_SITES_ONLY = 0,     // only sites are enabled/disabled in iterated loop
        SER_MAP_PINS_AND_SITES,     // sites and pins are enabled/disabled in iterated loop
        SER_MAP_REFERENCE           // reference to a map via a PackageTool defined expression
    };

    typedef EnumS<SERIALMAP_TYPE>            SerMapTypeS;

    // STRUCT DECLARATIONS *******************************************************

    //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    class SerMap : public Object
    {
        public:

            SerMap();

            SerMap(const StringS & name);
            SerMap(const char * name);
            SerMap(const SerMap &);
            explicit SerMap(const MagicVar &);
            SerMap(const Object &);
            ~SerMap();

            SerMap &operator=(const Object &);
            SerMap &operator=(const SerMap &);

            SerMap &operator=(const char *);
            SerMap &operator=(const StringS &);
            OA_INHERIT_ASSIGN(Object);


            SerMapTypeS  GetType() const;
 

            SerMap GetReference() const;


            ArrayOfPinML GetPinGroups() const; // Get the pins or groups


            StringSL GetExpressionNames() const; // Get the expression Names


            static SerMap Find(const StringS &);  // finds an object by name
            static SerMap Find(const char *);     // finds an object by name
            friend class SerMapIter;
        private:
    };

    class SerMapIter 
    {
        public:

            SerMapIter(const char *mapName);         // default constructor
            SerMapIter(const SerMap &);              // create from the object
            ~SerMapIter();
                                                // Traversal operators

            SerMapIter &operator ++ ();
            SerMapIter &operator ++ (int);
            SerMapIter &operator -- ();
            SerMapIter &operator -- (int);

            int operator * () const;                // get current loop number

            // Traversal

            void Begin();                           // start at beginning
            void RBegin();                          // start at end

            bool End() const;                       // have we reached the end?


            FloatM GetExpressionFloatMValue (const char *exprName); // get expression
            UnsignedM GetExpressionUnsignedMValue (const char *exprName);
            IntM GetExpressionIntMValue (const char *exprName);

            void RestoreContext();

            friend class SerMap;
        private:
            hdr_handle HD;
            static bool iterStart;  // avoid looping iterator
            SerMapIter() : HD(UTL_HDVOID) {}
    };
};


//------------------------------------------------------------------------------

