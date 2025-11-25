#ifndef BASE_STATUS_HXX
#define BASE_STATUS_HXX

#include <set>
#include <BaseTypedObject.hxx>
#include <expr.hxx>

#include <array_typedefs.hxx>


/******************************************************************************

     SourceFile Location: 4gl/class/symtab/BaseStatusObj.cxx

*******************************************************************************/

// argument of cache file virtual function InitTPCache__vtl
enum evc_prog_reset_t
{
    EVCByPassTPA,     //default argument
    EVCResetTPA
};

// Definition is in 4gl/class/symtab/TestProg.cxx
int is_site_enabled( void ); // to check if there is a site to be executed.

class BaseStatusObj;
class IPC_MSG;


class BaseSymbol;
class EVO_StatusData
{
  public:
    enum StatusDataType
    // There should be a one to one correspondence between members of this
    // enumeration, and the classes that are derived from this class. Each enum
    // guarantees a unique set of data to be found in the derived class 
    {
	CFormatStatusData,
        // For changes in CycleFormat
	SuperPatternStatusData,
        // For changes in SuperPattern
	PatternStatusData,
        // For changes in pattern
	PatSeqStatusData,
        // For changes in Pattern Sequence
	SubObjChange,
        // Used by the EVO_NullSymbol, when it comes into existence, it calls
        // SetAncChange passing in a data packet that contains a reference to
        // itself, and a reference to the object that was deleted. This way, the
        // parent object can go look at its children and find the one whose
        // reference has gone away, and change the reference to the
        // EVO_NullSymbol 
	WFTableStatusData,
        // for changes in EVO_WFTable
	LVPatternStatusData,
        // for changes in PatternLV
	PatGroupStatusData,
        // for changes in EVP_PatternGroup
	ThreadStatusData,
        // for changes in EVO_Thread
	ExpressionStatusData,
        // for changes in Expr
	TIPatStatusData,
        // for changes in TIPattern
	WFTidStatusData,
        // for changes in WFTid
	CachePathStatusChange,
        // for cache path changes in base sym
	MemDescrStatusData,
        // for change in the internal of the memory descriptor object used in apg patternlv.
	SignalHeaderStatusData,
        // for changes in SignalHeader object.
	AliasMapStatusData,
        // for changes in AliasMap object.
	TimeSetStatusData,    // for changes in TimeSet object.
    DeviceSetupStatusData,   // for changes in UNO_DeviceSetup
	UnknownDataType
    };

    EVO_StatusData(StatusDataType type)	:	Type(type) {} ;
    virtual ~EVO_StatusData();

    StatusDataType GetType() const { return Type; }
    virtual const BaseSymbol *GetOldSymbol() { return 0; }
    virtual boolean ProcessUniqAncestors () { return FALSE; }
  private:
    StatusDataType Type;

    EVO_StatusData();
};

class EVO_Status
{
  public:
    enum ChangeEnum
    {
	Changed	= 0x1,
        // A nested object has made some type of a change that will require
        // analysis by objects that reference it (for example, an expression was
        // changed by a user).
        //
        // Flags to indicate the type of change. These
        // flags are not interpreted by this class, but by the enVision objects
        // that contains this class. They are optional (the Changed flag can be
        // set without setting any of these), But these should not be set
        // without also setting the Changed flag.
	ChangedExprValue = 0x2,
        // Only the value changed
	ChangedExpr	 = 0x4,
        // Something more significant than the value changed. May have changed
        // from RTI to RTV or vice-versa, or maybe the type changed. Must redo
        // any optimizations based on knowledge of the expressions. 
	ChangedExprEquation = 0x8,
        // The above ChangedExpr status is used by the expression to notify the
	// parent at the start of a parse. This new ChangedExprEquation is used
	// at the end of the parse only if the expression equation changed. 
	ChangedPwid   = 0x10,
	DeletedSubObj = 0x20,
        // A sub-object has been deleted.e.g. CycleFormat belonging to a
        // ZipperTable. 
	ChangedSubObj = 0x40,
        // A sub-object has changed
        ChangedCalSetup = 0x80,
        // Something changed in the context that might invalidate the
        // calibration setup. This should force a recheck on the setup. 
	RenameSubObj    = 0x0100,
	// A sub-object's name has been changed.
	ChangedSegmentSet = 0x200,
	// A sub-object's segment composition has been changed.

	LockNullObjAncList = 0x400,
	// When this flag is set the AddAncestor and DelAncestor calls will return
	// immeadiately if the object is a EVO_NullSymbol.

	ChangedExprDisplayUnits = 0x800
        // The expression's display units have been changed.

    };

