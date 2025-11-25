// ***************************************************************************** 
// UTL_WaveformSupport.cpp
// Model support library functions and classes
// ***************************************************************************** 

#include <algorithm>
#include "dev/UTL_ModelSupport.h"
#include "TestProg.hxx"

using namespace std;

// ***************************************************************************** 
// UTL_BaseWaveformData

UTL_BaseWaveformData::
UTL_BaseWaveformData() : Events()
{
}

UTL_BaseWaveformData::
UTL_BaseWaveformData(const UTL_BaseWaveformData &ot) : Events(ot.Events)
{
    CopyData(ot);
}

UTL_BaseWaveformData::
~UTL_BaseWaveformData()
{
}

UTL_BaseWaveformData &UTL_BaseWaveformData::
operator = (const UTL_BaseWaveformData &ot)
{
    Events = ot.Events;
    CopyData(ot);
    return *this;
}

int UTL_BaseWaveformData::
NumEvents() const
{
    return Events.size() - 1;
}

void UTL_BaseWaveformData::
AddEvents(const UTL_StateType *Arr, int num_events)
{
    if ((Arr != NULL) && (num_events >= 0)) {
	char buff[1024];
	buff[0] = UTL_NO_STATE;
	for (int ii = 0; ii < num_events; ii++)
	    buff[ii + 1] = (char)Arr[ii];
	buff[num_events + 1] = '\0';
	Events = buff;
    }
    else
	Events.clear();
}

UTL_StateType UTL_BaseWaveformData::
GetEvent(int num) const
{
    int ii = num + 1;
    if ((ii > 0) && (ii < Events.size()))
	return (UTL_StateType)Events.at(ii);
    return UTL_NO_STATE;
}

const char *UTL_BaseWaveformData::
GetEventString() const
{
    return Events.c_str();
}

void UTL_BaseWaveformData::
CopyData(const UTL_BaseWaveformData &ot)
{
    Events = ot.Events;
}

// ***************************************************************************** 
// UTL_UniqueWaveform

UTL_UniqueWaveform::
UTL_UniqueWaveform(int id, const char *events) : WFID(id), Events((events != NULL) ? events : ""), BaseWFs()
{
}

UTL_UniqueWaveform::
UTL_UniqueWaveform(const UTL_UniqueWaveform &ot) : WFID(ot.WFID), Events(), BaseWFs()
{
    *this = ot;
}

UTL_UniqueWaveform::
~UTL_UniqueWaveform()
{
}

UTL_UniqueWaveform &UTL_UniqueWaveform::
operator = (const UTL_UniqueWaveform &ot)
{
    WFID = ot.WFID;
    Events = ot.Events;
    BaseWFs = ot.BaseWFs;
    return *this;
}

const UTL_BaseWaveformData &UTL_UniqueWaveform::
operator[] (int ii) const
{
    if ((ii >= 0) && (ii < BaseWFs.size())) {
	const UTL_BaseWaveformData *dptr = BaseWFs.at(ii);
	if (dptr != NULL)
	    return *dptr;
    }
    static UTL_BaseWaveformData NIL;
    return NIL;
}

void UTL_UniqueWaveform::
AddWaveform(const UTL_BaseWaveformData &data)
{
	if (BaseWFs.empty() && Events.empty())
	    Events = data.GetEventString();
	BaseWFs.push_back(&data);
}

int UTL_UniqueWaveform::
GetNumWaveforms() const
{
    return BaseWFs.size();
}

void UTL_UniqueWaveform::
SetID(int id)
{
    WFID = id;
}

int UTL_UniqueWaveform::
GetID() const
{
    return WFID;
}

void UTL_UniqueWaveform::
SetEventString(const char *events)
{
    if (events != NULL)
	Events = events;
}

const char *UTL_UniqueWaveform::
GetEventString() const
{
    return Events.c_str();
}

// ***************************************************************************** 
// UTL_WaveformLib

UTL_WaveformLib::
UTL_WaveformLib(UTL_TableWFType type) : Type(type), UniqueWFs(), BaseWFs(), Lookup()
{
}

UTL_WaveformLib::
UTL_WaveformLib(const UTL_WaveformLib &ot) : Type(ot.Type), UniqueWFs(), BaseWFs(), Lookup()
{
    *this = ot;
}

UTL_WaveformLib::
~UTL_WaveformLib()
{
    Zap();
}

UTL_WaveformLib &UTL_WaveformLib::
operator = (const UTL_WaveformLib &ot)
{
    Zap();
    int num = ot.BaseWFs.size();
    for (int ii = 0; ii < num; ii++) {
	UTL_BaseWaveformData *odptr = ot.BaseWFs.at(ii);
	if (odptr != NULL) {
	    UTL_BaseWaveformData *dptr = new UTL_BaseWaveformData(*odptr);
	    AddWaveform(*dptr);
	}
    }
    return *this;
}

const UTL_UniqueWaveform &UTL_WaveformLib::
operator[] (int ii) const
{
    if ((ii >= 0) && (ii < UniqueWFs.size()))
       return *UniqueWFs.at(ii);
    static UTL_UniqueWaveform NIL;
    return NIL;
}

int UTL_WaveformLib::
GetNumWaveforms() const
{
    return UniqueWFs.size();
}

// .MED.	UDIG supports only UnknownPrevious, Previous (DriveOn), and DriveOff as valid Entry states for both Drive and Compare.
static int UTLEntryEventIndexes[] = { UTL_EnterUnknown, UTL_EnterPrevious, UTL_EnterOff };

int UTL_WaveformLib::
AddWaveform(UTL_BaseWaveformData &wf)
{
    char lwf[1024];
    const char *wfstr = wf.GetEventString();
    int ret = 0;
    if (wfstr != NULL) {
	char buff[1024];
	for (int ii = 0; ii < (sizeof(UTLEntryEventIndexes)/sizeof(UTLEntryEventIndexes[0])); ii++) {
	    int len = (Type == UTL_DriveWFType) ?
		EV_WFDescriptor::GenUserDriveWaveform(UTLEntryEventIndexes[ii], wf.GetEventString(), buff, sizeof(buff)) :
		EV_WFDescriptor::GenUserCompareWaveform(UTLEntryEventIndexes[ii], wf.GetEventString(), buff, sizeof(buff));
	    if (len > 0) {
		int loc = ObtainUniqueWF(buff, wf);
		UniqueWFs[loc]->AddWaveform(wf);
		ret++;
	    }
	}
	BaseWFs.push_back(&wf);
    }
    return ret;
}

