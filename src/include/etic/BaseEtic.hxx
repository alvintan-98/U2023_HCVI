//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Don Organ & Mei-Mei Su
// Module: BaseEtic.hxx
// Created: November 3, 1994
// Description:
// Usage:
//     ETIC_DECLARATIONS(etic_class)
//     ETIC_DEFINITIONS(etic_class)
//     NEW_ETIC(ptr, type, args)
//     EXECUTE_ETIC(ptr, syncronous)
//
// HISTORY:
// JWY 06-09-95 add param checking
// JWY 06-15-95 ParamCheck() is non-const in order to return the right
//              return-type for the calling rtls
//    10-30-95  vas  Revised for D100 multiple TPAs
//    12-08-95  vas  Revised COPY_ETIC_DATA for single upper TPA usage
//    04-19-96  vas  Corrected ETIC_NEED_PARAM_CHECK macro (SPR LTXtr05846)
//    08-14-95  vas  Revised two value parameter checking (SPR LTXtr07392)
//    07-15-97  rst  Adding virtual function for accessing LocalEticName.
//    09-03-97  vas  Revised SubmitEtic parameter to eliminate compiler warning (SPR LTXtr12897)
//    07-31-97  MWS  Remove `#ifdef S_TPA #else' code.
//                   Remove unneeded S_TPA #defines.
//    08-29-97  Niro Added new fields MinParamCheckLimit, MaxParamCheckLimit,
//                   and ParamCheckRegister to keep track of actual limits
//                   used during parameter check for each register. Also
//                   added public access methods SetParamCheckLimit(...)
//                   and GetParamCheckLimit(...) to manipulate them.
//    12-10-98  rst  Adding EV_TriggerSet* etic_class::TriggerSet = NULL into
//                   the macro of ETIC_DEFINITIONS(etic_class) of
//                   PHASE_EXEC_LIB.  This is added so creating a new etic will
//                   be easier on the engineer.
//    09-10-03  glm  Added support for validate functions

#if !defined(BASEETIC_HXX)
#define BASEETIC_HXX
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <tpa.h>
#include <packet.h>
#include <etic/MinorId.hxx>
#include <Multi_Float.hxx>
#include <Multi_Boolean.hxx>
#include <Pgid.hxx>
#include <Multisite.hxx>
#include <rtls_bit_codes.h>

#if !defined(TPA)
// Undefine the following because they should not be
// used if etics are used.
// #undef EV_RESULT_PINS
// #undef EV_RESULT_ATTR
// #undef EV_SET_RESULT_ATTR
// #undef EV_RESULT_FLOAT
// #undef EV_RESULT_INT
// #undef EV_RESULT_SIZE
// #undef EV_PATTERN_COUNT
// #undef EV_PATTERN_PID
// #undef EV_PATTERN_OFFS
// #undef EV_FAIL_WORD

#include <trigger.hxx>
#include <etic/SubmitEtic.hxx>
#include <etic/EVe_ExecRecord.hxx>

#else
#include <hwp.h>
#endif

#if !defined(TPA)
#define ETIC_IN_NORMAL_MODE() \
(EVe_BaseEtic::GetEticMode()==EVe_BaseEtic::NORMAL)
#endif

enum Action_E
{
   DONT_USE_THIS_ENUM
   // This enumeration is here to deal with a bug in the c++ compiler that won't
   // let multiple classes have the same nested enumeration without a global one
   // of the same same. As soon as this problem is solved (probably by using a
   // different c++ compiler like version 4.0), this declaration will be
   // removed.
};

//JWY 6-15-95 macro for testprogram parma_check_flag
// The following rules are required to activate the parameter checking:
// 1. The paramcheck flag is on in Operator Tool(EV_CURTP->GetParamCheck()).
// 2. A global(static) variable(ParamCheckFlag) in EVe_BaseEtic is ON.
#define ETIC_NEED_PARAM_CHECK()                         \
(((EV_CURTP->GetParamCheck()==PARAM_NORMAL)   ||        \
  (EV_CURTP->GetParamCheck()==PARAM_FORCE_ON) ||        \
  (EV_CURTP->GetParamCheck()==PARAM_EXTENSIVE)) &&      \
 GetParamCheckFlag())