    enum ErrEnum
    {
	MissingValue = 0x01,	
	IllegalValue = 0x2,
        // An expression has a valid formula but results to an illegal
        // value. Normally this means the value is out-of-range (e.g. 6V on a 5V
        // range). 
	SyntaxError = 0x4,
        // An expression has an invalid formula. This includes expressions that
        // resolve to a different type than expected. 
	NotResolved = 0x8,
        // There is a reference to a non-existant object or expression.
	Resource = 0x10
        // A required resource is not available.
    };

    enum OptEnum
    // OPTIMIZATIONS. enVision supports multiple levels of optimization. The
    // specific optimizations may be tester specific, although enVision should
    // be able to handle multiple levels of optimization in a generic manner. In
    // all cases, Optimization level 0 does not require that any optimization
    // has been performed. Runnable may a higher level of optimization (any
    // required "load-time" operations have been performed - primarily this
    // means that patterns have been loaded, however, anything that is loadable
    // on demand does not have to be loaded for the object to be considered
    // runnable). Note: that runnable also assumes there are no errors
    // (AllErrors is 0). Note: specifically, an object does NOT have to be
    // Complete - we must support the execution of partial objects during
    // program creation and in engineering analysis. Not all optimizations may
    // be applicable to all objects. An implementation may or may not require
    // that lower level optimizations be preformated before higher level
    // optimizations. 
    {
	Optimized0 = 0x1, // Runable
	Optimized1 = 0x2, // StoredStated
	Optimized2 = 0x4, // Delta Stated
	Optimized3 = 0x8,
	Optimized4 = 0x10
    };

    enum CompEnum
    {
	Complete = 0x1
        // Indicates that all information that is necessary to describe A device
        // for test is present in this object and its sub-objects 
    };

    enum AltEnum
    // This is a set of bits the indicates that other status bits above are out
    // of date and need to be re-established. For instance: an expr changes
    // value in a Levels object to an illegal value. The dependent objects (Test
    // object) Err bits are set with IllegalValue. The expr changes value again
    // to a legal value. At this point, the IllegalValue bit cannot be removed
    // from the dependent objects because other values in them could be
    // IllegalValue. Therefore, the Err bit is set in the AltStatus to indicate
    // that the object needs to check all of its sub-objects to find out if they
    // are ALL OK, and then reset its own IllegalValue bit 
    {
	Change	= 0x1, // The ChangeStatus is out of date
	Err	= 0x2, // The ErrStatus is out of date
	Opt	= 0x4, // The OptStatus is out of date
	Comp	= 0x8, // The CompStatus is out of date
	Visited	= 0x10, // Used to break cycles

	HWOutOfDate = 0x40	// Used to identify that the object has changed in respect to HW.
    };
  public:
    const EVO_Status &operator=(const EVO_Status &);
    EVO_Status operator+(const EVO_Status &);
    const EVO_Status &operator+=(const EVO_Status &);

    void Set(const EVO_Status &status);
    void Reset(const EVO_Status &status);
	
    void SetChangeBit(const EVO_Status &status);
    void ResetChangeBit(const EVO_Status &status);
    boolean IsChangeBitSet(const EVO_Status &status) const;

    void SetErrBit(const EVO_Status &status);
    void ResetErrBit(const EVO_Status &status);
    boolean IsErrBitSet(const EVO_Status &status) const;

    void SetOptBit(const EVO_Status &status);
    void ResetOptBit(const EVO_Status &status);
    boolean IsOptBitSet(const EVO_Status &status) const;

    void SetCompBit(const EVO_Status &status);
    void ResetCompBit(const EVO_Status &status);
    boolean IsCompBitSet(const EVO_Status &status) const;

    void SetAltBit(const EVO_Status &status);
    void ResetAltBit(const EVO_Status &status);
    boolean IsAltBitSet(const EVO_Status &status) const;
    void SetHWOutOfDate () const	{ ((EVO_Status *) this) -> AltStatus |= HWOutOfDate; };
    void ResetHWOutOfDate () const	{ ((EVO_Status *) this) -> AltStatus &= ~HWOutOfDate; };
    boolean IsHWOutOfDate () const	{ return boolean ((AltStatus & HWOutOfDate) == HWOutOfDate); };


    EVO_Status() :
      ChangeStatus(0x0), ErrStatus(0x0), 
      OptStatus(0x0), CompStatus(0x0), AltStatus(0x0)
    {}

    EVO_Status(const EVO_Status &status) :
      ChangeStatus(status.ChangeStatus), ErrStatus(status.ErrStatus), 
      OptStatus(status.OptStatus), CompStatus(status.CompStatus),
      AltStatus(status.AltStatus)
    {}

