/*
 *  Copyright © Northwoods Software Corporation, 1995-2002. All Rights
 *  Reserved.
 *
 *  Restricted Rights: Use, duplication, or disclosure by the U.S.
 *  Government is subject to restrictions as set forth in subparagraph
 *  (c) (1) (ii) of DFARS 252.227-7013, or in FAR 52.227-19, or in FAR
 *  52.227-14 Alt. III, as applicable.
 *
 *  This software is proprietary to and embodies the confidential
 *  technology of Northwoods Software Corporation. Possession, use, or
 *  copying of this software and media is authorized only pursuant to a
 *  valid written license from Northwoods or an authorized sublicensor.
 */

// goselect.h : interface of the CGoSelection class

//++
// FACILITY:    GO++
//
// MODULE:      GOSELECT
//
// DESCRIPTION:
//
//  This header declares the CGoSelection class.
//
// DESIGN ISSUES:
//
//  CGoSelection objects maintain pointers to CGoObjects in the Vp 
//  application.  It maintains both a list of the currently selected
//  objects and the previously selected objects, providing member functions
//  for undoing and redoing changes to the selection.
//
//  The consumers of this class must ensure that the previous
//  selections maintained by this class does not contain any pointers to
//  deleted objects.  This simply means that care must be taken that if a 
//  CGoObject or set of CGoObjects is deleted while selected (very likely,
//  since the end-user probably must set a selection for the delete operation)
//  that the caller not only ClearSelection but ClearPreviousSelection, as
//  well.  The caller must use a separate mechanism to support undoing the
//  deletion.
//
//--

#ifndef _GOSELECT_H_
#define _GOSELECT_H_

#include "godll.h"
#include "goobject.h"
#include "godoc.h"

class CGoView;  //forward declaration

//++
// CLASS:       CGoSelection
// BASE CLASS:  CObject
// PURPOSE:     Stores a set of selected CGoObjects and a set of previously
//              selected object and provides member functions for manipulating
//              these selections
//--

class CGoHandle;

//:list of selected objects in a view
//One CGoSelection object is created for each CGoView, and belongs to that View. 
//It is used as the mechanism for tracking which objects are selected in the View, 
//as well as maintaining the support for the Handles that are associated with selection.

class CLASS_DECL_GODLL CGoSelection : public CObject
{
public:

    CGoSelection();
    DECLARE_DYNCREATE(CGoSelection)
    //:Constructor
    virtual ~CGoSelection();
    //:Destructor

    /* Operations */
public:
    void SetView(CGoView* pView);
    //:Internal method - Sets the view
    //you should never call this method
    CGoView* GetView() {return m_pView;}
    //:returns the view associcated with this selection   

    int GetSelectedCount() const {return m_oblistSelectedObjects.GetCount();}
    //:returns the number of items selected in this view
    POSITION GetFirstSelectedPos();
    //:Allows iteration of selection
    CGoObject* GetNextSelected(POSITION& pos);
    //:Allows iteration of selection

    void ClearSelection(CGoObject* pObject = NULL); 
    //:unselect everything
    
    void ClearSelectionHandles(CGoObject* pObj = NULL);   
    //:Hide the handles (so screen can be updated)
    //!param:pObject - indicates object (default = NULL)
    void RestoreSelectionHandles(CGoObject* pObj = NULL); 
    //:Show the handles (screen has been updated)
    //!param:pObject - indicates object (default = NULL)
    
    void DeleteObjects();               
    //:Delete the selected objects
    
    CGoObject* SelectObject(CGoObject* pObject);
    //:Select the object indicated
    //!param:pObject - indicates object to select
    CGoObject* ExtendSelection(CGoObject* pObject);
    //:Add the object indicated to the existing selection
    //!param:pObject - indicates object to select
    void ToggleSelection(CGoObject* pObject);
    //:add or remove the object from the selection
    //!param:pObject - indicates object to toggle

    CGoObject* PrimarySelection() const;
    //:Returns the primary selection object

    BOOL IsDraggable();
    //:Can the selection be dragged?
    BOOL IsEmpty() {return m_oblistSelectedObjects.IsEmpty() ;}
    //:Is there a selection?
    BOOL IsInSelection (CGoObject* pObject);
    //:Is this object in the selection?
    //!param:pObject - object in question

    void CreateBoundingHandle (CGoObject* pObject);
    //:Create a non-resize handle
    //!param:pObject - indicates object to create handle for
    CGoHandle* CreateResizeHandle (CGoObject* pObject, int x, int y, int nHandleType, BOOL bFilled);
    //:Create a Resize handle
    //!param:pObject - indicates object to create handle for
    //!param:x - x position of the center of the handle
    //!param:y - y position of the center of the handle
    //!param:nHandleType - an index that affects resizing constraints
    //!param:bFilled - fill with selection color

    void DeleteHandles (CGoObject* pObject);
    //:Delete the handles for indicated object

    void DeactivateHandles (CGoObject* pObject); 
    //:tells the selection to hide the selection handles
    //!param:pObject - indicates object to hide handles for
    void ActivateHandles (CGoObject* pObject); 
    //:tells selection to show the selection handles
    //!param:pObject - indicates object to show handles for

private:
    POSITION GetFirstHandlePos();
    CGoHandle* GetNextHandle(POSITION& pos);

    void AddHandle (CGoHandle* pHandle);

    void HideHandles (CGoObject* pObject); 
    void ShowHandles (CGoObject* pObject); 
	int HandleSize() {return m_nHandleSize;}
    
private:
    CObList m_oblistSelectedObjects;
    CObList m_oblistHandleObjects;
    CGoView*    m_pView;
	int m_nHandleSize;
};

#endif // _GOSELECT_H_
