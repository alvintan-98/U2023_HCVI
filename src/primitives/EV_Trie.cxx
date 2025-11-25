
#include <string.h>
#include <EV_Trie.hxx>

EV_Trie::EV_Trie( int num_of_indices )
   : NumOfIndices( num_of_indices ),
     TrieHead( num_of_indices )
{}

//------------------------------------------------------------------------------
bool EV_Trie::AddWord( const char* the_word, std::intptr_t the_key )
{
   if( the_word )
   {
      EV_TrieBlock* tmp = &TrieHead;
      const char* word = the_word;
      while( *word && tmp )
         tmp = tmp->AllocNextBlock( int( *word++ ));

      if( tmp && ( tmp->GetKey() == INT_MIN ))
      {
         tmp->SetKey( the_key );
         return true;
      }
   }

   return false;
}

//------------------------------------------------------------------------------
bool EV_Trie::DelWord( const char* the_word )
{
   if( the_word == NULL ) return false;

   EV_TrieBlock* tmp = &TrieHead;
   EV_TrieBlockStack stack( strlen( the_word ) + 1);

   stack.Push( tmp, INT_MIN );
   const char* word = the_word;
   while( *word )
   {
      tmp = tmp->GetNextBlock( *word );
      if( tmp == NULL ) return false; // So not found
      stack.Push( tmp, *word );
      word++;
   }

   tmp->SetKey( INT_MIN );

   int empty_block_found = 0;
   int position = INT_MIN;

   while( !stack.Empty() )
   {
      tmp = stack.TopBlock();
      if( empty_block_found )
         tmp->DelBlock( position );
      position = stack.TopPosition();
      empty_block_found = tmp->Empty();
      stack.Pop();
   }

   if( empty_block_found && ( position != INT_MIN ))
      TrieHead.DelBlock( position );
   return true;
}

//------------------------------------------------------------------------------
std::intptr_t EV_Trie::GetWordKey( const char* the_word )
{
   EV_TrieBlock* tmp = NULL;
   if( the_word )
   {
      tmp = &TrieHead;
      const char* word = the_word;
      while( *word && tmp )
         tmp = tmp->GetNextBlock( int( *word++ ));
   }
   
   return( tmp ? tmp->GetKey() : INT_MIN );
}

//------------------------------------------------------------------------------
void EV_Trie::Reset()
{
   for( int ii = 0; ii < NumOfIndices; ii++ )
      TrieHead.DelBlock( ii );
   TrieHead.SetKey( INT_MIN );
}

//------------------------------------------------------------------------------
EV_Trie::EV_TrieBlock::EV_TrieBlock( int num_of_indices )
   : Key( INT_MIN ),
     NumOfIndices( num_of_indices ),
     Next( new EV_TrieBlock*[ num_of_indices ] )
{
   memset( Next, 0, sizeof( EV_TrieBlock* ) * num_of_indices );
}

//------------------------------------------------------------------------------
EV_Trie::EV_TrieBlock::~EV_TrieBlock()
{
   if( Next )
   {
      for( int ii = 0; ii < NumOfIndices; ii++ )
         if( Next[ii] ) delete Next[ii];
      delete[] Next;
   }
   Next = NULL;
   Key = INT_MIN;
}

//------------------------------------------------------------------------------
int EV_Trie::EV_TrieBlock::Empty()
{
   if( Key != INT_MIN ) return 0;

   for( int ii = 0; ii < NumOfIndices; ii++ )
      if( Next[ii] ) return 0;

   return 1;
}

//------------------------------------------------------------------------------
void EV_Trie::EV_TrieBlockStack::Push( EV_Trie::EV_TrieBlock* the_block,
                                       int                    the_position )
{
   if( my_max <= 0 ) return;

   if( the_block )
   {
      Top++;
      if( Top >= my_max )
      {
         EV_TrieStack* stk = new EV_TrieStack[ my_max * 2 ];
         memcpy( stk, Stack, sizeof( EV_TrieStack ) * my_max );
         my_max *= 2;
         delete[] Stack;
         Stack = stk;
      }

      Stack[Top].Block    = the_block;
      Stack[Top].Position = the_position;
   }
}

//==============================================================================
