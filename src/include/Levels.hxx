#ifndef LEVELS_HXX
#define LEVELS_HXX

//
//      Copyright (C) Trillium A Division of LTX 1990.
//                    All rights reserved.
//	Module: 
//		Levels.hxx
//
//	Created: 
//		2/15/90	by:	Michael D. Carney
//
//	Purpose: 
//		Definition of the 4gl object Levels
//
//	History:
//		2/15/90		MDC	Created
//


#include <symtab.hxx>
#include <expr.hxx>
#include <hwoint.hxx>
#include <Device.hxx>
#include <EVResource.hxx>
#include <SharedString.hxx>
//#include <tester_config.h>
#include "MasterCellList.hxx"

#include <array_typedefs.hxx>
#define NO_PINNAME_INDEX -1
#define SET_BUFSIZE 100
class Levels;
class IPC_MSG;

/* ***************************************************************************** */

class LevelsValueHolder {
    public:
	LevelsValueHolder ();
	LevelsValueHolder (const LevelsValueHolder &);
	~LevelsValueHolder ();

	LevelsValueHolder &operator = (const LevelsValueHolder &);

	boolean Config (int num_channels, int *regs, int num_regs);

	void Zap ();
    private:
	tr_float_t *Arr;
	int *Regs;
	int NRegs;
	int NChannels;
};

/* ***************************************************************************** */

enum LevelsColumnType {
    evDigitalType     = EVResource::LEVELS_COL_DIGITAL_PINS,
    evPowerType       = EVResource::LEVELS_COL_DC_REF_PINS,
    evSeqPowerType    = EVResource::LEVELS_COL_SEQ_POWER_PINS,
    evDCTestType      = EVResource::LEVELS_COL_DC_TEST_PINS,
    evDCRefType       = EVResource::LEVELS_COL_DC_REF_PINS,
    evCalibrationType = EVResource::LEVELS_COL_CALIBRATION_PINS,
    evSerDesType      = EVResource::LEVELS_COL_SERDES_PINS,
    MAX_LEVELS_COL_TYPE
};

class LevelsColumn
  : public BaseSharedObject
			// This class holds the data that is seen in each column
			// on the screen in the levels tool. In it are the name
			// of the PinSet that heads the column, the Ptr to that
			// PinSet, and an array of Expr's corresponding to the
			// different tester resources associated with levels.
			// The meaning of those resources is contained in the
			// EVResource object. The information present there for
			// levels includes the lables for the Levels tool, the
			// unit type for a particular resource, the enumerated
			// function for the resource, and its availablility on
			// the current tester. 
{
  public:
    LevelsColumn(BaseSymbol *parent, LevelsColumnType col_type);
    LevelsColumn(const LevelsColumn &column, BaseSymbol *parent);
    ~LevelsColumn();
    LevelsColumnType GetColumnType() const;
    boolean ChangePinGroup(const char *str);
    const char *GetPinGroupStr();
    EVO_PinGroupExpr *GetPinGroupExprPtr();

    const Expr *GetCell(int which);
    void SetCell(int which, const char *str);
    void DelCell(int which);

      Expr*       get_StepDelayExpr( void );
      double      get_StepDelay( void ) const;
      void set_StepDelay( double the_time );

      Expr*       get_StepSizeExpr( void );
      double      get_StepSize( void ) const;
      void set_StepSize( double the_size );

    int NumLabels() const;	// Returns the total number of parameter for current LevelsColumn
    const char *GetLabel(int which);	// Return the specified parameter label
    double GetCellVal(int which);
    const char *GetTitle();
    const SharedString* GetTitleSharedString();

	// Will return a basic resource type of the pins or will return EVc_MixedPinType if there
	// is a mixture of types. Look at tester_config.h to see the types supported.
    evC_PinResourceType GetResourceType (boolean DisplayError = ev_False, int error_msg = 0) const;

    Expr *GetVilVihExpr();
    Expr *GetVihVilExpr();
    Expr *GetClampLoHiExpr();
    Expr *GetClampHiLoExpr();

    //Solve of hiding the base class method with the new compiler workshop 6
        void DebugDump(FILE *fout, int indent) const {
          BaseSharedObject::DebugDump( fout, indent); };


    EV_Mcl &GetMcl()	// Used for maintaining the graph of master cell lists
    {
	return Mcl;
    }


//    
//  void Available(int which);
//    
			// First checks the EVResource object to find out if
			// this parameter is available at all on this tester,
			// then calls ResourceAvailable() (not yet implemented)
			// which says if 'which' resource is available on these
			// pins. If everything still reads available, it checks
			// the PinType of the PinGroup (it does a recursive
			// check) to find out if the PinType allows programming
			// of 'which' parameter. If all that is ok, then its ok
			// with me if the cell is programmed. 

    void Save(int number, FILE *file = stderr, int indent = 0);
    void DebugDump(FILE *file = stderr, int indent = 0);

#if PHASE_EXEC_LIB 
    boolean UpdateMcl (EV_Mcl& mcl, boolean SkipTypeCheck = FALSE, boolean lCreateDummyCalMcl = FALSE);	// Generate the MCL's in the passed parameter
    boolean  UpdateMclUnison (EV_Mcl& mcl);
    boolean ExecPrep ();	// Prepare for execution
#endif

  static const char *LevelsColumnTypeName (LevelsColumnType);

  private:
    enum EVl_LevelsExprs {
	VolNonInverting,
	VolInverting,
	VohNonInverting,
	VohInverting,
	LoadRange,
	HWClampHi,
	HWClampLo,
	NumGenExprs
    };
    LevelsColumnType ColumnType;
    SharedString Title; // Title of the column, used in Lookups 
    EVO_PinGroupExprPtr PinGroup;
			// The pins on which these levels should be applied

    ExprArray Cell;	// An array of expressions representing the levels
			// resource on a tester for this PinSet in this instance
			// of the Leve object 
    EV_Mcl Mcl;		// A master cell list of cells to send to the tester. 
    BaseSymbolPtr Parent;	// pointer to the parent Levels object
    ExprPtr GenExpr[NumGenExprs];	// Holder for generated expressions so they can be deleted
    Expr *AllocExpr (EVl_LevelsExprs which);	// Generate local expression
    static const char *GenExprLabel (EVl_LevelsExprs which);	// Returns label of the generated expression
    void SetDirty () const;	// Mark parent dirty so it will re-evaluate
    boolean ChangeTitle(const char *title);	// Should not be directly called. Go through Levels::ChangeColumn()
    Expr *AllocCell(int which);

    // Make Levels a friend of LevelsColumn, so as it could call private method ChangeTitle()
    friend class Levels;

      ExprPtr my_StepDelay;
      ExprPtr my_StepSize;

    ExprPtr DelaySkipExpr; // LTXun19972 - holds dependency expression for Delay expr

    ExprPtr VilVih;
    ExprPtr VihVil;
    ExprPtr ClampLoHi;
    ExprPtr ClampHiLo;
};


