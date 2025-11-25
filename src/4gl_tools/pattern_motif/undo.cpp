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
// Written by Mark Edel
//
//    This module follows programming conventions which I would prefer were
//    kept intact (at least as long as I am maintaining it).  Please see
//    main.c for the details.  -- Mark
//
// This file contains code for handling storage and processing for the
// Undo and Redo commands
#include "pt.hxx"
#include "util.hxx"
#include "patDisp.hxx"
#include "pundo.hxx"

#define FORWARD 1
#define REVERSE 2

static int determineUndoType(int nVectorsInserted, int nVectorsDeleted,
	int nCharsInserted, int nCharsDeleted);
static void freeUndoRecord(pUndoInfo *undo);

pUndoData::pUndoData()
{
    m_undo = NULL;
    m_redo = NULL;
    m_undoOpCount = 0;
    m_undoMemUsed = 0;
}

pUndoData::~pUndoData()
{
    ClearUndoList();
    ClearRedoList();
}


PatternData *pUndoData::GetUndoEditor() const  // return the instigator editor for the undo event 152653
{
  // return if nothing to undo
  if (m_undo == NULL)
    return NULL;
  else 
    return m_undo->instigator;  // this is the editor the request came from.
}

PatternData *pUndoData::GetRedoEditor() const  // return the instigator editor for the redo event 152653
{
  // return if nothing to redo
  if (m_redo == NULL)
    return NULL;
  else 
    return m_redo->instigator;  // this is the editor the request came from.
}

//
// Undo the last operation, setting the cursor position in focusWidget
//
void pUndoData::Undo(PatternData *patData, Widget focusWidget,
	int *restoresToSaved)
{
  // return if nothing to undo
    if (m_undo == NULL)
    	return;
    
    // The pattern changes below will eventually call SavepUndoInformation.
    // This is mostly good because it makes accumulating redo operations
    // easier, however SavepUndoInformation needs to know that it is being
    // called in the context of an undo.  The inUndo field in the undo record
    // indicates that this record is in the process of being undone.
    m_undo->inUndo = True;
  
    // Use the saved undo information to reverse changes, and position the
    // cursor in the focus pane after the changed text to show the user where
    // the undo was done.
    const char *oldText = (m_undo->oldText != NULL ? m_undo->oldText : "");
    TR_DEBUG3(PATTERN_TOOL, BIT_22, 0, 
	      " pUndoData::Undo() %X `%s` %s",
	      this, oldText?oldText:"NULL", m_undo->type?"VECTOR":"FIELD" );

    if ( m_undo->type == VECTOR_OP)
      {
    	patData->ReplaceVectors(m_undo->startVector, m_undo->endVector,
				oldText, m_undo->nVectors);
	if(XtClass(focusWidget) == patDispWidgetClass)
	  {
            PatDispSetCursorPos(focusWidget, Min(patData->NVectors()-1,
	          m_undo->startVector + m_undo->nVectors), patData->GetVectorField(), 0, TRUE);
	  }
      } 
    else
      {
 	patData->ReplaceInField(m_undo->startVector, m_undo->field,
				m_undo->startPos, m_undo->endPos, oldText);
	if(XtClass(focusWidget) == patDispWidgetClass)
	  {
	    PatDispSetCursorPos(focusWidget, m_undo->startVector, m_undo->field,
				  m_undo->startPos + strlen(EV_NS(oldText)), TRUE);// 81770 01-20-2004 MEM
	  }
      }
    
    // Tell the caller that the undo command has restored the pattern to
    // its unmodified state.
    *restoresToSaved = m_undo->restoresToSaved;
    
    // free the undo record and remove it from the chain
    removeUndoItem();
}

void pUndoData::Redo(PatternData *patData, Widget focusWidget)
{
    // return if nothing to redo
    if (m_redo == NULL)
    	return;
    
    // The pattern changes below will eventually call SavepUndoInformation.
    // The inUndo field in the redo record indicates that this record is
    // in the process of being undone.
    m_redo->inUndo = True;

    // Use the saved redo information to reverse changes, and position the
    // cursor in the focus pane after the changed text to show the user where
    // the redo was done.
    const char *oldText = (m_redo->oldText != NULL ? m_redo->oldText : "");
    if (m_redo->type == VECTOR_OP) {
	patData->ReplaceVectors(m_redo->startVector, m_redo->endVector,
		oldText, m_redo->nVectors);
	if(XtClass(focusWidget) == patDispWidgetClass)
        {
            PatDispSetCursorPos(focusWidget, Min(patData->NVectors()-1,
                m_redo->startVector + m_redo->nVectors), patData->GetVectorField(), 0, TRUE);
        }
 
    } else {
	patData->ReplaceInField(m_redo->startVector, m_redo->field,
		m_redo->startPos, m_redo->endPos, oldText);
	if(XtClass(focusWidget) == patDispWidgetClass)
	  {
            PatDispSetCursorPos(focusWidget, m_redo->startVector, m_redo->field,
				m_redo->startPos + strlen(EV_NS(oldText)), TRUE);// 81770 01-20-2004 MEM
	  }
    }
    
    // free the redo record and remove it from the chain
    removeRedoItem();
}

