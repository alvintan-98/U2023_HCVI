////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/objects/format_set/UNO_FormatSet.cpp
//
////////////////////////////////////////////////////////////////////////////////
#pragma once

#include <symtab.hxx>

#ifndef WF_FORMATS_HXX
#include <WFFormats.hxx>
#endif

static const UTL_StateType UNWF_EMPTY_EVENT = UTL_FIRST_STATE;

enum UNWF_PARAM_TYPE
{
    UNWF_PARAM_TYPE_UNDEF,
    UNWF_PARAM_TYPE_NAME,
    UNWF_PARAM_TYPE_NUMDATA,
    UNWF_PARAM_TYPE_AVAILABLE,
    UNWF_PARAM_TYPE_VARIATION,
    UNWF_PARAM_TYPE_ENTRY,
    UNWF_PARAM_TYPE_EVENTS,
    UNWF_PARAM_TYPE_LAST // keep this last
};

enum UNWF_IO_VARIATION
{
    UNWF_IO_INVALID,
    UNWF_IO_UNIDIRECT,
    UNWF_IO_BIDIRECT,
    UNWF_LAST  // keep this last
};

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

class UNO_FormatSet;

class UNO_WaveformFormat : public BaseSharedObject {
private:
    int                       formatId;
    evWaveformFormatType      formatType;
    sm_chrptr                 formatName;
    int                       numEvents;
    Chrptr1dArray             eventNames;
    EVW_FMT_USAGE	          formatFlag;

    UNO_FormatSetPtr          formatSet;
    int                       numData;
    Chrptr1dArray             availabilityIO;
    bool                      availabilityUpdated;
    ByteArray                 eventIdsIOUnidirect;
    ByteArray                 eventIdsIOBidirect;

    UNO_WaveformFormat (const UNO_WaveformFormat &other); // Copy constructor (Not implemented)
    UNO_WaveformFormat &operator= (const UNO_WaveformFormat &other); // Assignment operator (Not implemented)
    ~UNO_WaveformFormat ();

    // for ObjectProcessor
    void SaveIOVariation(FILE *file, int indent, int num, UNWF_IO_VARIATION iovar) const;

    friend bool ev_WFF_Deallocate (int format_id);
    friend bool ev_WFF_Deallocate (UNO_WaveformFormat *WFFPtr);

    UTL_TableWFType ConvertFormatType(evWaveformFormatType type);
    void CreateEntryEvent ();
    
public:
    UNO_WaveformFormat (UNO_FormatSet *fmtSet);
    UNO_WaveformFormat (UNO_FormatSet *fmtSet, const char *fmtName);
    UNO_WaveformFormat (UNO_FormatSet *fmtSet, const char *fmtName, int insert_index);
    UNO_WaveformFormat (UNO_FormatSet *fmtSet, const char *fmtName, evWaveformFormatType fmtType);
    UNO_WaveformFormat (UNO_FormatSet *fmtSet, const UNO_WaveformFormat &other); // Copy constructor

    operator int() const;
    int GetFormatId () const;
    evWaveformFormatType GetWaveformFormatType () const;
    bool SetWaveformFormatType (evWaveformFormatType format_type);
    const char *GetFormatName () const;
    bool SetFormatName (const char *name);
    int GetNumEvents () const;
    UTL_StateType GetEvent(int index, UNWF_IO_VARIATION variation ) const;
    bool SetEvent(int index, UNWF_IO_VARIATION variation, UTL_StateType event);
    bool SetEvent(int index, UNWF_IO_VARIATION variation, const char* event_str);
    const char *GetEventName (int index) const;
    bool SetEventName (int index, const char *event_name);
    bool InsertEventAndName (int index);
    bool DeleteEventAndName (int index);
    int  FindEventIndex (const char *event_name) const;
    int GetNumData() const;
    bool SetNumData(int num_data);
    bool SetNumData(const char* num_data_str);
    const char* GetAvailability(UNWF_IO_VARIATION variation);
    bool SetAvailability(UNWF_IO_VARIATION variation, const char* digital_type_names);
    void UpdateAvailability();
    void UpdateAvailability(UNWF_IO_VARIATION variation);

