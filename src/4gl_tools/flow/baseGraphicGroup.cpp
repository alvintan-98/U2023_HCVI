/*
-----------------------------------------------------------------------------

FILE
        baseGraphicGroup.cxx

DESCRIPTION






UPDATES

-----------------------------------------------------------------------------
*/

#include "stdio.h"
#include "tool_frames.hxx"
//SPR150513 Lidia 20.01.2014
#include "bfWindow.hxx"
EVO_SubFlow *get_selected_subflow(); // 145836 MEM  because baseGraphicGroup will  be dealing with bfNodes directly
extern int text_toggles[ITXT_LAST];  // 145836 MEM  because baseGraphicGroup will  be dealing with bfNodes directly
extern bfNode *unpackFlowNode ( EVO_FlowNode *flownode ); // 145836 MEM  because baseGraphicGroup will
                                                          // be dealing with bfNodes directly

void reset_known_flownode (); // caching mechanism 6-9-95 VG
extern CalObjectDlog *calSelectionDialog;
extern MajorIdDlog * majorIdDlog;
//SPR150513 Lidia 20.01.2014
void manage_calibrationDialog();

UTL_MomentoGroup * m_momentoGroupStore = NULL; // 145836 new class to handle the cut/copy/paste

void ClearMomentos(); // clear the momneto cache

//SPR150513 Lidia 20.01.2014
extern void reset_tool_cursor ();

// SPR152146, tasatrya, 2/27/2014
std::vector<EVO_FlowNode*> copiedFlowNodesVector;
std::vector<bfLabel*> copiedLabels;
std::vector<int> Array_sm_key;

//141922 do general post select actions
void post_select_actions()
{
  if (calSelectionDialog) calSelectionDialog->RefreshAll();
  if ( majorIdDlog ) majorIdDlog->RefreshAll();
  if ( XtIsManaged(nodeCategoryBox)) manage_catsel();
  if ( XtIsManaged(exitExprBox)) XtCallCallbacks (exitExprBox, XmNmapCallback, NULL );
  if ( XtIsManaged(ecommentBox)) XtCallCallbacks (ecommentBox, XmNmapCallback, NULL );
  if ( XtIsManaged(calibrationSelectionBox) ) manage_calibrationDialog();
}

void post_unselect_actions()  //141922 do general post unselect actions
{
  reset_known_flownode(); // clear this

  if ( calSelectionDialog) calSelectionDialog->RefreshAll();
  if ( majorIdDlog ) majorIdDlog->RefreshAll();
  if ( XtIsManaged(nodeCategoryBox)) manage_catsel();
  if ( XtIsManaged(exitExprBox)) XtCallCallbacks (exitExprBox, XmNmapCallback, NULL );
  if ( XtIsManaged(ecommentBox)) XtCallCallbacks (ecommentBox, XmNmapCallback, NULL );
  // and unmanage if up...
  if ( XtIsManaged(portNumberBox)) XtUnmanageChild ( portNumberBox );
  if ( XtIsManaged(textTextBox)) XtUnmanageChild ( textTextBox );
  if ( XtIsManaged(textColorBox )) XtUnmanageChild ( textColorBox );
  if ( XtIsManaged(textSizeBox )) XtUnmanageChild (textSizeBox );
}



/*
-----------------------------------------------------------------------------
METHOD
        baseGraphicGroup::baseGraphicGroup


DESCRIPTION






UPDATES

-----------------------------------------------------------------------------
*/

baseGraphicGroup::baseGraphicGroup( baseCanvas& canv, int level, baseGraphic *obj)
  : baseGraphic(canv), showBbox_(0), level_(level), _showIndividualBboxes(0)
{
    canv.addGroup(this);
    if (obj) addMember(obj);
}

// copy constructor
baseGraphicGroup::baseGraphicGroup( baseGraphicGroup& g)
 : baseGraphic(g), showBbox_(0), level_(g.level()), _showIndividualBboxes(0)
{
LinkedListIterator<baseGraphic> iterator(g.getGroupList());
baseGraphic *p = NULL;

    canvas().addGroup(this);
    while( p = iterator() )
    {
	groupList.append(p);
    }
}


/*
-----------------------------------------------------------------------------
METHOD
        baseGraphicGroup::~baseGraphicGroup


DESCRIPTION






UPDATES

-----------------------------------------------------------------------------
*/
baseGraphicGroup::~baseGraphicGroup()
{
      if( showBbox_ ) eraseGroupBbox();
      baseGraphic::disable(); // keeps ~Graphic from calling the dead (us)
      _canvas.removeGroup(this);
}

