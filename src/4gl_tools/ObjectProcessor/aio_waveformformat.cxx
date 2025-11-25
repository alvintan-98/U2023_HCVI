#ifdef LEGACY_ASCII
////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Niraj Rangwala (niraj)
// Module:      aio_waveformformat.cxx
// Created:     Monday January 15, 2007
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              01/15/07       Initial implementation, niraj_DMSD_112081
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include "aio.tab.h"
#include "aio_waveformformat.hxx"

// #include "CodedString.hxx"

//------------------------------------------------------------------------------

boolean EVA_WaveformFormat::
    Load(void)
{

    if (GetShmAddr())
        return TRUE; // Already loaded

    EVO_WaveformFormat* waveformformat_ptr = NULL;
    if (GetName())
    {
        EVO_WaveformFormat* an_obj = (EVO_WaveformFormat*)TR_FindSymbol(GetName(), GetObjType());
        if (an_obj == NULL)
            return FALSE;

        boolean              request = FALSE;
        boolean              overlay = FALSE;
        InternalObjectValue* iov     = ObjectProcess::RequestOverlay(an_obj, request, overlay);
        if (request && overlay)
        {
            an_obj->Destruct(TRUE);
            an_obj = new (BASE_SHMINFO) EVO_WaveformFormat(GetName());
            if (iov)
                iov->set_internal_value(an_obj);
        } // if request overlay and do overlay

        if (iov)
            delete iov;
        an_obj->ResetOverlay();
        if (an_obj->IsLoaded())
            return TRUE;
        an_obj->SetLoaded();
        if (request && !overlay)
            return TRUE;
        waveformformat_ptr = an_obj;
    } // if the object has name
    else
    {
        waveformformat_ptr = new (BASE_SHMINFO) EVO_WaveformFormat();
    }

    EV_ASSERT2(waveformformat_ptr, "Unable to create %s, %s", EV_NS(ev_GetAsciiTypeStr(GetObjType())), EV_NS(GetName()));
    SetShmAddr(waveformformat_ptr);

    // Load members of the object
    for (int ii = 0; ii < MAX_MARKER_EVENTS_PER_FORMAT; ii++)
    {
        if (!eventIdsAsciiStr[ii].empty())
        {
            UTL_StateType marker_event_id = UTL_NameToState((NC_CHAR)eventIdsAsciiStr[ii].c_str());

            if (marker_event_id != UTL_FIRST_STATE)
            {
                waveformformat_ptr->SetEvent(ii, marker_event_id);
            } // if (eventIds[ii] != UTL_FIRST_STATE)
            else
                ObjectProcessorError("Invalid marker event %s found. Event %s will not be added.", eventIdsAsciiStr[ii].c_str(), eventIdsAsciiStr[ii].c_str());
        }
        if (eventNames[ii] != NULL)
        {
            waveformformat_ptr->SetEventName(ii, eventNames[ii]);
        } // if (eventNames[ii] != NULL)

    } // for (int ii = 0; ...)


    return TRUE;
} // EVA_WaveformFormat::Load */


//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~


void EVO_WaveformFormat::
    Save__vtl(FILE* obj_file_ptr, int indent)
{

    if ((obj_file_ptr == NULL) || (Status_NeedSave() == FALSE) || (IsUserDefined() == false))
        return;

    EVResource KeyWord(EV_KEYWORD);

    fprintf(obj_file_ptr, "%s %s {\n", EV_NS(ev_GetAsciiTypeStr(GetType())), EV_NS(GetFormatName()));

    const char* comment = BaseSymbol::GetComment();
    if (comment && comment[0])
    {
        CodedString buf;
        fprintf(obj_file_ptr, "%s%s = \"%s\";\n", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_COMMENT)), EV_NS(buf.GetEncodeString(comment)));
    } // if

    if (numEvents > 0)
    {
        // If any event is valid, we want to save evEventType section
        bool save_event_type = false;
        for (int ii = 0; ii < numEvents; ii++)
        {
            if (GetEvent(ii) != UTL_FIRST_STATE)
            {
                save_event_type = true;
                break; // out of for loop
            }
        }
        if (save_event_type == true)
        {
            // Save the user-defined event_type information
            fprintf(obj_file_ptr, "%s%s { ", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_WFF_EVENT_TYPE)));
            for (int ii = 0; ii < numEvents; ii++)
            {
                UTL_StateType event_id = GetEvent(ii);
                if (ii > 0)
                {
                    fprintf(obj_file_ptr, ", ");
                }
                if (event_id != UTL_FIRST_STATE)
                {
                    fprintf(obj_file_ptr, "%s", EV_NS(UTL_StateName(event_id)));
                }
            }
            fprintf(obj_file_ptr, " }\n");
        } // if (save_event_type == true)
        // If any name is valid, we want to save evEventName section
        bool save_event_name = false;
        for (int ii = 0; ii < numEvents; ii++)
        {
            const char* event_name = GetEventName(ii);
            if ((event_name != NULL) && (event_name[0] != '\0'))
            {
                save_event_name = true;
                break; // out of for loop
            }
        }
        if (save_event_name == true)
        {
            // Save the user-defined event_name information
            fprintf(obj_file_ptr, "%s%s { ", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_WFF_EVENT_NAME)));
            for (int ii = 0; ii < numEvents; ii++)
            {
                const char* event_name = GetEventName(ii);
                if (ii > 0)
                {
                    fprintf(obj_file_ptr, ", ");
                }
                if ((event_name != NULL) && (event_name[0] != '\0'))
                {
                    fprintf(obj_file_ptr, "%s", EV_NS(event_name));
                }
            }
            fprintf(obj_file_ptr, " }\n");
        } // if (save_event_name == true)
    }     // if (numEvents > 0)

    fprintf(obj_file_ptr, "}\n");
} // EVO_WaveformFormat::Save__vtl */

#endif