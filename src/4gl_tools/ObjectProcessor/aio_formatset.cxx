////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
// #include "aio.hxx"
// #include "include/object_load.hxx"
// #include "aio.tab.h"
// #include "aio_formatset.hxx"

// #include "CodedString.hxx"
#include "BaseSymbolLoadVisitor.h"
#include "ObjectProcessorUtils.h"
#include "ProgramDataObjectFactory.h"
#include "program_data/FormatSet.h"
#include "include/WFFormats.hxx"
#include "include/UNO_FormatSet.h"

using namespace std;
using namespace stgcore;
using namespace stgcore::ObjectProcessor;

// Register the GetFormatSet function (which takes a FormatSet BaseSymbol object as input and
// outputs a ProgramData::FormatSet object) with the central dispatcher.
std::shared_ptr<ProgramData::FormatSet> GetFormatSet(const BaseSymbol* object);
namespace {
    RegisterFactoryFunction registerFormatSet(EV_FORMAT_SET, GetFormatSet);
}

ProgramData::FormatSet_FormatType convert(evWaveformFormatType columnType)
{
    switch (columnType)
    {
    case evwft_DriveFormat: return ProgramData::FormatSet_FormatType::Drive; break;
    case evwft_CompareFormat: return ProgramData::FormatSet_FormatType::Compare; break;
    }
    throw runtime_error(string(__FUNCTION__) + " unknown enum type");
    return ProgramData::FormatSet_FormatType::Drive;
}

evWaveformFormatType convert(ProgramData::FormatSet_FormatType columnType)
{
    switch (columnType)
    {
    case ProgramData::FormatSet_FormatType::Drive: return evwft_DriveFormat; break;
    case ProgramData::FormatSet_FormatType::Compare: return evwft_CompareFormat; break;
    }
    // shouldn't happen, we have all cases covered
    return evwft_DriveFormat;
}

ProgramData::FormatSet_EventType convert(UTL_StateType eventType)
{
    switch (eventType)
    {
    case UTL_DR_H: return ProgramData::FormatSet_EventType::DriveHigh; break;
    case UTL_DR_L: return ProgramData::FormatSet_EventType::DriveLow; break;
    case UTL_DR_P: return ProgramData::FormatSet_EventType::DriveOn; break;
    case UTL_DR_OFF: return ProgramData::FormatSet_EventType::DriveOff; break;
    case UTL_DR_D: return ProgramData::FormatSet_EventType::DriveData; break;
    case UTL_DR_DNOT: return ProgramData::FormatSet_EventType::DriveDataNot; break;
    case UTL_CP_H: return ProgramData::FormatSet_EventType::CompareHigh; break;
    case UTL_CP_L: return ProgramData::FormatSet_EventType::CompareLow; break;
    case UTL_CP_D: return ProgramData::FormatSet_EventType::CompareData; break;
    case UTL_CP_DNOT: return ProgramData::FormatSet_EventType::CompareDataNot; break;
    case UTL_CP_CLOSE_D: return ProgramData::FormatSet_EventType::CompareClose; break;
    case UTL_CP_OPEN_D: return ProgramData::FormatSet_EventType::CompareOpenData; break;
    case UTL_CP_OPEN_H: return ProgramData::FormatSet_EventType::CompareOpenHigh; break;
    case UTL_CP_OPEN_L: return ProgramData::FormatSet_EventType::CompareOpenLow; break;
    case UTL_CP_OPEN_F: return ProgramData::FormatSet_EventType::CompareOpenFloat; break;
    case UTL_CP_F: return ProgramData::FormatSet_EventType::CompareFloat; break;
    case UTL_XCARE: return ProgramData::FormatSet_EventType::UnknownPrevious; break;
    case UTL_DR_D2: return ProgramData::FormatSet_EventType::DriveData2; break;
    case UTL_DR_D3: return ProgramData::FormatSet_EventType::DriveData3; break;
    case UTL_DR_D2_NOT: return ProgramData::FormatSet_EventType::DriveData2Not; break;
    case UTL_DR_D3_NOT: return ProgramData::FormatSet_EventType::DriveData3Not; break;
    case UTL_CP_FNOT: return ProgramData::FormatSet_EventType::CompareValid; break;
    case UTL_CP_OPEN_FNOT: return ProgramData::FormatSet_EventType::CompareOpenValid; break;
    case UTL_CP_D2: return ProgramData::FormatSet_EventType::CompareData2; break;
    case UTL_CP_D3: return ProgramData::FormatSet_EventType::CompareData3; break;
    case UTL_CP_OPEN_D2: return ProgramData::FormatSet_EventType::CompareOpenData2; break;
    case UTL_CP_D2_NOT: return ProgramData::FormatSet_EventType::CompareData2Not; break;
    case UTL_CP_D3_NOT: return ProgramData::FormatSet_EventType::CompareData3Not; break;
    }
    throw runtime_error(string(__FUNCTION__) + " unknown enum type");
    return ProgramData::FormatSet_EventType::DriveHigh;
}