// waste all of our members
void
baseGraphicGroup::clearAndDestroy()
{
LinkedListIterator<baseGraphic> iterator(groupList);
LinkedList<baseGraphicGroup> delList;
baseGraphic *p = NULL;
baseGraphicGroup *g = NULL;



    while( p = iterator() )
    {
	if(p->isA() == GroupType)
	{
		if(((baseGraphicGroup *)p)->level() == PRIMARY)
		  delList.append((baseGraphicGroup *)p);
	}

    }
    groupList.clear();
    _canvas.removeGroup(this);

    showBbox_ = False;


    LinkedListIterator<baseGraphicGroup> iter(delList);
    while( g = iter() )
    {
	p = g->groupList.first();
	delete p;
    }

}

// cut all of our members and put in canv
void
baseGraphicGroup::cutTo(baseCanvas &canv)
{
LinkedListIterator<baseGraphic> iterator(groupList);
LinkedList<baseGraphicGroup> delList;
baseGraphic *p = NULL;
baseGraphicGroup *g = NULL;

  // 145836 MEM  We're not really dealing with momentos. We've got actual EVO_FlowNodes that are stored here
  SharedMemory::lock shmLock;

  std::vector<EVO_FlowNode*> flownodeVector;
  ClearMomentos();

  while( p = iterator() )
  {
    if(p->isA() == GroupType)
    {
      if(((baseGraphicGroup *)p)->level() == PRIMARY)
        delList.append((baseGraphicGroup *)p);
    }
  }
  _canvas.removeGroup(this);
  groupList.clear();

  showBbox_ = False;

  LinkedListIterator<baseGraphicGroup> iter(delList);
  while( g = iter() )
  {
    p = g->groupList.first();
    if(p)
    {
      p->saveTo(canv);
      if(p->isA() == NodeType)
      {
        bfNode *bf = (bfNode*)p;
        EVO_FlowNode *fn = bf->flownode();
        if(fn)
        {
          flownodeVector.push_back(fn);
        }
      }

      // don't delete the object yet. We need to put the flownode vector in the UTL_MomentoGroup first.
      //   p->safeDestruct();
    }
  }

  // 145836 MEM  this actuall makes the copies of the flownodes
  m_momentoGroupStore->AddGroup(flownodeVector,true);

  iter.reset();
  while( g = iter() )
  {
    p = g->groupList.first();
    if(p)
    {
      // 145836 MEM  now delete the objects
      p->safeDestruct();
    }
  }
}

//  145836 MEM  removed copyFrom since it wasn't used
void
baseGraphicGroup::removeFromCanvas()
{
LinkedListIterator<baseGraphic> iter(groupList);
baseGraphic *obj = NULL;

while(obj = iter())
{
    obj->removeFromCanvas();
}
_canvas.removeGroup(this);
}

// stick a copy of all of our PRIMARY members into the canvas
baseGraphic*
baseGraphicGroup::saveTo(baseCanvas &canv)
{
LinkedListIterator<baseGraphic> iterator(groupList);
LinkedList<baseGraphicGroup> addList;
baseGraphic *p = NULL;
baseGraphicGroup *g = NULL;

  // 145836 MEM  We're not really dealing with momentos. We've got actual EVO_FlowNodes that are stored here
  std::vector<EVO_FlowNode*> flownodeVector;
  SharedMemory::lock shmLock;

   ClearMomentos();

  while( p = iterator() )
  {
    if(p->isA() == GroupType)
    {
      if(((baseGraphicGroup *)p)->level() == PRIMARY)
        addList.append((baseGraphicGroup *)p);
    }
  }

  LinkedListIterator<baseGraphicGroup> iter(addList);
  while( g = iter() )
  {
    p = g->groupList.first();
    p->saveTo(canv);  // 145836 MEM copy the baseGraphic objects onto the clipboard buffer
    if(p->isA() == NodeType) // if this is a node, then we need to fish out the EVO_FlowNode
    {
      bfNode *bf = (bfNode*)p;
      EVO_FlowNode *fn = bf->flownode();
      if(fn)
      {
        flownodeVector.push_back(fn); // save in the vector
      }
    }
  }
  m_momentoGroupStore->AddGroup(flownodeVector,false); // give the vector of Flownodes to UTL_MomentoGroup
  return(NULL);

}

