#ifndef LOG_OBJECT_HXX
#define LOG_OBJECT_HXX
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: Log.hxx - class to provide data organization, and
		communication from enVision TestMethods to enVision tools.

	Created: Don Organ, December 16, 1990

	Purpose: Provides a mechanism so that data may be stored an organized
		and then shared among tools. Intended primarily for data that
		may be collected from within a TestMethod. By using a consistent
		mechanism for organizing the data, the enVision tools may be
		able to display this data without customization for emerging
		applications. This can also be used to shared data between
		TestMethods.

		First implementation is to organize as a collection of columns.
		Presumably, each column has the same number of row (although this
		isn't checked) and the data in different columns but same row
		somehow corresponds.

		For example, in a leakage TestMethod, two measurements might be
			made for each pin: Leakage at Vih (i.e. Iih) and leakage
			at Vil (Iil). Each measurement might result in a pass/fail
			decision. The TestMethod programmer could organize these
			results:	Column #1 - the pin number (integer)
					Column #2 - Iih measurement (float)
					Column #3 - Iih pass/fail result (boolean)
					Column #4 - Iil measurement (float)
					Column #5 - Iil pass/fail result (boolean)

			This information could then be displayed on the Device Tool
			or in the TestTool.

	History:
		Prototype: DVO 12/16/90
                   JRW 3/15/91: added EV_LogComposite object

 ***************************************************************************/

#ifndef TR_TYPEDEFS
#include <tr_typedefs.h>
#endif

#include <Chrptr1dArray.hxx>
#include <PrimitiveArrays.hxx>

#ifndef SYMTAB_HXX
#include <symtab.hxx>
#endif

#ifndef EV_COMM_HXX
#include <EV_Comm.hxx>
#endif

#ifndef EV_LOGCOMPOSITE_HXX
#include <EV_LogComposite.hxx>
#endif

#ifndef EXPR_HXX
#include <expr.hxx>
#endif

#include <array_typedefs.hxx>

#define EVS_HINT_STATEMENT_ID 1
#define EVS_DT_HINT_PIN_COL 2
#define EVS_DT_HINT_UP_PIN_DISPLAY 3
#define EVS_DT_HINT_LO_PIN_DISPLAY 4
#define EVS_DT_HINT_COLOR_COL 5
#define EVS_DT_HINT_USER1_COL 6
#define EVS_DT_HINT_USER2_COL 7
#define EVS_HINT_MULTISITE 8

#define EVS_PLOT_HINT 0x77


enum evs_tool_type {
	EVS_TOOLTYPE_NONE = -1,
	EVS_TOOLTYPE_DEVICETOOL,	/* use DeviceTool for display              */
	EVS_TOOLTYPE_PLOTTOOL,		/* use PlotTool for display                */
	EVS_TOOLTYPE_LOGTOOL,		/* use LogTool for display                 */
	EVS_TOOLTYPE_LOGTOOL_PLOT,	/* use LogTool plot for display 3-9-94 VG  */
	EVS_TOOLTYPE_PATTERNTOOL,	/* use PatternTool for display             */
	EVS_TOOLTYPE_LAST
};

enum evs_dt_hint {  /* used to tell DT what it should be displaying in its pins */
	EVS_DT_HINT_NONE = -1,  /* display nothing */
	EVS_DT_HINT_PINNAME,
	EVS_DT_HINT_TC,
	EVS_DT_HINT_PPID,
	EVS_DT_HINT_PINTYPE,
	EVS_DT_HINT_USER1,
	EVS_DT_HINT_USER2,
	EVS_DT_HINT_COLOR,      /* used to indicate that COLOR_INDEX should be used */
	EVS_DT_HINT_NO_COLOR,   /* indicates that COLOR_INDEXes should NOT be uprocessed */ 
	EVS_DT_HINT_LAST
};


class EVO_Log : public BaseSymbol
{

private:
    sm_chrptr TitleStr; /* User-defined description of this object.
                    (HELP - is this already provided by
                    the basesymbol?) */
    Chrptr1dArray ColumnTitles; // ASCII string describing each column
    IntArray BasicType; /* Each element is a evs_basic_type. */
    ExprTypeArray ColumnType;
    BaseSharedObject2DArray Data;   /* Usage varies, depending on Type. Typically each
                    element is a pointer to either an IntArray,
                    FloatArray or ShmptrArray, which contains
                    the data for this column. */
    Int2dArray DataMaxRowIndex;
    IntArray ColumnEnables; /* Usage, mostly for plotting purposes 3-9-94 VG */
    IntArray DataHints; /* Usage varies */
    EV_CommPtr Comm;
    evs_tool_type tool_type; /* holds type of current tool used for display of log object */
    Chrptr1dArray ColumnTitles2; // Another ASCII string describing each column.
    // For indicating a multisite log, so when getting a max row, will get a
    // maximum row number by looking at each site.
    boolean my_multisite_log;

    // By default, log is created as a single site.  All the data will be
    // store in the my_site -- site 0.
    ev_SiteNumber my_site;

    virtual void DebugDump__vtl(FILE *fout = stderr, unsigned int indent = 0, const char* selector=NULL) const;

    void DebugDumpHelper(ev_SiteNumber the_site, FILE *fout = stderr, unsigned int indent = 0, const char* selector=NULL);
    void DebugDumpRowHelper(ev_SiteNumber the_site, FILE *fout = stderr, unsigned int indent = 0, const char* selector=NULL);
    int GetMaxRowIndexHelper(int column, ev_SiteNumber the_site );        /* see comment for GetMaxColumnIndex() */
    void CalcMaxRowIndex (int column, ev_SiteNumber the_site, int row, bool init_value );


public:
    EVO_Log( const char *name, boolean the_multisite = FALSE );
    EVO_Log();
    ~EVO_Log ();


    void SetMultisite()
    {
        my_multisite_log = TRUE;
    }
    /* These methods input data into the object. */
    void SetTitle(const char *title_string);

    boolean DefineColumn(int column, const char *header, const char *header2,evs_basic_type );
    /* DefineColumn fails if the column is already
        defined. (Use Zap() to undefine a
        column). */
    boolean SetValue(int column, int row, double value, ev_SiteNumber the_site = ev_NoSite );
    boolean SetValue(int column, int row, int value, ev_SiteNumber the_site = ev_NoSite );
    boolean SetValue(int column, int row, const char* str, ev_SiteNumber the_site = ev_NoSite );

    void Zap(int column);       /* Descard all data, leave undefined. */


    /* These methods return data from the object. */
    const char *GetTitle();
    int GetMaxColumnIndex();    /* Note: indexes start at 0 (i.e. a return value
                        of 0 means the first column exists. A
                        return value -1 means no columns exist.)
                        There may be empty columns with lower
                        number indexes (i.e. column 0 may not
                        exist even if column 1 does).
                    */
    const char *ColumnTitle(int column);
    const char *ColumnTitle2(int column);

    evs_basic_type GetBasicType(int column);
    ExprType *GetExprType(int column);

    int GetMaxRowIndex(int column, ev_SiteNumber the_site = ev_NoSite );        /* see comment for GetMaxColumnIndex() */

    EV_LogComposite *GetLogComposite (int column, int row,
                                      ev_SiteNumber the_site = ev_NoSite ); /* Returns Composite object pointer */ 

    const char *GetValue(int column, int row, 
/*		       enum ev_ExprDisplayMode the_mode = ev_ShowExpr,*/
                         ev_SiteNumber the_site = ev_NoSite );    /* Correctly formatted ASCII string, use
                                  this for printing and displaying. */

    int GetIntValue(int column, int row, ev_SiteNumber the_site = ev_NoSite );  /* Error if called on incompatible type. */
    unsigned GetUIntValue( int column, int row, ev_SiteNumber the_site = ev_NoSite );
    double GetFloatValue(int column, int row, ev_SiteNumber the_site = ev_NoSite );
    const char * GetString(int column, int row, ev_SiteNumber the_site = ev_NoSite );       /* ditto */

    boolean SetDataHint( int row, int value);
    int GetDataHint(int row);   
    evs_tool_type GetToolType ();
    EV_Comm* GetComm();

    boolean SetColumnEnable( int col, int value); /* 3-9-94 VG */
    int GetColumnEnable(int col);   

    int GetDataStorage( int the_col, int the_storage[], int the_size,
                        ev_SiteNumber the_site = ev_NoSite );
    int GetDataStorage( int the_col, double the_storage[], int the_size,
                        ev_SiteNumber the_site = ev_NoSite );
    int GetDataStorage( int the_col, const char* the_storage[], int the_size,
                        ev_SiteNumber the_site = ev_NoSite );


    int locateRow( int           the_column,           int    the_value,
                   ev_SiteNumber the_site = ev_NoSite, int    the_nth = 1 );
    int locateRow( int           the_column,           double the_value,
                   ev_SiteNumber the_site = ev_NoSite, int    the_nth = 1 );

    // Since double is very hard to do an equivalence, the_plus_minus is given
    // to create a range of checking
    int locateRow( int    the_column, double      the_value,
                   double the_plus_minus,
                   ev_SiteNumber the_site = ev_NoSite, int the_nth = 1 );
    int locateRow( int           the_column, const char* the_value,
                   ev_SiteNumber the_site = ev_NoSite, int the_nth = 1 );

    // Setting back to default value, at specific location
    // If the column is given but not the row, the whole column
    // If the row is given but not the column, the whole row
    // If neither the column nor the row is given, the whole table
    int clear( int the_column = -1, int the_row = -1 );

    int clearRow( int the_row )
    {
        return clear( -1, the_row );
    }
    int clearColumn( int the_column )
    {
        return clear( the_column );
    }

    int GetMaxSiteIndex( void );      /* see comment for GetMaxColumnIndex() */
    boolean isMultisiteLog( void ) const
    {
        return my_multisite_log;
    }
    ev_SiteNumber getDefaultSite( void ) const
    {
        return my_site;
    }
}; /* Class EVO_Log */
#endif