// Yes, converting the FIELD, so we can return default if not set
UTL_StateType convert(const ProgramData::Field<ProgramData::FormatSet_EventType>& eventType)
{
    if (!eventType)
        return UTL_FIRST_STATE;

    switch (*eventType)
    {
    case ProgramData::FormatSet_EventType::DriveHigh: return UTL_DR_H; break;
    case ProgramData::FormatSet_EventType::DriveLow: return UTL_DR_L; break;
    case ProgramData::FormatSet_EventType::DriveOn: return UTL_DR_P; break;
    case ProgramData::FormatSet_EventType::DriveOff: return UTL_DR_OFF; break;
    case ProgramData::FormatSet_EventType::DriveData: return UTL_DR_D; break;
    case ProgramData::FormatSet_EventType::DriveDataNot: return UTL_DR_DNOT; break;
    case ProgramData::FormatSet_EventType::CompareHigh: return UTL_CP_H; break;
    case ProgramData::FormatSet_EventType::CompareLow: return UTL_CP_L; break;
    case ProgramData::FormatSet_EventType::CompareData: return UTL_CP_D; break;
    case ProgramData::FormatSet_EventType::CompareDataNot: return UTL_CP_DNOT; break;
    case ProgramData::FormatSet_EventType::CompareClose: return UTL_CP_CLOSE_D; break;
    case ProgramData::FormatSet_EventType::CompareOpenData: return UTL_CP_OPEN_D; break;
    case ProgramData::FormatSet_EventType::CompareOpenHigh: return UTL_CP_OPEN_H; break;
    case ProgramData::FormatSet_EventType::CompareOpenLow: return UTL_CP_OPEN_L; break;
    case ProgramData::FormatSet_EventType::CompareOpenFloat: return UTL_CP_OPEN_F; break;
    case ProgramData::FormatSet_EventType::CompareFloat: return UTL_CP_F; break;
    case ProgramData::FormatSet_EventType::UnknownPrevious: return UTL_XCARE; break;
    case ProgramData::FormatSet_EventType::DriveData2: return UTL_DR_D2; break;
    case ProgramData::FormatSet_EventType::DriveData3: return UTL_DR_D3; break;
    case ProgramData::FormatSet_EventType::DriveData2Not: return UTL_DR_D2_NOT; break;
    case ProgramData::FormatSet_EventType::DriveData3Not: return UTL_DR_D3_NOT; break;
    case ProgramData::FormatSet_EventType::CompareValid: return UTL_CP_FNOT; break;
    case ProgramData::FormatSet_EventType::CompareOpenValid: return UTL_CP_OPEN_FNOT; break;
    case ProgramData::FormatSet_EventType::CompareData2: return UTL_CP_D2; break;
    case ProgramData::FormatSet_EventType::CompareData3: return UTL_CP_D3; break;
    case ProgramData::FormatSet_EventType::CompareOpenData2: return UTL_CP_OPEN_D2; break;
    case ProgramData::FormatSet_EventType::CompareData2Not: return UTL_CP_D2_NOT; break;
    case ProgramData::FormatSet_EventType::CompareData3Not: return UTL_CP_D3_NOT; break;
    }

    // shouldn't happen, we have all cases covered
    return UTL_FIRST_STATE;
}