// stick a copy of all of our PRIMARY members into the canvas
baseGraphic*
baseGraphicGroup::copyTo(baseCanvas &canv,int x, int y)
{
LinkedListIterator<baseGraphic> iterator(groupList);
LinkedList<baseGraphicGroup> addList;
baseGraphic *p = NULL, *n = NULL;
baseGraphicGroup *g = NULL;

  // 145836 MEM  We're not really dealing with momentos. We've got actual EVO_FlowNodes that are stored here
  std::vector<EVO_FlowNode*> flownodeVector;

    while( p = iterator() )
    {
	if(p->isA() == GroupType)
	{
		if(((baseGraphicGroup *)p)->level() == PRIMARY)
		  addList.append((baseGraphicGroup *)p);
	}

    }

    SharedMemory::lock shmLock;

    EVO_SubFlow* subflow = get_selected_subflow();

    flownodeVector = m_momentoGroupStore->PasteGroup(subflow);

    // SPR152146, tasatrya, 2/27/2014
    copiedFlowNodesVector.clear();
    copiedFlowNodesVector = flownodeVector;
    copiedLabels.clear();
    Array_sm_key.clear();

    // SPR 137595
    extern int _pasteItemsCount;
    _pasteItemsCount = addList.entries();

    int max_flownode = flownodeVector.size();
  int ii =0;
  LinkedListIterator<baseGraphicGroup> iter(addList);
  while( g = iter() )
  {
    int deltax = x - _bbox.minXY().x();
    int deltay = y - _bbox.minXY().y();
    //
    // make sure that there is room to paste the buffer on the screen with out going out of bounds.
    //  peh 04-01-04
    if( deltax > 32000) deltax = 32000;
    if( deltay > 32000) deltay = 32000;

    p = g->groupList.first();

    // 145836 MEM  If this baseGraphic object is a node and it's not more han the max number flownode
    if(p->isA() == NodeType && ii < max_flownode)
    {
      bfNode *bf = (bfNode*)p;
      EVO_FlowNode *fn = flownodeVector[ii];
      ii++;

      if(fn)
      {
        fn->Move(deltax + fn->GetX(), deltay + fn->GetY());
        n = unpackFlowNode( fn ); // this makes the bfNode and fills puts he fn into the newly created bfNode.
        bfNode *bf = (bfNode*)n;

        if(bf)
        {
          bf->updateText( &text_toggles[0]); // update the associated text for this node
        }

      }
      else
      {
        n = p->copyTo(canv,p->bbox().minXY().x() + deltax,
                      p->bbox().minXY().y() + deltay);

      }
    }
    else if(p->isA() == LabelType)
    {
       n = p->copyTo(canv,p->bbox().minXY().x() + deltax,
                      p->bbox().minXY().y() + deltay);
    }

    if (n != NULL)  canv.selectObj(n->group() != NULL ? n->group() : n);
  }
  LinkedListIterator<baseGraphicGroup> iter1(addList);
  // add the connection of the ports here for cut and paste
  while( g = iter1() )
  {
    p = g->groupList.first();
    p->connect_ports();
    //canv->selectObj(n->group() != NULL ? n->group() : n);
  }
  return(NULL);

}

#if 0
void
baseGraphicGroup::paste(baseCanvas *canv, int x, int y)
{
    // center the paste around the cursor
    copyTo(canv,x - _bbox.width()/2,y - _bbox.height()/2);
}
#endif

/*
-----------------------------------------------------------------------------
METHOD
        baseGraphicGroup::drag


DESCRIPTION






UPDATES

-----------------------------------------------------------------------------
*/
Boolean
baseGraphicGroup::drag( int mode )
{

    switch ( mode )
    {
    case DRAG_OK:
	// ask the owner (first element) only
	return( groupList.first() -> drag ( mode ) );
    case BEGIN_DRAG:
	{
	    _dragging = TRUE;
	    LinkedListIterator<baseGraphic> iterator(groupList);
	    baseGraphic *p = NULL;
	    baseGraphicGroup *g = NULL;
	    while( p = iterator())
	    {
		// get those SECONDARY groups
		if((g = p->group()) && (g != this)) g->drag( mode );
		else p -> drag ( mode );
	    }
	}
	break;
    case END_DRAG:
	{
	    _dragging = FALSE;
	    LinkedListIterator<baseGraphic> iterator(groupList);
	    baseGraphic *p = NULL;
	    baseGraphicGroup *g = NULL;
	    while( p = iterator())
	    {
		// get those SECONDARY groups
		if((g = p->group()) && (g != this)) g->drag( mode );
		else p -> drag ( mode );
	    }
	}
	break;
    }
    return TRUE;
}


