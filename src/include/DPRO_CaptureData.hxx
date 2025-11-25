//////////////////////////////////////////////////////////////////////
//             Copyright 2001, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// DPRO_CaptureData.hxx  --  
//
// Revision history:
//   01/19/2001    yux      Created
//   03/26/2001    yux      Added bank switch stuff
//   02/12/2002    yux      Added stuff for VX4 tester. Note that the DPRO 3GL+ model
//                          was initially designed to be tester independent; but as
//                          the hardware architecture of VX4 digital DPRO is completely
//                          changed, we have to make this tester specific. This is not
//                          a nice situation but there's no better choice now.
//  02/20/2002     yux      Added GetCaptureSize()
//////////////////////////////////////////////////////////////////////
#ifndef DPRO_CAPTUREDATA_HXX
#define DPRO_CAPTUREDATA_HXX

//for download id
#ifndef DPRO_DOWNLOADNAME_HXX
#include <DPRO_DownloadName.hxx>
#endif


#ifndef BSO_HXX
#include <BaseSharedObject.hxx>
#endif

#ifndef BASE_STATUS_HXX
#include <BaseStatusObj.hxx>
#endif

#include <PrimitiveArrays.hxx>


#ifndef PIN_GROUP_ID_HXX
#include <Pgid.hxx>
#endif

//this class defines DPRO 3GL+ data, it has the following information
// 1. pgid: the actual pgid number is not that significant, what we care is the
//          pins and their order. This information is the "KEY" for a pattern
//          vector to be grouped into object of this class, either as strobe
//          location or download location.
// 2. Strobe locations: strobe is strobe, it has nothing to do with download,
//          all that matters is the pin group.i.e. different download id of a
//          pin group share the same strobe locations information
// 3. Download ids: this is a list of download id(EVD_DproDownloadNameId) that
//          represents the different downloads defined associated with the pin
//          group
// 4. Download locations: this is a 2D array, each 1D array represents the
//          download locations for one download id
// 5. parent: the parent object where this object is defined, typically it will
//          be PatternLV or EVO_Thread(or the sub-object: PSeq_loader)
//
//for speed reason, I'll use the download id as the index for download array too
class EVD_DproCaptureData : public BaseSharedObject
{
private:
    EV_Pgid         Pgid;          	//pin group defines for
    int		    CpmPid;		// the pattern lv pid
    int             NumStrobes;    	//cached number of strobes
    IntArray        StrobeLocs;    	//strobe locations(vector)
    int             DproSubMode;   	//DPRO_MODE1, DPRO_MODE2 or DPRO_MODE4
    ByteArray       CaptureMasks;  	//capture mask for each strobe vector, it should be
                                      	//same size as StrobeLocs member
    // following info is to deal with reset of CPM
    int		    PhysStartAddr;	// where in physical memory the pattern starts - useful for clearing
    int		    PhysLength;		// how long in memory the pattern is - useful for clearing
    IntArray        NumDownloadLocs;  	//number of download locations for each id. NOTE : only first used for VX4
    Int2dArray      DownloadLocs;  	//download locations, one array per id. NOTE : only first used for VX4
    EVP_ExecutionMode ExecMode;		// in SVM or DVM mode?
    
public:
    static const int MaxCaptureSize;
    
public:
    //con/destructors
    EVD_DproCaptureData();
    EVD_DproCaptureData(const EVD_DproCaptureData&);
    EVD_DproCaptureData& operator=(const EVD_DproCaptureData&);
    ~EVD_DproCaptureData() {}

    //object support, I dont know if it is useful
    //pgid support
    void SetPgid(int pg);
    const EV_Pgid& GetPgid() const;
    boolean PinsCompatible(const EV_Pgid &pg) const;
    boolean PinsCompatible(const EVD_DproCaptureData&) const;
    static boolean SamePinGroupName(int pg1, int pg2);

    void 	SetCpmPID(int cpmPid);
    const 	int GetCpmPID() const;

    //add strobe/download location. No incremental support yet
    void AddStrobeLoc(int loc);
    int NumStrobeLocs() const;
    int GetStrobeLoc(int which) const;
    const IntArray& GetStrobeLocs() const;

    void AddDownloadLoc( int loc );
    int  GetNumDownloadLocs( void );
    int  GetDownloadLoc( int which );
    IntArray &GetDownloadLocs( void );
    const Int2dArray &GetDownloadLocs() const;

    //DPRO submode and capture mask information for VX4 tester
    void SetDproSubMode(int mode);
    int GetDproSubMode( void ) const;
    //overload this function, this one should be used for efficiency
    void AddStrobeLoc(int loc, int mask);
    int  GetCaptureMask(int which) const;
    const ByteArray& GetCaptureMasks( void ) const;

    void  SetStartPhysAddr(  int addr ) { PhysStartAddr = addr; }
    int	  GetStartPhysAddr( void ) const  { return PhysStartAddr; }
    void  SetPhysLength(  int len ) { PhysLength = len; }
    int	  GetPhysLength( void ) const  { return PhysLength; }