//------------------------------------------------------------------------------
void loadVariation(UNO_WaveformFormat& format, UNWF_IO_VARIATION type,
                   const char*                                                              ioName,
                   const ProgramData::FormatSet&                                            programDataObject,
                   const std::vector<ProgramData::Field<ProgramData::FormatSet_EventType>>& events,
                   int max, int offset)
{
    int num = events.size();
    // check if has more events than EventNames
    if (num > max)
    {
        for (int idx = max; idx < num; ++idx)
        {
            if (events[idx])
            {
                ObjectProcessorAdvisory("%s has more events than EventNames in Format %s "
                                        "and they are ignored",
                                        ioName, format.GetFormatName());
            }
        }
        num = max;
    }

    // load defined events
    for (int idx = 0; idx < num; ++idx)
        format.SetEvent(idx + offset, type, convert(events[idx]));

    // set to default if has less than max
    for (int idx = num; idx < max; ++idx)
        format.SetEvent(idx + offset, type, UTL_FIRST_STATE);
}

void LoadFormat(UNO_FormatSet& formatset, const ProgramData::FormatSet& programDataObject, const ProgramData::FormatSet_Format& formatToLoad)
{
    std::string formatToLoadName(formatToLoad.name.value_or(""));
    UNO_WaveformFormat* format = formatset.AddFormat(formatToLoadName.c_str());
    if (!format)
        return;

    if (formatToLoad.type)
        format->SetWaveformFormatType(convert(*formatToLoad.type));

    if (formatToLoad.numData.value_or(-1) >= 0)
        format->SetNumData(*formatToLoad.numData);

    int max = formatToLoad.eventNames.size();
    if (max < 1)
    {
        ObjectProcessorError("Missing EventNames in Format %s", formatToLoadName.c_str());
        return;
    }
    std::vector<ProgramData::Field<ProgramData::FormatSet_EventType>> ioUniVector(formatToLoad.ioUnidirect);
    std::vector<ProgramData::Field<ProgramData::FormatSet_EventType>> ioBiVector(formatToLoad.ioBidirect);
    std::vector<ProgramData::Field<std::string>>                      ioEventVector(formatToLoad.eventNames);
    //--------------------------
    // This part of code added for implementation of 5c section of SPR151751:
    // Examine the length of the remaining entries and remove the
    // ending "Off" or "On" at the end of the __EventNames as found.
    if ((ioEventVector[max - 1].value_or("") == "On") || (ioEventVector[max - 1].value_or("") == "Off"))
    {
        int unidirEvents = ioUniVector.size();
        int bidirEvents  = ioBiVector.size();
        // Decrease the number of events if the exist an ', 'at the end of list of events
        // e.g  __IOVariation IONone { __UnknownPrevious, __DriveOn, __DriveData, __DriveLow,  }
        // event with empty value ', ' (after __DriveLow).
        if (unidirEvents > 0 && (!ioUniVector[unidirEvents - 1]))
            unidirEvents--;
        if (bidirEvents > 0 && (!ioBiVector[bidirEvents - 1]))
            bidirEvents--;
        int maxEvent = std::max(unidirEvents, bidirEvents);
        if (max > maxEvent)
        {
            ioUniVector.pop_back();
            ioBiVector.pop_back();
            ioEventVector.pop_back();
            max--;
        }
    }
    //--------------------------

    // make spaces for events and names
    int offset = 0;
    if (ioEventVector[0].value_or("") != "Entry")
    { // add Entry if not the first one
        offset = 1;
        format->InsertEventAndName(max);
        format->SetEventName(0, "Entry");
        format->SetEvent(0, UNWF_IO_UNIDIRECT, UTL_NO_STATE); // set to UnknownPrevious
        format->SetEvent(0, UNWF_IO_BIDIRECT, UTL_NO_STATE);
    }
    else
        format->InsertEventAndName(max - 1);

    // event name
    for (int idx = 0; idx < max; ++idx)
    {
        if (ioEventVector[idx])
            format->SetEventName(idx + offset, ioEventVector[idx].value().c_str());
        else
            format->SetEventName(idx + offset, NULL);
    }

    // IOVariation
    loadVariation(*format, UNWF_IO_UNIDIRECT, "IOUnidirect", programDataObject, ioUniVector, max, offset);
    loadVariation(*format, UNWF_IO_BIDIRECT, "IOBidirect", programDataObject, ioBiVector, max, offset);
}

