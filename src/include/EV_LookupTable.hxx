//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: EV_LookupTable.hxx
// Created: May 10, 1996
// Description:
//

#ifndef EV_LOOKUPTABLE_HXX
#define EV_LOOKUPTABLE_HXX

#include <stddef.h>
#include <EV_Trie.hxx>


// ========================================================================
//  EV_LookupTable - This is a virtual memory string lookup table. It uses
//                   the EV_Trie state dictionary to facilitate fast string
//                   lookups.
// ========================================================================
class EV_LookupTable: private EV_Trie {

  public:
    //--------------------------------------------------------------
    // constructor for the LookupTable. The num_of_indices parameter
    // specifies the 
    //--------------------------------------------------------------
    EV_LookupTable(int num_of_indices) : EV_Trie(num_of_indices) { };
    
    //--------------------------------------------------------------
    //--------------------------------------------------------------
    ~EV_LookupTable() {};
    
    //--------------------------------------------------------------
    //--------------------------------------------------------------
    bool AddWord( const char *word, int key)
      { return EV_Trie::AddWord( word, key ); }
    
    //--------------------------------------------------------------
    //--------------------------------------------------------------
    bool DelWord( const char *word)
      { return EV_Trie::DelWord( word ); }
    
    //--------------------------------------------------------------
    //--------------------------------------------------------------
    int  GetWordKey( const char *word)
      { return EV_Trie::GetWordKey( word ); }

   private:
};



// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
#endif