//
// SavepUndoInformation stores away changes made to the pattern for later undo.
// Pass restoresToSaved as true if undoing this operation will restore the
// pattern to it's unmodified state.
//
void pUndoData::SaveUndoInformation(PatternData *srced, int vector, int field,
	int pos, int vectorsInserted, int vectorsDeleted, int charsInserted,
	int charsDeleted, const char *deletedText, int restoresToSaved)
{
    int isUndo = (m_undo != NULL && m_undo->inUndo);
    int isRedo = (m_redo != NULL && m_redo->inUndo);
    
    // redo operations become invalid once the user begins typing or does
    // other editing.  If this is not a redo or undo operation and a redo
    // list still exists, clear it.
    if (!(isUndo || isRedo) && m_redo != NULL)
    	ClearRedoList();

    // figure out what kind of editing operation this is, and recall
    // what the last one was
    int newType = determineUndoType(vectorsInserted, vectorsDeleted,
	    charsInserted, charsDeleted);
    if (newType == UNDO_NOOP)
    	return;
    int oldType = (m_undo == NULL || isUndo) ? UNDO_NOOP : m_undo->type;
        
    //
    // Check for continuations of single character operations.  These are
    // accumulated so a whole insertion or deletion can be undone, rather
    // than just the last character that the user typed.
    //

    // normal sequential character insertion
    if (((oldType == ONE_CHAR_INSERT || oldType == ONE_CHAR_REPLACE)
         && newType == ONE_CHAR_INSERT)
        && (pos == m_undo->endPos)
        && (vector == m_undo->endVector)) // 121348 08-27-2008 AE 
    {
	m_undo->endPos++;
	return;
    }

    // overstrike mode replacement
    if ((oldType == ONE_CHAR_REPLACE && newType == ONE_CHAR_REPLACE)
        && (pos == m_undo->endPos)
        && (vector == m_undo->endVector)) // 121348 08-27-2008 AE 
    {
    	appendDeletedText(deletedText, charsDeleted, FORWARD);
	m_undo->endPos++;
	return;
    }

    // forward delete
    if ((oldType==ONE_CHAR_DELETE && newType==ONE_CHAR_DELETE)
        && (pos==m_undo->startPos)
        && (vector == m_undo->endVector)) // 121348 08-27-2008 AE
    {
    	appendDeletedText(deletedText, charsDeleted, FORWARD);
    	return;
    }

    // reverse delete
    if ((oldType==ONE_CHAR_DELETE && newType==ONE_CHAR_DELETE)
        && (pos == m_undo->startPos-1)
        && (vector == m_undo->endVector)) // 121348 08-27-2008 AE
    {
    	appendDeletedText(deletedText, charsDeleted, REVERSE);
	m_undo->startPos--;
	m_undo->endPos--;
	return;
    }
    
    //
    // The user has started a new operation, create a new undo record
    // and save the new undo data.
    //
    pUndoInfo *undo = new pUndoInfo;
    undo->type = newType;
    undo->startVector = vector;
    undo->endVector = vector + vectorsInserted;
    undo->field = field;
    undo->startPos = pos;
    undo->endPos = pos + charsInserted;
    undo->nVectors = vectorsDeleted;
    undo->inUndo = False;
    undo->restoresToSaved = restoresToSaved;
    undo->instigator = srced; // encode the instigator editor 152653

    // Save deleted data (note that here is the performance penalty for undo)
    if (charsDeleted > 0 || vectorsDeleted > 0) {
	undo->memUsed = strlen(EV_NS(deletedText)) + 1;    // +1 is for null terminator// 81770 01-20-2004 MEM
	undo->oldText = new char[undo->memUsed];
	strcpy(undo->oldText, deletedText);
    } else {
	undo->memUsed = 0;
	undo->oldText = NULL;
    }
    	
    // Add the new record to the undo list, unless SavepUndoInfo is
    // saving information generated by an Undo operation itself, in
    // which case, add the new record to the redo list.
    if (isUndo)
	addRedoItem(undo);
    else
	addUndoItem(undo);
}

//
// Returns true if the current operation can be undone
//
int pUndoData::UndoDataAvailable(PatternData *patData)
{
  if (patData == NULL) // dont care about editors 
    return m_undo != NULL;
  else // 152653 check the list to see if a specific editor has at least an undo record in the list
    {
      pUndoInfo *xrec = m_undo;
      while (xrec )
	{
	  if ( xrec->instigator == patData ) return True;
	  xrec = xrec->next;
	}
    }
  return False;
}

//
// Returns true if the last un-done operation can be re-done
//
int pUndoData::RedoDataAvailable(PatternData *patData)
{
  if (patData == NULL) // dont care about editors 
    return m_redo != NULL;
  else // 152653 check the list to see if a specific editor has at least an undo record in the list
    {
      pUndoInfo *xrec = m_redo;
      while ( xrec )
	{
	  if ( xrec->instigator == patData ) return True;
	  xrec = xrec->next;
	}
    }
  return False;
}