void BaseSymbolLoadVisitor::visit(const ProgramData::FormatSet& programDataObject)
{
    if (object->GetType() != EV_FORMAT_SET)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    UNO_FormatSet* formatSet = static_cast<UNO_FormatSet*>(object);

    if (formatSet == nullptr)
        return;

    object->SetLoaded();

    // Transfer base object properties to base symbol
    LoadBaseSymbol(programDataObject, formatSet);

    // load FormatSet specific parameters
    for (auto& format : programDataObject.formats)
    {
        if (format)
            LoadFormat(*formatSet, programDataObject, *format);
    }
}

ProgramData::FormatSet_Format GetFormatSet_Format(const UNO_WaveformFormat* waveformFormat)
{
    ProgramData::FormatSet_Format rval;
    if (waveformFormat)
    {
        rval.name = waveformFormat->GetFormatName();
        if (waveformFormat->GetWaveformFormatType() != evWaveformFormatType::evwft_InvalidFormat)
            rval.type = convert(waveformFormat->GetWaveformFormatType());
        rval.numData  = waveformFormat->GetNumData();
        int numEvents = waveformFormat->GetNumEvents();
        rval.eventNames.resize(numEvents);
        rval.ioUnidirect.resize(numEvents);
        rval.ioBidirect.resize(numEvents);
        // event names
        for (int idx = 0; idx < numEvents; ++idx)
        {
            const char* name = waveformFormat->GetEventName(idx);

            if (!name || !*name)
            { // set a unique name if not defined
                for (int cnt = 1; true; ++cnt)
                {
                    char buf[128];
                    snprintf(buf, 128, "NONAME%d", cnt);
                    if (waveformFormat->FindEventIndex(buf) < 0)
                    { // not found
                        const_cast<UNO_WaveformFormat*>(waveformFormat)->SetEventName(idx, buf);
                        break;
                    }
                }
                name = waveformFormat->GetEventName(idx);
            }
            if (name)
                rval.eventNames[idx] = name;

            try
            {
                rval.ioUnidirect[idx] = convert(waveformFormat->GetEvent(idx, UNWF_IO_UNIDIRECT));
            }
            catch (exception&)
            {
            }
            try
            {
                rval.ioBidirect[idx] = convert(waveformFormat->GetEvent(idx, UNWF_IO_BIDIRECT));
            }
            catch (exception&)
            {
            }
        }
    }
    return rval;
}

std::shared_ptr<ProgramData::FormatSet> GetFormatSet(const BaseSymbol* object)
{
    tr_check_shm_sem_c                      CheckShm(__FILE__, __LINE__);
    std::shared_ptr<ProgramData::FormatSet> rval = std::shared_ptr<ProgramData::FormatSet>(new ProgramData::FormatSet());

    // verify passed in object is expected type
    if (!object || object->GetType() != EV_FORMAT_SET)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    SaveBaseSymbol(object, *rval); // transfer base object fields from BaseSymbol to ProgramData object

    const UNO_FormatSet* formatSet = static_cast<const UNO_FormatSet*>(object);
    int                  num       = formatSet->GetNumFormats();
    for (int idx = 0; idx < num; ++idx)
    {
        const UNO_WaveformFormat* format = formatSet->GetFormat(idx);
        if (format && format->Valid())
        {
            ProgramData::FormatSet_Format pdFormat = GetFormatSet_Format(formatSet->GetFormat(idx));
            rval->formats.push_back(pdFormat);
        }
    }
    return rval;
}