    EVO_Status(ChangeEnum status) : 
      ChangeStatus(status), ErrStatus(0x0), 
      OptStatus(0x0), CompStatus(0x0), AltStatus(0x0)
    {}
    EVO_Status(ErrEnum status) :
      ChangeStatus(0x0), ErrStatus(status), 
      OptStatus(0x0), CompStatus(0x0), AltStatus(0x0)
    {}
    EVO_Status(OptEnum status) :
      ChangeStatus(0x0), ErrStatus(0x0), 
      OptStatus(status), CompStatus(0x0), AltStatus(0x0)
    {}
    EVO_Status(CompEnum status) :
      ChangeStatus(0x0), ErrStatus(0x0), 
      OptStatus(status), CompStatus(status), AltStatus(0x0)
    {}
    EVO_Status(AltEnum status) :
      ChangeStatus(0x0), ErrStatus(0x0), 
      OptStatus(0x0), CompStatus(0x0), AltStatus(status)
    {}
    ~EVO_Status() {}

    const char *Print() const;
  private:
    int ChangeStatus;
    // Holds bits described by the ChangeEnum
    // D. Snitily, LTXun08023: Needed an int so I could add ChangedExprEquation
    char ErrStatus;
    // Holds bits described by the ErrEnum
    char OptStatus;
    // holds bits described by the OptEnum
    char CompStatus;
    // Indicates that all the information needed to test a device
    char AltStatus;
    // Holds bits described by the AltEnum
};

extern void BaseStatusObj_SetVPtr(void *object, int object_size, ev_type type);
// This is part of the virtual function kludge. It is a C routine which sets up
// the virtual table address: '*(void **)((char
// *)object+(size-4))=new_vtbl_addr[type]' 

/* 
				::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
				>>>>>>>>	READ FOR OBJECTS THAT ARE BASED ON BaseStatusObj	<<<<<<<<
				::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::



	The following description provides information regarding incremental changes (object change, object 
	deletion and object insertion) on enVision Objects that are based on BaseStatusObj:
		PROBLEM:	Objects within enVision make references to other objects. If the refered to objects
					are changed i.e. some value within these objects are changed, the refering objects
					need to be notified in order to update themselves. If the refered to objects are
					deleted or re-inserted, the refering objects need to update themselves accordingly
					too.
					On the deletion (DeletedSubObj), the refering objects have to know that the object 
					that they are refering to is turning into a "EVO_NullSymbol". They should update
					their poinetrs and invalidate the previously established data that was based on the
					old refered to object. On re-insertion (ChangedSubObj), the refering objects have to
					recognize that an object that they are refering to has re-established itself, they
					should update their internal pointers pointing to this new object and possibly re-
					resolve based on the new object. The important thing is to make sure that the refering
					object is only notified of the re-insertion when the refered to  object has fully been 
					constructed.

		SOLUTION:	In order to solve the above problem, the following services are needed:
					1) A way to post changes detected within an object and send status and data to the 
					   affected objects.
					2) A way to detect deletion of objects and getting replaced by EVO_NullSymbol followed
					   by notifying the affected objects.
					3) A way to detect if a constructed object has replaced a EVO_NullSymbol and notifying
					   the affected objects upon the completion of the new object constructor.

					1) is addressed by providing void PostChange(const EVO_Status &, EVO_StatusData *data=NULL).
					   PostChange takes a status parameter and possible data. Its virtual implementation at the
					   BaseStatusObj level marks some bits, and calls the list of ancestors with the given status
					   and data. The affected objects should respond to these notifications by implementing their
					   SetAncChange__vtl(BaseStatusObj *,const EVO_Status &status, EVO_StatusData *data).
					2) is addressed by calling PostChange(EVO_Status::DeletedSubObj,&data) from EVO_NullSymbol
					   constructor. The data field contains the old object address and the new (Null) object
					   address. The affected objects should respond by implementing a
					   SetAncChange__vtl(BaseStatusObj *,const EVO_Status &status, EVO_StatusData *data), 
					   recognizing that it is a "DeletedSubObj" (based on status), updating their old object 
					   address references to the new (Null) object (provided in data), and invalidating data 
					   that was established based on the old object address.
					3) Object constructors need to call CheckNullReplace() as the last thing in the body of
					   constructor (*). The affected objects should respond by implementing a
					   SetAncChange__vtl(BaseStatusObj *,const EVO_Status &status, EVO_StatusData *data),
					   recognizing that it is a "ChangedSubObj" (based on status), updating their old (Null) 
					   object address references to the new object address (provided in data). And  perhaps re-
					   establishing some data based on this new object.
		WARNING:	By convention, the address of the Null object is put in the 0th position of the list of
					ancestors of an object if that object replaces a Null object. This entry is deleted once the
					CheckNullReplace has completed. Therefore, the users should be aware that
					if an object refers to the list of ancestors in the body of its constructor and prior to the
					call to CheckNullReplace, they may find the address of the old Null symbol that this object
					has replaced in the 0th position in AncestorList!!!!

		-----------------------------------------------------------------------------------------------------------
		(*) This may have to change in the future when high level objects are created based on the existing 4gl 
		objects. The problem to deal with in this case is the following: Once the new high level is in process
		of getting constructed and therefore the body of the existing 4gl class object is getting executed, the
		call to CheckNullReplace that exist in the 4gl class object should act as a noop. Otherewise, there will
		be the same sequencing problem. i.e. the ancestors get notified too early and before the full construction
		has finished.
		The existing 4gl object constructors should have a way to know if they are called from a high level object
		constructor or not (perhaps a "CallingType" that defaults to the 4gl class type). The CheckNullReplace is a 
		noop when the calling type does not match the object type.
		
*/

