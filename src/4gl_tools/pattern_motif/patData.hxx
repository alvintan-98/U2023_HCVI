////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1998 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Pattern data unified (workspace + PatternBuffer) interface, and pattern
// data convenience routines (see patData.cxx file for descriptions of
// functions and data presented here)
//

#ifndef _patData_hxx_
#define _patData_hxx_

#include <limits.h>
#include <X11/Intrinsic.h>
#include "mtplib/mtp_boolean.h"
#include "patBuf.hxx"
#include "headerData.hxx"
#include <vector>
#include <string>
#include <map>

/** @def DEFAULT_SEGMENT, defines the default segment number */
#define DEFAULT_DOMAIN 0  //was DEFAULT_SEGMENT


/** @var validateRequest, structure to encode vector validation information */
typedef struct {
  int id;        ///< id number
  int vector;    ///< vector number to validate
  int field;     ///< field number to validate
  int spare;     ///<  spare/padding
} validateRequest;


/** @var validateGrant, structure to preserve vector validation information */
typedef struct {
  int id;         ///< id number
  int vector;     ///< vector number to validate
  int isbad;      ///< is this a bad vector
  int badLabel;   ///< flag for Label
  int badWFRef;   ///< flag for WFRef
  int badMicro;   ///< flag for Microcode
  int badVector;  ///< 153038 flag for (bad) empty vector, this can not be determined with empty vectormap
  std::string vectormap; ///< string for bad chars in vector
  std::string eventmap;  ///< string for bad chars in event
  std::string dspmap;    ///< string for bad chars in dsp
  int labelInPattern;     ///< 152895 cooperative label validation support
  std::string labelString; // 152895 label support 
} validateGrant;


/** @var validateLabel, structure to validate labels in the pattern and buffer */ 
typedef struct {
  std::string labelname;  // if multiples, were screwed, only the 1st label is checked.
  int patternindex;       // vector label live at in the pattern, -1 if it does not exits in the pattern
  int patternhidden;      // has the user done something to reneder the pattern label unused ( delete label,vector)
  std::vector <int> localindexes;  // should only be 1, but for errors > 1
} validateLabel;


/** @var vecTransport to communicate vector information between patternData and CapPatted */
typedef struct {
  int vec;   ///< vector number of this string
  int chg;   ///< changed fields in this vector
  int mbi;   ///< modbuf index of the vector
} vecTransport;

/** @var mapTransport to communicate ins and del vector information between patternData and CapPatted */
typedef struct {
  bool isIns; ///< true if an insert, otherwise its a delete
  int vec;    ///< vector number of action
  int num;    ///< how many vectors to do action on
} mapTransport;


/// @enum selectionTypes type of selection in pattern widget
enum selectionTypes
{
  NO_SELECTION,
  RECTANGULAR_SELECTION,
  CHARACTER_SELECTION,
  VECTOR_SELECTION,
  HEADER_SELECTION
};

/// contains the selection location information
class Selection
{
    int m_header_field;
    int m_all_fields;
    int m_type;
    int m_startVector;
    int m_endVector;
    int m_field;
    int m_startPos;
    int m_endPos;
    HeaderHandle m_headerID;
public:
    Selection();
    void SetFields(int header, int all) {m_header_field = header; m_all_fields = all;}
    inline int AllFields() const {return m_all_fields;} // 120262 05-21-2008 AE
    inline int Type() const {return m_type;}
    inline int StartVector() const {return m_startVector;}
    inline int EndVector() const {return m_endVector;}
    inline int Field() const {return m_field;}
    inline int StartPos() const {return m_startPos;}
    inline int EndPos() const {return m_endPos;}
    inline HeaderHandle HeaderID() const {return m_headerID;}
    inline int InSelection(int vector, int field, int pos) const;
    int SignalSelected(HeaderHandle headerID, int signal) const;
    inline int Selected() const {return m_type != NO_SELECTION;}
    inline int TextSelected() const
	    {return m_type != NO_SELECTION && m_type != HEADER_SELECTION;}
    void CharSelect(int vector, int field, int startPos, int endPos);
    void VectorSelect(int startVector, int endVector);
    void RectSelect(int startVector, int endVector, int field, int startPos,
	    int endPos);
    void HeaderSelect(HeaderHandle id, int startSignal, int endSignal);
    void Unselect();
    void UpdateSelection(int vector, int nVectorsInserted, int nVectorsDeleted,
	    int inField, int fieldPos, int nCharsInserted, int nCharsDeleted);
};