/*
-----------------------------------------------------------------------------
METHOD
        baseGraphicGroup::paint


DESCRIPTION






UPDATES

-----------------------------------------------------------------------------
*/
void
baseGraphicGroup::paint()
{
LinkedListIterator<baseGraphic> iterator(groupList);
baseGraphic *p = NULL;


    Boolean repairing = _canvas.repairing();

    while( p = iterator() )
    {

	if(!repairing ||
	   (repairing && !p->fragile() && !p->dragging())) _canvas.paintGraphic(p);
    }
    if( showBbox_ )
    {
	paintGroupBbox();
    }

}

void
baseGraphicGroup::refresh()
{
LinkedListIterator<baseGraphic> iterator(groupList);
baseGraphic *p = NULL;


    Boolean repairing = _canvas.repairing();

    while( p = iterator() )
    {

	if(!repairing ||
	   (repairing && !p->fragile() && !p->dragging())) _canvas.refreshGraphic(p);
    }
    if( showBbox_ )
    {
	paintGroupBbox();
    }

}


/*
-----------------------------------------------------------------------------
METHOD
        baseGraphicGroup::erase


DESCRIPTION






UPDATES

-----------------------------------------------------------------------------
*/
void
baseGraphicGroup::erase()
{
LinkedListIterator<baseGraphic> iterator(groupList);
baseGraphic *p = NULL;


    if( showBbox_ )
    {
	eraseGroupBbox();
    }


    while( p = iterator() )
    {
	_canvas.eraseGraphic(p);
    }
}


/*
-----------------------------------------------------------------------------
METHOD
        baseGraphicGroup::enable


DESCRIPTION






UPDATES

-----------------------------------------------------------------------------
*/
void
baseGraphicGroup::enable()
{
LinkedListIterator<baseGraphic> iterator(groupList);
baseGraphic *p = NULL;
//baseGraphicGroup *g = NULL;

    while( p = iterator() )
    {
	//if((g = p->group()) && (g != this)) g->enable();
	/*else*/ p -> enable();
    }
    _active = TRUE;
}


/*
-----------------------------------------------------------------------------
METHOD
        baseGraphicGroup::disable


DESCRIPTION






UPDATES

-----------------------------------------------------------------------------
*/
void
baseGraphicGroup::disable()
{
LinkedListIterator<baseGraphic> iterator(groupList);
baseGraphic *p = NULL;
//baseGraphicGroup *g = NULL;

    while( p = iterator() )
    {
	//if((g = p->group()) && ( g != this )) g->disable();
	/*else*/ p -> disable();
    }
    _active = FALSE;
}


/*
-----------------------------------------------------------------------------
METHOD
        baseGraphicGroup::pick


DESCRIPTION






UPDATES

-----------------------------------------------------------------------------
*/
void
baseGraphicGroup::pick()
{
LinkedListIterator<baseGraphic> iterator(groupList);
baseGraphic *p = NULL;

    while( p = iterator() )
    {
	p -> pick();
    }
}


/*
-----------------------------------------------------------------------------
METHOD
        baseGraphicGroup::scale


DESCRIPTION






UPDATES

-----------------------------------------------------------------------------
*/
void
baseGraphicGroup::scale(float val)
{
LinkedListIterator<baseGraphic> iterator(groupList);
baseGraphic *p = NULL;

    while(( p = iterator() ) != NULL )
    {
	p -> scale(val);
    }
}


/*
METHOD
        baseGraphicGroup::saveUnder


DESCRIPTION






UPDATES

-----------------------------------------------------------------------------
*/
void
baseGraphicGroup::saveUnder()
{
LinkedListIterator<baseGraphic> iterator(groupList);
baseGraphic *p = NULL;


    while( p = iterator() )
    {
	p -> saveUnder();
    }
}