int UTL_WaveformLib::
ObtainUniqueWF(const char *events, UTL_BaseWaveformData &wf)
{
    int ret = -1;
    if (events != NULL) {
        map<const char *, int, ltstr>::iterator it1 = Lookup.find(events);
        if (it1 != Lookup.end())
            return it1 -> second;
        ret = UniqueWFs.size(); // add to end
        auto wf = std::make_unique<UTL_UniqueWaveform>(ret, events);
        Lookup[wf->GetEventString()] = ret; // add to lookup table
        UniqueWFs.push_back(std::move(wf));
    }
    return ret;
}

void UTL_WaveformLib::
SubmitToUnison(int hwtype, const char *user_name) const
{
    if (UTL_RESOURCE_MANAGER_PORTAL::instance() -> IsValidHardwareType(hwtype) == false)
        UTL_ReportCriticalError("Error: Digital driver Translation Table submission with invalid Hardware Type specified.");
    if ((user_name == NULL) || (strlen(user_name) < 1))
        UTL_ReportCriticalError("Error: Digital driver Translation Table submission with invalid user_name string.");

    int num_wf = UniqueWFs.size();
    EV_WaveformValidate &WFV = (Type == UTL_DriveWFType) ? EV_CURTP -> GetDriveWFValidate() : EV_CURTP -> GetCompareWFValidate();
    if (num_wf > 0) {
        int hw_index = WFV.ReportUserName(hwtype, user_name);
        WFV.PreSize(num_wf - 1);
        if (hw_index >= 0) {
            int cnt = 0;
            for (int ii = 0; ii < num_wf; ii++) {
                auto & wf = *UniqueWFs[ii];
                if (wf.GetNumWaveforms() > 0)
                    WFV.AddWaveform(hw_index, wf.GetEventString(), wf.GetID());
            }
        }
    }
}

void UTL_WaveformLib::
Zap()
{
    int num = BaseWFs.size();
    for (int ii = 0; ii < num; ii++) {
        UTL_BaseWaveformData *dptr = BaseWFs.back();
        if (dptr != NULL)
            delete dptr;
        BaseWFs.pop_back();
    }
    BaseWFs.clear();
    Lookup.clear();
    UniqueWFs.clear();
}


// ---------------------------------------------------------------------------
//        UTL_DataState()
// ---------------------------------------------------------------------------

