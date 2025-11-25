////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////

#ifndef _SPREADSHEET_HXX_
#define _SPREADSHEET_HXX_

#include <stdio.h>
#include <stdlib.h>

#ifndef _Xm_h
#include <Xm/Xm.h>
#endif
#ifndef SYMTAB_HXX
#include <symtab.hxx>
#endif
#ifndef MOTIF_EDITOR_WORKS_HXX
#include <MotifEditorworks.hxx>
#include "include/primitives.h"
#include "include/evm_multimenu.hxx"
#include "include/tr_typedefs.h"
#include "include/Editorworks.hxx"
#include "include/pointer_base.hxx"
#include "include/spreadsheet.hxx"
#include "mtplib/expr_fundemental_type.hxx"
#include "mtplib/ev_ExprDisplayMode.hxx"
#include "include/expr.hxx"
#include "mtplib/ev_type.h"
#endif
#ifndef Spreadsheet_HXX
#include <spreadsheet.hxx>
#endif
#ifndef EVM_MULTIMENU_HXX
#include <evm_multimenu.hxx>
#include "include/SaUi_Utility.hxx"
#include "include/primitives.h"
#endif
#ifndef _gcm_enh_hxx_
#include <gcm_enh.hxx>
#endif

#include "globalWid.hxx"

#ifndef _spec_finder_hxx_
#include <spec_finder.hxx>
#include "include/primitives.h"
#include "include/tr_typedefs.h"
#include "include/EV_Comm.hxx"
#include "include/Multisite.hxx"
#include "include/PatNames.hxx"
#include "include/TestProg_TRIL.hxx"
#include "include/PatternLabels.hxx"
#include "include/Spec.hxx"
#endif

#include "CalObjectDlog.hxx"
#include "ResultsSheet.hxx"

#include "4gl/privacy_wrappers/Wrap_EVO_SubFlow.h"


//******************************************************************************
//
//     SPREAD   S H E E T   A D A P T E R
//
//******************************************************************************
class    SpreadSheetAdapter : public ViewSheetAdapter
{
    public:
        SpreadSheetAdapter() {};
        ~SpreadSheetAdapter() {};

        int SSRowToSubRow(int ss_row);
};

//******************************************************************************
//
//      SPREAD   S H E E T
//
//******************************************************************************
class SpreadSheet : public EditorSSheet
{
protected:
    //evWaveformFormatType m_type;
    SpreadSheetAdapter *m_adapter; // talks w/ our cache table

	int LargestPortCount, ViewPort;

	StringList * m_content_provider;
	std::vector<std::vector<const char *> > m_content_ports;

	pm_cache * m_icon_bin;
	pm_cache * m_icon_test;
	pm_cache * m_icon_ctest;

    int expr_display;

	int m_row;
	int m_col;

    bool changed; //SPR150702 6.11.2013 Lidia

	PrivacyWrapper<EVO_SubFlow> local_flow;
	int site_num;
	std::vector<int> sort;

    header_array *current_view;  // pointer to mode cache

    // returns the object or NULL
    virtual BaseSymbol *getCellObject(int row, int col) {return NULL;}

    virtual evm_multimenu * create_popup_menu();
    virtual Boolean calculate_internals();
    const char * getColumnHeading(int ss_col);

    virtual void makeCell(int ss_row, int ss_col);

    virtual Boolean storeCellText(int row, int col, const char *text,
                                  Boolean isCellOp, SHUndoEvent * doEvent=NULL);

    // get the text of the object or NULL
    virtual const char* getCellObjectText(int row, int col, ev_ExprDisplayMode displayMode,
                                          Boolean autoCreateOK = True);

    void setupMenus(int ss_row, int ss_col);

    void spawnTool(int ss_row, int ss_col);
	void spawnTool1(int ss_row, int ss_col);

	void GoTo();
	void GoTo1();

	int getRow() {return m_row;}
	int getCol() {return m_col;}

   public:
       SpreadSheet(Widget sheet, Gcm *gcm, Arg args[], Cardinal ac);
       ~SpreadSheet();

       void FetchCellStyle( int ss_row, int ss_col, SHStyleData *style);

	   Boolean FetchCellOverlap(int ss_row, int ss_col, int &toRow, int &toCol,
										 int &obscuringRow, int &obscuringCol);


	   virtual void DrawCell(int ss_row, int ss_col);
       virtual void PostBGMenu(int row, int col, XEvent *event );
       virtual ViewSheetAdapter * GetSheetAdapter()  {return m_adapter;}

	   void set_flow (PrivacyWrapper<EVO_SubFlow> floptr);

	   void fillCache();

	   void init_header ();  //sets or restores original flow header

	   void set_port_view ( int view );
	   int get_port_view_selection();

	   EVO_FlowNode *get_subflow_flownode ( int xindex );

       virtual void SelectionChange();

       Boolean MouseEvent(int ss_row, int ss_col, XEvent *event);

       static void do_name_menu( Widget, XtPointer, XtPointer );
	   static void do_sheet_menu( Widget, XtPointer, XtPointer );
	   static void do_port_menu(Widget, XtPointer, XtPointer);

	   void set_site_num ( int number );
	   void qSort(StringList * sList, int low, int high, int ss_col, std::vector<std::vector<const char *> > & sVector);
	   void Reverse(StringList * sList, int high, std::vector<std::vector<const char *> > & sVector, int ss_col);
	   void qSortPorts(StringList * sList, int low, int high, int ss_col, std::vector<std::vector<const char *> > & sVector);
	   void ReversePorts(StringList * sList, int high, std::vector<std::vector<const char *> > & sVector, int ss_col);

	   void set_string ( int app_row, int app_col, const char *string );

	   int GetNumOfDisplayRows();
	   int GetNumOfDisplayCols();

	   Boolean DoCustomCut();
	   void setExprDisplay ( int display_mode ) { expr_display = display_mode; } // flag for expr-value mode
	   int  getExprDisplay () { return (expr_display); }
	   const char *get_string ( int app_row, int app_col, int ExprMode );

	   void adjustColumns(Boolean suppressRedraw);

	   void ReDimension(Boolean suppressRedraw);

	   void RefreshAll(PrivacyWrapper<EVO_SubFlow> floptr);

	   void PortConnections(EVO_FlowNode * x1, int row);
	   void fillPortConnections(int row);

	   void ReplacePorts(char * string);
	   void SetChanged(bool value) {changed = value;} //SPR150702 6.11.2013 Lidia

	   //SPR143462, tasatrya, 11/19/2013
	   const char* GetFlowNodeName(int row){ return m_content_provider->GetName(m_content_provider->get_row_flownode(row)); }
	   EVO_FlowNode* GetFlowNode(int row){ return m_content_provider->get_row_flownode(row); }
};

#endif