extern const ev_multi_float _AR_;
extern const ev_multi_float _NC_;
extern const ev_multi_float _BV_;
extern const ev_multi_float _AV_;
extern const ev_multi_float _NV_;
extern const ev_multi_int32 _NV_I_;

/***************************************************************************
			class EVe_BaseEtic
 ***************************************************************************/

const int ETIC_NAME_LENGTH = 40;
const int EXEC_LIMIT_BEFORE_RELOCATE = 250;

// ETIC_DECLARATIONS is a macro which expands to the
// special declarations that are required to be in all
// derived classes. It should be the last thing in the
// class declaration. Note that the final semi-colon is
// missing. 
#if defined(TPA)
#define ETIC_DECLARATIONS(etic_class)                   \
   public:                                              \
      static EV_TriggerSet* TriggerSet;                 \
      static int TPA_EticId;                            \
      const char* static_etic_name();            \
      static const char *LocalEticName;			\
      static void Exec(EVe_BaseEtic* base_etic);        \
   protected:						\
      ~etic_class();                                    \
   private:                                             \
      virtual EV_TriggerSet* GetTriggerSet() const;     \
      virtual void Execute();                                   \
      int& StaticEticId();                              \
      etic_class* EticPtr[MAX_TPA];                     \
      etic_class();                                     \
      etic_class(const etic_class&);                    \
      const etic_class& operator=(const etic_class&);
#else
#define ETIC_DECLARATIONS(etic_class)                   \
   public:                                              \
      static EV_TriggerSet* TriggerSet;                 \
      static int TPA_EticId;                            \
      const char* static_etic_name();            \
      static const char *LocalEticName;			\
      static void Exec(EVe_BaseEtic* base_etic);        \
   protected:						\
      ~etic_class();                                    \
   private:                                             \
      virtual EV_TriggerSet* GetTriggerSet() const;     \
      virtual void Execute();                                   \
      int& StaticEticId();                              \
      etic_class* EticPtr[MAX_TPA];                     \
      etic_class();                                     \
      etic_class(const etic_class&);                    \
      const etic_class& operator=(const etic_class&);	\
      static const EVe_SubmitEtic Submit
#endif


// ETIC_DEFINITIONS defines all of the things that it
// can for the derived class (Note that Execute() on the
// TPA is not defined as this will be different for
// every derived etic)
#if defined(TPA)
#define ETIC_DEFINITIONS(etic_class)                                            \
void etic_class::                                                               \
Exec(EVe_BaseEtic *base_ptr)                                                    \
{                                                                               \
}                                                                               \
int& etic_class::                                                               \
StaticEticId()                                                                  \
{                                                                               \
   return TPA_EticId;                                                           \
}                                                                               \
                                                                                \
                                                                                \
int etic_class::TPA_EticId = EVe_BaseEtic::RegisterETIC(etic_class::LocalEticName, Exec)
#else  // if TPA

#define ETIC_DEFINITIONS(etic_class)                                            \
EV_TriggerSet* etic_class::                                                     \
GetTriggerSet() const                                                           \
{                                                                               \
    return TriggerSet;                                                          \
}                                                                               \
EV_TriggerSet* etic_class::TriggerSet = NULL;                                   \
const char *etic_class::LocalEticName = #etic_class;                            \
const char* etic_class::static_etic_name()                                      \
{                                                                               \
   return LocalEticName;                                                        \
}                                                                               \
const EVe_SubmitEtic etic_class::Submit(etic_class::LocalEticName, (const EV_TriggerSet*&) etic_class::TriggerSet)       \

#endif // if TPA

#if defined(TPA)
#define NEW_ETIC(ptr, type, args)               \
    type __LOCAL_ETIC__ args;                   \
    type* ptr = &__LOCAL_ETIC__
#else
#define NEW_ETIC(ptr, type, args)               \
    type* ptr = new type args
#endif

#if defined(TPA)
#define EXECUTE_ETIC(ptr, syncronous)           \
    ptr->Execute()
#else
#define EXECUTE_ETIC(ptr, syncronous)           \
    ptr->DoRPC(syncronous)
#endif

#if !defined(TPA)
#define COPY_ETIC_DATA(etic_class)		\
	EticPtr[0] = (etic_class *) GetEticPtr(0);