static struct {
    UTL_StateType state;
    UTL_StateType data0;
    UTL_StateType data1;
    UTL_StateType data2; // Used by MSDI. It uses four different compare data, they
    UTL_StateType data3; //               are: low, high, valid, float
    int dnum;
    bool complement;
    bool data_sensitive; 
    bool has_drive;
    bool has_compare;
    bool has_window_compare;
    bool has_io;
    bool is_driver_on;
    bool is_driver_off;
    bool has_msdi_compare;
} EVT_DataState[] = {


//    -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//                                                                                                                                   data                    has             is      is      has
//                                                                                                                        d   compl  sensi-  has     has     window  has     driver  driver  msdi         enum
//    state                  data-0                 data-1                 data-2                 data-3                 num  ement  tive    drive   compare compare io      on      off     compare      value
//    ---------------------  ---------------------  ---------------------  ---------------------  ---------------------  ---  -----  ------  ------  ------  ------  ------  ------  ------  ------       -------
    { UTL_FIRST_STATE,       UTL_FIRST_STATE,       UTL_FIRST_STATE,       UTL_FIRST_STATE,       UTL_FIRST_STATE,        0,  false, false,  false,  false,  false,  false,  false,  false,  false,   },  //    0
    { UTL_DR_H,              UTL_DR_H,              UTL_DR_H,              UTL_DR_H,              UTL_DR_H,               0,  false, false,  true,   false,  false,  false,  true,   false,  false,   },  //    1
    { UTL_DR_H_IF1,          UTL_NO_STATE,          UTL_DR_H,              UTL_NO_STATE,          UTL_DR_H,               0,  false, true,   true,   false,  false,  false,  true,   false,  false,   },  //    2
    { UTL_DR_H_IFON,         UTL_DR_H_IFON,         UTL_DR_H_IFON,         UTL_DR_H_IFON,         UTL_DR_H_IFON,          0,  false, false,  true,   false,  false,  false,  false,  false,  false,   },  //    3
    { UTL_DR_H_IFON_IF1,     UTL_NO_STATE,          UTL_DR_H_IFON,         UTL_NO_STATE,          UTL_DR_H_IFON,          0,  false, true,   true,   false,  false,  false,  false,  false,  false,   },  //    4
                                                                                                                        					                
    { UTL_DR_L,              UTL_DR_L,              UTL_DR_L,              UTL_DR_L,              UTL_DR_L,               0,  false, false,  true,   false,  false,  false,  true,   false,  false,   },  //    5
    { UTL_DR_L_IF0,          UTL_DR_L,              UTL_NO_STATE,          UTL_DR_L,              UTL_NO_STATE,           0,  false, true,   true,   false,  false,  false,  true,   false,  false,   },  //    6
    { UTL_DR_L_IFON,         UTL_DR_L_IFON,         UTL_DR_L_IFON,         UTL_DR_L_IFON,         UTL_DR_L_IFON,          0,  false, false,  true,   false,  false,  false,  false,  false,  false,   },  //    7
    { UTL_DR_L_IFON_IF0,     UTL_DR_L_IFON,         UTL_NO_STATE,          UTL_DR_L_IFON,         UTL_NO_STATE,           0,  false, true,   true,   false,  false,  false,  false,  false,  false,   },  //    8
    { UTL_DR_D,              UTL_DR_L,              UTL_DR_H,              UTL_DR_L,              UTL_DR_H,               1,  false, true,   true,   false,  false,  false,  true,   false,  false,   },  //    9
                                                                                                                        					                
    { UTL_DR_D_IFON,         UTL_DR_L_IFON,         UTL_DR_H_IFON,         UTL_DR_L_IFON,         UTL_DR_H_IFON,          1,  false, true,   true,   false,  false,  false,  false,  false,  false,   },  //   10
    { UTL_DR_DNOT,           UTL_DR_H,              UTL_DR_L,              UTL_DR_H,              UTL_DR_L,               1,  true,  true,   true,   false,  false,  false,  true,   false,  false,   },  //   11
    { UTL_DR_DNOT_IFON,      UTL_DR_H_IFON,         UTL_DR_L_IFON,         UTL_DR_H_IFON,         UTL_DR_L_IFON,          1,  true,  true,   true,   false,  false,  false,  false,  false,  false,   },  //   12
    { UTL_DR_OFF,            UTL_DR_OFF,            UTL_DR_OFF,            UTL_DR_OFF,            UTL_DR_OFF,             0,  false, false,  false,  false,  false,  true,   false,  true,   false,   },  //   13
    { UTL_DR_P,              UTL_DR_P,              UTL_DR_P,              UTL_DR_P,              UTL_DR_P,               0,  false, false,  false,  false,  false,  true,   true,   false,  false,   },  //   14
                                                                                                                        					                
    { UTL_DR_SET_H,          UTL_DR_SET_H,          UTL_DR_SET_H,          UTL_DR_SET_H,          UTL_DR_SET_H,           0,  false, false,  true,   false,  false,  false,  false,  false,  false,   },  //   15
    { UTL_DR_SET_H_IF1,      UTL_NO_STATE,          UTL_DR_SET_H,          UTL_NO_STATE,          UTL_DR_SET_H,           0,  false, true,   true,   false,  false,  false,  false,  false,  false,   },  //   16
    { UTL_DR_SET_L,          UTL_DR_SET_L,          UTL_DR_SET_L,          UTL_DR_SET_L,          UTL_DR_SET_L,           0,  false, false,  true,   false,  false,  false,  false,  false,  false,   },  //   17
    { UTL_DR_SET_L_IF0,      UTL_DR_SET_L,          UTL_NO_STATE,          UTL_DR_SET_L,          UTL_NO_STATE,           0,  false, true,   true,   false,  false,  false,  false,  false,  false,   },  //   18
    { UTL_DR_SET_D,          UTL_DR_SET_L,          UTL_DR_SET_H,          UTL_DR_SET_L,          UTL_DR_SET_H,           1,  false, true,   true,   false,  false,  false,  false,  false,  false,   },  //   19
                                                                                                                        					                
    { UTL_DR_SET_DNOT,       UTL_DR_SET_H,          UTL_DR_SET_L,          UTL_DR_SET_H,          UTL_DR_SET_L,           1,  true,  true,   true,   false,  false,  false,  false,  false,  false,   },  //   20
    { UTL_CP_D,              UTL_CP_L,              UTL_CP_H,              UTL_CP_F,              UTL_CP_FNOT,            1,  false, true,   false,  true,   false,  false,  false,  false,  true,    },  //   21
    { UTL_CP_H_IF1,          UTL_NO_STATE,          UTL_CP_H,              UTL_NO_STATE,          UTL_CP_FNOT,            0,  false, true,   false,  true,   false,  false,  false,  false,  true,    },  //   22
    { UTL_CP_L_IF0,          UTL_CP_L,              UTL_NO_STATE,          UTL_CP_L,              UTL_NO_STATE,           0,  false, true,   false,  true,   false,  false,  false,  false,  true,    },  //   23
    { UTL_CP_F,              UTL_CP_F,              UTL_CP_F,              UTL_CP_F,              UTL_CP_F,               0,  false, false,  false,  true,   false,  false,  false,  false,  true,    },  //   24
                                                                                                                        					                
    { UTL_CP_OPEN_D,         UTL_CP_OPEN_L,         UTL_CP_OPEN_H,         UTL_CP_OPEN_F,         UTL_CP_OPEN_FNOT,       1,  false, true,   false,  true,   true,   false,  false,  false,  true,    },  //   25
    { UTL_CP_CLOSE_D,        UTL_CP_CLOSE_L,        UTL_CP_CLOSE_H,        UTL_CP_CLOSE_F,        UTL_CP_CLOSE_FNOT,      0,  false, true,   false,  false,  true,   false,  false,  false,  true,    },  //   26
    { UTL_CP_OPEN_F,         UTL_CP_OPEN_F,         UTL_CP_OPEN_F,         UTL_CP_OPEN_F,         UTL_CP_OPEN_F,          0,  false, false,  false,  true,   true,   false,  false,  false,  true,    },  //   27
    { UTL_CP_CLOSE_F,        UTL_CP_CLOSE_F,        UTL_CP_CLOSE_F,        UTL_CP_CLOSE_F,        UTL_CP_CLOSE_F,         0,  false, false,  false,  false,  true,   false,  false,  false,  true,    },  //   28
    { UTL_CP_OPEN_FNOT,      UTL_CP_OPEN_FNOT,      UTL_CP_OPEN_FNOT,      UTL_CP_OPEN_FNOT,      UTL_CP_OPEN_FNOT,       0,  false, false,  false,  true,   true,   false,  false,  false,  true,    },  //   29
                                                                                                                        					                
    { UTL_CP_CLOSE_FNOT,     UTL_CP_CLOSE_FNOT,     UTL_CP_CLOSE_FNOT,     UTL_CP_CLOSE_FNOT,     UTL_CP_CLOSE_FNOT,      0,  false, false,  false,  false,  true,   false,  false,  false,  true,    },  //   30
    { UTL_XCARE,             UTL_XCARE,             UTL_XCARE,             UTL_XCARE,             UTL_XCARE,              0,  false, false,  false,  false,  false,  false,  false,  false,  false,   },  //   31
    { UTL_NO_STATE,          UTL_NO_STATE,          UTL_NO_STATE,          UTL_NO_STATE,          UTL_NO_STATE,           0,  false, false,  false,  false,  false,  false,  false,  false,  false,   },  //   32
    { UTL_CP_H,              UTL_CP_H,              UTL_CP_H,              UTL_CP_H,              UTL_CP_H,               0,  false, false,  false,  true,   false,  false,  false,  false,  true,    },  //   33
    { UTL_CP_L,              UTL_CP_L,              UTL_CP_L,              UTL_CP_L,              UTL_CP_L,               0,  false, false,  false,  true,   false,  false,  false,  false,  true,    },  //   34
                                                                                                                        					                
    { UTL_CP_OPEN_H,         UTL_CP_OPEN_H,         UTL_CP_OPEN_H,         UTL_CP_OPEN_H,         UTL_CP_OPEN_H,          0,  false, false,  false,  true,   true,   false,  false,  false,  true,    },  //   35
    { UTL_CP_CLOSE_H,        UTL_CP_CLOSE_H,        UTL_CP_CLOSE_H,        UTL_CP_CLOSE_H,        UTL_CP_CLOSE_H,         0,  false, false,  false,  false,  true,   false,  false,  false,  true,    },  //   36
    { UTL_CP_OPEN_L,         UTL_CP_OPEN_L,         UTL_CP_OPEN_L,         UTL_CP_OPEN_L,         UTL_CP_OPEN_L,          0,  false, false,  false,  true,   true,   false,  false,  false,  true,    },  //   37
    { UTL_CP_CLOSE_L,        UTL_CP_CLOSE_L,        UTL_CP_CLOSE_L,        UTL_CP_CLOSE_L,        UTL_CP_CLOSE_L,         0,  false, false,  false,  false,  true,   false,  false,  false,  true,    },  //   38
    { UTL_ECP_OPEN_L,        UTL_ECP_OPEN_L,        UTL_ECP_OPEN_L,        UTL_ECP_OPEN_L,        UTL_ECP_OPEN_L,         0,  false, false,  false,  true,   true,   false,  false,  false,  true,    },  //   39
                                                                                                                        					                
    { UTL_ECP_OPEN_D,        UTL_ECP_OPEN_L,        UTL_ECP_OPEN_H,        UTL_ECP_OPEN_L,        UTL_ECP_OPEN_H,         1,  false, true,   false,  true,   true,   false,  false,  false,  true,    },  //   40
    { UTL_ECP_OPEN_H,        UTL_ECP_OPEN_H,        UTL_ECP_OPEN_H,        UTL_ECP_OPEN_H,        UTL_ECP_OPEN_H,         0,  false, false,  false,  true,   true,   false,  false,  false,  true,    },  //   41
    { UTL_ECP_CLOSE,         UTL_ECP_CLOSE,         UTL_ECP_CLOSE,         UTL_ECP_CLOSE,         UTL_ECP_CLOSE,          0,  false, false,  false,  false,  true,   false,  false,  false,  true,    },  //   42
    { UTL_CP_CONT_H,         UTL_CP_CONT_H,         UTL_CP_CONT_H,         UTL_CP_CONT_H,         UTL_CP_CONT_H,          0,  false, false,  false,  false,  true,   false,  false,  false,  false,   },  //   43
    { UTL_CP_CONT_L,         UTL_CP_CONT_L,         UTL_CP_CONT_L,         UTL_CP_CONT_L,         UTL_CP_CONT_L,          0,  false, false,  false,  false,  true,   false,  false,  false,  false,   },  //   44
                                                                                                                        					                
    { UTL_CP_CONT_F,         UTL_CP_CONT_F,         UTL_CP_CONT_F,         UTL_CP_CONT_F,         UTL_CP_CONT_F,          0,  false, false,  false,  false,  true,   false,  false,  false,  false,   },  //   45
    { UTL_CP_CONT_FNOT,      UTL_CP_CONT_FNOT,      UTL_CP_CONT_FNOT,      UTL_CP_CONT_FNOT,      UTL_CP_CONT_FNOT,       0,  false, false,  false,  false,  true,   false,  false,  false,  false,   },  //   46
    { UTL_CP_D2,             UTL_CP_D2,             UTL_CP_D2,             UTL_CP_D2,             UTL_CP_D2,              2,  false, true,   false,  true,   false,  false,  false,  false,  false,   },  //   47
    { UTL_CP_D3,             UTL_CP_D3,             UTL_CP_D3,             UTL_CP_D3,             UTL_CP_D3,              3,  false, true,   false,  true,   false,  false,  false,  false,  false,   },  //   48
    { UTL_CP_OPEN_D2,        UTL_CP_OPEN_D2,        UTL_CP_OPEN_D2,        UTL_CP_OPEN_D2,        UTL_CP_OPEN_D2,         2,  false, true,   false,  true,   true,   false,  false,  false,  false,   },  //   49
                                                                                                                        					                
    { UTL_CP_D_HOLD,         UTL_CP_L_HOLD,         UTL_CP_H_HOLD,         UTL_CP_L_HOLD,         UTL_CP_H_HOLD,          1,  false, true,   false,  true,   false,  false,  false,  false,  true,    },  //   50
    { UTL_CP_L_HOLD,         UTL_CP_L_HOLD,         UTL_CP_L_HOLD,         UTL_CP_L_HOLD,         UTL_CP_L_HOLD,          0,  false, false,  false,  true,   false,  false,  false,  false,  true,    },  //   51
    { UTL_CP_H_HOLD,         UTL_CP_H_HOLD,         UTL_CP_H_HOLD,         UTL_CP_H_HOLD,         UTL_CP_H_HOLD,          0,  false, false,  false,  true,   false,  false,  false,  false,  true,    },  //   52
    { UTL_DR_V,              UTL_DR_V,              UTL_DR_V,              UTL_DR_V,              UTL_DR_V,               0,  false, false,  true,   false,  false,  false,  false,  false,  false,   },  //   53
    { UTL_CP_DNOT,           UTL_CP_H,              UTL_CP_L,              UTL_CP_FNOT,           UTL_CP_F,               1,  true,  true,   false,  true,   false,  false,  false,  false,  true,    },  //   54
                                                                                                                        					                
    { UTL_CP_FNOT,           UTL_CP_FNOT,           UTL_CP_FNOT,           UTL_CP_FNOT,           UTL_CP_FNOT,            0,  false, false,  false,  true,   false,  false,  false,  false,  true,    },  //   55
    { UTL_DR_D3_NOT,         UTL_DR_D3_NOT,         UTL_DR_D3_NOT,         UTL_DR_D3_NOT,         UTL_DR_D3_NOT,          3,  true,  true,   true,   false,  false,  false,  false,  false,  false,   },  //   56
    { UTL_CP_D2_NOT,         UTL_CP_D2_NOT,         UTL_CP_D2_NOT,         UTL_CP_D2_NOT,         UTL_CP_D2_NOT,          2,  true,  true,   false,  true,   false,  false,  false,  false,  false,   },  //   57
    { UTL_CP_D3_NOT,         UTL_CP_D3_NOT,         UTL_CP_D3_NOT,         UTL_CP_D3_NOT,         UTL_CP_D3_NOT,          3,  true,  true,   false,  true,   false,  false,  false,  false,  false,   },  //   58
    { UTL_SPARE_STATE_59,    UTL_SPARE_STATE_59,    UTL_SPARE_STATE_59,    UTL_SPARE_STATE_59,    UTL_SPARE_STATE_59,     0,  false, false,  false,  false,  false,  false,  false,  false,  false,   },  //   59
                                                                                                                        					                
    { UTL_RESP_XCARE,        UTL_RESP_XCARE,        UTL_RESP_XCARE,        UTL_RESP_XCARE,        UTL_RESP_XCARE,         0,  false, false,  false,  false,  false,  false,  false,  false,  false,   },  //   60
    { UTL_DR_D2,             UTL_DR_D2,             UTL_DR_D2,             UTL_DR_D2,             UTL_DR_D2,              2,  false, true,   true,   false,  false,  false,  false,  false,  false,   },  //   61
    { UTL_DR_D2_NOT,         UTL_DR_D2_NOT,         UTL_DR_D2_NOT,         UTL_DR_D2_NOT,         UTL_DR_D2_NOT,          2,  true,  true,   true,   false,  false,  false,  false,  false,  false,   },  //   62
    { UTL_DR_D3,             UTL_DR_D3,             UTL_DR_D3,             UTL_DR_D3,             UTL_DR_D3,              3,  false, true,   true,   false,  false,  false,  false,  false,  false,   },  //   63

    { UTL_LAST_STATE,        UTL_LAST_STATE,        UTL_LAST_STATE,        UTL_LAST_STATE,        UTL_LAST_STATE,         0,  false, false,  false,  false,  false,  false,  false,  false,  false,   },  // 0x40
    { UTL_LAST_STATE,        UTL_LAST_STATE,        UTL_LAST_STATE,        UTL_LAST_STATE,        UTL_LAST_STATE,         0,  false, false,  false,  false,  false,  false,  false,  false,  false,   },  // 0x80
    { UTL_LAST_STATE,        UTL_LAST_STATE,        UTL_LAST_STATE,        UTL_LAST_STATE,        UTL_LAST_STATE,         0,  false, false,  false,  false,  false,  false,  false,  false,  false,   },  // 0xC0
    { UTL_LAST_STATE,        UTL_LAST_STATE,        UTL_LAST_STATE,        UTL_LAST_STATE,        UTL_LAST_STATE,         0,  false, false,  false,  false,  false,  false,  false,  false,  false,   }   // 0xFF
};