///////////////////////////////////////////////////////////////////////////////////////
// OLD CODE
//------------------------------------------------------------------------------
#ifdef LEGACY_ASCII
void UNA_Format::load(UNO_FormatSet& formatset)
{
    UNO_WaveformFormat* format = formatset.AddFormat(_name);
  if (!format)
    return;
  
  if (_type != evwft_InvalidFormat)
    format->SetWaveformFormatType(_type);

  if (_numData >= 0)
    format->SetNumData(_numData);

  int max = _eventNames.get_last() + 1;
    if (max <= 0)
    {
    EV_AIO_ERR_1("Missing EventNames in Format %s", _name);
    return;
  }
  //--------------------------
  // This part of code added for implementation of 5c section of SPR151751:
  // Examine the length of the remaining entries and remove the 
  // ending "Off" or "On" at the end of the __EventNames as found. 
    if ((strcmp(_eventNames[max - 1], "On") == 0) || (strcmp(_eventNames[max - 1], "Off") == 0))
    {
    int unidirEvents = _ioUnidirect.size();
    int bidirEvents = _ioBidirect.size();
    // Decrease the number of events if the exist an ', 'at the end of list of events
    // e.g  __IOVariation IONone { __UnknownPrevious, __DriveOn, __DriveData, __DriveLow,  }
    // event with empty value ', ' (after __DriveLow)  equals to '0'.
        if (unidirEvents > 0 && (_ioUnidirect[unidirEvents - 1] == 0))
      unidirEvents--;
        if (bidirEvents > 0 && (_ioBidirect[bidirEvents - 1] == 0))
      bidirEvents--;
    int maxEvent = std::max(unidirEvents, bidirEvents);
        if (max > maxEvent)
        {
      _ioUnidirect.pop_back();
      _ioBidirect.pop_back();
      _eventNames.remove_pointer_address(_eventNames.get_last());
      max--;
    }
  }
  //--------------------------

  // make spaces for events and names
  int offset = 0;
    if (strcmp(_eventNames[0], "Entry") != 0)
    { // add Entry if not the first one
    offset = 1;
    format->InsertEventAndName(max);
    format->SetEventName(0, "Entry");
        format->SetEvent(0, UNWF_IO_UNIDIRECT, UTL_NO_STATE); // set to UnknownPrevious
    format->SetEvent(0, UNWF_IO_BIDIRECT, UTL_NO_STATE);
  }
  else
    format->InsertEventAndName(max - 1);

  // event name
  for (int idx = 0; idx < max; ++idx)
    format->SetEventName(idx + offset, _eventNames[idx]);
  
  // IOVariation
    loadVariation(*format, UNWF_IO_UNIDIRECT, "IOUnidirect", _ioUnidirect, max, offset);
  loadVariation(*format, UNWF_IO_BIDIRECT, "IOBidirect", _ioBidirect,  max, offset);
}

//------------------------------------------------------------------------------
void UNA_Format::loadVariation(UNO_WaveformFormat& format, UNWF_IO_VARIATION type,
                               const char* ioName, EventTypes& events,
                               int max, int offset)
{
  int num = events.size();

  // check if has more events than EventNames
    if (num > max)
    {
        for (int idx = max; idx < num; ++idx)
        {
      if (events[idx] != DefaultType)
        EV_AIO_Advisory_2("%s has more events than EventNames in Format %s "
                                  "and they are ignored",
                                  ioName, _name);
    }
    num = max;
  }

  // load defined events
  for (int idx = 0; idx < num; ++idx)
    format.SetEvent(idx + offset, type, events[idx]);

  // set to default if has less than max
  for (int idx = num; idx < max; ++idx)
    format.SetEvent(idx + offset, type, DefaultType);
}


////////////////////////////////////////////////////////////////////////////////
//  Class UNA_FormatSet
////////////////////////////////////////////////////////////////////////////////

