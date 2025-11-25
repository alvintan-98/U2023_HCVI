//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: BasePatternGenerator.hxx
// Created: Jan 26, 1996
// Description:
//

#ifndef BASEPATTERNGENERATOR_HXX
#define BASEPATTERNGENERATOR_HXX

#ifndef EAO_PRIMITIVES_HXX
#include <EAOPrimitives.hxx>
#endif

#ifndef EAO_INTERNALS_HXX
#include <EAOInternalObjs.hxx>
#endif

#ifndef EAO_INTERNAL_LISTS_HXX
#include <EAOInternalLists.hxx>
#endif

enum EVE_SignalDisplayInfo {
    EVE_ShSignalHidden	         = 0x80,
    EVE_ShSeparator              = 0x40,
    EVE_ShRadixBits  	         = 0x1F,
    EVE_ShBitsMinusSeparator     = 0xBF,
    EVE_ShBitsMinusHidden	 = 0x7F, 
    EVE_ShBitsMinusRadix	 = 0xE0
};

// types of SignalHeader Records
enum EVE_SHRecType {
    EVE_SH_SignalPin,    // record is for a single pin
    EVE_SH_ConstantPin,  // record is a constant pin
    EVE_SH_DuplicatePin, // record contains a duplicate pin
    EVE_SH_Bus           // record contains a SignalGroup
};

// types of comments allowed in EVE_CommentRec
enum EVE_CommentType {
    EVE_CommentText,
    EVE_CommentFilePtr
};

// container for comment info
class EVE_PatternCommentRec {
  public:
    EVE_PatternCommentRec(EVE_CommentType ctype, char* ctext): type(ctype), text(ctext) {}
    ~EVE_PatternCommentRec() {}
  private:
    friend class EAO_BaseTest;
    EVE_CommentType type;
    char*            text;
};



    //##################################################################################################
    //# EVE_PatternVector - This object is used for internal storage of the pattern vector information.
    //##################################################################################################

class EVE_PatternVector {
  public:
        // ---------------------------------------------------------------------------------
        // Constructor for EVE_PatternVector
        // ---------------------------------------------------------------------------------
    EVE_PatternVector() {}
    
        // ---------------------------------------------------------------------------------
        // Destructor 
        // ---------------------------------------------------------------------------------
    ~EVE_PatternVector() {}
    
        // ---------------------------------------------------------------------------------
        // Adds the signal_id specifed to the end of the SignalGroup list for this vector.
        // This information can be used by the pattern generator to recreate the groups
        // that this vector was created from.
        // ---------------------------------------------------------------------------------
    void AddSignalGroup(int signal_id);

        // ---------------------------------------------------------------------------------
        // This method returns a pointer to the alias character that is used by the specified
        // signal_id. If the signal_id is invalid or is not a signal_name (i.e., is a group),
        // NULL will be returned. This method is used by the PatternGenerator object when it is 
        // creating the vector string to output to the pattern file.
        // ---------------------------------------------------------------------------------
    const char* GetAlias(int signal_id) const;
    
        // ---------------------------------------------------------------------------------
        // This method returns a pointer the micro-instruction string for this vector. If
        // this vector does not have any micro-instructions, NULL is returned.
        // ---------------------------------------------------------------------------------
    const char* GetMicroInstr() const;

        // ---------------------------------------------------------------------------------
        // This method returns the WFTRefId for this vector. This id can then be converted
        // to the WFTRef by using GetWFTRefName method of the EAO.
        // ---------------------------------------------------------------------------------
    int GetWFTRefId() const;
    
  private:
    friend class EAO_BaseTest;
    friend class ExternalAccessObject;
    

        // ---------------------------------------------------------------------------------
        // This method adds the specified label to the PatternVector object. It should only
        // be used by the EAO AddPatternLabel method.
        // ---------------------------------------------------------------------------------
    void AddLabel(const char* label_name);
    
        // ---------------------------------------------------------------------------------
        // This method sets the alias character for the specified signal id and checks to see
        // if all the alias characters have been set for this vector. If all the alias characters
        // have been set, the return value will be 1; otherwise, the return value will be zero.
        // This method is used by the EAO ReportAliasSelection method.
        // ---------------------------------------------------------------------------------
    int SetAlias (int signal_id, char const alias);
    
        // ---------------------------------------------------------------------------------
        // This methods sets the WFTRefId for the vector. The return value is the completion
        // status of the method. If the wftref_id that is passed in is invalid, the method
        // will return a non-zero status; otherwise, zero is returned. This method is used by
        // the EAO ReportWFTRef method.
        // ---------------------------------------------------------------------------------
    int SetWFTRefId (int wftref_id);
    