/// @enum textTypes type of text in the pattern widget
enum  textTypes
{
  PLAIN_TEXT,
  VECTOR_TEXT
};

/// @enum updateRetVals return values from operations
enum updateRetVals
{
  PD_SUCCESS,
  PD_BAD_FORMAT,
  PD_DUPLICATE_LABEL,
  PD_MISSING_HEADER,
  PD_INVALID_HEADER,
  PD_MISSING_WFTREF,
  PD_INVALID_MICRO,
  PD_INVALID_BACKGROUND,
  PD_MICRO_ON_SYNTH,
  PD_LABEL_ON_SYNTH,
  PD_INVALID_DPM_VECTOR_NUMBER,
  PD_INVALID_CPM_VECTOR_SIZE,
  PD_INVALID_KAP_VECTOR_NUMBER,
  PD_INVALID_KAP_WFT_REF,
  PD_INVALID_KAP_ALIAS,
  PD_INVALID_INIT_POSITION,
  PD_INVALID_VECTOR_DATA,
  PD_INVALID_EVX_NUM_VECTORS,
  PD_BAD_DSPREF
};

/// @enum bkRetVals return values for SetBackgroundVector
enum bkRetVals
{
  BK_SUCCESS,
  BK_NO_DEFAULT_HEADER,
  BK_INVALID_FORMAT,
  BK_INVALID_ALIAS
};


enum VectorCommentType /// a surrogate for EV_VectorCommentType
{
  COMMENT_FOR_DUMMY_VECTOR,  ///< dummy enum to hide newlines as 0
  COMMENT_BEFORE_VECTOR = 1, ///<has to start at 1, since the comment type
  COMMENT_AT_VECTOR = 2,     ///<will be encoded as first character of the
  COMMENT_AFTER_VECTOR = 3,  ///<comment string, and 0 is a newline
  // The following types are to support MultiState/MuxMode pattern only
  // They should only be used by the EVP_VectorGroup class
  COMMENT_NEW_VEC_DUMMY = 4,  ///< unused, added for completeness
  COMMENT_NEW_VEC_BEFORE = 5, ///< unused, added for completeness
  COMMENT_NEW_VEC_AT = 6,     ///< unused, added for completeness
  COMMENT_NEW_VEC_AFTER = 7   ///< unused, added for completeness
};

enum SEViewStyle  // style of disable columns in small editors.
{
  SE_NOACTION, // = no action
  SE_ONLYVEC,  // = all fields except vector are disabled
  SE_LABVEC,   // = all fields except vector and label are disabled
  SE_ONLYLAB,  // = all fields except label are disabled
};


/// function prototype for patModifyCallbackProc
typedef void (*patModifyCallbackProc)(int vector,
				      int nVectorsInserted,
				      int nVectorsDeleted,
				      int nVectorsRestyled,
				      int inField,
				      int fieldPos,
				      int nCharsInserted,
				      int nCharsDeleted,
				      int nCharsRestyled,
				      const char *deletedText,
				      const void *cbArg);


//=============================================================
//
//
/// Pattern data unified (workspace + PatternBuffer) interface
//
//
//=============================================================
class PatternData
{
  int m_domainNumber;         ///< domain number (was m_segmentNumber)

  RangeMap m_tilvMap;         ///< array of ranges for virtual tipattern and patternlv
  PatternBuffer m_tilvBuf;    ///< Text buffer which holds the virtual tipattern and patternlv

