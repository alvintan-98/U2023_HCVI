/*
-----------------------------------------------------------------------------

FILE
 	baseGraphicGroup.hxx

DESCRIPTION





UPDATES

-----------------------------------------------------------------------
*/

#ifndef _baseGraphicGroup
#define _baseGraphicGroup

#include <X11/X.h>

#include <X11/Intrinsic.h>

#include "tool_globals.hxx"
#include "baseCanvas.hxx"
#include "include/evm_multimenu.hxx"
#include "include/coord.hxx"
#include "include/motif_common.hxx"
#include "include/ev_motif_common.hxx"
#include "include/bgo_base.hxx"
#include "include/symtab.hxx"
#include "include/char_list.hxx"
#include "include/GhostExec.hxx"
#include "include/LinkedList.hxx"
#include "include/EVO_CTest.hxx"
#include "include/statement_id.h"
#include "include/primitives.h"
#include "include/UTL_UTest.h"
#include "include/baseGraphic.hxx"
#include "include/evm_menu.hxx"
#include "include/EV_Comm.hxx"
#include "include/Multisite.hxx"
#include "include/common_code.hxx"
#include "include/expr.hxx"
#include "include/l_list.hxx"
#include "include/fm_tool_help.h"
#include "include/Spec.hxx"
#include "include/gcm_enh.hxx"
#include "include/bgo_types.hxx"
#include "include/matrix_frame.hxx"
#include "include/tr_typedefs.h"
#include "include/VMemString.hxx"
#include "include/ProgRes.hxx"
#include "include/char_list_xt.hxx"
#include "include/cosu.hxx"
#include "evxa/ProgramControl.hxx"
#include "4gl_tools/flow/globalWid.hxx"
#include "include/baseGeom.hxx"



/* group levels (identify a hierarchy) */
#define TRANSIENT	0
#define PRIMARY		1
#define SECONDARY	2


//---------------------------------------------------------------
//  baseGraphicGroup
//
//   This class manages a group or list of baseGraphic objects
//   which are related in common operations such as drag
//
//----------------------------------------------------------------


class  baseGraphicGroup : public baseGraphic {


	LinkedList<baseGraphic> groupList;
	Boolean showBbox_;
	Boolean _showIndividualBboxes;
	int level_;

public:

	virtual ~baseGraphicGroup();
	virtual void clearAndDestroy();
	virtual void cutTo(baseCanvas &);
  // 145836 MEM  removed cutFrom as it wasn't used
	//virtual void paste(baseCanvas *,int,int);
	virtual void removeFromCanvas ();
	baseGraphicGroup( baseCanvas&, int, baseGraphic *obj = 0);
	baseGraphicGroup( baseGraphicGroup&);

	LinkedList<baseGraphic>&  getGroupList() { return groupList; }
	void addMember( baseGraphic *);
	void delMember( baseGraphic *);

	void showBbox( Boolean val) { showBbox_ = val; };
	void fitBbox();
	baseGraphic *onMember(const baseGraphicBounds&);
	baseGraphic *firstMember() { return groupList.first(); }
	Boolean isMember(const baseGraphic*);

	int level() { return level_; };

        virtual Type isA() { return GroupType; }

        virtual void  paint();
        virtual void  refresh();
        virtual void  erase();
	virtual void  enable();
	virtual void  disable();
        virtual void  pick();
	virtual baseGraphic*  saveTo(baseCanvas&);
	virtual baseGraphic*  copyTo(baseCanvas&,int,int);
        virtual void  scale(float);
	virtual void  saveUnder();
	virtual void  restoreUnder();
	virtual void  repairDamage();
        virtual Boolean  drag( int );
        virtual basePoint drag_constrain( const basePoint& );
        virtual void drag_unconstrain( const basePoint& );

	// this display the group with dashed lines around the components
	virtual void eraseGroupBbox();
	virtual void paintGroupBbox();
	virtual void select();
	virtual void unselect();

	void showIndividualBboxes( Boolean state ) { _showIndividualBboxes = state; }
	Boolean btnEventHandler( baseCanvas&, XEvent& );

	bool HasStartPoint(); // 2014_03_28 vsargsya 152554
};


#endif