UTL_StateType UTL_DataState (UTL_StateType state, int DataLevel)
{
    if ((state < UTL_FIRST_STATE) || (state >= UTL_EDGE_MARK)) {
	return state;
    }

    if (EVT_DataState[state - UTL_FIRST_STATE].state == state) {
	if (DataLevel) {
	    return EVT_DataState[state - UTL_FIRST_STATE].data1;
	} else {
	    return EVT_DataState[state - UTL_FIRST_STATE].data0;
	}
    }
    else {
	return state;
    }
}

int UTL_DataNum(UTL_StateType state)
{
    if ((state < UTL_FIRST_STATE) || (state >= UTL_EDGE_MARK))
	return false;
    return EVT_DataState[state - UTL_FIRST_STATE].dnum;
}

bool UTL_IsComplement(UTL_StateType state)
{
    if ((state < UTL_FIRST_STATE) || (state >= UTL_EDGE_MARK))
	return false;
    return EVT_DataState[state - UTL_FIRST_STATE].complement;
}

bool UTL_IsDataSensitive(UTL_StateType state)
{
    if ((state < UTL_FIRST_STATE) || (state >= UTL_EDGE_MARK))
	return false;
    return EVT_DataState[state - UTL_FIRST_STATE].data_sensitive;
}

bool UTL_IsWindowEvent (UTL_StateType state)
{
    if ((state < UTL_FIRST_STATE) || (state >= UTL_EDGE_MARK))
	return false;
    return EVT_DataState[state - UTL_FIRST_STATE].has_window_compare;
}