  RangeMap m_rangeMap;        ///< array of user edits to the pattern data
  PatternBuffer m_modBuf;     ///< Text buffer which holds the user's modifications until saved
  int m_loadAddress;	      ///< Address where the pattern is loaded -- now repurposed to say if the pat is loaded
  HeaderDomainArray *m_hdrData; ///< signal header information, was HeaderDataList, or HeaderDataArray before 149542
  Selection m_sel;  	      ///< Primary selection information
  int m_nModifyProcs;         ///< number of modify-redisplay procs attached
  patModifyCallbackProc *m_modifyProcs; ///< procedures to call when pattern is modified to redisplay contents
  const void **m_cbArgs;      ///< caller arguments for modifyProcs above
  Widget m_selOwnerWidget;    ///< Widget designated as owner for X primary selection, for selections in this object
  int m_lastFailVectorCheck;  ///< Cached failure information for IsFailVector
  int m_lastFailVectorFromVec; //  153038 empty vector fails
  char *m_lastFailVectorMap;
  int m_lastFailVectorWFRef;
  int m_lastFailVectorMicro;
  int m_lastFailVectorLabel;
  char *m_lastFailEventMap;   ///< MSC
  char *m_lastFailDspMap;
  int m_fieldDirtyFlags; ///< If some fields of a pattern have gone completely unmodified, they can be skipped
                         /// on update so that changes don't trigger modification sensitive actions, like DPRO
  int m_tilv_draw; ///< flag to determine if its safe to draw tilv data
  std::string m_tag; ///< internal tag name
  int num_vectors_per_group; // demo for realtime multimode pattern display  VG UDIG
  int m_cv, m_cf;   ///< vector,field  cached
  std::vector <validateRequest> m_tovalidate; ///< array of fields to validate
  std::vector <validateGrant> m_valBuf; ///< array of vectors that failed validate
  std::map <int,int>m_valMap; ///< map of failing vector data
  void (*m_validateProc)(const void*); ///< procedure to call when pat is modified and needs validation
  const void *m_vcbArg;      ///< caller arguments for validateProc
  std::vector <int> m_seview; ///< array of small editor row views, disabling columns et al
  int m_field_modified; // returns field number that has edits, or -1 for none. 152249
  std::vector <validateLabel> m_label_db; // 152895 edit label database. 

  int moveVectorToModBuf(int vectorNum); ///< Declare vec to be modified, map inmodified-data buffer
  void insertInitialEmptyVector(); ///< Insert an empty vector in an pattern to give the user somewhere to type
  void callModifyCBs(int vector,    ///<  Call the stored modify callback procedure(s)
		     int nVectorsInserted,  /// for this buffer to update the changed area(s) on the screen,
		     int nVectorsDeleted,   /// store undo information,
		     int nVectorsRestyled,  /// and update any other parts of the program
		     int inField,           /// invalidates Cached failure information for IsFailVector.
		     int fieldPos,
		     int nCharsInserted,
		     int nCharsDeleted,
		     int nCharsRestyled,
		     const char *deletedText);
  int countCommentLines(int vectorNum, VectorCommentType commentType) const; ///< Count number of lines in a single type of comment on workspace vector vecNum
  int countCommentChars(int vectorNum, VectorCommentType commentType) const;
  int hasComment(int vectorNum, VectorCommentType commentType) const;
  char *copyCommentStrings(int vectorNum,
			   VectorCommentType commentType) const;
  char *getWkspFieldString(int vectorNum, int field, int non_trans_vector) const; ///< Return the contents of a field text from a workspace vector.
  char *getWkspVectorLabelString(int vectorNum) const;
  char *getWkspVectorString(int vectorNum) const;
  int getWkspVectorLabelLength(int vectorNum) const;
  const char *getWkspVectorCommentString(int vectorNum) const;
  char *getWkspPostCommentString(int vectorNum) const;
  char *getWkspPreCommentString(int vectorNum) const;
  char *getWkspWholeVectorString(int vectorNum, int non_trans_vector) const;
  char *getWkspWftRefString(int vectorNum) const; // VG UDIG
  char *getWkspMicroString(int vectorNum) const; // VG UDIG