#else
#define COPY_ETIC_DATA(etic_class)
#endif

#if defined(TPA)
#define SET_TPA_IDS(pgid)
#define SET_TPAS_PER_SITE(pgid)
#else
#define SET_TPA_IDS(pgid) TpaIds = TPA_0;
#define SET_TPAS_PER_SITE(pgid) TPAsPerSite = (int)TPA_0;
#endif


class EVe_BaseEtic;
typedef void (*(Etic_ExecFunction)) (EVe_BaseEtic *);
    
class EVe_BaseEtic
{

   public:
      EVe_BaseEtic(int Id, const char* EticName, const char* file, int,
                   const ev_MinorId& minor_id);

      static void* operator new(size_t, void *fifo=NULL);
      // allocates memory in FIFO (if NULL, then the default fifo is used).
      static void* operator new(size_t, size_t extra_memory, void* fifo = NULL);
      enum EticStatusBits
      // Bit field enumeration used for communications between the TPA and TC
      // versions of the Etic
      {
         NoStatus       = 0x0,
         RecordLastTest = 0x1,
         RecordLastDlog = 0x2,
         DuringLastTest = 0x4,  // Set by EVe_LastTest
         RelocateEtic   = 0x8,  // The same LastEtic has been relocated in the fifo
         DuringDlog     = 0x10, // The etic is executed to collect fail information
         ResetLastTest  = 0x20, // Run the last test again the reset the device
         DlogNormal     = 0x100,
         DlogFails      = 0x200,
         DlogWF         = 0x400,
         DlogAll        = 0x800,
         ParamError     = 0x1000, //JWY, set when there ever exists an error in ParamCheck()
         InternalEtic   = 0x2000,
         ForceDlog      = 0x4000, // forces dlog to be turned on even during last test.
         BlockCpmu	= 0x8000, // Set if DPS1 is being used as PS and not CPMU to inhibit CPMU action
	 SetupChanging  = 0x10000,	// Identifies to LastTest usage that it needs to fully resolve
	 LastTestSetup  = 0x20000,  // Set by the TPA after updating EticStatus in SetupLastTest()
	 ForceAsynchronous = 0x40000,
	 AlwaysExecute  = 0x80000
      };
      virtual boolean ParamCheck() const;
      // Check the value of all of the etic's members to make sure they're
      // valid. The default implementation is to return TRUE without any
      // checking being done.
      virtual void FormatBreakBefore(char *buf, int buflen) const;
      virtual void FormatBreakAfter(char* buf, int buflen) const;
      // Format information that will be displayed in the breakpoint
      // popup. These are called by BreakBefore() and BreakAfter() respectively
      // (see below), and put their message into the buffer that's passed
      // in. This is to enable the buffer being on the stack so that these
      // routines can be entered recursively.
      //
      // this routine is overridden in the derived class if the tc_driver_comm interface
      // is used to communicate driver calls between TPA and TC
      // NOTE: 5/2005 W. Brune -removed this feature
      virtual void TraceBefore(FILE *file) const;
      virtual void TraceAfter(FILE *file) const;
      // Output a message to the passed in file. The file is passed in so that
      // the implementers do not need to know which FILE enVision expects
      // tracing to be output to.
      virtual void DataLog(FILE* file = stderr, int mode =0) const;
      // Old way is combined with TraceCallBack - should this change?

      virtual void UpdateTestSummary() const;
      // Update the per-test summary statistics

      virtual EV_TriggerSet* GetTriggerSet() const = 0;
      void TriggerBefore() const;
      // Interrogate the before trigger flags and invoke the above Before
      // actions as needed
      void TriggerAfter() const;
      // Interrogate the after trigger flags and invoke the above After actions
      // as needed
      virtual void TriggerBeforeHook() const;
      virtual void TriggerAfterHook() const;
      // Call these before any trigger operations. This gives the etic
      // implementor the ability to add functionality to the TriggerBefore() and
      // TriggerAfter() functions.
      virtual void LastTestHook() const;
      // This get's called before the LastTest DoTest to allow processing of
      // potential variant setups to tests.
      virtual void BreakAfterHook() const;
      // Call this before any break operations. This gives the etic implementor
      // the ability to add functionality to the BreakAfter() function.
 