        // ---------------------------------------------------------------------------------
        // This method copies the micro_inst string to the micro_inst field in the PatternVector
        // object. The method makes no attempt to validate the micro_instr content.
        // ---------------------------------------------------------------------------------
    void SetMicroInstr(const char* micro_inst);
    
        // ---------------------------------------------------------------------------------
        // The method adds a CommentRec object to the PatternVector. The type parameter is
        // used to indicate if the comment is literal_text (contained in the text string),
        // or if the comment is a file pointer. If the comment is a file pointer, the text
        // string will be displayed in the patternTool in a special color, and clicking on
        // that line will display the file that is pointed to by the file_ptr parameter.
        // ---------------------------------------------------------------------------------
    void AddComment (EVE_CommentType type, const char*text, const char*file_ptr = NULL);

    EVE_StringList            labels;
    EVE_StringList            vector;
    char*                     wftref;
    char*                     micro_inst;
    EVE_PatternCommentRecList comments;
    EVE_IndexList             group_list;
};

    //**************************************************************************************************
    //* EVE_PatternObj - This class contains the pattern data provided by the external program.
    //**************************************************************************************************
class EVE_PatternObj {
  public:
        // ---------------------------------------------------------------------------------
        // Constructor for the EVE_PatternObj
        // ---------------------------------------------------------------------------------
    EVE_PatternObj(int Initial_size, old_bool grow_vectors = false): initial_size(Initial_size), grow(grow_vectors) {}
    
        // ---------------------------------------------------------------------------------
        // Destructor 
        // ---------------------------------------------------------------------------------
    EVE_PatternObj() {}
    
  private:
    friend class EAO_BaseTest;
    int initial_size;
    old_bool grow;
    EVE_PatternVectorList vectors;
};

    //**************************************************************************************************
    //* EVE_PatternVectorLabelIterator - This class is a Iterator object for the EVE_PatternVectorLabel
    //*                                  class. It is used to cycle through the list of labels that are
    //*                                  contained in the EVE_PatternVector Object.  
    //**************************************************************************************************
class EVE_PatternVectorLabelIterator {
  public:
        // ---------------------------------------------------------------------------------
        // Constructor for the EVE_PatternVectorLabelIterator
        // ---------------------------------------------------------------------------------
    EVE_PatternVectorLabelIterator(const EVE_PatternVector* pv): index(0), obj(pv) {}
    
        // ---------------------------------------------------------------------------------
        // Destructor 
        // ---------------------------------------------------------------------------------
    ~EVE_PatternVectorLabelIterator() {}
    
        // ---------------------------------------------------------------------------------
        // Sets the internal index to point to the first label in the list.  When Next() is
        // called, the first label in the list will be returned.
        // ---------------------------------------------------------------------------------
    void Reset() {index = 0; }
    
        // ---------------------------------------------------------------------------------
        // Returns the next label in the EVE_PatternVector object. If all the labels have been
        // accessed already, the return value will be NULL.
        // ---------------------------------------------------------------------------------
    const char* Next();

  private:
    friend class EAO_BaseTest;
    int index;
    int  NumElements() const;
    const EVE_PatternVector* obj;
};

    //**************************************************************************************************
    //* EVE_PatternVectorCommentIterator - This class is a Iterator object for the EVE_PatternVector
    //*                                  class. It is used to cycle through the list of comments that are
    //*                                  contained in the EVE_PatternVector Object.  
    //**************************************************************************************************
class EVE_PatternVectorCommentIterator {
  public:
        // ---------------------------------------------------------------------------------
        // Constructor for the EVE_PatternVectorCommentIterator
        // ---------------------------------------------------------------------------------
    EVE_PatternVectorCommentIterator(const EVE_PatternVector* pv): index(0), obj(pv) {}
    
        // ---------------------------------------------------------------------------------
        // Destructor 
        // ---------------------------------------------------------------------------------
    ~EVE_PatternVectorCommentIterator() {}
    
        // ---------------------------------------------------------------------------------
        // Sets the internal index to point to the first label in the list.  When Next() is
        // called, the first label in the list will be returned.
        // ---------------------------------------------------------------------------------
    void Reset() { index = 0; }
    
        // ---------------------------------------------------------------------------------
        // Returns the next label in the EVE_PatternVector object. If all the labels have been
        // accessed already, the return value will be NULL.
        // ---------------------------------------------------------------------------------
    const EVE_PatternCommentRec* Next();