  int replaceModVectorInWksp(int wkspVecIndex, int modVecIndex, boolean& labels_modified, int createNewPat = 0);
  void redisplaySelection(Selection *sel);
  void processSelectionChange(Selection *oldSel, Selection *newSel);
  void intReplaceInField(int vectorNum, int field, int fromPos, int toPos, const char *text);
  void cancelSelection();
  void markFieldDirty(int field);
  int fieldDirty(int field);
  void callValidateCB(); ///<  Call the stored validate callback procedure(s) UDIG
  void SetEditedField( int ); //set field that has edits or -1 for none 152249

public:
  PatternData( const char *tag, int domain );
  ~PatternData ();  // dtor 152653


  HeaderDataArray *GetHeaderDataArray(int domain);
  const HeaderDataArray *GetHeaderDataArray(int domain) const;

  int GetVectorField() const { return m_modBuf.GetVectorField();} ///< returns PatternBuffer vector field enum

  int AttachExistingPattern(const char *patName ); ///< Open an existing pattern by name  (remove domain 152653 )

  void Clear(); ///< Close out the current pattern, dumping any changes.
  void DiscardModified(int expectIdentical); ///< Discard all changes represented in the modified buffer
  int UpdateWorkspace(int *failVector, std::vector<mapTransport> &positions, std::vector<vecTransport> &vctrs ); ///< Write back all pattern-changes to the workspace, get list of failures
  int PatternLoaded() const; ///< Return true if a pattern is currently loaded
  int IsModified() const; ///< Return modification status of the currently loaded pattern
  void SetSelOwnerWidget(Widget w); ///< Pick widget to be Xselection owner for selections made in this PatternData object
  void AddModifyCB(patModifyCallbackProc patModifiedCB, const void *cbArg); ///< Add a callback routine to be called when the pattern is modified
  void RemoveModifyCB(patModifyCallbackProc patModifiedCB, void *cbArg); ///< Remove a callback routine by routine pointer and argument
  int NVectors() const; ///<  Return the number of vectors in the current pattern, including unsaved modifications
  void ReplaceVectors(int fromVector, int toVector, const char *vectorData,  int nVectorsInData=-1);
  void InsertVectors(int atVector, const char *vectorData,  int nVectorsInData=-1);
  void DeleteVectors(int fromVector, int toVector);
  void InsertEmptyVector(int atVector, int headerID = NULL_HEADER_HANDLE );
  void ReplaceInField(int vectorNum, int field, int fromPos, int toPos,  const char *text);
  int ReplaceSelected(const char *text, int textType, int overstrike,
		      int *endVector=NULL, int *endPos=NULL);
  int ReplaceRegion(Selection *sel, const char *text, int textType,
		    int overstrike, int *endVector=NULL, int *endPos=NULL);
  int DeleteSelected(int overstrike, int *endVector=NULL, int *endPos=NULL);
  int DeleteRegion(Selection *sel, int overstrike, int *endVector,
		   int *endPos);
  void InsertText(int vector, int field, int pos, const char *text,
		  int *endVector=NULL, int *endPos=NULL);
  void OverlayText(int vector, int field, int pos, const char *text,
		   int *endVector=NULL, int *endPos=NULL);
  int ValidateHeader(HeaderHandle id, int exactMatch=FALSE);
  void ChangeWFRefs(const char *newWFRef, int fromVector, int toVector);
  void ChangeTimeSets(const char *newTimeSet, int fromVector, int toVector);
  char *GetVectorRange(int fromVector, int toVector) const;
  char *GetSelected(int *textType) const;
  void ParseScanData(int vectorNum, int *nSignals, int *chainLengths); // const; VG removed
  int NLinesInVector(int vectorNum, int inlineHeaders, int scanWrapMargin);
  int NVectorLinesInVector(int vectorNum, int wrapMargin, int *nSignals=NULL,
			   int *sigStartLines=NULL, int shid = -1);
  int NPreCommentLinesInVector(int vectorNum) const;
  int VectorHasPreComment(int vectorNum) const;
  int NPostCommentLinesInVector(int vectorNum) const;
  int VectorHasPostComment(int vectorNum) const;
  int NHeaderLinesInVector(int vectorNum, int inlineHeaders, int prev_shid = -1, int shid = -1);
  int VectorChangesHeader(int vectorNum, int prev_shid = -1, int shid = -1) const;
  int IsScanVector(int vectorNum, int shid = -1);
  void ScanPosToSignalOffset(int vectorNum, int pos, int *signal, int *posInSignal); // VGremoved const;
  int ScanPosToColumn(int vectorNum, int pos, int wrapMargin); // VG removed const;
  // 116590 AE 12-14-07 begin
  int MaxHeaderHeight();
  int HeaderHeight(HeaderHandle headerID);
  int MaxTriggerHeaderHeight();
  int TriggerHeaderHeight(HeaderHandle headerID);
  int MaxDSPHeaderHeight();
  int DSPHeaderHeight(HeaderHandle headerID);
  // 116590 AE 12-14-07 end
  int MaxSignalHeaderHeight();
  int SignalHeaderHeight(HeaderHandle headerID);

