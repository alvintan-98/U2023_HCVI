/**
 * FormatSet.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "Object.h"
#include "client_lib/FormatSetInterface.h"
#include "client_lib/Common.h"
#include "UNO_FormatSet.h"

namespace LTXC
{
    namespace ObjectAccess
    {
        UNWF_IO_VARIATION ConvertType(WF_IO_VARIATION type);

        class FormatSetServantImpl : virtual public LTXC::ObjectAccess::UipcFormatSetServant, virtual public ObjectServantImpl
        {
        public:
            FormatSetServantImpl(BaseSymbol * ptr);
            virtual ~FormatSetServantImpl() {}

            UNO_FormatSet * GetFormatSet();

            virtual ObjectData Clone(std::string const &);

            // Get API
            virtual AllFormatSetData GetData(GetDataContext const &);
            bool IsReadOnly();
            virtual std::vector<std::string> GetStates(WAVEFORM_FORMAT_TYPE formatType, int formatIndex, bool isEntry);

            // Set API
            virtual void InsertFormat(WAVEFORM_FORMAT_TYPE formatType, int formatIndex, const std::string &formatName);
            virtual void RemoveFormat(WAVEFORM_FORMAT_TYPE formatType, int formatIndex);
            virtual void CloneFormat(WAVEFORM_FORMAT_TYPE formatType, int formatIndex);
            virtual void InsertEvent(WAVEFORM_FORMAT_TYPE formatType, int formatIndex, int eventIndex);
            virtual void RemoveEvent(WAVEFORM_FORMAT_TYPE formatType, int formatIndex, int eventIndex);
            virtual void SetFormatName(WAVEFORM_FORMAT_TYPE formatType, int formatIndex, const std::string &formatName);
            virtual void SetNumData(WAVEFORM_FORMAT_TYPE formatType, int formatIndex, const std::string &numData);
            virtual void SetEventName(WAVEFORM_FORMAT_TYPE formatType, int formatIndex, int eventIndex, const std::string &eventName);
            virtual void SetEvent(WAVEFORM_FORMAT_TYPE formatType, int formatIndex, int eventIndex,
                                  WF_IO_VARIATION variationType, const std::string &eventStr);
        };
    }
}