//------------------------------------------------------------------------------
boolean UNA_FormatSet::Load()
{
    throw std::runtime_error(__PRETTY_FUNCTION__);

    if (GetShmAddr())
        return TRUE; // Already loaded

    UNO_FormatSet* formatset = 0;
    if (GetName())
    {
        UNO_FormatSet* obj = (UNO_FormatSet*)TR_FindSymbol(GetName(), GetObjType());
        if (!obj)
            return FALSE;

      boolean request = FALSE;
      boolean overlay = FALSE;
        InternalObjectValue* iov     = ObjectProcess::RequestOverlay(obj, request, overlay);

      // if requested and then confirmed by user to do overlay
        if (request && overlay)
        {
         obj->Destruct(TRUE);
            obj = new (BASE_SHMINFO) UNO_FormatSet(GetName());
            if (iov)
                iov->set_internal_value(obj);
        }

        if (iov)
            delete iov;
      obj->ResetOverlay();
        if (obj->IsLoaded())
            return TRUE;
      obj->SetLoaded();
        if (request && !overlay)
            return TRUE;
      formatset = obj;
   }
   else
        formatset = new (BASE_SHMINFO) UNO_FormatSet();

   EV_ASSERT2(formatset, "Unable to create %s, %s",
              EV_NS(ev_GetAsciiTypeStr(GetObjType())), EV_NS(GetName()));
   SetShmAddr(formatset);

    if (GetComment())
    {
      CodedString buf;
      formatset->PutComment(buf.GetDecodeString(GetComment()));
   }

   if (GetFlavorFilter())
      formatset->PutFlavorFilter(GetFlavorFilter());

    formatset->SetUserPrivacy(GetPrivacy());
    
   // load FormatSet specific parameters

   int num = _formats.get_last();
    for (int idx = 0; idx <= num; ++idx)
    {
        UNA_Format* format = _formats[idx];
      if (format)
         format->load(*formatset);
   }


   return TRUE;
}


////////////////////////////////////////////////////////////////////////////////
//  Class UNO_FormatSet
////////////////////////////////////////////////////////////////////////////////

//------------------------------------------------------------------------------
void UNO_FormatSet::Save__vtl(FILE* file, int indent)
{

   if (!file || Status_NeedSave() == FALSE)
      return;

    const char* indentStr = EV_NS(Indent(indent + 1));
   EVResource KeyWord(EV_KEYWORD);

   fprintf(file, "%s %s {\n", EV_NS(ev_GetAsciiTypeStr(GetType())), EV_NS(GetName()));

    const char* comment = BaseSymbol::GetComment();
    if (comment && comment[0])
    {
      CodedString buf;
      fprintf(file, "%s%s = \"%s\";\n", indentStr,
                                        EV_NS(MAKE_KEYWORD(EVA_COMMENT)),
                                        EV_NS(buf.GetEncodeString(comment)));
   }
   if (GetFlavorFilter())
      fprintf(file, "%s%s = \"%s\";\n", indentStr,
                                        EV_NS(MAKE_KEYWORD(EVA_FLAVOR_FILTER)),
                                        EV_NS(GetFlavorFilter()));

    if (GetUserPrivacy() != BaseSymbol::Privacy::Inherit)
        fprintf (file, "%s%s = %s;\n", indentStr, EV_NS(MAKE_KEYWORD (UNA_PRIVACY)), BaseSymbol::to_string(GetUserPrivacy()).c_str());

   // FormatSet specific paramters

   int num = GetNumFormats();
    for (int idx = 0; idx < num; ++idx)
    {
        const UNO_WaveformFormat* format = GetFormat(idx);
      if (format && format->Valid())
         format->Save(file, indent + 1);
   }

   fprintf(file, "}\n");
}

////////////////////////////////////////////////////////////////////////////////
//  Class UNO_WaveformFormat
////////////////////////////////////////////////////////////////////////////////

//------------------------------------------------------------------------------
void UNO_WaveformFormat::Save(FILE* file, int indent) const
{
    const char* indentStr = EV_NS(Indent(indent + 1));
   EVResource KeyWord(EV_KEYWORD);

   fprintf(file, "%s%s %s {\n", EV_NS(Indent(indent)), 
                 EV_NS(MAKE_KEYWORD(EVA_FORMAT)), EV_NS(GetFormatName()));

    switch (GetWaveformFormatType())
    {
     case evwft_DriveFormat:
       fprintf(file, "%s%s = Drive;\n", indentStr, EV_NS(MAKE_KEYWORD(EVA_TYPE)));
       break;

     case evwft_CompareFormat:
       fprintf(file, "%s%s = Compare;\n", indentStr, EV_NS(MAKE_KEYWORD(EVA_TYPE)));
       break;
   }

   fprintf(file, "%s%s = %d;\n", indentStr, EV_NS(MAKE_KEYWORD(UNA_NUM_DATA)), GetNumData());

   // event names
   fprintf(file, "%s%-25s {", indentStr, EV_NS(MAKE_KEYWORD(UNA_EVENT_NAMES))); 
   int num = GetNumEvents();
    for (int idx = 0; idx < num; ++idx)
    {
        const char* name = GetEventName(idx);

        if (!name || !*name)
        { // set a unique name if not defined
            for (int cnt = 1; true; ++cnt)
            {
                char buf[128];
                snprintf(buf, 128, "NONAME%d", cnt);
                if (FindEventIndex(buf) < 0)
                { // not found
                    const_cast<UNO_WaveformFormat*>(this)->SetEventName(idx, buf);
           break;
         }
       }

       name = GetEventName(idx);
     }

     fprintf(file, " %s", name);
     if (idx < num - 1) // not the last one
       fprintf(file, ",");
   }
   fprintf(file, " }\n");

   // IOVariations
   SaveIOVariation(file, indent + 1, num, UNWF_IO_UNIDIRECT);
   SaveIOVariation(file, indent + 1, num, UNWF_IO_BIDIRECT);

   fprintf(file, "%s}\n", EV_NS(Indent(indent)));
}