  private:
    friend class EAO_BaseTest;
    int index;
    int  NumElements() const;
    const EVE_PatternVector* obj;
};

       

    //##################################################################################################
    //# EVE_SignalHeaderRec - This object describes how one signal should be output as ASCII.
    //##################################################################################################

class EVE_SignalHeaderRec {
  public:
        // ---------------------------------------------------------------------------------
        // Constructor for the EVE_SignalHeader
        // ---------------------------------------------------------------------------------
    EVE_SignalHeaderRec(): signal_id(0), rec_type(EVE_SH_SignalPin), display_info(0), index(0) {}
    
        // ---------------------------------------------------------------------------------
        // Destructor for the EVE_SignalHeader
        // ---------------------------------------------------------------------------------
    ~EVE_SignalHeaderRec() {}

        // ---------------------------------------------------------------------------------
        // ---------------------------------------------------------------------------------
        // This method returns TRUE if the signal should be output with a leading space.
        // ---------------------------------------------------------------------------------
    old_bool ContainsSeparator() const { return (display_info & EVE_ShSeparator) == EVE_ShSeparator; }

        // ---------------------------------------------------------------------------------
        // This method returns True if the signal is not supposed to be output. This will be
        //true for ConstantPin and DuplicatePin signals.
        // ---------------------------------------------------------------------------------
    old_bool SignalHidden() const { return (display_info & EVE_ShSignalHidden) == EVE_ShSignalHidden; }

        // ---------------------------------------------------------------------------------

        // ---------------------------------------------------------------------------------

        // ---------------------------------------------------------------------------------
        // Return the id for the source pin of this duplicate pin, if not a duplicate pin
        
        // ---------------------------------------------------------------------------------

  private:
    friend class EAO_Test;
    friend class EAO_BaseTest;
    friend class EAO_SignalHeaderTest;
    friend class EVE_SignalHeader;
    friend class EAO_FileSignalHeaders;

        // ---------------------------------------------------------------------------------
        // This method is used to set the type, signal_id and separator fields of the
        // SignalHeaderRec object. It will be used by the EAO when it creates the EVE_SignalHeader.
        // ---------------------------------------------------------------------------------
    void SetSignalInfo (EVE_SHRecType type, int signal_id, old_bool separator);
    
        // ---------------------------------------------------------------------------------
        // This method is used to set the alias character that will be used for EVE_SignalHeaderRecs
        // that are of type SHConstantPin. The return value is the completion status of the
        // method; a return value of zero means the method was successful.
        // ---------------------------------------------------------------------------------
    void SetConstantAlias(char alias);
    
        // ---------------------------------------------------------------------------------
        // This method is used to set the pin to be duplicated by this record. This method
        // is only valid for EVE_SignalHeaderRecs that are of EVE_SH_DuplicatePin type. The
        // return value is the completion status of the method; a return value of zero means
        // the method was successful.
        // ---------------------------------------------------------------------------------
    void SetDuplicateSourcePin(int signal_id);

        // ---------------------------------------------------------------------------------
        // Set the radix for the bus. The radix must be an integer between 2 and 16, if it
        // is not a negative value will be returned. If it is valid 0 will be returned. This
        // method is only valid for bus records.
        // ---------------------------------------------------------------------------------
    int SetBusRadix(int radix);

        // ---------------------------------------------------------------------------------
        // This method sets the signal hidden flag. If the flag is true, the signal will
        // not be part of the ASCII pattern.
        // ---------------------------------------------------------------------------------
    void SetSignalHidden(old_bool value);
    
    int           signal_id;    
    EVE_SHRecType rec_type;
    int           display_info;
    int           index;
};

    //##################################################################################################
    //# EVE_SignalHeader - Contains the definition of how the pattern vector will be written
    //#                    to the .evo file.
    //##################################################################################################
class EVE_SignalHeader {
  public:
        // ---------------------------------------------------------------------------------
        // Constructor for the EVE_SignalHeader
        // ---------------------------------------------------------------------------------
    EVE_SignalHeader (const ExternalAccessObject* EAO):
        name (NULL),
        current_index(0),
        num_signal_ids(0),
        signal_id_to_sh_index(),
        num_signal_recs(0),
        recs(NULL),
        eao(EAO)

    {}
    
        // ---------------------------------------------------------------------------------
        // Destructor
        // ---------------------------------------------------------------------------------
    ~EVE_SignalHeader ();

        // ---------------------------------------------------------------------------------

