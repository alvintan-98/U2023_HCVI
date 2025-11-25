#ifndef PLOT_HXX
#define PLOT_HXX

//
//	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.
//

#include <symtab.hxx>
#include <Axis.hxx>
#include <DataHolder.hxx>
#include <Test.hxx>
#include <MasterCellList.hxx>
#include <EVO_Region.hxx>

#include <array_typedefs.hxx>
class EVP_DataGenStatus
{
  public:
    enum EVP_DataGenStatusEnum
    {
	NoStatus      = 0x0,
	Writable      = 0x1,
	NoDataGenExpr = 0x2
    };
    void SetBit(EVP_DataGenStatusEnum status) { StatusBits |= status; }
    void ResetBit(EVP_DataGenStatusEnum status) { StatusBits &= ~status; }
    boolean IsBitSet(EVP_DataGenStatusEnum status) const
    {
	return boolean((StatusBits & status) != 0);
    }

    EVP_DataGenStatus() : StatusBits(0x0) {}
    EVP_DataGenStatus(const EVP_DataGenStatus &status)
      : StatusBits(status.StatusBits)
    {}
    EVP_DataGenStatus(EVP_DataGenStatusEnum status)
      : StatusBits(status)
    {}
    ~EVP_DataGenStatus() {}

    const char *Print() const;
  private:
    unsigned32 StatusBits;
};

class EVP_TestSpaceStatus
{
  public:
    enum EVP_TestSpaceStatusEnum
    {
	NoStatus	= 0x0,
	ExprChanged	= 0x1,
			// If this bit is set, the type of the data in the
			// DataHolder must be recalculated 
	DimResize	= 0x2,
			// indicates that the dimension of the data has changed,
			// and that results cannot be stored. This bit cannot
			// still be set at execution time 
	Executable	= 0x4,
	UseLastTestRtls	= 0x8,
			// Don't execute the test that is in this test space,
			// but execute the last test rtls instead
	UsePatCntOnFail =  0x10
    };

    void SetBit(EVP_TestSpaceStatusEnum status) { StatusBits |= status; }
    void ResetBit(EVP_TestSpaceStatusEnum status) { StatusBits &= ~status; }
    boolean IsBitSet(EVP_TestSpaceStatusEnum status) const
    {
	return boolean((StatusBits & status) != 0);
    }

    EVP_TestSpaceStatus() : StatusBits(0x0) {}
    EVP_TestSpaceStatus(const EVP_TestSpaceStatus &status)
      : StatusBits(status.StatusBits)
    {}
    EVP_TestSpaceStatus(EVP_TestSpaceStatusEnum status)
      : StatusBits(status)
    {}
    ~EVP_TestSpaceStatus() {}

    const char *Print() const;

  private:
    unsigned32 StatusBits;
};

class EVP_PlotStatus
{
  public:
    enum EVP_PlotStatusEnum
    {
	NoStatus	= 0x0,
	PreCondition	= 0x1,
	AxisResized	= 0x2,
	ChangedNumAxes	= 0x4,
	IncrementalExec	= 0x8,
	SinglePointExec	= 0x10,
	Halt		= 0x20,
	Readable	= 0x40,
	RestoreAxes	= 0x80,
	TestMethodExec	= 0x100
			// Indicates that the plot is to be filled up by
			// something other than the execution of the
			// plot. Currently this is used to have the plot filled
			// by a data gathering routine in a test method. By
			// setting this bit, if Plot->Execute() is called, only
			// the setup actions will happen. The responsibility to
			// fill up the data area is left to the test method
			// writer.
    };
    void SetBit(EVP_PlotStatusEnum status) { StatusBits |= status; }
    void ResetBit(EVP_PlotStatusEnum status) { StatusBits &= ~status; }
    boolean IsBitSet(EVP_PlotStatusEnum status) const
    {
	return boolean((StatusBits & status) != 0);
    }
    void SetState(EVP_PlotStatusEnum status, boolean state)
    {
        if (state)
            SetBit(status);
        else
            ResetBit(status);
    }
    EVP_PlotStatus() : StatusBits(0x0) {}
    EVP_PlotStatus(const EVP_PlotStatus &status)
      : StatusBits(status.StatusBits)
    {}
    EVP_PlotStatus(EVP_PlotStatusEnum status) : StatusBits(status) {}
    ~EVP_PlotStatus() {}