bool UTL_HasDrive(UTL_StateType state)
{
    if ((state < UTL_FIRST_STATE) || (state >= UTL_EDGE_MARK))
	return false;
    return EVT_DataState[state - UTL_FIRST_STATE].has_drive;
}

bool UTL_HasCompare(UTL_StateType state)
{
    if ((state < UTL_FIRST_STATE) || (state >= UTL_EDGE_MARK))
	return false;
    return EVT_DataState[state - UTL_FIRST_STATE].has_compare;
}

bool UTL_HasIO(UTL_StateType state)
{
    if ((state < UTL_FIRST_STATE) || (state >= UTL_EDGE_MARK))
	return false;
    return EVT_DataState[state - UTL_FIRST_STATE].has_io;
}

bool UTL_IsDriverON(UTL_StateType state)
{
    if ((state < UTL_FIRST_STATE) || (state >= UTL_EDGE_MARK))
	return false;
    return EVT_DataState[state - UTL_FIRST_STATE].is_driver_on;
}

bool UTL_IsDriverOFF(UTL_StateType state)
{
    if ((state < UTL_FIRST_STATE) || (state >= UTL_EDGE_MARK))
	return false;
    return EVT_DataState[state - UTL_FIRST_STATE].is_driver_off;
}

bool UTL_HasDMSDCompare(UTL_StateType state)
{
    if ((state < UTL_FIRST_STATE) || (state >= UTL_EDGE_MARK))
	return false;
    return EVT_DataState[state - UTL_FIRST_STATE].has_msdi_compare;
}

UTL_StateType
UTL_DMSDDataState (UTL_StateType state, int DataLevel)
{
    if ((state < UTL_FIRST_STATE) || (state >= UTL_EDGE_MARK)) {
	return state;
    }

    if (EVT_DataState[state - UTL_FIRST_STATE].state == state) {
	switch (DataLevel) {
	    case 0: return EVT_DataState[state - UTL_FIRST_STATE].data0;
	    case 1: return EVT_DataState[state - UTL_FIRST_STATE].data1;
	    case 2: return EVT_DataState[state - UTL_FIRST_STATE].data2;
	    case 3: return EVT_DataState[state - UTL_FIRST_STATE].data3;
	}
    }
    return state;
}


/****************************************************************************************
                        Transition Names
 ****************************************************************************************/

/*-------------------------------------------
        UTL_StateName()
  -------------------------------------------*/