    bool IsUserDefined () const;
    void SetUserDefined (bool user_defined);
    bool IsFormatUsed () const;
    void SetFormatUsed ();       // Note that once it is set, it will not be reset until exit
    EVW_FMT_USAGE   GetFormatFlag () const;
    void SetFormatFlag (EVW_FMT_USAGE   bits);
    void ResetFormatFlag (EVW_FMT_USAGE   bits);
    bool HasFormatFlag (EVW_FMT_USAGE   bits) const;
    static const char* GetParameterHelpInfo(UNWF_PARAM_TYPE param);
    static const char* GetVariationString(UNWF_IO_VARIATION var);
    static const char* GetVariationStringToDisplay(UNWF_IO_VARIATION var);

//protected:
    void DebugDump(FILE *fout, int indent)	const;

    bool Valid() const;
    bool IsChanged() const;

    // for ObjectProcessor
    void Save(FILE *file, int indent) const;
    static int GetKeyword(UTL_StateType state);
};

inline EVW_FMT_USAGE UNO_WaveformFormat::GetFormatFlag () const      { return formatFlag; }
inline void UNO_WaveformFormat::SetFormatFlag (EVW_FMT_USAGE bits)	{ formatFlag = (EVW_FMT_USAGE) (formatFlag | bits); }
inline void UNO_WaveformFormat::ResetFormatFlag (EVW_FMT_USAGE bits)	{ formatFlag = (EVW_FMT_USAGE) (formatFlag & ~bits); }
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------


class UNO_FormatSet : public BaseSymbol
{
    public:
        UNO_FormatSet();
        UNO_FormatSet(const char *formatSetName);
        UNO_FormatSet(const UNO_FormatSet& source_fmtSet);
        ~UNO_FormatSet();

        UNO_WaveformFormat *      AddFormat(const char *name, int insert_index = -1);
        int                       RegisterFormat(const UNO_WaveformFormat *fmtPtr, int insert_index = -1);
        void                      UnregisterFormat(const UNO_WaveformFormat *fmtPtr);
        bool                      RemoveFormat(int index);
        void                      DeleteAllFormats();
        
        int                       GetNumFormats() const;
        UNO_WaveformFormat *      GetFormat(int index);
        const UNO_WaveformFormat *GetFormat(int index) const;
        UNO_WaveformFormat *      GetFormat(const char *format_name);
        const UNO_WaveformFormat *GetFormat(const char *format_name) const;
        UNO_WaveformFormat *      GetFormatById(int format_id);
        // Drive/Compare type specific index methods for GUI
        UNO_WaveformFormat *      AddFormat(const char *name, evWaveformFormatType format_type, int insert_type_index = -1);
        bool                      RemoveFormat(evWaveformFormatType format_type, int type_index);
        int                       GetNumFormats(evWaveformFormatType format_type) const;
        UNO_WaveformFormat *      GetFormat(evWaveformFormatType format_type, int type_index);
        int                       GetGlobalIndex(evWaveformFormatType format_type, int type_index) const;

        void                      GetFormatSelections (evWaveformFormatType format_type, EV_FormatFilter filter, ConstCharPtrArray &formatNames) const;
        int                       GetNumFormats (evWaveformFormatType format_type, VIntArray &ids);
        
    protected:
        virtual boolean ParseAndLoad__vtl();
        virtual void    SetAncChange__vtl(BaseStatusObj*    obj,
                const EVO_Status& status,
                EVO_StatusData*   data);
    public:
        virtual void    DebugDump__vtl(FILE*        file   = stderr,
                unsigned int indent = 0,
                const char*  select = NULL) const;

    private:
        UNO_WaveformFormatArray   WFFormatArray;
};