class BlockObjQueuedEvents;

class BaseStatusObj
  : public BaseTypedObject
{
    friend class BlockObjQueuedEvents;

  public:
    // EV_Status virtual wrappers
    void Destruct(boolean overlay = FALSE); // Use this instead of the delete operator.
    void Save(FILE *file = stderr, int indent = 0);
    boolean ParseAndLoad( void );
      boolean ImportCSVFile( void );
      boolean ExportCSVFile( void );
    void DebugDump(FILE *file, unsigned int indent, const char* selector) const;

    void DebugDump(FILE *file = stderr, int indent = 0) const
    {
	BaseSharedObject::DebugDump(file, indent);
    }

    ExprPtr Lookup(char * = NULL, char * = NULL, char * = NULL, char * = NULL, char * = NULL);
    ExprPtr ExLookup(char * = NULL, char * = NULL, char * = NULL, char * = NULL, char * = NULL);
    ev_ArrayOfExprPtr ArrayLookup(char * = NULL,char * = NULL, char * = NULL, char * = NULL, char * = NULL);
    boolean ExecPrep();
    boolean Execute();

    const char *Id() const;

    boolean LoadCacheFile(ev_type type, char *name, char *cache_path, char *cache_name,
                          BaseSymbol *trans_source, boolean* err_flag = NULL);
    void CheckNullReplace(boolean lProcessUniqAncestors = FALSE);
    boolean CacheableObject();
    void PostChange(const EVO_Status &, EVO_StatusData *data=NULL);
    void SetErr(const EVO_Status &);
    void SetChange(const EVO_Status &);
    void SetExprChange(const EVO_Status &, const Expr *expr=NULL);
    void SetOpt(const EVO_Status &);
    void SetComp(const EVO_Status &);
    void ResetErr(const EVO_Status &);
    void ResetChange(const EVO_Status &);
    void ResetOpt(const EVO_Status &);
    void ResetComp(const EVO_Status &);
    void SetAncErr(BaseStatusObj *,const EVO_Status &, EVO_StatusData *data=NULL);
    void SetAncChange(BaseStatusObj *,const EVO_Status &, EVO_StatusData *data=NULL);
    void SetAncOpt(BaseStatusObj *,const EVO_Status &, EVO_StatusData *data=NULL);
    void SetAncComp(BaseStatusObj *,const EVO_Status &, EVO_StatusData *data=NULL);
    void SetAncAlt(BaseStatusObj *,const EVO_Status &, EVO_StatusData *data=NULL);
    boolean Update(const EVO_Status &status);

    // The above methods are only wrappers to the actual virtual ones (above
    // methods ending in __vtl).
    
    // public declaration of the virtual function
    void Notify(int16 = -1,int16 = -1,int16 = -1,int16 = -1);
    void QueueEvent();
    void InitTPCache(); // Cache file virtual function

    // Get Object Description for tr_error_handler.  The output is placed in the error tool
    // errorBody is used to add the two strings to the output with the following format:
    //   <label>: <name>,
    // End of line characters are placed so that lines do not exceed 80 characters.
    // If the second string is null or empty (i.e. "") then no output will be created.

    void getObjectDescription(ErrorBody& errorBody) 
                                          {SetVPtr(); getObjectDescription__vtl(errorBody);}
    // END OF VIRTUALS

    BaseStatusObj(ev_type type);
    BaseStatusObj(ev_type type, const EVO_Status &status) 
      : BaseTypedObject(type), LStatus(status), HStatus(), TransactionCount(0),
	Ancestor(BASE_TYPED_SHMINFO), QueuedEventsStopped(0) {}
    BaseStatusObj(const BaseStatusObj &, ev_type);
    virtual ~BaseStatusObj();

    void AddAncestor(const BaseStatusObj *);
    void DelAncestor(const BaseStatusObj *);
    BaseStatusObj *GetAncestor(int which) const;
    int NumAncestors() const;
    std::set<BaseStatusObj*> GetUniqueAncestors();

    void IncTransactionCount();
    int GetTransactionCount() const;
    void SetTransactionCount(int count);
    // This can only be called once on each object. A status bit is set which
    // prevents SetTransactionCount() from getting called more than once per
    // object while it is in memory. This needs to be called during ascii io
    // load 

    const EVO_Status& GetHStatus();
    const EVO_Status& GetHStatus() const;
    const EVO_Status& GetLStatus();
    const EVO_Status& GetLStatus() const;
    // Return the given status object so that it can be
    // queried.
	
    void DumpBaseData(FILE *file = stderr, unsigned int indent = 0, const char* selector = NULL) const;

  //-------------------------------------------------------------------------------------------------------
  // This method will go though first 'num_ancs' Ancestors of 'this_obj' and
  // when accumulate unique 'required_type' object pointer in 'UniqueObjects'.
  // It has been observed that it's possible to have same objects more than
  // once in the ancestor list. While sending notifications we need to send
  // only once to that object and not as many times as their referances.
  // So this method will separate out all unqiue instances of required ancestor type.
  // Note : Allocation/Deallocation of 'UniqueObjects' object array is callers
  //        responsibility.
  //        For most cases 'num_ancs' will be passed as this_obj->NumAncestors();
  //-------------------------------------------------------------------------------------------------------
  static int GetUniqueAncestorObjects(BaseStatusObj *this_obj, int num_ancs, BaseStatusObj **UniqueObjects, ev_type required_type);

    // EV_Status VIRTUALS
  protected:
    void SetVPtr() const;
    // Sets up the pointer to the virtual table based on the ev_type of this
    // object. This calls a routine written in C (not C++) which is C++ compiler
    // dependent. The virtual table pointer needs to be set before virtual
    // functions can be called because the table is at a different address for
    // each process that accesses the object in shared memory. 

    virtual void Save__vtl(FILE *file, int indent);
    virtual boolean ParseAndLoad__vtl( void );
      virtual boolean ImportCSVFile__vtl( void );
      virtual boolean ExportCSVFile__vtl( void );
    virtual void DebugDump__vtl(FILE *file = stderr, unsigned int indent = 0, const char* selector = NULL) const;
    virtual ExprPtr Lookup__vtl(char *, char *, char *, char *, char *);
    virtual ExprPtr ExLookup__vtl(const char *, const char *, const char *, const char *, const char *);
    virtual ev_ArrayOfExprPtr ArrayLookup__vtl(char *,char *, char *, char *, char *);
    virtual boolean ExecPrep__vtl();
    virtual boolean Execute__vtl();
    virtual int NumAncestors__vtl() const;
    virtual BaseStatusObj *GetAncestor__vtl(int) const;
    virtual const char *Id__vtl() const;

    virtual void SetErr__vtl(const EVO_Status &);
    virtual void SetChange__vtl(const EVO_Status &);
    virtual void SetExprChange__vtl(const EVO_Status &, const Expr *expr=NULL);
    virtual void SetOpt__vtl(const EVO_Status &);
    virtual void SetComp__vtl(const EVO_Status &);
    // Each of the above 4 set the appropriate bits in LStatus and HStatus, then
    // loop through all the ancestors calling the appropriate 'Anc' routine. For
    // example SetErr__vtl() will call SetAncErr() on its ancestors. Each object
    // derived from BaseSymbol can implement its own version of these to
    // accomplish any special actions required. These are kept separate so that
    // responses can be different for each. Note that no SetAlt__vtl() is there
    // because the altered status is only set in ANCESTORS, not locally, and
    // only during a Reset operation 
    virtual void ResetErr__vtl(const EVO_Status &);
    virtual void ResetChange__vtl(const EVO_Status &);
    virtual void ResetOpt__vtl(const EVO_Status &);
    virtual void ResetComp__vtl(const EVO_Status &);
    // Each of the above 4 set the appropriate bits in LStatus and HStatus, then
    // loop through all the ancestors calling SetAncAlt() with the appropriate
    // bit from the AltEnum to say which set of bits is out of date 

    virtual void SetAncErr__vtl(BaseStatusObj *,const EVO_Status &, EVO_StatusData *);
    virtual void SetAncChange__vtl(BaseStatusObj *,const EVO_Status &, EVO_StatusData *);
    virtual void SetAncOpt__vtl(BaseStatusObj *,const EVO_Status &, EVO_StatusData *);
    virtual void SetAncComp__vtl(BaseStatusObj *,const EVO_Status &, EVO_StatusData *);
    virtual void SetAncAlt__vtl(BaseStatusObj *,const EVO_Status &, EVO_StatusData *);
    // These are kept separate so that responses can be different for each
    // SetAncAlt__vtl is used by the Reset routines 

    virtual boolean Update__vtl(const EVO_Status &);
    // This routine should be inherited for each class that has descendents,
    // updating them to the given optimization level. If a class has no
    // descendents, then the base one just returns HStatus.IsOptBitSet(status) 

    virtual void Notify__vtl(int16,int16,int16,int16);
    virtual void QueueEvent__vtl();
    virtual void InitTPCache__vtl(evc_prog_reset_t mode = EVCByPassTPA);/* Cache file virtual function */ 
    virtual void AddAncestor__vtl(const BaseStatusObj *);
    virtual void DelAncestor__vtl(const BaseStatusObj *);
    virtual void PostChange__vtl(const EVO_Status &, EVO_StatusData *);
    virtual void CheckNullReplace__vtl(boolean lProcessUniqAncestors);
    virtual boolean CacheableObject__vtl();
    virtual boolean LoadCacheFile__vtl(ev_type type, const char *name, const char *cache_path, const char *cache_name,
                                       BaseSymbol *trans_source, boolean* err_flag = NULL);

    // Get Object Description for tr_error_handler.  The output is placed in the error tool
    // errorBody is used to add the two strings to the output with the following format:
    //   <label>: <name>,
    // End of line characters are placed so that lines do not exceed 80 characters.
    // If the second string is null or empty (i.e. "") then no output will be created.

    virtual void getObjectDescription__vtl(ErrorBody& ) {}
    virtual boolean ReadyToExecute__vtl() const;

private:
    EVO_Status LStatus;
    EVO_Status HStatus;
    int TransactionCount;
    // Used for keeping cache files in sync with the objects themselves. The
    // high bit (#32) is used to indicate that a call has been made to
    // SetTransactionCount. 
    BaseStatusObjArray Ancestor;
    // From here down are the virtual methods for this class. Note that they are
    // private, as they should never be called directly, but from their external
    // interface method. All of the virtual methods will have the suffix
    // "__vtl", and their equivalent intervace methods in the public area will
    // not. The interface method should be the only public access to the virtual
    // functions, otherwise its core dump city.
    void BlockQueuedEvents() { ++QueuedEventsStopped; }
    void UnblockQueuedEvents() { if (QueuedEventsStopped > 0) --QueuedEventsStopped; }
    int QueuedEventsStopped;
    // Put in place to stop queued events for this object during its
    // destruction, but it could be used for other purposes.
};

