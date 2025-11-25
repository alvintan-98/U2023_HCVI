/**
 * FormatSet.cpp
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#include <sstream>
#include <string>
#include "FormatSet.h"
#include "SetupEnumsSupport.h"


namespace LTXC
{
    namespace ObjectAccess
    {
        template<>
        ServantPointerType Helper<FORMAT_SET_OBJECT>::CreateServant(BaseSymbol * ptr)
        {
            return std::make_shared<FormatSetServantImpl>(ptr);
        }

        template<>
        BaseSymbol* Helper<FORMAT_SET_OBJECT>::CreateObject(std::string const & name)
        {
            return new(BASE_SHMINFO) UNO_FormatSet(name.c_str());
        }

        UNWF_IO_VARIATION ConvertType(WF_IO_VARIATION type)
        {
            switch (type)
            {
                case WF_IO_INVALID:
                    return UNWF_IO_INVALID;
                case WF_IO_UNIDIRECT:
                    return UNWF_IO_UNIDIRECT;
                case WF_IO_BIDIRECT:
                    return UNWF_IO_BIDIRECT;
                case WF_LAST:
                    return UNWF_LAST;

                default: break;
            }

            throw std::runtime_error("Unknown WF_IO_VARIATION value");
        }

        FormatSetServantImpl::FormatSetServantImpl(BaseSymbol * ptr) : ObjectServantImpl(ptr)
        {
            setBaseSymbolOnly();
        }
      
        UNO_FormatSet * FormatSetServantImpl::GetFormatSet()
        {
            UNO_FormatSet * formatSet = static_cast<UNO_FormatSet*>(getBaseSymbol());
            if (!formatSet)
                throw std::runtime_error("Invalid object");
            return formatSet;
        }

        ObjectData FormatSetServantImpl::Clone(std::string const & name)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            if (!IsValidObjectName(name))
                throw std::runtime_error(std::string("Object with that name already exists: ") + name);
            
            UNO_FormatSet * ptr = GetFormatSet();

            UNO_FormatSet * clone = new(BASE_SHMINFO) UNO_FormatSet(*ptr);
            clone->Rename(name.c_str());

            auto data = GetObjectData(*uipcGetServer(), clone);
            if (!data)
                throw std::runtime_error("Failed to clone object");
            return data->first;
        }

        AllFormatSetData FormatSetServantImpl::GetData(GetDataContext const &)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto *formatSet = GetFormatSet();

            SetProcessTypeAsUI ui;

            AllFormatSetData ret = AllFormatSetData();

            ret.IsReadOnly = formatSet->IsReadOnly();

            // drive & compare
            for (int i = WF_DRIVE_FORMAT; i <= WF_COMPARE_FORMAT; ++i)
            {
                WaveformFormat wf = WaveformFormat();

                wf.FormatType = WAVEFORM_FORMAT_TYPE(i);
                auto formatType = ConvertType(wf.FormatType);
                int numFormats = formatSet->GetNumFormats(formatType);
                if (numFormats > 0)
                {
                    const char *str = NULL;

                    wf.Rows.reserve(numFormats);
                    for (int indx = 0; indx < numFormats; ++indx)
                    {
                        auto *fmtPtr = formatSet->GetFormat(formatType, indx);

                        if (fmtPtr)
                        {
                            WaveformFormatRow row = WaveformFormatRow();

                            row.FormatName = fmtPtr->GetFormatName()?:"";

                            row.NumData = std::to_string(static_cast<long long>(fmtPtr->GetNumData()));

                            // Available
                            row.Available.push_back("");
                            for (int subRow = UNWF_IO_UNIDIRECT; subRow < UNWF_LAST; ++subRow)
                            {
                                row.Available.push_back(fmtPtr->GetAvailability(UNWF_IO_VARIATION(subRow))?:"");
                            }

                            // Direction
                            for (int subRow = UNWF_IO_INVALID; subRow < UNWF_LAST; ++subRow)
                            {
                                row.Direction.push_back(UNO_WaveformFormat::GetVariationStringToDisplay(UNWF_IO_VARIATION(subRow))?:"");
                            }

                            // Entry State, Events ...
                            int numEvents = fmtPtr->GetNumEvents();
                            if (numEvents > 0)
                            {
                                row.Events.reserve(numEvents);
                                for (int eventIndex = 0; eventIndex < numEvents; ++eventIndex)
                                {
                                    WaveformFormatEventsData data;

                                    for (int subRow = UNWF_IO_INVALID; subRow < UNWF_LAST; ++subRow)
                                    {
                                        if (subRow == 0)
                                        {
                                            str = fmtPtr->GetEventName(eventIndex);
                                        }
                                        else
                                        {
                                            UTL_StateType type = fmtPtr->GetEvent(eventIndex,
                                                                                  UNWF_IO_VARIATION(subRow));
                                            str = ( type == UNWF_EMPTY_EVENT ? "" :
                                                    UTLEventState::StateName(type, false) );
                                        }

                                        data.EventsData.push_back(str?:"");
                                    }

                                    row.Events.push_back(data);
                                }
                            }
                            wf.Rows.push_back(row);
                        }
                    }
                }

                ret.Formats.push_back(wf);
            }

            //get tooltips info
            for (int index = UNWF_PARAM_TYPE_UNDEF + 1; index < UNWF_PARAM_TYPE_LAST; ++index)
            {
                ret.ColTooltips.push_back(UNO_WaveformFormat::GetParameterHelpInfo(UNWF_PARAM_TYPE(index)) ? : "");
            }

            ret.Name = formatSet->GetName() ? : "";

            return ret;
        }

        bool FormatSetServantImpl::IsReadOnly()
        {
            ShmSemaphore sem;
            return GetFormatSet()->IsReadOnly();
        }

        std::vector<std::string> FormatSetServantImpl::GetStates(WAVEFORM_FORMAT_TYPE formatType, int formatIndex, bool isEntry)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto *formatSet = GetFormatSet();
            UNO_WaveformFormat *fmtPtr = formatSet->GetFormat(ConvertType(formatType), formatIndex);
            if (fmtPtr == NULL)
            {
                throw std::runtime_error("Failed to get UNO_WaveformFormat object");
            }

            int numData = fmtPtr->GetNumData();
            std::vector<const char*> states;
            if(isEntry)
            {
                UTLEventState::GetEntryStates(states, false, numData);
            }
            else if(formatType == WF_DRIVE_FORMAT)
            {
                UTLEventState::GetDriveStates(states, false, numData);
            }
            else if(formatType == WF_COMPARE_FORMAT)
            {
                UTLEventState::GetCompareStates(states, false, numData);
            }

            int size = states.size();
            std::vector<std::string> ret;
            ret.reserve(size);

            for(auto & str : states)
            {
                ret.push_back(str);
            }

            return ret;
        }

        void FormatSetServantImpl::InsertFormat(WAVEFORM_FORMAT_TYPE formatType, int formatIndex, const std::string &formatName)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto *formatSet = GetFormatSet();
            if (formatSet->AddFormat(formatName.c_str(), ConvertType(formatType), formatIndex) == NULL)
            {
                throw std::runtime_error(std::string("Failed to Insert format: ") + formatName);
            }
        }

        void FormatSetServantImpl::RemoveFormat(WAVEFORM_FORMAT_TYPE formatType, int formatIndex)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto *formatSet = GetFormatSet();
            if (!formatSet->RemoveFormat(ConvertType(formatType), formatIndex))
            {
                throw std::runtime_error("Failed to Remove format.");
            }
        }

        void FormatSetServantImpl::CloneFormat(WAVEFORM_FORMAT_TYPE formatType, int formatIndex)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");

            const char *str = NULL;
            auto *formatSet = GetFormatSet();
            UNO_WaveformFormat *fmtPtr = formatSet->GetFormat(ConvertType(formatType), formatIndex);
            if (!fmtPtr)
            {
                throw std::runtime_error("Failed to get UNO_WaveformFormat object");
            }

            int clonedFormatIndex = formatIndex + 1;

            //Add format with new clone name
            std::string sNewNameBase = fmtPtr->GetFormatName()?:"";
            sNewNameBase += "_Clone_";
            std::string sNewName = "";
            std::string sIndex;
            int index = 0;
            do
            {
                if (index > 1000)
                {
                    throw std::runtime_error(std::string("Could not find valide clone name!"));
                }

                std::ostringstream ostIndex;
                ostIndex << index;
                sIndex = ostIndex.str();

                sNewName = sNewNameBase + sIndex;

                index++;

            }while (!formatSet->AddFormat(sNewName.c_str(), ConvertType(formatType), clonedFormatIndex));
            //

            UNO_WaveformFormat *clonedFormatPtr = formatSet->GetFormat(ConvertType(formatType), clonedFormatIndex);
            if (!clonedFormatPtr)
            {
                throw std::runtime_error("Failed to get cloned UNO_WaveformFormat object");
            }

            //Set Num Data for cloned waveform format
            int numData = fmtPtr->GetNumData();
            if (!clonedFormatPtr->SetNumData(numData))
            {
                throw std::runtime_error(std::string("Failed to Set format numData: ") + std::to_string(static_cast<long long>(numData)));
            }

            //Set events for cloned waveform format
            int numEvents = fmtPtr->GetNumEvents();
            if (numEvents > 0)
            {
                for (int eventIndex = 0; eventIndex < numEvents; ++eventIndex)
                {
                    for (int subRow = UNWF_IO_INVALID; subRow < UNWF_LAST; ++subRow)
                    {
                        if (subRow == 0 && eventIndex > 0)
                        {
                            str = fmtPtr->GetEventName(eventIndex);
                            if(!clonedFormatPtr->SetEventName(eventIndex, str))
                            {
                                throw std::runtime_error(std::string("Failed to Set Event Name: ") + str);
                            }
                        }
                        else
                        {
                            UTL_StateType type = fmtPtr->GetEvent(eventIndex,
                                                                  UNWF_IO_VARIATION(subRow));
                            str = ( type == UNWF_EMPTY_EVENT ? "" :
                                    UTLEventState::StateName(type, false) );
                            if(!clonedFormatPtr->SetEvent(eventIndex, UNWF_IO_VARIATION(subRow), str))
                            {
                                throw std::runtime_error(std::string("Failed to Set Event: ") + str);
                            }
                        }
                    }
                }
            }
        }

        void FormatSetServantImpl::InsertEvent(WAVEFORM_FORMAT_TYPE formatType, int formatIndex, int eventIndex)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto *formatSet = GetFormatSet();
            UNO_WaveformFormat *fmtPtr = formatSet->GetFormat(ConvertType(formatType), formatIndex);
            if (fmtPtr == NULL || !fmtPtr->InsertEventAndName(eventIndex))
            {
                throw std::runtime_error("Failed to Insert Event.");
            }
        }

        void FormatSetServantImpl::RemoveEvent(WAVEFORM_FORMAT_TYPE formatType, int formatIndex, int eventIndex)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto *formatSet = GetFormatSet();
            UNO_WaveformFormat *fmtPtr = formatSet->GetFormat(ConvertType(formatType), formatIndex);
            if (fmtPtr == NULL || !fmtPtr->DeleteEventAndName(eventIndex))
            {
                throw std::runtime_error("Failed to Remove Event.");
            }
        }

        void FormatSetServantImpl::SetFormatName(WAVEFORM_FORMAT_TYPE formatType, int formatIndex, const std::string &formatName)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto *formatSet = GetFormatSet();
            int numFormats = formatSet->GetNumFormats(ConvertType(formatType));
            if (numFormats == formatIndex)
            {
                if (formatSet->AddFormat(formatName.c_str(), ConvertType(formatType), formatIndex) == NULL)
                {
                    throw std::runtime_error(std::string("Failed to Insert format: ") + formatName);
                }
            }
            else
            {
                UNO_WaveformFormat *fmtPtr = formatSet->GetFormat(ConvertType(formatType), formatIndex);
                if (fmtPtr == NULL || !fmtPtr->SetFormatName(formatName.c_str()))
                {
                    throw std::runtime_error(std::string("Failed to Set format name: ") + formatName);
                }
            }
        }

        void FormatSetServantImpl::SetNumData(WAVEFORM_FORMAT_TYPE formatType, int formatIndex, const std::string &numData)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto *formatSet = GetFormatSet();
            UNO_WaveformFormat *fmtPtr = formatSet->GetFormat(ConvertType(formatType), formatIndex);
            if (fmtPtr == NULL || !fmtPtr->SetNumData(numData.c_str()))
            {
                throw std::runtime_error(std::string("Failed to Set format numData: ") + numData);
            }
        }

        void FormatSetServantImpl::SetEventName(WAVEFORM_FORMAT_TYPE formatType, int formatIndex,
                                                int eventIndex, const std::string &eventName)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto *formatSet = GetFormatSet();
            UNO_WaveformFormat *fmtPtr = formatSet->GetFormat(ConvertType(formatType), formatIndex);
            if (fmtPtr == NULL || !fmtPtr->SetEventName(eventIndex, eventName.c_str()))
            {
                throw std::runtime_error(std::string("Failed to Set Event Name: ") + eventName);
            }
        }

        void FormatSetServantImpl::SetEvent(WAVEFORM_FORMAT_TYPE formatType, int formatIndex, int eventIndex,
                                            WF_IO_VARIATION variationType, const std::string &eventStr)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto *formatSet = GetFormatSet();
            UNO_WaveformFormat *fmtPtr = formatSet->GetFormat(ConvertType(formatType), formatIndex);
            if (fmtPtr == NULL || !fmtPtr->SetEvent(eventIndex, ConvertType(variationType), eventStr.c_str()))
            {
                throw std::runtime_error(std::string("Failed to Set Event: ") + eventStr);
            }
        }
    }
}