/*
-----------------------------------------------------------------------------
METHOD
        baseGraphicGroup::restoreUnder


DESCRIPTION






UPDATES

-----------------------------------------------------------------------------
*/
void
baseGraphicGroup::restoreUnder()
{
LinkedListIterator<baseGraphic> iterator(groupList);
baseGraphic *p = NULL;
//baseGraphicGroup *g;


    if( showBbox_ ) eraseGroupBbox();

    while( p = iterator() )
    {
	//if((g = p->group()) && (g != this))
	//{
	//    g -> enable();
	//    g -> restoreUnder();
	//    g -> disable();
//	}
//	else
	{
		// we must enable and disable to avoid arc shadows
	    p -> enable();
	    p -> restoreUnder();
	    p -> disable();
	}
    }

}



/*
-----------------------------------------------------------------------------
METHOD
        baseGraphicGroup::repairDamage


DESCRIPTION






UPDATES

-----------------------------------------------------------------------------
*/
void
baseGraphicGroup::repairDamage()
{
LinkedListIterator<baseGraphic> iterator(groupList);
baseGraphic *p = NULL;

    while( p = iterator() )
    {
	p -> repairDamage();
    }

}


/*
-----------------------------------------------------------------------------
METHOD
        baseGraphicGroup::drag_constrain


DESCRIPTION






UPDATES

-----------------------------------------------------------------------------
*/
basePoint
baseGraphicGroup::drag_constrain( const basePoint& delta )
{
LinkedListIterator<baseGraphic> iterator(groupList);
baseGraphic *p = NULL;
Boolean first = TRUE;
basePoint constrained_delta;

    // run through the group and move the first one under constrain control

    while( p = iterator() )
    {
	if(first)
	{
	    constrained_delta = p -> drag_constrain( delta );
	    first = FALSE;
	}
	else
	    p -> drag_unconstrain( constrained_delta );

    }

    // reshape the group bbox to snap around the resulting configuration
    fitBbox();

    return constrained_delta;
}


/*
-----------------------------------------------------------------------------
METHOD
        baseGraphicGroup::drag_unconstrain


DESCRIPTION






UPDATES

-----------------------------------------------------------------------------
*/
void
baseGraphicGroup::drag_unconstrain( const basePoint& delta )
{
LinkedListIterator<baseGraphic> iterator(groupList);
baseGraphic *p = NULL;
Boolean first = TRUE;

    while( p = iterator() )
    {
	    p -> drag_unconstrain( delta );

    }

    // update our _bbox (move it by the same delta)

    _bbox += delta;
}



/*
-----------------------------------------------------------------------------
METHOD
        baseGraphicGroup::addMember


DESCRIPTION






UPDATES

-----------------------------------------------------------------------------
*/
void
baseGraphicGroup::addMember( baseGraphic *obj )
{
	// add it to our group
         groupList.append(obj);

	// adjust our bbox to enclose it
	// if we are adding members to an existing group (2nd case below)
	// then it is important that they have valid bbox coordinates,
	// otherwise _bbox will get 0,0 for minXY_

	if( obj -> trackBbox() )
	{
	    if( showBbox_  && !_showIndividualBboxes ) eraseGroupBbox();

	        if(trackBbox())
		{
	            if( !_bbox ) _bbox = obj -> bbox();
	            else 	      _bbox = _bbox.max( obj -> bbox() );
		}

	    if( showBbox_ && !_showIndividualBboxes) paintGroupBbox();
	    else if(_showIndividualBboxes) _canvas.paintBbox(obj->bbox());
	}
}


/*
-----------------------------------------------------------------------------
METHOD
        baseGraphicGroup::delMember


DESCRIPTION






UPDATES

-----------------------------------------------------------------------------
*/

void
baseGraphicGroup::delMember( baseGraphic *obj )
{

    baseGraphic *ret = groupList.remove(obj);

    if(obj->trackBbox()) fitBbox();


}

void
baseGraphicGroup::fitBbox()
{
    LinkedListIterator<baseGraphic> iterator(groupList);
    baseGraphic *p = NULL;
    Boolean first = TRUE;

    // reshape the _bbox
    while( p = iterator() )
    {
	if( p->isA() == GroupType ) ((baseGraphicGroup *)p)->fitBbox();

	if(first)
	{
	    if( p -> trackBbox())
	    {
	        first = FALSE;
	        _bbox = p->bbox();
	    }
	}
	else

	    if( p -> trackBbox() )
	        _bbox = _bbox.max(p->bbox());

    }
}