class BlockObjQueuedEvents
{
  public:
    BlockObjQueuedEvents (BaseStatusObj *obj) : BlockObj(obj)
        { if (BlockObj) BlockObj->BlockQueuedEvents(); }
    ~BlockObjQueuedEvents() { if (BlockObj) BlockObj->UnblockQueuedEvents(); }

  private:
    BaseStatusObj *BlockObj;
};


class BSO_AncestorIterator {
public:
  // to match against either of two types, pass in both otype1 and otype2
  // to match against just one type, pass it in otype1
  // if otype1 is EV_NOTHING, otype2 will be ignored, so don't do that
  BSO_AncestorIterator(const BaseStatusObj *obj, ev_type otype1 = EV_NOTHING,
                       ev_type otype2 = EV_NOTHING)
    : object(obj), currentAncestor(NULL), currentIndex(-1),
      objType1(otype1), objType2(otype2)
  {
    // we start at -1, and ++ to the first object of the given type
    operator++();
  }
  
  ~BSO_AncestorIterator() {}
  
  void operator++()
  {
    currentAncestor = NULL;
    currentIndex++;
    while (!Done()  &&  currentAncestor == NULL) {
      currentAncestor = object->GetAncestor(currentIndex);
      if (!CurrentAncMatches()) {
        currentAncestor = NULL;
        currentIndex++;
      }
    }
  }