      virtual boolean tc_driver_active() const;

      virtual ev_RTLS_types EticType() const;
      virtual boolean RecordAsLastTest() const;
      // The default implementation of this is to return TRUE if EticType() is
      // EVr_RTLS_TEST. This allows an etic to override whether or not it should
      // be viewed in the 'LastTest' context (e.g. EVe_TestInt, and
      // EVe_TestFloat override this to always return FALSE).
      virtual boolean AllSitesPassed () const;
      // check result of all active sites, return TRUE if all active sites
      // passed.
      virtual void DebugDump(FILE*fout=stderr,unsigned int indent=0,
                             const char*section = NULL) const;
#if defined(TPA)
      static int RegisterETIC(const char *RtlsName,  void (*Exec)(EVe_BaseEtic *));


      static void DumpEticFunctionTable();
      static void SetSOC (int);
      static void SetIFC (int);
      static void SetVXTOC (int);
      static void SetNeedExecPrep (boolean);
#else
      enum EticMode
      // Used during parameter checking to gate how errors are processed.
      {
         NORMAL,
         SEARCH,
         PLOT,
         MARGIN          // JWY:
      };
      // Below are various routines which used to be implemented by the rtls_id
      // class.

      //JWY Add constraints checking
      static float GetConstraint(reg_names reg, float value, const EV_Pgid&
                                 pin_def);
      static float CheckForConstraint(reg_names reg, float value, const EV_Pgid& pin_def);
    
      // The following routines are here to support the parameter check virtual
      // functions.
      static boolean BadParameter(reg_names reg, int value, const EV_Pgid&
                                  pin_def);
      static boolean BadParameter(reg_names reg, float value, const EV_Pgid&
                                  pin_def);
      //JWY: return-type changes from multi-boolean to boolean
      static boolean BadParameter(reg_names reg,
                                  const ev_multi_float& value,
                                  const EV_Pgid& pin_def);
      static boolean BadParameter(reg_names reg1,
                                  float value1,
                                  reg_names reg2,
                                  float value2,
                                  float offset,
                                  const EV_Pgid& pin_def,
                                  ev_RTLS_check_mode mode);
      static boolean BadParameter(reg_names reg1,
                                  const ev_multi_float& value1,
                                  reg_names reg2,
                                  float value2,
                                  float offset,
                                  const EV_Pgid& pin_def,
                                  ev_RTLS_check_mode mode);

      static boolean BadParameter(reg_names reg1,
                                  const ev_multi_float& value1,
                                  reg_names reg2,
                                  const ev_multi_float& value2,
                                  float offset,
                                  const EV_Pgid& pin_def,
                                  ev_RTLS_check_mode mode);
      static void ProcessError(reg_names reg,
                               int value,
                               const EV_Pgid& pin_def,
                               tr_error_codes_t error,
                               ev_SiteNumber site = 0);
      static void ProcessError(reg_names reg,
                               float value,
                               const EV_Pgid& pin_def,

                               tr_error_codes_t error,
                               ev_SiteNumber site = 0);
      static void ProcessError(reg_names reg1,
                               float value1,
                               reg_names reg2,
                               float value2,
                               float offset,
                               const EV_Pgid& pin_def,
                               tr_error_codes_t error);

      static EVe_BaseEtic::EticMode GetEticMode();
      static void SetParamCheckFlag(boolean flag);
      static boolean GetParamCheckFlag();
      static void SetParamCheckFail(boolean flag);
      // End ParamCheck support


      // The default action of FormatBreakAfter() is to call
      // FormatBreakBefore(), whose default action is to put
      // the name of the Etic in the buffer.
      void BreakBefore() const;
      void BreakAfter() const;
      // These are what is called by TriggerBefore() and TriggerAfter() when the
      // BREAK trigger is set. These call their respective format routines and
      // pass the results to EV_Breakpoint. This is done so that the
      // implementers of of the formatting routines don't need to know the
      // details of how to invoke breakpoints in envision.
      //
      // Note these should not be reimplemented by the derived
      // classes. 
      boolean PackTraceBuffer(char *s1, char *s2, const char *s3, int buflen = 32768) const; // Added buflen as parameter with a default value so that the length of s1 can be passed to maintain the buffer within memory bounds
      const ev_multi_boolean& GetResult() const;
      // This is the external interface to getting results from the etics. It is
      // essentially a wrapper around the virtual i_GetResult() function (see
      // below). It checks the global override bits to see if we should override
      // failures in test etics, and if so, returns all sites TRUE, otherwise it
      // calls i_GetResult().