//
// Functions for clearing all of the information off of the undo or redo lists
//
void pUndoData::ClearUndoList()
{
    while (m_undo != NULL)
    	removeUndoItem();
}
void pUndoData::ClearRedoList()
{
    while (m_redo != NULL)
    	removeRedoItem();
}

//
// Add an undo record (already allocated by the caller) to the window's undo
// list if the item pushes the undo operation or character counts past the
// limits, trim the undo list to an acceptable length.
//
void pUndoData::addUndoItem(pUndoInfo *undo)
{
    /* Add the item to the beginning of the list */
    undo->next = m_undo;
    m_undo = undo;
    
    /* Increment the operation and memory counts */
    m_undoOpCount++;
    m_undoMemUsed += undo->memUsed;
    
    /* Trim the list if it exceeds any of the limits */
    if (m_undoOpCount > PUNDO_OP_LIMIT)
    	trimUndoList(PUNDO_OP_TRIMTO);
    if (m_undoMemUsed > PUNDO_WORRY_LIMIT)
    	trimUndoList(PUNDO_WORRY_TRIMTO);
    if (m_undoMemUsed > PUNDO_PURGE_LIMIT)
    	trimUndoList(PUNDO_PURGE_TRIMTO);
}

//
// Add an item (already allocated by the caller) to the window's redo list.
//
void pUndoData::addRedoItem(pUndoInfo *redo)
{
    redo->next = m_redo;
    m_redo = redo;
}

//
// Pop (remove and free) the current (front) undo record from the undo list
//
void pUndoData::removeUndoItem()
{
    if (m_undo == NULL)
    	return;
    
    // Decrement the operation and memory counts
    m_undoOpCount--;
    m_undoMemUsed -= m_undo->memUsed;
    
    // Remove and free the item
    pUndoInfo *toDelete = m_undo;
    m_undo = m_undo->next;
    freeUndoRecord(toDelete);
}

//
// Pop (remove and free) the current (front) redo record from the redo list
//
void pUndoData::removeRedoItem()
{
    // 121348 08-26-2008 AE 
    if (m_redo == NULL) {
    	return;
    }
    // Remove and free the item
    pUndoInfo *toDelete = m_redo;
    m_redo = m_redo->next;
    freeUndoRecord(toDelete);
}

//
// Add deleted text to the beginning or end of the text saved for undoing
// the last operation.
//
void pUndoData::appendDeletedText(const char *deletedText, int deletedLen,
	int direction)
{
    // re-allocate, adding space for the new character(s)
    char *comboText = new char[m_undo->memUsed + deletedLen];

    // copy the new character and the already deleted text to the new memory
    if (direction == FORWARD) {
    	strcpy(comboText, m_undo->oldText);
    	strcat(comboText, deletedText);
    } else {
	strcpy(comboText, deletedText);
	strcat(comboText, m_undo->oldText);
    }

    // keep track of the additional memory now used by the undo list
    m_undoMemUsed++;

    // free the old saved text and attach the new
    delete [] m_undo->oldText;
    m_undo->oldText = comboText;
    m_undo->memUsed += deletedLen;
}

//
// Trim records off of the END of the undo list to reduce it to length
// maxLength
//
void pUndoData::trimUndoList(int maxLength)
{
    if (m_undo == NULL)
    	return;

    // Find last item on the list to leave intact
    pUndoInfo *u = NULL;
    int i = 0;
    for (i=1, u=m_undo; i<maxLength && u!=NULL; i++, u=u->next);
    if (u == NULL)
    	return;
    
    // Trim off all subsequent entries
    pUndoInfo *lastRec = u;
    while (lastRec->next != NULL) {
	u = lastRec->next;
	lastRec->next = u->next;
    	m_undoOpCount--;
    	m_undoMemUsed -= u->memUsed;
    	freeUndoRecord(u);
    }
}
  
static int determineUndoType(int nVectorsInserted, int nVectorsDeleted,
	int nCharsInserted, int nCharsDeleted)
{
    if (nVectorsInserted != 0 || nVectorsDeleted != 0)
	return VECTOR_OP;
    
    int textDeleted = (nCharsDeleted > 0);
    int textInserted = (nCharsInserted > 0);
    
    if (textInserted && !textDeleted) {
    	// Insert
	if (nCharsInserted == 1)
	    return ONE_CHAR_INSERT;
	else
	    return BLOCK_CHAR_OP;
    } else if (textInserted && textDeleted) {
    	// Replace
	if (nCharsInserted == 1)
	    return ONE_CHAR_REPLACE;
	else
	    return BLOCK_CHAR_OP;
    } else if (!textInserted && textDeleted) {
    	// Delete
	if (nCharsDeleted == 1)
	    return ONE_CHAR_DELETE;
	else
	    return BLOCK_CHAR_OP;
    } else {
    	// Nothing deleted or inserted
	return UNDO_NOOP;
    }
}

static void freeUndoRecord(pUndoInfo *undo)
{
    if (undo == NULL)
    	return;
    	
    delete [] undo->oldText;
    delete undo;
}