  bool Done() const
  { return (object == NULL ? true : currentIndex >= object->NumAncestors()); }

  BaseStatusObj *CurrentAncestor()  { return currentAncestor; }
  
 private:
  const BaseStatusObj *object;
  BaseStatusObj *currentAncestor;
  int currentIndex;
  ev_type objType1;
  ev_type objType2;

  // this is used by operator++ to decide which ancestors are skipped
  // note that while I do not expect the ancestor list to contain null entries, if
  // there are any this logic will skip over them  
  bool CurrentAncMatches()
  {
    // diana, 5/18/2006 - I added a second object type
    // in order to keep the logic simple, here's the rules
    // if objectType1 is nothing then the second type will be ignored, so if you only
    // want to match one type it must be objectType1
    return (currentAncestor == NULL  ? false :
            (objType1 == EV_NOTHING) ? true :
            (currentAncestor->GetType() == objType1  ||
             (objType2 != EV_NOTHING  &&  currentAncestor->GetType() == objType2)));
  }

};


// EV_Status
inline void EVO_Status::
SetChangeBit(const EVO_Status &status) 
{
    EV_ASSERT1(status.ChangeStatus != 0, "No Change bits in %s",status.Print());
    ChangeStatus |= status.ChangeStatus;
}

inline void EVO_Status::
ResetChangeBit(const EVO_Status &status) 
{
    EV_ASSERT1(status.ChangeStatus != 0, "No Change bits in %s",status.Print());
    ChangeStatus &= ~status.ChangeStatus;
}

