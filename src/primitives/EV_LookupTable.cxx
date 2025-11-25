//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: EV_LookupTable.cxx
// Created: May 11, 1996
// Description:
//

#include <EV_LookupTable.hxx>

/*
 * add a character string into the dictionary with the given key
 */
void EV_LookupTable::AddWord(char *word, int key)
{
    if (word != NULL) {
        EV_TrieBlock *tmp = &TrieHead;
        while (*word)
            tmp = tmp->AllocNextBlock(int(*word++));
        if (tmp->GetKey() == INT_MIN)
            tmp->SetKey(key);
    }
}


/*
 * delete a character string from the dictionary
 */
void 
EV_LookupTable::DelWord(char *word)
{
    if (word != NULL) {
        EV_TrieBlock 			*tmp = &TrieHead;
        EV_Trie::EV_TrieBlockStack	 stack;
        
        stack.Push(tmp, int(*word));
        while (*word) {
            tmp = tmp->GetNextBlock(int(*word));
            if (tmp == NULL)
                return;
            stack.Push(tmp,int(*word));
            word++;
        }
        tmp->SetKey(INT_MIN);
        
        int empty_block_found = 0;
        int     position = INT_MIN;
        
        while (!stack.Empty()) {
            tmp = stack.TopBlock();
            if (empty_block_found)
                tmp->DelBlock(position);
            position = stack.TopPosition();
            empty_block_found = tmp->Empty();
            stack.Pop();
        }
        if (empty_block_found)
            TrieHead.DelBlock(position);
    }
}


/*
 * return the key (specified in a previous AddWord) associated with the given character string
 */
int 
EV_LookupTable::GetWordKey(char *word)
{
    if (word != NULL) {
        EV_TrieBlock *tmp = &TrieHead;
        while (*word) {
            tmp = tmp->GetNextBlock(*word++);
            if (tmp == NULL)
                return INT_MIN;
        }
        return tmp->GetKey();
    }
    return INT_MIN;
}



// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