static struct {
    UTL_StateType state;
    const char *name;
    const char *on_name;
    const char *off_name;
} state_name_short[] = {

    {UTL_FIRST_STATE, 		"No Action",		"No Action",		"No Action"},
    {UTL_DR_H, 			"High",			"OnHigh",		"OffHigh"},
    {UTL_DR_H_IF1, 		"High",			"OnHigh",		"OffHigh"},
    {UTL_DR_H_IFON, 		"High",			"OnHigh",		"OffHigh"},
    {UTL_DR_H_IFON_IF1, 	"High",			"OnHigh",		"OffHigh"},
    {UTL_DR_L, 			"Low",			"OnLow",		"OffLow"},
    {UTL_DR_L_IF0, 		"Low",			"OnLow",		"OffLow"},
    {UTL_DR_L_IFON, 		"Low",			"OnLow",		"OffLow"},
    {UTL_DR_L_IFON_IF0, 	"Low",			"OnLow",		"OffLow"},
    {UTL_DR_D, 			"Data",			"OnData",		"OffData"},
    {UTL_DR_D_IFON, 		"Data",			"OnData",		"OffData"},
    {UTL_DR_DNOT, 		"DataNot",		"OnDataNot",		"OffDataNot"},
    {UTL_DR_DNOT_IFON, 		"DataNot",		"OnDataNot",		"OffDataNot"},
    {UTL_DR_OFF, 		"Off",			"Off",			"Off"},
    {UTL_DR_P, 			"On",			"On",			"On"},
    {UTL_DR_SET_H, 		"High",			"OnHigh",		"OffHigh"},
    {UTL_DR_SET_H_IF1, 		"High",			"OnHigh",		"OffHigh"},
    {UTL_DR_SET_L, 		"Low",			"OnLow",		"OffLow"},
    {UTL_DR_SET_L_IF0, 		"Low",			"OnLow",		"OffLow"},
    {UTL_DR_SET_D, 		"Data",			"OnData",		"OffData"},
    {UTL_DR_SET_DNOT, 		"DataNot",		"OnDataNot",		"OffDataNot"},

    {UTL_CP_D, 			"EdgeData",		"OnEdgeData",		"OffEdgeData"},
    {UTL_CP_H_IF1, 		"EdgeHigh",		"OnEdgeHigh",		"OffEdgeHigh"},
    {UTL_CP_L_IF0, 		"EdgeLow",		"OnEdgeLow",		"OffEdgeLow"},
    {UTL_CP_F, 			"EdgeFloat",		"OnEdgeFloat",		"OffEdgeFloat"},
    {UTL_CP_OPEN_D, 		"DataWindow",		"OnDataWindow",		"OffDataWindow"},
    {UTL_CP_CLOSE_D, 		"CloseWindow",		"OnCloseWindow",	"OffCloseWindow"},
    {UTL_CP_OPEN_F, 		"FloatWindow",		"OnFloatWindow",	"OffFloatWindow"},
    {UTL_CP_CLOSE_F, 		"CloseWindow",		"OnCloseWindow",	"OffCloseWindow"},
    {UTL_CP_OPEN_FNOT, 		"ValidWindow",		"OnValidWindow",	"OffValidWindow"},
    {UTL_CP_CLOSE_FNOT, 	"CloseWindow",		"OnCloseWindow",	"OffCloseWindow"},

    {UTL_XCARE, 		"No Action",		"No Action",		"Action"},
    {UTL_NO_STATE, 		"No Action",		"No Action",		"Action"},

    {UTL_CP_H, 			"EdgeHigh",		"OnEdgeHigh",		"OffEdgeHigh"},
    {UTL_CP_L, 			"EdgeLow",		"OnEdgeLow",		"OffEdgeLow"},
    {UTL_CP_OPEN_H, 		"HighWindow",		"OnHighWindow",		"OffHighWindow"},
    {UTL_CP_CLOSE_H, 		"CloseWindow",		"OnCloseWindow",	"OffCloseWindow"},
    {UTL_CP_OPEN_L, 		"LowWindow",		"OnLowWindow",		"OffLowWindow"},
    {UTL_CP_CLOSE_L, 		"CloseWindow",		"OnCloseWindow",	"OffCloseWindow"},

    {UTL_ECP_OPEN_L, 		"ExtLowWindow",		"OnExtLowWindow",	"OffExtLowWindow"},
    {UTL_ECP_OPEN_D, 		"ExtDataWindow",	"OnExtDataWindow",	"OffExtDataWindow"},
    {UTL_ECP_OPEN_H, 		"ExtHighWindow",	"OnExtHighWindow",	"OffExtHighWindow"},
    {UTL_ECP_CLOSE, 		"CompareClose",		"OnCompareClose",	"OffCompareClose"},

    {UTL_CP_CONT_H,		"No Action",		"No Action",		"No Action"},
    {UTL_CP_CONT_L,		"No Action",		"No Action",		"No Action"},
    {UTL_CP_CONT_F, 		"No Action",		"No Action",		"No Action"},
    {UTL_CP_CONT_FNOT, 		"No Action",		"No Action",		"No Action"},

    {UTL_CP_D2, 		"EdgeData2",		"OnEdgeData2",		"OffEdgeData2"},
    {UTL_CP_D3, 		"EdgeData3",		"OnEdgeData3",		"OffEdgeData3"},
    {UTL_CP_OPEN_D2, 		"Data2Window",		"OnData2Window",	"OffData2Window"},
    {UTL_CP_D_HOLD, 		"EdgeDataHold",		"OnEdgeDataHold",	"OffEdgeDataHold"},
    {UTL_CP_L_HOLD, 		"EdgeLowHold",		"OnEdgeLowHold",	"OffEdgeLowHold"},
    {UTL_CP_H_HOLD, 		"EdgeHighHold",		"OnEdgeHighHold",	"OffEdgeHighHold"},
    {UTL_DR_V, 			"No Action",		"No Action",		"No Action"},

    {UTL_CP_DNOT, 		"EdgeDataNot",		"OnEdgeDataNot",	"OffEdgeDataNot"},
    {UTL_CP_FNOT, 		"EdgeValid",		"OnEdgeValid",		"OffEdgeValid"},

    {UTL_DR_D3_NOT,             "Data3Not",		"OnData3Not",		"OffData3Not" },
    {UTL_CP_D2_NOT,             "EdgeData2Not",		"OnEdgeData2Not",	"OffEdgeData2Not" },
    {UTL_CP_D3_NOT,             "EdgeData3Not",		"OnEdgeData3Not",	"OffEdgeData3Not" },
    {UTL_SPARE_STATE_59,        "No Action",   		"No Action",		"No Action" },

    {UTL_RESP_XCARE, 		"No Action",		"No Action",		"No Action"},

    {UTL_DR_D2,			"Data2",		"OnData2",		"OffData2"},
    {UTL_DR_D2_NOT, 		"Data2Not",		"OnData2Not",		"OffData2Not"},
    {UTL_DR_D3, 	        "Data3",		"OnData3",		"OffData3"},
			/* Add all new states above here! */
    {UTL_EDGE_MARK, 		"No Action",		"No Action",		"No Action"},
    {UTL_PERIOD_MARK, 		"No Action",		"No Action",		"No Action"},
    {UTL_CONTINUE, 		"No Action",		"No Action",		"No Action"},
    {UTL_LAST_STATE, 		"No Action",		"No Action",		"No Action"}
};				       /* state_name_short */

const char *UTL_StateNameShort (UTL_StateType stype, UTL_EdgeType etype)
{
    int state = (stype - UTL_FIRST_STATE) & ~UTL_CONTINUE;
    if (state < 0 || state > UTL_LAST_STATE || state_name_short[state - UTL_FIRST_STATE].state != state)
         return "???";
    if (etype & UTL_OnEdge)
	return state_name_short[state].on_name;
    if (etype & UTL_OffEdge)
	return state_name_short[state].off_name;
    return state_name_short[state].name;
}

/*-------------------------------------------
        UTL_StateName()
  -------------------------------------------*/