  int FieldLength(int vectorNum, int transVec, int field) const;  // VG UDIG
  int FieldLength(int vectorNum, int field) const;

  int VectorVisFieldLength(int vectorNum, int scanWrapMargin) const;
  char *GetFieldString(int vectorNum, int field) const;
  char *GetFieldRange(int vectorNum, int field, int startPos, int endPos) const;
  char *GetPostCommentString(int vectorNum) const;
  char *GetPreCommentString(int vectorNum) const;
  void VectorOperationsComplete() const;
  HeaderHandle GetDefaultSignalHeaderID() const;
  HeaderHandle GetSignalHeaderID(int vectorNum) const;
  int InSelection(int vector, int field, int pos) const;
  inline int HasSelection() const {return m_sel.Selected();}
  inline int HasTextSelection() const {return m_sel.TextSelected();}
  void CharSelect(int vector, int field, int startPos, int endPos);
  void VectorSelect(int startVector, int endVector);
  void RectSelect(int startVector, int endVector, int field, int startPos,
		  int endPos);
  void HeaderSelect(HeaderHandle id, int startSignal, int endSignal);
  void Unselect();
  inline Selection *GetSelection() {return &m_sel;}
  HeaderData *GetHeaderData(HeaderHandle id);
  void HideSignalRange(HeaderHandle id, int fromSignal, int toSignal);
  void ShowSignalRange(HeaderHandle id, int fromSignal, int toSignal);
  void ShowAllSignals(HeaderHandle id);
  int SepColContainsChar(int vector, int field, int pos) const;
  int IsFailVector(int vector, char **map, int *badWFRef,   //152653 removed `int *fromDatalog,`
		   int *badMicro, int *badLabel, char **eventmap, char ** dspmap, int *badVector ); // 153038 bad vector check
  int SetDefaultHeader(HeaderHandle headerID);
  int NVectorsPerGroup() const;
  Boolean IsSynthVector(int vector) {return (vector % NVectorsPerGroup());}
  int GetDomainNumber() const {return m_domainNumber;}
  void ChangeDomain( int domain_number );  // 152653 re-domain as necessary
  char *getWkspTriggerRefString(int vectorNum) const; // MSC
  char *getWkspPinReferenceString(int vectorNum) const; // MSDI

  void AddHeader ( HeaderData * ); ///< stuff in actual (syntho-signal) header
  void RegisterHeaderData ( HeaderDomainArray *, HeaderDataArray * ); ///< get the header data array singelton
  void fetchScanDataFromHeader( HeaderHandle headerID,
				int *nSignals,
				int *chainLengths);// VG made into method UDIG

  void VirtualClear(); ///< removes content from virtual pattern layer
  void SetVirtualDraw ( int ); ///< access to virtual pattern layer drawing
  int GetVirtualDraw() const; ///< access to virtual pattern layer drawing


  /// insert a buffer of vec21 vectors
  void setVirtualBuffer ( int starting_vec,    // starting at vector number
			  const char *vec21buffer ); // buffer of vec21 vectors