      static void DataLogLastTest();
      static float ResultFloat(EV_Pgid, ev_SiteNumber);
      static void ResultFloat(EV_Pgid, ev_multi_float& result);




      // 082997, Niro : Added static public methods to set and get
      //                parameter check limit value.
      //                SPR : LTXtr08276
      static void SetParamCheckLimit(tr_float_t, tr_float_t, reg_names *);
      static void GetParamCheckLimit(tr_float_t &, tr_float_t &, reg_names *);
#endif

      void DoRPC(boolean synchronous);
      // This needs to be valid on both the tc and the tpa. On the tc it works
      // with the fifo to get the etic executed. On the tpa (although it is a
      // misnomer), it simply executes the Execute member function and returns.
      EVe_BaseEtic::EticStatusBits GetEticStatus () const;
      void SetStatusBits (int bits);
      void ResetStatusBits (int bits);
      EVe_BaseEtic* GetEticPtr (int)       { return this; };
      virtual const char* static_etic_name() = 0;
      virtual int& StaticEticId() = 0;
      // this is only valid on the machine in which the object is created, but
      // the declaration is needed on all machines to ensure that the sizes of
      // the classes (i.e. the vtbl member) are aligned properly.
      void LocalDebugDump(FILE*fout=stderr,unsigned int indent=0,
                          const char*section = NULL) const;
      void dbx_DebugDump() const;

      void *GetFifo (int tpa_id);
      packet_t *GetTCPacketAddr (int tpa_id);

      const char* GetFile() const;
      int GetLine() const;
      void UpdateLastDlogTest() const;

      static void operator delete(void*);
   protected:
      void SetupLastTest();
      // If we're on the TC, Check for the type of the etic and if its a
      // EVr_RTLS_TEST type then set RecordLastTest bit and LastTest to 'this'
      //
      // If we're on the tpa, then if RecordLastTest is set, then
      // set LastTest to 'this'
      static EVe_BaseEtic* LastTest;
      // This is set up by any derived etic classes that are test etics. It
      // exists both on the TC and the TPA. It is set on the TC in the
      // functional interface, and on the TPA by the Execute() member
      // function. It's used by the EVe_LastTest etic for executing the last
      // test.
      static EVe_BaseEtic* LastDlogTest;
      // This points to the last Etic that collected datalog data for TC
      // consumption. It is used by the ResultXXX virtual methods to find the
      // data.
      static int32 ExecCount;
      static int32 LastTestExecCountSnapShot;

      virtual void Execute();

#if defined(TPA)
      static boolean InLastTestExec;
      // This indicates to the etic being executed whether or not it is a true
      // and full execution, or only a TPA resident execution
      static int SOCValue;
      // This stores the value of Stop On Count during variances
      static int IFCValue;
      // This stores the value of Ignore Fail Count during variances
      static int VXTOCValue;
      // This stores the value of VxTrigger On Count during variances
      static boolean NeedExecPrep;
      // This indicates to the etic, whether it need to unconditionally call
      // ExecPrep() of the TPA resident part of PatternExec object, because
      // one of the parameter which it depends/programs has changed since last
      // setup (at present it tracks changes to SOCValue, IFCValue & VXTOCValue)
#endif  // !TPA
      virtual EV_Pgid i_ResultPins(int) const;
      virtual boolean i_ResultAttr(EV_Pgid, ev_SiteNumber) const;
      virtual void i_ResultAttr(EV_Pgid, ev_multi_boolean&) const;
      virtual void i_SetResultAttr(EV_Pgid, ev_SiteNumber, int);
      virtual float i_ResultFloat(EV_Pgid, ev_SiteNumber) const;
      virtual void i_ResultFloat(EV_Pgid, ev_multi_float&) const;
      virtual int i_ResultInt(EV_Pgid, ev_SiteNumber) const;
      virtual void i_ResultInt(EV_Pgid, ev_multi_int32&) const;
      virtual int i_ResultSize() const;
      virtual int i_PatternCount(ev_RTLS_tc_counter_type, ev_SiteNumber site = 1) const;
      virtual int i_PatternPid(ev_RTLS_pattern_type, ev_SiteNumber site = 1) const;
      virtual int i_PatternOffs(ev_RTLS_pattern_type, ev_SiteNumber site = 1) const;
      virtual int i_ScanRegNum(ev_SiteNumber site = 1) const;
      virtual int i_ScanBitNum(ev_SiteNumber site = 1) const;
      virtual int i_FailWord(ev_SiteNumber site = 1) const;
	// operator delete has moved to public zone to prevent visibility error
	// messages generated by GCC 4.3 and higher
      //static void operator delete(void*);
      // operator delete is not implemented
   private:
      volatile int EticId;
      // identifying number given to this by the TPA. When the TPA is restarted,
      // the TC needs to mark these numbers invalid.
      char EticName[ETIC_NAME_LENGTH];
      // String name of this Etic. Used by the TPA to initiallize the EticId.

