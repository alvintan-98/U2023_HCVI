/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

        Module: expr_util.cxx -  utility routines used in expr processor.

        Created: RS  May 1, 1993
  
 ***************************************************************************/

#include <expr_util.hxx>
#include <ctype.h>
#include <UFMid_internal.hxx>
#include <UTL_BaseMid.h>

enum {ChunkSize = 4096,                       // Initial Size of one chunk of string storage
      MaxHeaps  = 32                          // Initial Maximum number of chunks
      };


struct HeapDsc {
char* begin;                                  // Current ptr to heap
char* end;                                    // end of heap

  HeapDsc() {begin = end = 0;}
 ~HeapDsc() {begin = end = 0;}
  };


class StringHeap {
unsigned int  chunkSize;                      // allocate chunk with this size
unsigned int  maxHeaps;                       // Current maximum number of chunks

int           curChunk;                       // index of current chunk from which to
                                              // allocate string space
int           noHeaps;                        // no of chunks actually allocated starting
                                              // at index of one in heap array.
char*         cur;                            // pointer in current chunk to next 
                                              // character that may be allocated
HeapDsc*      heap;                           // array of heap descriptors -- it may 
                                              // increase in size.
public:

  StringHeap() {
    curChunk = 0; noHeaps = 0; cur = 0; chunkSize = ChunkSize; maxHeaps = MaxHeaps; 
    
    heap = (HeapDsc*) malloc(maxHeaps * sizeof(HeapDsc));

    heap[0].begin= heap[0].end = 0;
    }

 ~StringHeap() {}

  const char* store(const char* stg, int lng);

  void        reset() {curChunk = 0; cur = heap[curChunk].begin;}

private:

  char* getStorage(int lng);
  void  fatalError(const char* prefix, const char* stg, int lng);

  friend void addPrefixToSymbol(token_type& tknType, const char* prefix);
  };


static int token_array_index;
static int maxNoTokens           = 0;
static token_type token_array[ MAX_NUMBER_OF_TOKENS ];
                                /* Memory used to allocate the parse blocks from. (Not used
                                        as an array but as a heap). Previous to this
                                        implmentation, the blocks were malloc()ed and free()ed
                                        as appropriate, but this caused a high run-time overhead. */

static StringHeap stgHeap;      // Used to store symbol in token_type

void *tr_this_ptr;              /* Although this compiles to C not C++, want to maintain the
                                        C++ this pointer. (This is required during symbol
                                        table lookup. */

int tr_parse_errors;            /* Number of errors - other then the syntax errors that yacc
                                        finds (e.g. type mismatch erros - etc.) */
int tr_empty_expression;

/* Flag, if TRUE, then suppress error messages. */

ExprParseModeType tr_report_errors;

int tr_undefined_symbol;        /* Flag to indicate that an undefined symbol (forward reference
                                        was encountered. Needed since, although this is not an
                                        error, the parsed expression is not usable (must be
                                        reparsed when the symbol is defined). */
int tr_ref_expr_any_real;        /* Flag indicates that a reference to another expression
                                                of type EXPR_ANY_REAL has been encountered. The
                                                EXPR_ANY_REAL probably won't have its units defined
                                                until run-time - so this expression should suppress
                                                many unit mis-match errors at load-time. */
int tr_undefined_function;      /* Flag to indicate that an undefined function is called. Similar to
                                        tr_undefined symbol. */
int tr_has_assign_to;           /* See HAS_ASSIGN_TO in expr.hxx */
const char *tr_input_string = NULL;    /* The string to be parsed is supplied here. */
int ev_jammed_value_with_any_real; /* See comments in token_type.h */

UTL_UserDefinedUnit *utlUserUnits; // to save the first user unit found in the token tree


/*-------------------------------------------
        ev_allocate_parse_block()
  -------------------------------------------*/
token_type *
ev_allocate_parse_block( const char* lexTkn, const char *str, int lng, int token, token_type *parent )
{
        token_type *ptr = NULL;

        /* Allocate memory for the token_type block. */
        tr_assert( token_array_index < MAX_NUMBER_OF_TOKENS );
        ptr = &token_array[ token_array_index++ ];

        ptr->token = token;
        ptr->lexTkn = lexTkn ? lexTkn : parent ? parent->lexTkn : 0;  // 06/15/04 Reverting Back 
        ptr->symbol = stgHeap.store(str, lng);

        ptr->lson = NULL;
        ptr->rson = NULL;
        ptr->brother = NULL;

        ptr->TypePtr = ExprType(EXPR_NONE);

        ptr->expr_ptr.SetNull(); /* This is C++, can't do this here in lex (cheat by doing the following). */ 
        ptr->strptr.SetNull(); /* This is C++, can't do this here in lex (cheat by doing the following). */

        return ptr;
}                               /* ev_allocate_parse_block() */


// Add Prefix string to symbol string in token.  Used for unary minus.

void addPrefixToSymbol(token_type& tknType, const char* prefix) {
const char* symbol  = tknType.symbol;
int 	    lng     = symbol ? strlen(symbol) : 0;
int         lngBoth = lng + (prefix ? strlen(prefix) : 0);
char*       p       = stgHeap.getStorage(lngBoth);


  if (!p) stgHeap.fatalError(prefix, symbol, lng);
  
  strcpy(p, prefix ? prefix : ""); if (symbol) strcat(p, symbol); tknType.symbol = p;
  }


