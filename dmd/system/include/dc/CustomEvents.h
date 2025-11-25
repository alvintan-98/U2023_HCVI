#ifndef __DC_CUSTOM_EVENTS__H__
#define __DC_CUSTOM_EVENTS__H__

#include <wx/event.h>

enum teDcEventType
{
    keEVT_TASK_FINISHED = 1,
    keEVT_TASK_STARTED,
    keEVT_JOB_FINISHED,
    keEVT_JOB_STARTED,
    keEVT_LOG_MESSAGE,
    keEVT_TRACE,
    keEVT_COMMIT_REQUEST,
    keEVT_ANSWER_REQUEST,
    keEVT_INPUT_VAL_REQUEST,
    keEVT_PAUSE_ON_RESULT,
    keEVT_TASK_NODE_REMOVING,
    keEVT_TASK_LIB_REMOVING,
    keEVT_SET_PROGRESS_TEXT,
    keEVT_SET_PROGRESS_STATE
};

//#define DEVTYPE_TEST_FINISHED        1
//#define DEVTYPE_LOG_MESSAGE          2
//#define DEVTYPE_TRACE                3    
//#define DEVTYPE_COMMIT_REQUEST       4
//#define DEVTYPE_PAUSE_ON_RESULT      5

#ifndef _WX_TREEBASE_H_
    #ifndef  __DC__DATA_MANAGER__H__
//        #ifdef SMCWX28
            typedef void* wxTreeItemIdValue;
//        #else
//            typedef long int wxTreeItemIdValue;
//        #endif
    #endif
#endif

class dcGeneralEvent    :    public wxEvent
{
public:
    int                 m_dcEventType;
    wxString            m_strParam;
    int                 m_intParam;
    void*               m_ptrParam;
    wxTreeItemIdValue   m_treeItemId;

    dcGeneralEvent(int dcEventType, wxEventType eventType = wxEVT_NULL);
    dcGeneralEvent(const dcGeneralEvent* const event);

    virtual ~dcGeneralEvent() {}

    wxEvent* Clone() const { return new dcGeneralEvent(this); }
};

BEGIN_DECLARE_EVENT_TYPES()
    DECLARE_LOCAL_EVENT_TYPE(dcGeneralEventID, 1)
END_DECLARE_EVENT_TYPES()

//#ifdef SMCWX28

   typedef void (wxEvtHandler::*wxDcGeneralEventFunction)(dcGeneralEvent&);

   #define wxDcGeneralEventHandler(func) \
       (wxObjectEventFunction)(wxEventFunction)wxStaticCastEvent(wxDcGeneralEventFunction, &func)

   #define EVT_SMC_GENERAL(func)  wx__DECLARE_EVT0(dcGeneralEventID, wxDcGeneralEventHandler(func))

   //   Just sample to define own events: (as a hint for the future)
   //  #define EVT_SMC_GENERAL(winid, event, func) wx__DECLARE_EVT1(dcGeneralEventID, winid, wxDcGeneralEventHandler(func))
   //  #define EVT_SMC_GENERAL_RANGE(id1, id2, event, func) wx__DECLARE_EVT2(dcGeneralEventID, id1, id2, wxDcGeneralEventHandler(func))

//#endif

//extern const wxEventType dcGeneralEventID;

#endif    //    __DC_CUSTOM_EVENTS__H__