class Levels
  : public BaseSymbol
			// This class represents the 4gl object Levels. It is
			// derived from the BaseSymbol class. It contains an
			// array of Columns, each of which represents the
			// programming of specific tester resources on specific
			// PinGroup's

{
  public:
    Levels(const char *name);
    Levels();
    Levels(const Levels &levels);
			// used for object cloning
    ~Levels();

    EV_Mcl &GetMcl()	// Returns the master cell list for this levels object,
			// used to keep the graph of mcls in tact. 
    {
	return Mcl;
    }
    int GetLevelsID() const
    {
	return LevelsID;
    }
    void SetAlwaysExec(const char *str);
    const Expr* GetAlwaysExecExpr() const;
    bool GetAlwaysExec() const;
#if defined(PHASE_EXEC_LIB)
    int GetContextID() const;
#endif
    boolean ChangePinGroup(int column, const char *string);
    const char *GetPinGroupStr(int column);
    EVO_PinGroupExpr *GetColumnExprPtr(int column);
    boolean ChangeColumn(int column, const char *title);
    void InsertColumn(int column, LevelsColumnType col_type);
    boolean DeleteColumn(int column);
    const char *GetTitle(int column);
    int GetNumOfColumns();
    const char *GetLabel(int column, int cell);
    const Expr *GetCell(int column, int cell);
    void SetCell(int column, int cell, const char *str);
    int FindLevelsColumn (const LevelsColumn *col);
    LevelsColumn *GetColumn (int column);
    LevelsColumnType GetColumnType(int column) const;

      Expr*       get_StepDelayExpr( int the_column );
      Expr*       get_StepSizeExpr( int the_column );
//    
//  void Available(int col, int cell);
//    
			// Checks to see if the given register is available on
			// this machine 
    void ArtTest();
    void Print();
    int AllocInstanceNum ();
    friend class EVA_Levels;
  private:
    LevelsColumnArray Column;
    Int2dArray LevelsColumnMap;
    EV_Mcl Mcl;		// A master cell list whose children are the master cell
			// lists in each of its levels columns
    int InstanceCounter;	// used to insure that generated LevelsColumn title names are unique names
    int LevelsID;	// Unique identifier per Levels object
    ExprPtr AlwaysExec;	// Optimization flag, if false OK to optimize
    UTL_ExprContextIDPtr ExprContext;	// Tells the optimization class if spec / category changed
    
			// set of virtual methods from BaseSymbol
    virtual void SetChange__vtl(const EVO_Status &);
    virtual void DebugDump__vtl(FILE *file = stderr,
				unsigned int indent = 0,
				const char* selector = NULL) const;

    virtual ExprPtr Lookup__vtl(char *aa=NULL, char *bb=NULL, char *cc=NULL, char *dd=NULL, char *ee=NULL);
#if PHASE_EXEC_LIB || PHASE_EXEC_TOOLS || PHASE_TM
    virtual boolean Execute__vtl();
    virtual boolean ExecPrep__vtl();
#endif
};

#endif

