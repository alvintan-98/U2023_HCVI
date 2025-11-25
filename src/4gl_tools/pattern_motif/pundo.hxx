////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1999 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Pattern Tool Undo and Redo Commands
//

#pragma once

#include "patData.hxx"

/** A Note from Mark Edel ...
  The accumulated list of undo operations can potentially consume huge
  amounts of memory.  These tuning parameters determine how much undo 
  information is retained.  Normally, the list is kept between UNDO_OP_LIMIT and
  UNDO_OP_TRIMTO in length (when the list reaches UNDO_OP_LIMIT, it is
  trimmed to UNDO_OP_TRIMTO then allowed to grow back to UNDO_OP_LIMIT).
  When there are very large amounts of saved text held in the list,
  UNDO_WORRY_LIMIT and UNDO_PURGE_LIMIT take over and cause the list to
  be trimmed back further to keep its size down. */

#define PUNDO_PURGE_LIMIT 25000000 ///< If undo list gets this large (in bytes), trim it to length of UNDO_PURGE_TRIMTO
#define PUNDO_PURGE_TRIMTO 1	  ///< Amount to trim the undo list in a purge
#define PUNDO_WORRY_LIMIT 5000000  ///< If undo list gets this large (in bytes), trim it to length of UNDO_WORRY_TRIMTO
#define PUNDO_WORRY_TRIMTO 5	  ///< Amount to trim the undo list when memory use begins to get serious
#define PUNDO_OP_LIMIT 400	  ///< normal limit for length of undo list
#define PUNDO_OP_TRIMTO 200	  ///< size undo list is normally trimmed to when it exceeds UNDO_OP_TRIMTO in length

enum pundoTypes {    /// types of undo
  UNDO_NOOP,        ///< nop type
  ONE_CHAR_INSERT,  ///< char insert undo type
  ONE_CHAR_REPLACE, ///< char replace undo type
  ONE_CHAR_DELETE,  ///< char delete undo type
  BLOCK_CHAR_OP,    ///< block of chars undo type
  VECTOR_OP         ///< vector undo type
};

/// Record on undo list
typedef struct _pUndoInfo {
  struct _pUndoInfo *next; ///< pointer to the next undo record
  int type;   
  int startVector;    ///< starting vector number 
  int endVector;      ///< ending vector number 
  int field;
  int startPos;
  int endPos;
  int memUsed;    	    ///< Length of data in stored in oldText
  int nVectors;   	    ///< Number of vectors in oldText
  char *oldText;            ///< text that is being changed
  char inUndo;	    /** Flag to indicate undo command on this record
 			        in progress.  Redirects SaveUndoInfo to save
 			        the next mod- ifications on the redo list
 			        instead of the undo list. */
 
  char restoresToSaved;   /// Flag to indicate undoing this operation will  restore file to last saved (unmodified) state
  PatternData *instigator;  // this is the editor the request came from. 152653 undo list services multiple editors
} pUndoInfo;


/// central class for undo in the patternTool
class pUndoData {
  pUndoInfo *m_undo;	    ///< The undo record list
  pUndoInfo *m_redo;	    ///< The redo record list
  int m_undoOpCount;	    ///< Count of stored undo operations
  int m_undoMemUsed;	    ///< Memory (in bytes) dedicated to the undo list
    
    void addUndoItem(pUndoInfo *undo);
    void addRedoItem(pUndoInfo *redo);
    void removeUndoItem();
    void removeRedoItem();
    void appendDeletedText(const char *deletedText, int deletedLen,
	    int direction);
    void trimUndoList(int maxLength);
public:
    pUndoData();
    ~pUndoData();
    void Undo(PatternData *patData, Widget focusWidget, int *restoresToSaved);
    void Redo(PatternData *patData, Widget focusWidget);
    void SaveUndoInformation(PatternData *patData, int vector, int field,
	    int pos, int vectorsInserted, int vectorsDeleted, int charsInserted,
	    int charsDeleted, const char *deletedText, int restoresToSaved);
    void ClearUndoList();
    void ClearRedoList();
  int UndoDataAvailable(PatternData *patData = NULL );  // 152653 add qualifier 
    int RedoDataAvailable(PatternData *patData = NULL );

    PatternData *GetUndoEditor() const;  // return the instigator editor for the undo event 152653
    PatternData *GetRedoEditor() const;  // return the instigator editor for the redo event 152653
};
 