      // Following are data specific to the TC and may not be valid on the TPA
      packet_t* TCPacketAddr[MAX_TPA];
      void* ThisFifo[MAX_TPA];
      EVe_BaseEtic* EticPtr[MAX_TPA];
      const char* File;
      int Line;
      ev_MinorId MinorId;
      // Flag used to tell the TC when the TPA have processed a call.
      volatile int32 CompletedTransactionCount;
      // Set by the TPA at the conclusion of execution
      EticStatusBits EticStatus;
 
      // Saved minorId to be used for Updating Test Summary Information
      int CachedMinorId;

public:
private:
      virtual void SetResult(boolean);
      // Used by the datalogging code to force results to be a certain
      // value. The default implementation is to do nothing.
      virtual const ev_multi_boolean& i_GetResult() const;

      // returns the last test result, TRUE by default. Note that this needs to
      // be implemented by all test etics.
      //FALSE implies no error, TRUE implies error encounter
      virtual boolean GetSyncronousExecFlag();
      // Returns whether or not a given etic executes syncronously. Defaults to
      // TRUE if the etic type is test and FALSE otherwise. This can be
      // overridden by each etic as needed.

      virtual void Reset();
      virtual void UpdateCache(int section_id);
      virtual void UpdateFromCache(int section_id);

      // 082997, Niro : Added static global variable's used to store
      //                parameter check limit value. Also added public method
      //                to set and get these parameter values.
      //                SPR : LTXtr08276
#if !defined(TPA)
      static EticMode Mode;
      static boolean ParamCheckFlag;
      static boolean ParamCheckFail;
      static tr_float_t MinParamCheckLimit;
      static tr_float_t MaxParamCheckLimit;
      static reg_names  ParamCheckRegister;
      static VIntArray  FailingPats[ev_MaxSite];	/* Holds PID of failing patterns from 
							   last pattern execution */
      static int	NumFailingPats[ev_MaxSite];	/* number in the array */
      static int LastExecMode;

      // The following fields/functions are used in phased execution of etics.
      static VInt2dArray CachedEtics;  /* Holds the cached etics for all the sections of a CCTest */

      
#endif

      // The following are not implemented
      EVe_BaseEtic();
      EVe_BaseEtic(const EVe_BaseEtic&);
      const EVe_BaseEtic& operator=(const EVe_BaseEtic&);

public:


};

#if !defined(TPA)
// prototypes to support validate functions
tr_error_codes_t BadParamIntChecking(reg_names reg,
                                     int value,
                                     const EV_Pgid& pin_def);

tr_error_codes_t BadParamFloatChecking(reg_names reg,
                                       float value,
                                       const EV_Pgid& pin_def);

tr_error_codes_t BadParam2RegChecking(reg_names,
                                      float value1,
                                      reg_names,
                                      float value2,
                                      float offset,
                                      const EV_Pgid&,
                                      ev_RTLS_check_mode mode);
#endif

void SetUpSiteName(char* site_name,ev_SiteNumber site);

// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
#endif
