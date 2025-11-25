////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2011
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#ifndef INSTRUMENTROWDATA_HXX
#define INSTRUMENTROWDATA_HXX

#include "pointer_typedefs.hxx"
#include "sm_chrptr.hxx"

class EV_DigitalBase;

// Move from Clocking.hxx to share with PSeq.hxx

#define EV_ACTUAL_INST_PERIOD_NAME     "ActualInstPeriod"
#define EV_ACTUAL_INST_FREQUENCY_NAME  "ActualInstFrequency"
#define EV_INST_PERIOD_ERROR_NAME      "InstPeriodError"
#define EV_INST_FREQUENCY_ERROR_NAME   "InstFrequencyError"

#define EV_INST_USER_EXPR_NAME         "InstUserValue"
#define EV_INST_PERIOD_EXPR_NAME       "InstPeriod"
#define EV_INST_FREQUENCY_EXPR_NAME    "InstFrequency"
#define EV_INST_PINS_EXPR_NAME         "Pins"

#define EV_INST_HSIO_REFCLK_NAME       "HsioRefClock"
#define EV_INST_HSIO_M_N_SUBRATE_NAME  "HsioMNSubRate"
#define EV_INST_HSIO_RATIO_FREQ_NAME   "HsioRatioFreq"
#define EV_INST_HSIO_RATIO_PERIOD_NAME "HsioRatioPeriod"

const char *const EV_InstrumentRowClkType = "T0";

// used to address the different fields within an Instrument Row of the Clocking panel
enum EV_IR_DataFields {
    EV_IR_PINS,           	// addresses the Pins field
    EV_IR_T0_USER,        	// addresses the T0 User field
    EV_IR_T0_FREQ,		// addresses the User Freq Field
    EV_IR_T0_PERIOD,		// addresses the User Period Field
    EV_IR_T0_ACTUAL,		// addresses the T0 Actual Req or Actual Per field based on PatSetup Panel freq/per selection
    EV_IR_T0_ACTUAL_FREQ,       // addresses the T0 Actual Freq field
    EV_IR_T0_ACTUAL_PERIOD,     // addresses the T0 Actual Period field
    EV_IR_T0_ERROR,		// addresses the T0 Error Freq or Error Per field based on PatSetup Panel freq/per selection
    EV_IR_T0_ERROR_FREQ,      	// addresses the T0 Error Freq field
    EV_IR_T0_ERROR_PERIOD,  	// addresses the T0 Error Period field
    EV_IR_PRIMARY,        	// addresses the PrimaryPeriod flag
    EV_IR_HSIO_REFCLK_PERIOD,   // addresses the Hsio RefClock Period field
    EV_IR_HSIO_M_N_SUBRATE,     // addresses the Hsio M/N, SubRate field
    EV_IR_HSIO_T0_RATIO_FREQ,	// addresses the Hsio User Freq Field with ratio of first digital PrimaryPeriod
    EV_IR_HSIO_T0_RATIO_PERIOD,	// addresses the Hsio User Period Field with ratio of first digital PrimaryPeriod
    EV_IR_TAG,               // addreses the tag field
    EV_IR_CLKTYPE,            // address the clkType field
    EV_IR_LAST_FIELD
};

// ---------------------------------------------------------------------------

// Defined in /vobs/src/4gl/class/PatSetup/Clocking.cxx --> /vobs/src/phase_ev_com/4gl/class/PatSetup/Clocking.cpp
class EV_HSIO_TimeSetSubData {
private:
    bool    PrimaryPeriod;
    ExprPtr RefClkPeriodExpr;
    ExprPtr M_N_SubRateExpr;
    ExprPtr ActualPeriodExpr;
    ExprPtr ErrorPeriodExpr;
    ExprPtr ActualFreqExpr;
    ExprPtr ErrorFreqExpr;
    ExprPtr RatioPeriodExpr;
    ExprPtr RatioFreqExpr;

public:
    EV_HSIO_TimeSetSubData ();
    ~EV_HSIO_TimeSetSubData ();
    EV_HSIO_TimeSetSubData (const EV_HSIO_TimeSetSubData &other);
    EV_HSIO_TimeSetSubData &operator= (const EV_HSIO_TimeSetSubData& other);

    void SetPrimaryPeriod (bool pp);
    bool GetPrimaryPeriod () const;
    bool SetCellExpr (EV_IR_DataFields cell, const Expr *ee);
    Expr *GetCellExpr (EV_IR_DataFields cell) const;
    void Zap ();
    void DebugDump (FILE *fout = stderr, int indent = 0) const;
}; // class EV_HSIO_TimeSetSubData

// ---------------------------------------------------------------------------

class EV_InstrumentRowData : public BaseSharedObject
{
private:
    EV_DigitalPtr          Parent;          // back pointer to the parent object
    ExprPtr                Pins;            // pin expression for this InstrumentRow
    ExprPtr                T0UserExpr;
    ExprPtr                T0PeriodExpr;
    ExprPtr                T0FrequencyExpr;
    EV_HSIO_TimeSetSubData HsioData;        // Holds RefClkPeriod, M/N/SubRate, Actual, Error and Primary Period data.
    int                    RowIndex;        // row index value (follows the UI row index)
    sm_chrptr              TagName;
    sm_chrptr              ClkType;

    bool                   FindTagName(const char *tagName);
    char                  *GetUniqueTagName(const char *tagName=0);
    int                    GetRowIndex () const;
    void                   GenLocalExpr ();
    void                   SetTagName(const char *tagName);
    const char            *GetTagName() const { return TagName.dref(); }
    const char            *GetClkType() const { return ClkType.dref(); }

    Expr *CreateNamedExpression(const char *name1, const char *name2) const;
    bool  RenameNamedExpression(Expr *expr, const char *name1, const char *name2) const;

public:
    EV_InstrumentRowData(const EV_DigitalBase *parent, int row_index);
    ~EV_InstrumentRowData();
    EV_InstrumentRowData(const EV_InstrumentRowData &other, const EV_DigitalBase *parent);
    EV_InstrumentRowData & operator=(const EV_InstrumentRowData &other);

    void                   SetRowIndex(int row_index);
    void                   SetPrimaryPeriod(bool value);
    bool                   GetPrimaryPeriod() const;
    const EV_DigitalBase  *GetParent() const;
    bool                   SetCell(EV_IR_DataFields field, const char *string);
    bool                   SetCell(EV_IR_DataFields field, bool value);
    const char            *GetCell(EV_IR_DataFields field) const;
    bool                   GetCellBool(EV_IR_DataFields field) const;
    const Expr            *GetCellExpr(EV_IR_DataFields field) const;

    Expr                  *GetCellExpr(EV_IR_DataFields field);
    void                   SetCellExpr(EV_IR_DataFields field, const Expr *ee);

    void DebugDump(FILE *fout = stderr, int indent = 0) const;
};

#endif