static struct {
    UTL_StateType state;
    const char *name;
} state_name[] = {

    {UTL_FIRST_STATE, 		"FirstState"},
    {UTL_DR_H, 			"DriveHigh"},
    {UTL_DR_H_IF1, 		"DriveHighIfOne"},
    {UTL_DR_H_IFON, 		"DriveHighIfOn"},
    {UTL_DR_H_IFON_IF1, 	"DriveHighIfOnAndOne"},
    {UTL_DR_L, 			"DriveLow"},
    {UTL_DR_L_IF0, 		"DriveLowIfZero"},
    {UTL_DR_L_IFON, 		"DriveLowIfOn"},
    {UTL_DR_L_IFON_IF0, 	"DriveLowIfOnAndZero"},
    {UTL_DR_D, 			"DriveData"},
    {UTL_DR_D_IFON, 		"DriveDataIfOn"},
    {UTL_DR_DNOT, 		"DriveDataNot"},
    {UTL_DR_DNOT_IFON, 		"DriveDataNotIfOn"},
    {UTL_DR_OFF, 		"DriveOff"},
    {UTL_DR_P, 			"DriveOn"},
    {UTL_DR_SET_H, 		"SetupToDriveHigh"},
    {UTL_DR_SET_H_IF1, 		"SetupToDriveHighIfDataOne"},
    {UTL_DR_SET_L, 		"SetupToDriveLow"},
    {UTL_DR_SET_L_IF0, 		"SetupToDriveLowIfDataZero"},
    {UTL_DR_SET_D, 		"SetupToDriveData"},
    {UTL_DR_SET_DNOT, 		"SetupToDriveDataNot"},

    {UTL_CP_D, 			"CompareData"},
    {UTL_CP_H_IF1, 		"CompareHighIfOne"},
    {UTL_CP_L_IF0, 		"CompareLowIfZero"},
    {UTL_CP_F, 			"CompareFloat"},
    {UTL_CP_OPEN_D, 		"CompareOpenData"},
    {UTL_CP_CLOSE_D, 		"CompareClose"},
    {UTL_CP_OPEN_F, 		"CompareOpenFloat"},
    {UTL_CP_CLOSE_F, 		"CompareCloseFloat"},
    {UTL_CP_OPEN_FNOT, 		"CompareOpenValid"},
    {UTL_CP_CLOSE_FNOT, 	"CompareCloseFloatNot"},

    {UTL_XCARE, 		"UnknownPrevious"},
    {UTL_NO_STATE, 		"NoState"},

    {UTL_CP_H, 			"CompareHigh"},
    {UTL_CP_L, 			"CompareLow"},
    {UTL_CP_OPEN_H, 		"CompareOpenHigh"},
    {UTL_CP_CLOSE_H, 		"CompareCloseHigh"},
    {UTL_CP_OPEN_L, 		"CompareOpenLow"},
    {UTL_CP_CLOSE_L, 		"CompareCloseLow"},

    {UTL_ECP_OPEN_L, 		"CompareOpenExtendedLow"},
    {UTL_ECP_OPEN_D, 		"CompareOpenExtendedData"},
    {UTL_ECP_OPEN_H, 		"CompareOpenExtendedHigh"},
    {UTL_ECP_CLOSE, 		"CompareCloseExtendedWindow"},

    {UTL_CP_CONT_H,		"CompareContinueHigh"},
    {UTL_CP_CONT_L,		"CompareContinueLow"},
    {UTL_CP_CONT_F, 		"CompareContinueFloat"},
    {UTL_CP_CONT_FNOT, 		"CompareContinueNotFloat"},

    {UTL_CP_D2, 		"CompareData2"},
    {UTL_CP_D3, 		"CompareData3"},
    {UTL_CP_OPEN_D2, 		"CompareOpenData2"},
    {UTL_CP_D_HOLD, 		"CompareDataHold"},
    {UTL_CP_L_HOLD, 		"CompareLowHold"},
    {UTL_CP_H_HOLD, 		"CompareHighHold"},
    {UTL_DR_V, 			"DriveSpecificVoltage"},

    {UTL_CP_DNOT, 		"CompareDataNot"},
    {UTL_CP_FNOT, 		"CompareValid"},

    {UTL_DR_D3_NOT,             "DriveData3Not"},
    {UTL_CP_D2_NOT,             "CompareData2Not"},
    {UTL_CP_D3_NOT,             "CompareData3Not"},
    {UTL_SPARE_STATE_59,        "SpareState59"},

    {UTL_RESP_XCARE, 		"ResponseUnknown"},

    {UTL_DR_D2,                 "DriveData2"},
    {UTL_DR_D2_NOT,             "DriveData2Not"},
    {UTL_DR_D3,                 "DriveData3"},
    
			/* Add all new states above here! */
    {UTL_EDGE_MARK, 		"EdgeMarker"},
    {UTL_PERIOD_MARK, 		"PeriodMarker"},
    {UTL_CONTINUE, 		"EdgeContinue"},

    {UTL_LAST_STATE, 		"LAST_STATE"}
};				       /* state_name */

#define EVW_CONTINUE_STRING	"..."
/*-------------------------------------------
        UTL_StateName()
  -------------------------------------------*/
const char *UTL_StateName(UTL_StateType state)
{
    int local_state = state & UTL_LAST_STATE;
    if (state & UTL_CONTINUE) {
	switch (state & UTL_CONTINUE) {
	    case UTL_EDGE_MARK:		
		return "EdgeMarker";
	    case UTL_PERIOD_MARK:	
		return "PeriodMarker";
	    default:
	    case UTL_CONTINUE:		
		return "EdgeContinue";
	}
    }
    if (state < UTL_FIRST_STATE || state > UTL_LAST_STATE || state_name[state - UTL_FIRST_STATE].state != state)
        return "???";

    if (state & UTL_CONTINUE) { //this is impossible
	char buff[256];
	strcpy (buff, state_name[state - UTL_FIRST_STATE].name);
	strcat (buff, EVW_CONTINUE_STRING);
	return EV_Buffer::Submit (buff);
    }
    return state_name[state - UTL_FIRST_STATE].name;
}

/*-------------------------------------------
        UTL_NameToState()
  -------------------------------------------*/
UTL_StateType UTL_NameToState(char *name)
{
    if (name == NULL) {
	return UTL_LAST_STATE;
    }
    char *cont_str = strstr (name, EVW_CONTINUE_STRING);
    if (cont_str != NULL) {
	*cont_str = '\0';
    }
    for (int ii = 0; state_name[ii].state != UTL_LAST_STATE; ii++) {
	if (strcmp (state_name[ii].name, name) == 0) {
	    return state_name[ii].state;
	}
    }
    return UTL_LAST_STATE;
}


// ***************************************************************************** 

//------------------------------------------------------------------------------
// UTLEventState namespace
//
// NOTE: The valid state list should be consistent with the one in aio_formatset.yxx
//------------------------------------------------------------------------------