    const char *Print() const;
  private:
    unsigned32 StatusBits;
};

class EVO_TestSpaceExpr
  : public BaseSharedObject
{
  public:
    EVO_TestSpaceExpr(BaseSymbol *parent);
    EVO_TestSpaceExpr(const EVO_TestSpaceExpr &ee, BaseSymbol *parent);

    ~EVO_TestSpaceExpr() {}

    Expr &GetDataGen() { return DataGen; }
    const EVP_DataGenStatus &GetStatus() { return DataGenStatus; }

    void SetBit(EVP_DataGenStatus::EVP_DataGenStatusEnum status)
    {
	DataGenStatus.SetBit(status);
    }
    
    void ResetBit(EVP_DataGenStatus::EVP_DataGenStatusEnum status)
    {
	DataGenStatus.ResetBit(status);
    }
    
    boolean IsBitSet(EVP_DataGenStatus::EVP_DataGenStatusEnum status)
    {
	return DataGenStatus.IsBitSet(status);
    }

    boolean ReadyForStorage() const;
    void DebugDump(FILE *file = stderr, int indent = 0);

    //Solve of hiding the base class method with the new compiler workshop 6
    void DebugDump(FILE *fout, int indent) const {
        BaseSharedObject::DebugDump( fout, indent); };

    void Save(FILE *file, int indent);
  private:
    BaseSymbolPtr Parent;
    Expr DataGen;
    EVP_DataGenStatus DataGenStatus;
};


class EVO_TestSpace
  : public BaseSharedObject
// Holds the information necessary to gather data based on one Test and a set of
// data gathering formulas (expressions)
{
  public:
    EVO_TestSpace(BaseSymbol *parent);
    EVO_TestSpace(const EVO_TestSpace &test_space, BaseSymbol *parent);
    ~EVO_TestSpace();

    EVO_DataHolder &GetDataHolder() { return DataHolder; }
    const EVP_TestSpaceStatus& GetStatus() const { return TestSpaceStatus; }
    void SetLastTestRtls(boolean on)
    {
	on ? TestSpaceStatus.SetBit(EVP_TestSpaceStatus::UseLastTestRtls) :
	    TestSpaceStatus.ResetBit(EVP_TestSpaceStatus::UseLastTestRtls);
    }
    void SetPatCntOnFail(boolean on)
    {
	on ? TestSpaceStatus.SetBit(EVP_TestSpaceStatus::UsePatCntOnFail) :
	    TestSpaceStatus.ResetBit(EVP_TestSpaceStatus::UsePatCntOnFail);
    }
    
    void SetTestGroup(const BaseSymbol *testgrp);
    // Changes which test will be used to stimulate the device
    EVO_FlowNode *GetTestGroup() { return (EVO_FlowNode *)TestGroup.dref(); }

    ExprType &GetDataGenType(int data_space);
    void MoveDataGen(int from, int to);
    boolean InsertDataGen(const char *ee, int data_space);

    void DeleteDataSpace(int data_space);

    boolean SetupDataHolder(const EVO_Coord& max_point);
    // This will make sure that the data holder is set up with the proper type
    // and dimension for each data area

    void SetTitle(const char *title) { Title.strcpy(title, BASE_SHARED_SHMINFO); }
      const char* GetTitle() { return Title.GetString(); }

    
    double GetMinVal(int data_space)
    {
	return DataHolder.GetMinVal(data_space);
    }
    double GetMaxVal(int data_space)
    {
	return DataHolder.GetMaxVal(data_space);
    }
    
    int GetNumDataSpaces() { return NumTestSpaceExprs; }

    void DebugDump(FILE *file = stderr, int indent = 0);

    //Solve of hiding the base class method with the new compiler workshop 6
    void DebugDump(FILE *fout, int indent) const {
           BaseSharedObject::DebugDump( fout, indent); };

    void Save(FILE *file, int indent);

#if PHASE_EXEC_LIB || PHASE_EXEC_TOOLS || PHASE_TM || PHASE_ART
    void PreloadExecute();
    // Execute the entry objects, send the EntryMcl, execute the test method,
    // execute the exit objects, send the ExitMcl
    EV_Mcl &GetEntryMcl() { return EntryMcl; }
    EV_Mcl &GetExitMcl() { return ExitMcl; }
    // Above two used during the reduction process

    boolean ExecPrep();
    void ExecCleanUp();
    boolean Execute(const EVO_Coord &coord, int AxisPost = 0);
#endif
    void SetCheckParam( int data_space, const EVO_Coord& coord, boolean set );
    void ClearCheckParam( const EVO_Coord& coord );
  private:
    BaseSymbolPtr Parent;
    BaseSymbolPtr TestGroup;
    evm_MethodPtrRecArray TestMethods;
    // Stores a local version of the test methods for execution.

    sm_chrptr Title;
    // used for the user interface

    EVP_TestSpaceStatus TestSpaceStatus;

    int NumTestSpaceExprs;
    EVO_TestSpaceExprArray TestSpaceExpr;

    EVO_DataHolder DataHolder;
    // holds the values resulting from evaluation of all the DataGen expressions
    
    Expr Result;
    // This is used when the UseLastTestRtls bit is set in TestSpaceStatus. It
    // stores the result of the last rtls test execution.
    EV_Mcl EntryMcl;
    EV_Mcl ExitMcl;
    // This is used to hold the reduced Mcl's from the object pointed to by Test
    // (above).

    void SetNumTestSpaceExprs();
    // internal use only, sets 'NumTestSpaceExprs' up by 'Compress'ing the
    // 'TestSpaceExpr' array and recording the largest non-SHMNULL element + 1
    EVO_TestSpaceExpr *GetTestSpaceExprPtr(int which);
    Expr &GetDataGen(int which)
    {
	return GetTestSpaceExprPtr(which)->GetDataGen();
    }   

    EVO_Test *GetTest() { return GetTest(GetTestGroup()); }
    EVO_Test *GetTest(EVO_FlowNode *testgrp)
                        { return (testgrp && testgrp->IsTestGroupType() ?
                                  (EVO_Test *)testgrp->GetExecuteObj() : 0); }
};



