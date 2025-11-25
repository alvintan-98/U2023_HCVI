//////////////////////////////////////////////////////////////////////
//             Copyright 2001, LTX Corporation, Westwood, MA
//
// DSP_Send_PatternData.hxx  --  
//
// Revision history:
//   10/10/2001    aday      Created
//////////////////////////////////////////////////////////////////////
#ifndef DSP_SEND_PATTERNDATA_HXX
#define DSP_SEND_PATTERNDATA_HXX

#ifndef BSO_HXX
#include <BaseSharedObject.hxx>
#endif

#ifndef BASE_STATUS_HXX
#include <BaseStatusObj.hxx>
#endif

#ifndef PIN_GROUP_ID_HXX
#include <Pgid.hxx>
#endif

#ifndef DSP_SEND_COMMON_HXX
#include <DSP_Send_Common.hxx>
#include <stdio.h>
#endif

#include <array_typedefs.hxx>

//this class defines DSP SEnd 3GL+ data, it has the following information
// 1. pgid: the actual pgid number is not that significant, what we care is the
//          pins and their order. This information is the "KEY" for a pattern
//          vector to be grouped into object of this class as strobe location.
// 2. Strobe locations: there are two types of strobes - those that hold the last
//			vector and those that post-increment the vector
// 3. Select locations: these are locations to select waveform patterns
// 4. parent: the parent object where this object is defined, typically it will
//          be PatternLV or EVO_Thread(or the sub-object: PSeq_loader)
//
class EVD_DspSendPatternData : public BaseSharedObject
{
private:
    EV_Pgid     Pgid;          		//pin group defines for
    int         NumHoldStrobes;    	//cached number of strobe and hold locations
    IntArray    HoldStrobeLocs;    	//strobe and hold locations(vector)
    int         NumIncrStrobes;    	//cached number of strobe and increment locations
    IntArray    IncrStrobeLocs;    	//strobe and increment locations(vector)
    int	    	NumSelectLocs; 		//number of select locations(for each id)
    Int2dArray   SelectLocs;  		//select locations, an array for each id - vector and segment number

    // following info is to deal with CPM reset
    int		CpmPid;			// the pattern lv pid
    int		PhysStartAddr;		// where in physical memory the pattern starts - useful for clearing
    int		PhysLength;		// how long in memory the pattern is - useful for clearing
    EVP_ExecutionMode ExecMode;		// in SVM or DVM mode?

public:
    //con/destructors
    EVD_DspSendPatternData();
    EVD_DspSendPatternData(const EVD_DspSendPatternData&);
    EVD_DspSendPatternData& operator=(const EVD_DspSendPatternData&);
    ~EVD_DspSendPatternData() {}

    //object support, I dont know if it is useful
    //pgid support
    void 	SetPgid(int pg);
    const 	EV_Pgid& GetPgid() const;
    boolean	PinsCompatible(const EV_Pgid &pg) const;
    boolean	PinsCompatible(const EVD_DspSendPatternData&) const;
    static boolean SamePinGroupName(int pg1, int pg2);

    void 	SetCpmPID(int cpmPid);
    const 	int GetCpmPID() const;

    //add strobe/select location. No incremental support yet
    void 	AddHoldStrobeLoc( int loc);
    int 	NumHoldStrobeLocs() const;
    int 	GetHoldStrobeLoc(int which) const;
    const IntArray& GetHoldStrobeLocs() const;

    void 	AddIncrStrobeLoc( int loc);
    int 	NumIncrStrobeLocs() const;
    int 	GetIncrStrobeLoc(int which) const;
    const IntArray& GetIncrStrobeLocs() const;

    void 	AddSelectLoc( int loc, int segNum );
    int 	GetNumSelectLocs() const; 
    int		GetSelectLocOffset(int which) const;
    int		GetSelectLocSegNum(int which) const;
    const Int2dArray &GetSelectLocs() const;

    void	SetStartPhysAddr(  int addr ) { PhysStartAddr = addr; }
    int		GetStartPhysAddr() const  { return PhysStartAddr; }
    void	SetPhysLength(  int len ) { PhysLength = len; }
    int		GetPhysLength() const  { return PhysLength; }
    void	SetExecMode( EVP_ExecutionMode mode ) { ExecMode = mode; }
    EVP_ExecutionMode	GetExecMode() const  { return ExecMode; }

    //get the current statistics of the data
    boolean IsEmpty() const;
    boolean NoHoldStrobes() const;
    boolean NoIncrStrobes() const;
    boolean NoSelects() const;
    