  void setVirtualVectors ( int nvectors );

  // find 1st range of empty vectors in the declared range.
  // Returns true if there an empty range(s), and false if
  // the entire range is filled. When true, the srt, stp
  // arguments will contain the  actual values for the empty range
   bool FillRange ( int start, int stop, int *srt, int *stp );
  const char *get_tag(); ///< return which editor this is
  void SetNVectorsPerGroup( int num ); //VG UDIG

  void PosNow ( int, int );  ///< set the cursor position now
  void PosCache ( int, int );  ///< set the cached cursor position
  int GetCPosV() const;  ///< return cached cursor vector
  int GetCPosF() const; ///< return cached cursor field
  int GetEditedField() const; // return a field that has edits or -1 for none 152249

  // collect fields to validate from the editor
  void AddToValidate ( int vector, int field = PDFV_ALL_FIELDS ); ///< directive to validate
  int NumToValidate() const; ///< number of items to validate
  int GetToValidate ( int num, int *id, int *vec, int *field ); ///< get info out of validate
  void ClearToValidate(); ///< clears list of to validate items.
  int ProcessToValidate(); ///< do local validation returns number of shared,pattern items to still validate.

  // collect results of validation processing
  int NumValidated() const; ///< length of the failed to validate list
  int NumValidatedBad() const; //number of bad entries in validated list
  void AddValidated ( validateGrant & ); ///< add post validate results, needs to do a merge operation
  const validateGrant &GetValidatedIndex( int indx ); ///< return the structure at the index
  const validateGrant *GetValidated( int vector ); ///< maybe return structure at the vector number, may be NULL
  void ClearValidated(); ///< clears list of validated items.
  void ClearRegisteredFailure ( int vector, int field ); ///< clears a validated field failure
  void FixValidated( int v1, int ins, int del ); // 153038 fix in process validations.
  int matchLabelValidated ( int vec, std::string &label ); // 152895 label work


  // validation callback, which gets delegated to the caped so it can communicate
  // with the pattern to do the validation and then send back results.
  void AddValidateCB( void (*validate_function)( const void *), const void *cbArg); ///< Add a callback routine to be called when the pattern needs validation UDIG
  void RemoveValidateCB( void (*validate_function)( const void *), void *cbArg); ///< Remove a callback routine by routine pointer and argument UDIG

  void DebugDumpValidation ();  // dump state of validation structures
  int compare_vectors ( int vec ); ///< compare modbuf vs tilv vector strings, returns changed fields
  int changed_vectors ( int vec ); ///< returns changed fields for vector 154717

  void SetPatternLoaded();  ///< api to set the flag to say if the pattern was loaded
  void SetPatternUnloaded(); ///< api to unset the flag to say if the pattern was loaded

  int GetSERowView() const; ///< small editor row view enabled?
  void SetSERowView ( int vector, int viewstyle ); ///< set a small editor row view
  int GetSERowView ( int vector ) const; ///< get a small editor row view value
 
  // 152895 crud label db.  
  int label_num();  // number of labels
  int label_duplicate ( int num, std::string &label, std::vector<int> &locations );  // find duplicates
  int label_create ( const std::string &realname, int pvector, int hidden, int lvector ); // create a db record
  int label_delete ( int atlocalvector );  // delete a db record by vector
  int label_delete_local ( const std::string &realname, int lvector );  // delete local vector ONLY
  int label_update_pat ( const std::string &realname, int pvector, int hidden ); // update locations in db record  
  int fix_label_locations ( int vec, int nins, int ndel );  // fix label local locations
  int label_any ( const std::string &realname );  // are there any labels of this name
  const char *label_at_vector ( int atlocalvector );  // read label at vector
  int label_get_patloc (  const std::string &realname ); // read patterm label location
  int label_get_hidden (  const std::string &realname ); // read pattern label hidden value
  void label_clear() ; // clears the db when needed.
  void label_DebugDump(); // dunps the database for all to see.

  // tasatrya, SPR155654, 02 June 2015
  bool NeedLoadVectors(int nowVector);

};


#endif
