#ifndef EV_TRIE_HXX
#define EV_TRIE_HXX

#include <stddef.h>
#include <limits.h>
#include <cstdint>

// This is an array trie implementation of a dictionary. It tends to be a memory
// hog, but when access time is at a premium, this can't really be beat. The
// access time for any word in the dictionary is roughly the same as ONE string
// compare (not one for each word in the dictionary, but only one), no matter
// how many words are in the dictionary. 

class EV_Trie
{
  public:
    EV_Trie(int NumOfIndices);
    virtual ~EV_Trie() {}


    // return true if successful
    bool AddWord( const char* the_word, std::intptr_t the_key );
    bool DelWord( const char* the_word );

    std::intptr_t GetWordKey( const char* the_word );

    int Empty() { return TrieHead.Empty(); }
    void Reset();	// Frees up all the memory used in the Trie

    class EV_TrieBlock {
      private:
        std::intptr_t Key;
        int NumOfIndices;
        EV_TrieBlock **Next;	// set of printable characters

      public:
        EV_TrieBlock(int num_of_indices);
        ~EV_TrieBlock();

        EV_TrieBlock *GetNextBlock(int which) 
            {
                return( (( 0 <= which ) && ( which < NumOfIndices ))
                        ? Next[which]
                        : NULL );
            }
        EV_TrieBlock *AllocNextBlock(int which)
            {
                int within = (( 0 <= which ) && ( which < NumOfIndices ));
                if( within && ( Next[which] == NULL ))
                    Next[which] = new EV_TrieBlock(NumOfIndices);
                return( within ? Next[which] : NULL );
            }
        void DelBlock(int which)
            {
                if(( 0 <= which ) && ( which < NumOfIndices ))
                {
                    delete Next[which];
                    Next[which] = NULL;
                }
            }

        void SetKey(std::intptr_t key) { Key = key; }
        std::intptr_t GetKey() { return Key; }
        int Empty();		// return if all of the indices are NULL
    };

  protected:
    class EV_TrieBlockStack {	// used during delete operations
      private:
        struct EV_TrieStack
        {
          public:
            EV_TrieStack( void ) 
              : Block( NULL ),
                Position( INT_MAX )
                {}

            EV_TrieBlock* Block;
            int Position;
        };

        int Top;
        int my_max;
        EV_TrieStack* Stack;

      public:
        EV_TrieBlockStack( int the_max = 0 )
          : Top( -1 ),
            my_max( the_max ),
            Stack( the_max > 0 ? new EV_TrieStack[the_max] : NULL )
            {}
        
        ~EV_TrieBlockStack()
            { if( Stack ) delete[] Stack; Stack = NULL; }

        void Push(EV_Trie::EV_TrieBlock *block, int position);
        void Pop()
            {
                if (Top >= 0) Top--;
            }
        EV_Trie::EV_TrieBlock *TopBlock()
            {
                return ((( 0 <= Top ) && ( Top < my_max )) ? Stack[Top].Block : NULL);
            }
        int TopPosition()
            {
                return ((( 0 <= Top ) && ( Top < my_max )) ? Stack[Top].Position : INT_MIN);
            }
        int Empty()
            {
                return int(Top == -1);
            }
    };

    int NumOfIndices;
    EV_TrieBlock TrieHead;
};
#endif

//
// Local Variables:
// c-file-style: "envision"
// End:
//