    //sort the vectors. Not sure if this is needed. In one pattern, it should be
    //guaranteed to be in order(if parse from beginning to end); in a thread, it
    //may just follow the pattern index and stuff together.
    //void Sort();

    //this function is used to check DVM mode error, make sure only one of two
    //continous vectors can have capture/end capture
    void CheckDVMError(DspSendCompilerErrMgr &errMgr);
    
    //for debug print
    void DebugDumpP(BaseStatusObj *parent, boolean show_label = FALSE,
                   FILE *fout = stderr, unsigned int indent = 0) const;
    void DebugDump(FILE *fout = stderr, int indent = 0) const;
};

//inline function definition
inline void EVD_DspSendPatternData::SetPgid(int pg)
{
    Pgid = pg;
}

inline const EV_Pgid& EVD_DspSendPatternData::GetPgid() const
{
    return Pgid;
}

inline void  EVD_DspSendPatternData::SetCpmPID(int cpmPid)  { CpmPid = cpmPid; }
inline const int EVD_DspSendPatternData::GetCpmPID( ) const {  return CpmPid;  }

//the rule is that the two pgid must have same pin group name. I'm not sure if
//each time a pin group is evaluated it will get a different pgid; if a pin
//group name(not expression) will be uniquely associated with a pgid, then we
//should just compare their pgid
inline boolean EVD_DspSendPatternData::
SamePinGroupName(int pg1, int pg2)
{
#if 0
    return (pg1 == pg2 ||
            strcmp(EV_NS(EV_Pgid(pg1).GetName()), EV_NS(EV_Pgid(pg2).GetName()) ) == 0);
#else
    return ( pg1 == pg2 );	// compare pin indices is good enough
#endif
}

inline boolean EVD_DspSendPatternData::
PinsCompatible(const EV_Pgid &pg) const
{
    return (SamePinGroupName((int)Pgid, (int)pg));
}

inline boolean EVD_DspSendPatternData::
PinsCompatible(const EVD_DspSendPatternData &other) const
{
    return (PinsCompatible(other.Pgid));
}

inline void EVD_DspSendPatternData::
AddHoldStrobeLoc(int loc)
{
    HoldStrobeLocs[NumHoldStrobes++] = loc;
}

inline int EVD_DspSendPatternData::
NumHoldStrobeLocs() const
{
    return NumHoldStrobes;
}

inline int EVD_DspSendPatternData::
GetHoldStrobeLoc(int which) const
{
    return (which < NumHoldStrobes) ? HoldStrobeLocs[which] : -1;
}

inline const IntArray& EVD_DspSendPatternData::
GetHoldStrobeLocs() const
{
    return HoldStrobeLocs;
}

inline void EVD_DspSendPatternData::
AddIncrStrobeLoc(int loc)
{
    IncrStrobeLocs[NumIncrStrobes++] = loc;
}

inline int EVD_DspSendPatternData::
NumIncrStrobeLocs() const
{
    return NumIncrStrobes;
}

inline int EVD_DspSendPatternData::
GetIncrStrobeLoc(int which) const
{
    return (which < NumIncrStrobes) ? IncrStrobeLocs[which] : -1;
}

inline const IntArray& EVD_DspSendPatternData::
GetIncrStrobeLocs() const
{
    return IncrStrobeLocs;
}

inline void EVD_DspSendPatternData::
AddSelectLoc(int loc, int segNum)
{
    SelectLocs[NumSelectLocs][0] = loc;
    SelectLocs[NumSelectLocs++][1] = segNum;
}

inline int EVD_DspSendPatternData::
GetNumSelectLocs() const
{
    return NumSelectLocs;
}

inline int EVD_DspSendPatternData::
GetSelectLocOffset(int which) const
{
    return SelectLocs[which][0];
}

inline int EVD_DspSendPatternData::
GetSelectLocSegNum(int which) const
{
    return SelectLocs[which][1];
}

inline const Int2dArray& EVD_DspSendPatternData::
GetSelectLocs() const
{
    return SelectLocs;
}

inline boolean EVD_DspSendPatternData::IsEmpty() const
{
    return (NoHoldStrobes() && NoIncrStrobes() && NoSelects());
}

inline boolean EVD_DspSendPatternData::NoHoldStrobes() const
{
    return (NumHoldStrobes == 0);
}

inline boolean EVD_DspSendPatternData::NoIncrStrobes() const
{
    return (NumIncrStrobes == 0);
}

inline boolean EVD_DspSendPatternData::NoSelects() const
{
    return (NumSelectLocs == 0);
}

// Local Variables:
// c-file-style: "ltx"
// End:
//
#endif