        // ---------------------------------------------------------------------------------
        // Returns true, if the specified signal is used by this signal header.
        // ---------------------------------------------------------------------------------
    old_bool SignalUsed(int signal_id) const;

    
  private:
    friend class EAO_Test;
    friend class EAO_BaseTest;
    friend class EAO_SignalHeaderTest;
    friend class EVE_SignalHeaderIterator;
    friend class ExternalAccessObject;
    friend class EAO_FileSignalHeaders;


        // ---------------------------------------------------------------------------------
        // This method is used by the EAO to fill in the SignalIdToSHIndex lookup array.
        // ---------------------------------------------------------------------------------
    int SetSignalIdtoSHIndex(int signal_id, int index) { return signal_id_to_sh_index.Set(signal_id, index); }

        // ---------------------------------------------------------------------------------
        // Creates a EVE_SignalHeaderRec of type EVE_SH_SignalPin for the specified signal_id.
        // If separator is True, the pin will be written to the output file with a space preceding
        // the alias character. The return value is the completion status of the method; a return
        // value of zero means the record was added correctly.
        // ---------------------------------------------------------------------------------
    int AddSignalPin(int signal_id, old_bool separator, old_bool hidden = false);
    
        // ---------------------------------------------------------------------------------
        // Creates a SignalHeaderRec of type EV_SH_DuplicatePin for the specified signal_id.
        // The source_pin input parameter is the signal id of the pin that will be duplicated.
        // If separator is True, the pin will be written to the output file with a space
        // preceding the alias character. By default constant signals will not be output to
        // the pattern file (they are hidden signals).The return value is the completion status
        // of the method; a return value of zero means the record was added correctly.
        // ---------------------------------------------------------------------------------
    int AddDuplicateSignal (int signal_id, int source_pin, old_bool separator, old_bool hidden = true);
    
        // ---------------------------------------------------------------------------------
        // Creates a SignalHeaderRec of type SHConstantSignal for the specified signal_id.
        // The value parameter is the alias character that will be used for this signal.
        // If separator is True, the pin will be written to the output file with a space preceding
        // the alias character. By default constant signals will not be output to the pattern file
        // (they are hidden signals).The return value is the completion status of the method; a
        // return value of zero means the record was added correctly.
        // ---------------------------------------------------------------------------------
    int AddConstantSignal (int signal_id, const char value, old_bool separator, old_bool hidden = true);

    
        // ---------------------------------------------------------------------------------
        // ---------------------------------------------------------------------------------
    int AddBus (int signal_id, int radix, old_bool separator, old_bool hidden = false);

        // ---------------------------------------------------------------------------------
        // This method tells the SignalHeader object the definition process is complete.
        // The return value is the completion status of the method; a return value of zero
        // means the signal header definition is valid.
        // ---------------------------------------------------------------------------------
    int SignalDefinitionComplete();

        // ---------------------------------------------------------------------------------
        // This method returns the index of the SignalHeaderRec that defines how to output

        // ---------------------------------------------------------------------------------
        // ---------------------------------------------------------------------------------
    void SetName(const char* sh_name);

        // ---------------------------------------------------------------------------------
        // creates memory for the signal_header_recs and the signal_id_to_sh_index lookup
        // array.
        // ---------------------------------------------------------------------------------
    void PreSize(int num_recs, int num_signal_ids);

        // ---------------------------------------------------------------------------------
        // Adds a signal (used by the File interface routine), Returns 0 on 
        // ---------------------------------------------------------------------------------
    int AddSignal (int signal_id, EVE_SHRecType type, int disp_info, int index);
        
    char*                 name;
    int                   current_index;
    int                   num_signal_ids;
    EVE_IndexList         signal_id_to_sh_index;
    int                   num_signal_recs;
    EVE_SignalHeaderRec*  recs;
    const ExternalAccessObject* eao;
};

    //**************************************************************************************************
    //* EVE_SignalHeaderIterator - This class is a Iterator object for the EVE_SignalHeader class. It is
    //*                           used to cycle through the list of EVE_SignalHeaderRec that are contained
    //*                           in the EVE_SignalHeader Object. 
    //**************************************************************************************************
class EVE_SignalHeaderIterator {
  public:
        // ---------------------------------------------------------------------------------
        // Constructor for the EVE_SignalHeaderIterator
        // ---------------------------------------------------------------------------------
    EVE_SignalHeaderIterator(const EVE_SignalHeader* sg) : index(0), obj(sg) {}
    