namespace UTLEventState
{
  //------------------------------------------------------------------------------
  bool ValidEntry(UTL_StateType state)
  {
      switch (state) {
          case UTL_XCARE:
          case UTL_DR_P:
          case UTL_DR_OFF:
              return true;
      }
      return false;
  }

  //------------------------------------------------------------------------------
  bool ValidDrive(UTL_StateType state)
  {
      switch (state) {
          case UTL_DR_P:
          case UTL_DR_OFF:
          case UTL_DR_D:
          case UTL_DR_DNOT:
          case UTL_DR_L:
          case UTL_DR_H:
          case UTL_DR_D2:
          case UTL_DR_D2_NOT:
          case UTL_DR_D3:
          case UTL_DR_D3_NOT:
              return true;
      }
      return false;
  }

  //------------------------------------------------------------------------------
  bool ValidCompare(UTL_StateType state)
  {
      switch (state) {
          case UTL_DR_P:
          case UTL_DR_OFF:
          case UTL_CP_D:
          case UTL_CP_DNOT:
          case UTL_CP_H:
          case UTL_CP_L:
          case UTL_CP_F:
          case UTL_CP_FNOT:
          case UTL_CP_OPEN_D:
          case UTL_CP_OPEN_F:
          case UTL_CP_OPEN_FNOT:
          case UTL_CP_OPEN_H:
          case UTL_CP_OPEN_L:
          case UTL_CP_CLOSE_D:
          case UTL_CP_D2:
          case UTL_CP_D2_NOT:
          case UTL_CP_OPEN_D2:
          case UTL_CP_D3:
          case UTL_CP_D3_NOT:
              return true;
      }
      return false;
  }

  //------------------------------------------------------------------------------
  bool Valid(UTL_StateType state)
  {
      return (ValidEntry(state) || ValidDrive(state) || ValidCompare(state));
  }

  //------------------------------------------------------------------------------
  int DataNum(UTL_StateType state)
  {
      return (Valid(state) ? EVT_DataState[state - UTL_FIRST_STATE].dnum : -1);
  }

  //------------------------------------------------------------------------------
  inline bool validDataNum(UTL_StateType state, int numData)
  {
      return (numData < 0 || EVT_DataState[state - UTL_FIRST_STATE].dnum <= numData);
  }

  //------------------------------------------------------------------------------
  bool strcompare(const char *str1, const char *str2)
  {
      return (strcmp(str1, str2) < 0);
  }

  //------------------------------------------------------------------------------
  void GetEntryStates(NameList &names, bool fullname, int numData)
  {
      names.clear();

      for (int idx = UTL_DR_H; idx <= UTL_DR_D3; ++idx) {
          UTL_StateType state = static_cast<UTL_StateType>(idx);
          if (ValidEntry(state) && validDataNum(state, numData))
              names.push_back(StateName(state, fullname));
      }

      std::sort(names.begin(), names.end(), strcompare);
  }

  //------------------------------------------------------------------------------
  void GetDriveStates(NameList &names, bool fullname, int numData)
  {
      names.clear();

      for (int idx = UTL_DR_H; idx <= UTL_DR_D3; ++idx) {
          UTL_StateType state = static_cast<UTL_StateType>(idx);
          if (ValidDrive(state) && validDataNum(state, numData))
              names.push_back(StateName(state, fullname));
      }

      std::sort(names.begin(), names.end(), strcompare);
  }

  //------------------------------------------------------------------------------
  void GetCompareStates(NameList &names, bool fullname, int numData)
  {
      names.clear();

      for (int idx = UTL_DR_H; idx <= UTL_DR_D3; ++idx) {
          UTL_StateType state = static_cast<UTL_StateType>(idx);
          if (ValidCompare(state) && validDataNum(state, numData))
              names.push_back(StateName(state, fullname));
      }

      std::sort(names.begin(), names.end(), strcompare);
  }

  //------------------------------------------------------------------------------
  void GetStates(NameList &names, bool fullname, int numData)
  {
      names.clear();

      for (int idx = UTL_DR_H; idx <= UTL_DR_D3; ++idx) {
          UTL_StateType state = static_cast<UTL_StateType>(idx);
          if (Valid(state) && validDataNum(state, numData))
              names.push_back(StateName(state, fullname));
      }

      std::sort(names.begin(), names.end(), strcompare);
  }

  //------------------------------------------------------------------------------
  const char *StateName(UTL_StateType state, bool full)
  {
      if (!Valid(state))
          return "???";

      const char *name = UTL_StateName(state);
      if (full)
          return name;

      if (strstr(name, "Drive") == name)   // remove Drive if staring with it
          return (name + strlen("Drive"));

      if (strstr(name, "Compare") == name) // remove Compare if staring with it
          return (name + strlen("Compare"));

      return name;
  }

  //------------------------------------------------------------------------------
  UTL_StateType getCommonState(const char *name)
  {
      // names common for drive & compare

      if (strcmp(name, StateName(UTL_XCARE)) == 0)
          return UTL_XCARE;

      const char *fullname = StateName(UTL_DR_P);
      if (fullname && (strcmp(name, fullname) == 0 ||
                       strcmp(name, fullname + strlen("Drive")) == 0))
          return UTL_DR_P;

      fullname = StateName(UTL_DR_OFF);
      if (fullname && (strcmp(name, fullname) == 0 ||
                       strcmp(name, fullname + strlen("Drive")) == 0))
          return UTL_DR_OFF;

      return UTL_LAST_STATE;
  }

  //------------------------------------------------------------------------------
  UTL_StateType NameToState(const char *name, UTL_TableWFType wftype)
  {
      if (!name)
          return UTL_LAST_STATE;

      // expects fullname if all types
      if (wftype == UTL_AllWFTypes) {
          UTL_StateType state = UTL_NameToState(const_cast<char *>(name));
          return (Valid(state) ? state : UTL_LAST_STATE);
      }

      // states common for drive & compare
      UTL_StateType state = getCommonState(name);
      if (state != UTL_LAST_STATE)
          return state;

      const char *fullname = name;
      char buf[256];
      if (wftype == UTL_DriveWFType) {
          if (strstr(name, "Drive") != name) { // prepend if not found
              snprintf(buf, 256, "Drive%s", name);
              fullname = buf;
          }
          UTL_StateType state = UTL_NameToState(const_cast<char *>(fullname));
          if (ValidDrive(state))
              return state;
      }
      else {
          if (strstr(name, "Compare") != name) { // prepend if not found
              snprintf(buf, 256, "Compare%s", name);
              fullname = buf;
          }
          UTL_StateType state = UTL_NameToState(const_cast<char *>(fullname));
          if (ValidCompare(state))
              return state;
      }

      return UTL_LAST_STATE;
  }
}