baseGraphic *
baseGraphicGroup::onMember( const baseGraphicBounds& box )
{
	LinkedListIterator<baseGraphic> iterator(groupList);

	/* find the first group which is at this position */

	// advance the iterator to the last entry and iterate from the end.
        if (!groupList.isEmpty()) {
	  iterator += groupList.entries();
	  do
	  {
	    if( iterator.key() -> pickable() &&
	        iterator.key() -> bbox().intersects( box ))
    	    {
		return(iterator.key());
	    }
	  } while (--iterator);
	}
return NULL;
}

Boolean
baseGraphicGroup::isMember( const baseGraphic *obj )
{
	LinkedListIterator<baseGraphic> iterator(groupList);

	baseGraphic *p = NULL;
 	while(p = iterator() )
	{
	   if( p == obj )
	   {
		return TRUE;
	   }
	}
	return FALSE;
}


void
baseGraphicGroup::eraseGroupBbox()
{

LinkedListIterator<baseGraphic> iterator(groupList);
baseGraphic *p = NULL;

	    if( _showIndividualBboxes )
	    {
    		while( p = iterator() )
    		{
			_canvas.eraseBbox(p->bbox());
    		}
	    }
	    else
	        _canvas.eraseBbox(_bbox);
}


void
baseGraphicGroup::paintGroupBbox()
{

LinkedListIterator<baseGraphic> iterator(groupList);
baseGraphic *p = NULL;

	    if( _showIndividualBboxes )
	    {
    		while( p = iterator() )
    		{
			_canvas.paintBbox(p->bbox());
    		}
	    }
	    else
	        _canvas.paintBbox(_bbox);
}

void
baseGraphicGroup::select()
{

LinkedListIterator<baseGraphic> iterator(groupList);
baseGraphic *p = NULL;

    		while( p = iterator() )
    		{
			p->select();
    		}

		post_select_actions(); // do general post select actions
}

void
baseGraphicGroup::unselect()
{

LinkedListIterator<baseGraphic> iterator(groupList);
baseGraphic *p = NULL;

    		while( p = iterator() )
    		{
			p->unselect();
    		}

		post_unselect_actions();  //141922 do general post unselect actions
}



// handle the group menu
Boolean
baseGraphicGroup::btnEventHandler( baseCanvas& canv, XEvent& event )
{
Boolean ret = FALSE;

    if( event.type == ButtonPress )
    {
	switch ( WHICH_BUTTON(event))
	{
	case Button1:
	    break;
	case Button2:
	    canv.dragDownHandler( this, MOUSE_POINT(event));
	    ret = TRUE;
	    break;
	case Button3:
	    if(groupList.entries() == 1 )
	    {
		baseGraphicGroup *g = (baseGraphicGroup *)groupList.first();
		if(g->isA() == GroupType)
		    g->firstMember()->btnEventHandler(canv, event);
		ret = TRUE;
		break;
	    }
	    _canvas.callGroupMenu((XButtonPressedEvent *)&event, canv.shared_from_this());
	    ret = TRUE;
	    break;
	}
    }
    else if( event.type == ButtonRelease )
    {
	switch ( WHICH_BUTTON(event))
	{
	case Button1:
	    break;
	case Button2:
	    canv.dragUpHandler( MOUSE_POINT(event));
	    ret = TRUE;
	    break;
	case Button3:
            break;
	}
    }
    return ret;
}

bool baseGraphicGroup::HasStartPoint()
{
	bool hasStartPoint = false;
	LinkedListIterator<baseGraphic> iterator(groupList);
	LinkedList<baseGraphicGroup> delList;
	baseGraphic *p = NULL;
	baseGraphicGroup *g = NULL;

	SharedMemory::lock shmLock;
	std::vector<EVO_FlowNode*> flownodeVector;

	while( p = iterator() )
	{
		if(p->isA() == GroupType)
		{
			if(((baseGraphicGroup *)p)->level() == PRIMARY)
				delList.append((baseGraphicGroup *)p);
		}
	}

	LinkedListIterator<baseGraphicGroup> iter(delList);
	while( g = iter() )
	{
		p = g->groupList.first();
		if(p)
		{
			if(p->isA() == NodeType)
			{
				bfNode *bf = (bfNode*)p;
				EVO_FlowNode *fn = bf->flownode();
				if(fn && fn->GetState() == fn->GetSubFlowParent()->GetStartState())
				{
					hasStartPoint = true;
					break;
				}
			}
		}
	}
	return hasStartPoint;
}