inline boolean EVO_Status::
IsChangeBitSet(const EVO_Status &status) const
{
    EV_ASSERT1(status.ChangeStatus != 0, "No Change bits in %s",status.Print());
    return boolean((ChangeStatus&status.ChangeStatus)!=0);
}

inline void EVO_Status::
SetErrBit(const EVO_Status &status) 
{
    EV_ASSERT1(status.ErrStatus != 0, "No Err bits in %s",status.Print());
    ErrStatus |= status.ErrStatus;
}

inline void EVO_Status::
ResetErrBit(const EVO_Status &status) 
{
    EV_ASSERT1(status.ErrStatus != 0, "No Err bits in %s",status.Print());
    ErrStatus &= (char)~status.ErrStatus;
}

inline boolean EVO_Status::
IsErrBitSet(const EVO_Status &status) const 
{
    EV_ASSERT1(status.ErrStatus != 0, "No Err bits in %s",status.Print());
    return boolean((ErrStatus&status.ErrStatus)!=0);
}

inline void EVO_Status::
SetOptBit(const EVO_Status &status) 
{
    EV_ASSERT1(status.OptStatus != 0, "No Opt bits in %s",status.Print());
    OptStatus |= status.OptStatus;
}

inline void EVO_Status::
ResetOptBit(const EVO_Status &status) 
{
    EV_ASSERT1(status.OptStatus != 0, "No Opt bits in %s",status.Print());
    OptStatus &= (char)~status.OptStatus;
}

inline boolean EVO_Status::
IsOptBitSet(const EVO_Status &status) const
{
    EV_ASSERT1(status.OptStatus != 0, "No Opt bits in %s",status.Print());
    return boolean((OptStatus&status.OptStatus)!=0);
}

inline void EVO_Status::
SetAltBit(const EVO_Status &status) 
{
    EV_ASSERT1(status.AltStatus != 0, "No Alt bits in %s",status.Print());
    AltStatus |= status.AltStatus;
}

inline void EVO_Status::
ResetAltBit(const EVO_Status &status) 
{
    EV_ASSERT1(status.AltStatus != 0, "No Alt bits in %s",status.Print());
    AltStatus &= (char)~status.AltStatus;
}

inline boolean EVO_Status::
IsAltBitSet(const EVO_Status &status) const
{
    EV_ASSERT1(status.AltStatus != 0, "No Alt bits in %s",status.Print());
    return boolean((AltStatus&status.AltStatus)!=0);
}

inline void EVO_Status::
SetCompBit(const EVO_Status &status) 
{
    EV_ASSERT1(status.CompStatus != 0, "No Comp bits in %s",status.Print());
    CompStatus |= status.CompStatus;
}

inline void EVO_Status::
ResetCompBit(const EVO_Status &status) 
{
    EV_ASSERT1(status.CompStatus != 0, "No Comp bits in %s",status.Print());
    CompStatus &= (char)(~status.CompStatus);
}

inline boolean EVO_Status::
IsCompBitSet(const EVO_Status &status) const
{
    EV_ASSERT1(status.CompStatus != 0, "No Comp bits in %s",status.Print());
    return boolean((CompStatus&status.CompStatus)!=0);
}

inline void EVO_Status::
Set(const EVO_Status &status)
{
    SetChangeBit(status);
    SetErrBit(status);
    SetOptBit(status);
    SetCompBit(status);
    SetAltBit(status);
}

inline void EVO_Status::
Reset(const EVO_Status &status)
{
    ResetChangeBit(status);
    ResetErrBit(status);
    ResetOptBit(status);
    ResetCompBit(status);
    ResetAltBit(status);
}

inline void BaseStatusObj::
SetVPtr()
const
{
    DEBUG_LOG_ENTRY(EVType,"is EVType in BaseStatusObj::SetVPtr()");
    BaseStatusObj_SetVPtr((BaseStatusObj *)this, sizeof(*this), EVType);
}


inline boolean BaseStatusObj::
LoadCacheFile(ev_type type, char *name, char *cache_path, char *cache_name,
              BaseSymbol *trans_source, boolean* err_flag)
{
    SetVPtr();
    return LoadCacheFile__vtl(type, name, cache_path, cache_name,
                              trans_source, err_flag);
}