        // ---------------------------------------------------------------------------------
        // Destructor 
        // ---------------------------------------------------------------------------------
    ~EVE_SignalHeaderIterator() {}
    
        // ---------------------------------------------------------------------------------
        // Sets the internal index to point to the first Signal in the list.  When Next() is
        // called, the first signal in the list will be returned.
        // ---------------------------------------------------------------------------------
    void Reset() { index = 0; }

        // ---------------------------------------------------------------------------------
        // ---------------------------------------------------------------------------------
    int  NumElements() const { return obj->num_signal_recs; }
        // ---------------------------------------------------------------------------------
        // Returns the next record in the EVE_SignalHeader object. If all the pins have been
        // accessed already, the return value will be NULL. The method also returns the id
        // for the signal in the id output argument.
        // ---------------------------------------------------------------------------------
    const EVE_SignalHeaderRec* Next();


  private:
    friend class EAO_BaseTest;
    int index;
    const EVE_SignalHeader* obj;
};




    //##################################################################################################
    //# EVE_BasePatternGenerator - This is the base class for pattern generators. The pattern generator
    //#                            is used to create the ASCII representaion of the pattern file.
    //##################################################################################################
class EVE_BasePatternGenerator {
  public:
        // ---------------------------------------------------------------------------------
        // Constructor for the BasePatternGenerator Object.
        // ---------------------------------------------------------------------------------
    EVE_BasePatternGenerator(const char* Pattern_path,
                             const char* Pattern_file_name,
                             const char* Pattern_name,
                             const char* Pattern_type,
                             ExternalAccessObject* Eao):
        pattern_path(Pattern_path),
        pattern_file_name (Pattern_file_name),
        pattern_name (Pattern_name),
        pattern_type(Pattern_type),
        eao(Eao)
    {}
    
        // ---------------------------------------------------------------------------------
        // the destructor for the BasePatternGenerator Object.
        // ---------------------------------------------------------------------------------
    virtual ~EVE_BasePatternGenerator() {}

        // ---------------------------------------------------------------------------------
        // 
        // ---------------------------------------------------------------------------------
    void SetPatternName (const char* name);

        // ---------------------------------------------------------------------------------
        // 
        // ---------------------------------------------------------------------------------
    const char* GetPatternName () const;
    
        // ---------------------------------------------------------------------------------
        // 
        // ---------------------------------------------------------------------------------
    int SetPatternPathName (const char* path_name);

        // ---------------------------------------------------------------------------------
        // 
        // ---------------------------------------------------------------------------------
    int SetPatternFileName (const char* name);
    
        // ---------------------------------------------------------------------------------
        // 
        // ---------------------------------------------------------------------------------
    int SetPatternType (const char* pat_type );    

        // ---------------------------------------------------------------------------------
        // 
        // ---------------------------------------------------------------------------------
    const char* GetPatternType () const;


  protected:
        // ---------------------------------------------------------------------------------
        // 
        // ---------------------------------------------------------------------------------
    virtual int  InitializeVectorFile () = 0;
        // ---------------------------------------------------------------------------------
        // 
        // ---------------------------------------------------------------------------------
    virtual int  OutputVector(int vector_num) = 0;
        // ---------------------------------------------------------------------------------
        // 
        // ---------------------------------------------------------------------------------
    virtual int  EndPattern() = 0;
        // ---------------------------------------------------------------------------------
        // 
        // ---------------------------------------------------------------------------------
    virtual int  CloseFile() = 0;
  
    
  private:
    friend class EAO_BaseTest;
        // ---------------------------------------------------------------------------------
        // 
        // ---------------------------------------------------------------------------------
    const EVE_PatternVector* GetVector(int vector_num) const;
        // ---------------------------------------------------------------------------------
        // 
        // ---------------------------------------------------------------------------------
    const EVE_SignalHeader* GetSignalHeader() const;

        // ---------------------------------------------------------------------------------
        // 
        // ---------------------------------------------------------------------------------
    const EVE_SignalGroup* GetSignalGroup (int signal_id) const;
    
        // ---------------------------------------------------------------------------------
        // 
        // ---------------------------------------------------------------------------------
    int GetWFTDef (int vector_num, int pin, EVE_WFTCell* waveform_cell);

    

    const char* pattern_path;
    const char* pattern_file_name;
    const char* pattern_name;
    const char* pattern_type;
    int   file_initialized;
    int   signal_header_id;
    ExternalAccessObject* eao;
};


    

// Local Variables:
// mode: c++
// c-file-style: "GaryStyle"
// End:
#endif