class EVO_Plot
  : public BaseSymbol
			// Stores all information necessary for the gathering of
			// data for the purposes of plotting in a tool 
{
  public:

    enum PlotExecutionMode
    {
        LINEAR_PLOT,
        BINARY_PLOT,
        BINARY_WITH_EDGE_DETECT
    };
    
    EVO_Plot(const char *name);
    EVO_Plot();
    EVO_Plot(const EVO_Plot &plot);
    ~EVO_Plot();

    const EVP_PlotStatus& GetStatus() const;
    const EVP_TestSpaceStatus& GetTestSpaceStatus(int test_space) const;

    void SetSinglePointExec(boolean on);
    boolean SinglePointExec();
    const EVO_Coord& GetSinglePoint() const;
    
    void SetIncrementalExec(boolean on);
    boolean Incremental();
    void SetHalt(boolean on);
    boolean Halted();
    void SetRestoreAxes(boolean on);
    boolean Readable();
    void SetLastTestRtls(int test_space, boolean on);
    void SetPatCntOnFail(int test_space, boolean on);
    void SetTestMethodExec(boolean on);

    void SetupMaxPoint();

    void SetAxis(int axis, EVO_Axis *axis_ptr);
    EVO_Axis* GetAxis(int axis);
    int GetNumAxes() { return NumAxes; }
    // insert the axis at position 'from' in position 'to', compress the Axis
    // back down

    void SetTestSpace(int test_space);
    EVO_TestSpace& GetTestSpace(int test_space);
    void SetTestGroup(const BaseSymbol *testgrp, int test_space);
    EVO_FlowNode *GetTestGroup(int test_space);
    int GetNumTestSpaces()	{ return NumTestSpaces; }
    void DeleteTestSpace(int test_space);
    // insert the TestSpace at position 'from' in position 'to', compress the
    // TestSpace back down



    double GetValue(const EVO_Coord &coord,
                    int test_space = 0 ,
                    int data_space = 0);


    boolean SetupDataSpaces();
    // Walks through each test space telling it to setup its
    // data holder with new axis information, only if the
    // dimensions have changed 
    const EVO_DataSpace& GetDataSpace(int = 0, int = 0) const
    {
        // Return the data area specified. This is usually used
        // by a TestMethod which needs to write data into the
        // area to be displayed by the plot. It returns a const
        // pointer to ensure that the memory is not deleted.
        // Note that if the data for a plot is filled up this
        // way, there is no guarantee as to the consistency of
        // the data with respect to the specified plot.
        EVO_Plot* this_ptr = (EVO_Plot *)this;
	return this_ptr->GetTestSpace(0).GetDataHolder().GetDataSpace(0);
    }

    EVO_DataSpace& GetDataSpace(int = 0, int = 0)
    {
	return GetTestSpace(0).GetDataHolder().GetDataSpace(0);
    }


#if PHASE_EXEC_LIB
    void Restore();
    // restores all of the 'SendTo' exprs on all of the axes
    // in this plot to the state they were in before this
    // plot was executed 
    static boolean LastTestValid();
    static boolean ExecLastTest();
    static boolean ExecLastTestComplete();
    static int LastTestCount();
    static void DatalogLastTest();

    void ExecutePostProcess();	// Execute any Axis PostProcess expressions
#endif
			// Dump out the contents of the most recent execution in
			// a text readable format to the given file.
    boolean Test();

    void SetPlotMode(PlotExecutionMode mode) { PlotMode = mode; }
    PlotExecutionMode GetPlotMode() const { return PlotMode; }

    boolean LoadCache(int which);

    static void  LastSinglePointRestore();
    void ArtTest();

  private:
    static EVO_Plot *LastSinglePoint;
    sm_chrptr Title;

    EVP_PlotStatus PlotStatus;
    PlotExecutionMode PlotMode;
    
    EVO_Coord MaxPoint;
    EVO_Coord SinglePoint;
    // Used during single point execution only. Holds the point to execute.
    EVO_RegionFifo DisplayFifo;
    // this is used to coordinate display with the Plot tool. The Plot object
    // writes into the fifo during execution, and the plot tool reads from it in
    // order to display the plot.

    EVO_AxisArray Axis;
    int NumAxes;
    // This referes to the number of AxisInfo, or Axis objects above (the number
    // of each should ALWAYS be the same). Note that this means that an axis
    // cannot be set in such a way that it is ordered at a higher number than
    // the number of axes.
    
    EVO_TestSpaceArray TestSpace;
    int NumTestSpaces;

    int AxisPostFlags;		// one bit representing a boolean for each Axis on if it has a
				// post process expression to be executed or not

    void SetNumAxes();
    void SetNumTestSpaces();
    void SetValue(double value,
                  const EVO_Coord &coord,
                  int test_space = 0 ,
                  int data_space = 0);

#if PHASE_EXEC_LIB || PHASE_EXEC_TOOLS || PHASE_TM || PHASE_ART
    boolean ExecPrep__vtl();
    // walk the TestSpaces reducing their EntryMcl and ExitMcl to only cells
    // that are marked with REDUCE_MARK. HELP: This needs to be expanded such
    // that the output arguments and result expressions of previous tests are
    // marked as well so that their effect on future tests wont be ignored by
    // the reduction!!!

    void ExecCleanUp();
    // Cleanup any transient data in the plot object
    
    virtual boolean Execute__vtl();
    // The algorithm for 'Exec' is pretty straight forward.  In a nested manner,
    // execute each axis, with the zero'th axis defined changing the
    // fastest. With each new loop through the axes, execute Test on the active
    // space, then execute the DataGen expr on the requested subspace, and plot
    // the point, getting its color from the Test, and the value from the
    // DataGen expr.

    virtual void BreakpointCleanup__vtl(boolean ghost_cleanup = FALSE);
    // Restore the tester to the condition it was before execution.
    
    void ExecutePoint(const EVO_Coord& coord);
    void ExecuteLinear();
    // The algorithm for ExecuteLinear() is pretty straight forward.  In a
    // nested manner, execute each axis, with the zero'th axis defined changing
    // the fastest. With each new loop through the axes, execute Test on the
    // active space, then execute the DataGen expr on the requested subspace,
    // and plot the point, getting its color from the Test, and the value from
    // the DataGen expr.
    void NewExecuteBinary();
    void i_ExecuteBinary(const EVO_Coord& start,
                         const EVO_Coord& end,
                         int level,
                         int dimension,
                         int num_points,
                         int& points_tested);
    // do a multidimensional binary approximation.
    void ExecuteEdgeDetect();
    void CheckNeighbors(const EVO_Coord& point,
                        int dimension);
    // after a binary plot has been executed, do an edge detection to get more
    // accurate results.

    boolean ExecAxes(const EVO_Coord &coord);
    // runs though the axes executing them on the coord

    void GetLastValuesForAxes();
    void RestoreAxes();
    // restores all of the SendTo expressions in each Axis to their original
    // values

    void RestoreTester(bool execSetupMcls);

#endif

    void SetReadable(boolean on) 
    { 
	tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
	on ? PlotStatus.SetBit(EVP_PlotStatus::Readable) : 
	    PlotStatus.ResetBit(EVP_PlotStatus::Readable);
    }

    virtual void DebugDump__vtl(FILE *file = stderr,
				unsigned int indent = 0,
				const char* selector = NULL) const;
    virtual void SetAncChange__vtl(BaseStatusObj *obj,
				   const EVO_Status &status,
				   EVO_StatusData *data);

    //To remove warning EVO_Plot::Register hides the 
    //function BaseSymbol::Register(signed int).
    void Register(signed int){ EV_ASSERT0(FALSE ,"Method not defined"); }

    //To remove warning EVO_Plot::Register hides the 
    //function BaseSymbol::Register(short, unsigned int)
    void Register(int16, unsigned int){ EV_ASSERT0(FALSE ,"Method not defined"); }

    //To remove EVO_Plot::UnRegister hides the 
    //function BaseSymbol::UnRegister(signed int)
    void UnRegister(signed int){ EV_ASSERT0(FALSE ,"Method not defined"); }

    //To remove  EVO_Plot::UnRegister hides the 
    //function BaseSymbol::UnRegister(short, unsigned int).
    void UnRegister(int16, unsigned int){ EV_ASSERT0(FALSE ,"Method not defined"); }
};