//------------------------------------------------------------------------------
void UNO_WaveformFormat::SaveIOVariation(FILE* file, int indent, int numEvents,
                                         UNWF_IO_VARIATION iovar) const
{
   EVResource KeyWord(EV_KEYWORD);

   fprintf(file, "%s%s %-11s {", EV_NS(Indent(indent)),
           EV_NS(MAKE_KEYWORD(UNA_IOVARIATION)), GetVariationString(iovar)); 
    for (int idx = 0; idx < numEvents; ++idx)
    {
     int keyword = GetKeyword(GetEvent(idx, iovar));
     fprintf(file, " ");
     if (keyword >= 0)
       fprintf(file, "%s", EV_NS(MAKE_KEYWORD(keyword)));

     if (idx < numEvents - 1) // not the last one
       fprintf(file, ",");
   }

   fprintf(file, " }\n");
}


//------------------------------------------------------------------------------
int UNO_WaveformFormat::GetKeyword(UTL_StateType state)
{
   EVResource KeyWord(EV_KEYWORD);
    switch (state)
    {
     case UTL_DR_H:         return EVA_DriveHigh;
     case UTL_DR_L:         return EVA_DriveLow;
     case UTL_DR_P:         return EVA_DriveOn;
     case UTL_DR_OFF:       return EVA_DriveOff;
     case UTL_DR_D:         return EVA_DriveData;
     case UTL_DR_DNOT:      return EVA_DriveDataNot;
     case UTL_CP_H:         return EVA_CompareHigh;
     case UTL_CP_L:         return EVA_CompareLow;
     case UTL_CP_D:         return EVA_CompareData;
     case UTL_CP_DNOT:      return EVA_CompareDataNot;
     case UTL_CP_CLOSE_D:   return EVA_CompareClose;
     case UTL_CP_OPEN_D:    return EVA_CompareOpenData;
     case UTL_CP_OPEN_H:    return EVA_CompareOpenHigh;
     case UTL_CP_OPEN_L:    return EVA_CompareOpenLow;
     case UTL_CP_OPEN_F:    return EVA_CompareOpenFloat;
     case UTL_CP_F:         return EVA_CompareFloat;
     case UTL_XCARE:        return UNA_UNKNOWN_PREVIOUS;
     case UTL_DR_D2:        return UNA_DRIVE_DATA2;
     case UTL_DR_D3:        return UNA_DRIVE_DATA3;
     case UTL_DR_D2_NOT:    return UNA_DRIVE_DATA2_NOT;
     case UTL_DR_D3_NOT:    return UNA_DRIVE_DATA3_NOT;
     case UTL_CP_FNOT:      return UNA_COMPARE_VALID;
     case UTL_CP_OPEN_FNOT: return UNA_COMPARE_OPEN_VALID;
     case UTL_CP_D2:        return UNA_COMPARE_DATA2;
     case UTL_CP_D3:        return UNA_COMPARE_DATA3;
     case UTL_CP_OPEN_D2:   return UNA_COMPARE_OPEN_DATA2;
     case UTL_CP_D2_NOT:    return UNA_COMPARE_DATA2_NOT;
     case UTL_CP_D3_NOT:    return UNA_COMPARE_DATA3_NOT;
   }
   return -1;
}
#endif