inline void BaseStatusObj::
CheckNullReplace(boolean lProcessUniqAncestors)
{
    SetVPtr();
    CheckNullReplace__vtl(lProcessUniqAncestors);
}
inline boolean BaseStatusObj::
CacheableObject()
{
    SetVPtr();
    return CacheableObject__vtl();
}
inline void BaseStatusObj::
PostChange(const EVO_Status &status, EVO_StatusData *data)
{
    SetVPtr();
    PostChange__vtl(status, data);
}

inline boolean BaseStatusObj::ParseAndLoad( void )
{
   SetVPtr();
   return ParseAndLoad__vtl();
}

inline boolean BaseStatusObj::ImportCSVFile( void )
{
   SetVPtr();
   return ImportCSVFile__vtl();
}

inline boolean BaseStatusObj::ExportCSVFile( void )
{
   SetVPtr();
   return ExportCSVFile__vtl();
}

inline ExprPtr BaseStatusObj::
ExLookup(char *q1, char *q2, char *q3, char *q4, char *q5)
{
    SetVPtr();
    return ExLookup__vtl(q1,q2,q3,q4,q5);
}

inline ExprPtr BaseStatusObj::
Lookup(char *q1, char *q2, char *q3, char *q4, char *q5)
{
    SetVPtr();
    return Lookup__vtl(q1,q2,q3,q4,q5);
}

inline ev_ArrayOfExprPtr BaseStatusObj::
ArrayLookup(char *q1,char *q2, char *q3, char *q4, char *q5)
{
    SetVPtr();
    return ArrayLookup__vtl(q1,q2,q3,q4,q5);
}

inline boolean BaseStatusObj::
ExecPrep()
{
    SetVPtr();
    return ExecPrep__vtl();
}

inline boolean BaseStatusObj::
Execute()
{
   if( (tr_sp->reset_flag == EVs_RUN_MODE) && is_site_enabled() )
    {
	SetVPtr();
	return Execute__vtl();
    }
    else
	return ev_False;
}

inline int BaseStatusObj::
NumAncestors(void) const { SetVPtr(); return NumAncestors__vtl(); }

inline BaseStatusObj *BaseStatusObj::
GetAncestor(int which) const { SetVPtr(); return GetAncestor__vtl(which); }

inline void BaseStatusObj::
SetErr(const EVO_Status &status)
{
    SetVPtr();
    SetErr__vtl(status);
}

inline void BaseStatusObj::
SetChange(const EVO_Status &status)
{
    SetVPtr();
    SetChange__vtl(status);
}

inline void BaseStatusObj::
SetExprChange(const EVO_Status &status, const Expr *expr)
{
    SetVPtr();
    SetExprChange__vtl(status,expr);
}

inline void BaseStatusObj::
SetOpt(const EVO_Status &status)
{
    SetVPtr();
    SetOpt__vtl(status);
}

inline void BaseStatusObj::
SetComp(const EVO_Status &status)
{
    SetVPtr();
    SetComp__vtl(status);
}

inline void BaseStatusObj::
ResetErr(const EVO_Status &status)
{
    SetVPtr();
    ResetErr__vtl(status);
}

inline void BaseStatusObj::
ResetChange(const EVO_Status &status)
{
    SetVPtr();
    ResetChange__vtl(status);
}

inline void BaseStatusObj::
ResetOpt(const EVO_Status &status)
{
    SetVPtr();
    ResetOpt__vtl(status);
}

inline void BaseStatusObj::
ResetComp(const EVO_Status &status)
{
    SetVPtr();
    ResetComp__vtl(status);
}


inline void BaseStatusObj::
SetAncChange(BaseStatusObj *obj,const EVO_Status &status, EVO_StatusData *data)
{
/*	EV_ASSERT0(obj != NULL, "NULL child object passing status"); 	Commented out 12-14-93	.MED. */
    SetVPtr();
    SetAncChange__vtl(obj,status,data);
}


inline boolean BaseStatusObj::
Update(const EVO_Status &status)
{
    SetVPtr();
    return Update__vtl(status);
}

inline void BaseStatusObj::
Notify(int16 p1, int16 p2, int16 p3, int16 p4)
{
    SetVPtr();
    Notify__vtl(p1,p2,p3,p4);
}

inline void BaseStatusObj::
QueueEvent()
{
    if (QueuedEventsStopped == 0)
    {
        SetVPtr();
        QueueEvent__vtl();
    }
}


inline const EVO_Status& BaseStatusObj::
GetLStatus()
{
    return LStatus;
}

inline const EVO_Status& BaseStatusObj::
GetLStatus() const
{
    return LStatus;
}


#endif