    void  SetExecMode( EVP_ExecutionMode mode ) { ExecMode = mode; }
    EVP_ExecutionMode	GetExecMode( void ) const  { return ExecMode; }

    //get the current statistics of the data
    boolean IsEmpty() const;
    boolean NoStrobes() const;
    boolean NoDownloads() const;
    boolean NoBankSwitch() const;
    
    //sort the vectors. Not sure if this is needed. In one pattern, it should be
    //guaranteed to be in order(if parse from beginning to end); in a thread, it
    //may just follow the pattern index and stuff together.
    //void Sort();

    //this function is used to check DVM mode error, make sure only one of two
    //continous vectors can have capture/end capture
    void CheckDVMError(DproCompilerErrMgr &errMgr);

    //get the WORD size of this capture
    int GetCaptureSize() const;
    
    //for debug print
    void DebugDump(BaseStatusObj *parent = NULL, boolean show_label = FALSE,
                   FILE *fout = stderr, unsigned int indent = 0) const;

   //Add this function to avoid hiding-base-function warning for workshop 6.0
   void DebugDump(FILE *file = stderr, int indent = 0) const;
};

//inline function definition
inline void EVD_DproCaptureData::SetPgid(int pg)
    {
    Pgid = pg;
    }

inline const EV_Pgid& EVD_DproCaptureData::GetPgid() const
    {
    return Pgid;
    }

inline void  EVD_DproCaptureData::SetCpmPID(int cpmPid)  { CpmPid = cpmPid; }
inline const int EVD_DproCaptureData::GetCpmPID( ) const {  return CpmPid;  }

//the rule is that the two pgid must have same pin group name. Since a pin
//group name(not expression) will be uniquely associated with a pgid, we
//should just compare their pgid
inline boolean EVD_DproCaptureData::
SamePinGroupName(int pg1, int pg2)
    {
    return (pg1 == pg2);
    }

inline boolean EVD_DproCaptureData::
PinsCompatible(const EV_Pgid &pg) const
    {
    return (SamePinGroupName((int)Pgid, (int)pg));
    }

inline boolean EVD_DproCaptureData::
PinsCompatible(const EVD_DproCaptureData &other) const
    {
    return (PinsCompatible(other.Pgid));
    }

inline int EVD_DproCaptureData::
NumStrobeLocs() const
    {
    return NumStrobes;
    }

//for VX4 tester, add strobe location and add capture mask should always go together,
//for other type of testers, there's no need for capture mask.
inline void EVD_DproCaptureData::
AddStrobeLoc(int loc)
    {
    StrobeLocs[NumStrobes++] = loc;
    }

inline int EVD_DproCaptureData::
GetStrobeLoc(int which) const
    {
    return (which < NumStrobes) ? StrobeLocs[which] : -1;
    }
    
inline const IntArray& EVD_DproCaptureData::
GetStrobeLocs() const
    {
    return StrobeLocs;
    }

inline int EVD_DproCaptureData::
GetDproSubMode() const
    {
    return DproSubMode;
    }

inline void EVD_DproCaptureData::
SetDproSubMode(int mode)
    {
    DproSubMode = mode;
    }

//overload the normal function, use this one to add location and mask together
inline void EVD_DproCaptureData::
AddStrobeLoc(int loc, int mask)
    {
    StrobeLocs[NumStrobes] = loc;
    CaptureMasks[NumStrobes++] = (int8)mask;
    }

inline int EVD_DproCaptureData::
GetCaptureMask(int which) const
    {
    return (which < NumStrobes) ? CaptureMasks[which] : -1;
    }

inline const ByteArray& EVD_DproCaptureData::
GetCaptureMasks() const
    {
    return CaptureMasks;
    }

    // VX4 just uses the first entry of the arrays
inline void EVD_DproCaptureData::
AddDownloadLoc( int loc )
    {
    DownloadLocs[ 0 ][NumDownloadLocs[ 0 ]++] = loc;
    }

inline int EVD_DproCaptureData::
GetNumDownloadLocs( void )
    {
    return NumDownloadLocs[ 0 ];
    }

inline int EVD_DproCaptureData::
GetDownloadLoc( int which )
    {
    return DownloadLocs[ 0 ][ which ];
    }

inline IntArray& EVD_DproCaptureData::
GetDownloadLocs( void )
    {
    return DownloadLocs[ 0 ];
    }

inline const Int2dArray& EVD_DproCaptureData::
GetDownloadLocs( void ) const
    {
    return DownloadLocs;
    }

inline boolean EVD_DproCaptureData::IsEmpty() const
    {
    return (NoStrobes() && NoDownloads());
    }


inline boolean EVD_DproCaptureData::NoStrobes() const
    {
    return (NumStrobes == 0);
    }

inline boolean EVD_DproCaptureData::NoDownloads() const
    {
    return (NumDownloadLocs.LargestDefined() == -1);
    }

inline int EVD_DproCaptureData::GetCaptureSize() const
    {
    return Pgid.NumPins(); //each pin use 1 bit of the WORD
    }

                    
// Local Variables:
// c-file-style: "ltx"
// End:
//
#endif

