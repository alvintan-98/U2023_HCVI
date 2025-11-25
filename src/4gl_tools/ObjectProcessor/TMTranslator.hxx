////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Julie Techasaratoole (juliet)
// Module:      TMTranslator.hxx
// Created:     Oct 01, 2008
//
// Description:
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2008/10/01       Initial implementation by juliet
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/4gl_tools/ObjectProcessor/TMTranslator.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(TMTRANSLATOR_HXX)
#define TMTRANSLATOR_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************
#include <string>
#include <vector>
#include <map>
#include <cstring>
// CLASS DECLARATION ***********************************************************
using namespace std;

struct TMParamList
{
   public:
      enum ENTRY_EXIT_TYPE
      {
         ENTRY_OBJECT,
         ENTRY_EXPRESSION,
         EXIT_EXPRESSION,
         EXIT_OBJECT
      };

      TMParamList();
      TMParamList( const char* to_name, const char* mid_name,
                   const char* cb_name, int cb_num, const char* prev_bname,
                   int indent = 0 );
      TMParamList( const TMParamList& the_other );
      TMParamList& operator=( const TMParamList& the_other );
      ~TMParamList();

      void PushCoBParam( string name, string value );
      void PushEntryExit( int index, string value, ENTRY_EXIT_TYPE type );
      void PushParam( string name, string value, int index = -1,
                      string tag = "" );

      string TestObjectName;
      string TestMethodName; // for the default translator to use

      string CoBName; // Column or Block name
      int    CoBNum;  // Column or Block number
      string PrevBlkName; // Previous Block name

      // Column or Block Parameter
      vector<string> CoBParamNames;  // Column or Block parameter name array
      vector<string> CoBParamValues; // value corresponding to the above array

      // can be empty string
      vector<string> EntryObjects;
      vector<string> EntryExpressions;
      vector<string> ExitExpressions;
      vector<string> ExitObjects;

      struct StrCmp
      {
            bool operator()(const char* s1, const char* s2) const
            {
               return( strcmp( s1, s2 ) < 0 );
            }
      };

      struct ArrayVPair
      {
            ArrayVPair()
               : Index( -1 ), Tag(), Value() {}
            ArrayVPair( int index, string tag, string value )
               : Index( index ), Tag( tag ), Value( value ) {}
            ArrayVPair( const ArrayVPair& other )
               : Index( other.Index ), Tag( other.Tag ), Value( other.Value ) {}
            ~ArrayVPair() {}
            ArrayVPair& operator=( const ArrayVPair& other )
            { Index = other.Index; Tag = other.Tag; Value = other.Value; return *this; }

            int    Index;
            string Tag;
            string Value;
      };

      // Test Method Parameter Name and Value pairs
      map<const char*, string, StrCmp> Params;
      int MaxArrayLength;
      multimap<const char*, ArrayVPair, StrCmp> ArrayParams;
      int Indentation; // Indentation for the ascii syntax.

   private:
      vector<char*> my_names; // created for map
};

struct UTestBlockSyntax
{
   public:
      UTestBlockSyntax();
      UTestBlockSyntax( string block, string at_end, string cpp, string pblock,
                        size_t beforetm );
      void Append( const UTestBlockSyntax& the_block );

      string Block;         // block ascii syntax
      string AtEnd;         // ascii syntax that should be appended at the end
                            // of the test
      string Cpp;           // c++ source to be added to the .cpp for the
                            // application library.
      string PrevBlock;     // ContinueOnFail to be put in the previous block
      size_t BeforeTM;      // index into this block before TestMethod line
      string Error;
      int    NumBlocks;     // number of block written in Block
      string LastBlockName; // name of last block of Block

   private:
      void InitKeywords();
};

// INLINE DEFINITIONS **********************************************************
inline UTestBlockSyntax::UTestBlockSyntax()
   : Block(),
     AtEnd(),
     Cpp(),
     PrevBlock(),
     BeforeTM( string::npos ),
     Error(),
     NumBlocks( 0 ),
     LastBlockName()
{ InitKeywords(); }

inline UTestBlockSyntax::UTestBlockSyntax( string block, string at_end,
                                           string cpp, string pblock,
                                           size_t btm )
   : Block( block ),
     AtEnd( at_end ),
     Cpp( cpp ),
     PrevBlock( pblock ),
     BeforeTM( btm ),
     Error(),
     NumBlocks ( 0 ),
     LastBlockName()
{ InitKeywords(); }

//------------------------------------------------------------------------------

#endif // TMTRANSLATOR_HXX