// Store string in string heap

const char* StringHeap::store(const char* stg, int lng) {
char* p   = stgHeap.getStorage(lng);


  if (!p) fatalError("", stg, lng);
  strncpy(p, stg ? stg : "", lng);
  p[lng] = '\0';
  return p;
  }


// Display fatal error (i.e. program cannot continue as there is no more memory).
// stg - pointer to string that need not be terminated by a zero.
// lng - length of string to report.

void StringHeap::fatalError(const char* prefix, const char* stg, int lng) {
EV_String msg;
EV_String name;

  if (stg && lng > 0)
    name.copy(stg, lng);

  msg.sprintf("Fatal error when attempting to allocate storage for "
              "token_type symbol: '%s%s'.", prefix ? prefix : "", name.getString());

  tr_error_handler(ERR_FATAL, EV_OBJLOAD, TR, "ERROR_2_STR", 0, __FILE__, __LINE__, 
                   msg.getString(), "Submit SPR with example program.");
  exit(1);
  }


// Returns enough storage to store string AND trailing zero where lng is length of string
// needing storage.  Will only quit if there is no more storage of the requested size in
// memory.  It will adjust the heap array as needed to continue.  It will adjust the size
// of the chunk of memory that it allocates to the heap so that the string will fit in a 
// chunk.  It will allocate memory only once and from that point the memory will be reused
// as each expression is processed.  The only free is when the array of heaps needs to be 
// expanded (the old array is copied and then released back into the malloc/free heap).

char* StringHeap::getStorage(int lng) {
HeapDsc* p;
char*    q;
int      i;
int      n;
HeapDsc* t;

  p = &heap[curChunk];

  while (lng + 1 > p->end - cur) {

    curChunk++; p = &heap[curChunk];

    if (curChunk > noHeaps) {

      if (noHeaps >= maxHeaps - 1) {

        n = maxHeaps * 2;  
        
        t = (HeapDsc*) malloc(n * sizeof(HeapDsc));  if (!t) {curChunk--; return 0;}

        memcpy(reinterpret_cast<void*>(t), heap, maxHeaps * sizeof(HeapDsc)); 
        
        free(heap); heap = t; maxHeaps = n; p = &heap[curChunk];
        }

      if (lng >= chunkSize) {

        for (i = 0; lng >= chunkSize && i < 31; i++) chunkSize *= 2;

        if (lng >= chunkSize) return 0;
        }

      p->begin = (char*) malloc(chunkSize);       if (!p->begin) {curChunk--; return 0;}
      
      p->end = p->begin + chunkSize; noHeaps++;
      }

    cur = p->begin;
    }

  q = cur; cur += lng + 1; return q;
  }


/*-------------------------------------------
        ev_deallocate_parse_blocks()
  -------------------------------------------*/

void ev_deallocate_parse_blocks(Expr *expr, bool successfulParse)
{
    // D. Snitily, 8/98, fix for LTXsj22819:
    // We don't actually deallocate anything here. We just need to reassign 
    // the ExprType in all the token_array elements so that ExprType will clean up
    // any shared memory it was using. We encountered a problem where
    // both the ObjectProcessor and one of its forked processes was calling
    // the destructor for the token_array. Some inconsistencies with the
    // parent/child process enviroment sharing was resulting in the ExprType's
    // array_type pointers being deleted twice. We avoid that problem by having
    // Parse call this function when it is done with its parse tree. The destructor
    // will still get called in both the ObjectProcessor and its child, but
    // there will be no array_type pointers in any of the ExprTypes at that point.
    //

    for (int i = 0; i < token_array_index; i++) {
      token_array[i].TypePtr = ExprType(EXPR_NONE);

      // diana, 8/2007
      // if the parse was not successful, then we need to free the string literals
      // and we need to remove ourself from the UserFunction ClientExpr list
      if (!successfulParse) {
        if (!token_array[i].strptr.IsNull())
          token_array[i].strptr.free();
        if (token_array[i].ufmid_ptr != NULL) {
          if (token_array[i].ufmid_ptr->GetType() == EV_MID_USER_FUNC)
            // legacy user function
            ((EVO_UFMid*)(token_array[i].ufmid_ptr))->RemoveClientExpression(expr);
          else if (token_array[i].ufmid_ptr->GetType() == EV_MID_FUNC_DESCRIPTOR)
            // unison user function
            ((UTL_FuncDescriptor*)(token_array[i].ufmid_ptr))->RemoveClientExpression(expr);
        }
      }
    }
}


/*-------------------------------------------
        lex_init()
  -------------------------------------------*/

const char *TR_NULL_INPUT = "";

void
tr_lex_init( Expr *this_ptr, const char *str)
{
    extern int tr_func_stack_index;

    if ( str == NULL )
                tr_input_string = TR_NULL_INPUT;
    else
                tr_input_string = str;

    tr_func_stack_index = -1;
    token_array_index = 0;       stgHeap.reset();
    tr_parse_errors = 0;
    tr_empty_expression = 0;

    tr_this_ptr = this_ptr;     /* The C++ this pointer. */
    tr_undefined_symbol = 0;
    tr_ref_expr_any_real = 0;
    tr_has_assign_to = 0;
    ev_jammed_value_with_any_real = 0;

    utlUserUnits = 0;

    stgHeap.reset();
    
} /* tr_lex_init() */