inline const EVP_PlotStatus& EVO_Plot::
GetStatus() const
{
    return PlotStatus;
}
    
inline const EVP_TestSpaceStatus& EVO_Plot::
GetTestSpaceStatus(int test_space) const
{
    EVO_Plot* NonConst_This = (EVO_Plot*)this; 
    return NonConst_This->GetTestSpace(test_space).GetStatus();
}

inline void EVO_Plot::
SetSinglePointExec(boolean on) 
{ 
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    on ? PlotStatus.SetBit(EVP_PlotStatus::SinglePointExec)
	: PlotStatus.ResetBit(EVP_PlotStatus::SinglePointExec);
}

inline boolean EVO_Plot::
SinglePointExec()
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    return PlotStatus.IsBitSet(EVP_PlotStatus::SinglePointExec);
}

inline void EVO_Plot::
SetIncrementalExec(boolean on) 
{ 
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    on ? PlotStatus.SetBit(EVP_PlotStatus::IncrementalExec) : 
	PlotStatus.ResetBit(EVP_PlotStatus::IncrementalExec);
}

inline boolean EVO_Plot::
Incremental()
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    return PlotStatus.IsBitSet(EVP_PlotStatus::IncrementalExec);
}

inline void EVO_Plot::
SetHalt(boolean on)
			// No semaphore on this!!!
{ 
    on ? PlotStatus.SetBit(EVP_PlotStatus::Halt) : 
	PlotStatus.ResetBit(EVP_PlotStatus::Halt);
}

inline boolean EVO_Plot::
Halted()
{
    return PlotStatus.IsBitSet(EVP_PlotStatus::Halt);
}

inline void EVO_Plot::
SetRestoreAxes(boolean on)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    on ? PlotStatus.SetBit(EVP_PlotStatus::RestoreAxes) : 
	PlotStatus.ResetBit(EVP_PlotStatus::RestoreAxes);
}

inline boolean EVO_Plot::
Readable()
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    return PlotStatus.IsBitSet(EVP_PlotStatus::Readable);
}

inline void EVO_Plot::
SetLastTestRtls(int test_space, boolean on)
{
    GetTestSpace(test_space).SetLastTestRtls(on);
}

inline void EVO_Plot::
SetPatCntOnFail(int test_space, boolean on)
{
    GetTestSpace(test_space).SetPatCntOnFail(on);
}

inline void EVO_Plot::
SetTestMethodExec(boolean on)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    on ? PlotStatus.SetBit(EVP_PlotStatus::TestMethodExec) :
	PlotStatus.ResetBit(EVP_PlotStatus::TestMethodExec);
}

#endif

