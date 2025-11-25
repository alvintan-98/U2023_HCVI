#ifndef EvxioErrorClientTypes_HXX
#define EvxioErrorClientTypes_HXX

#include <string>

class MsgDeviceType
{
public:
    MsgDeviceType( int num, const char* name)
    {
        devNum = num;
        if (name != NULL) {
            devName = name;
        }
        else {
            devName = "NULLNAME";
        }
    };
    const char* Name()
    {
        return devName.c_str();
    };
    int Val()
    {
        return devNum;
    };
private:
    std::string devName;
    int devNum;

    MsgDeviceType();
    MsgDeviceType& operator=(const MsgDeviceType&);
};

/***********************************************************************
// Here's a map of when to call the following enum based on which button is selected.:

// UTL_ERR_ADVISORY: 
// No response

// UTL_ERR_DIALOG_YES_NO:
// err_YesButton, "Yes", "Yes to All"
// err_NoButton,  "No" , "No to "All"
// err_resetButton "Reset"

// UTL_ERR_DIALOG_OK:
// err_AckButton  "Continue"

// UTL_ERR_WARNING:
// err_NoneButton

// UTL_ERR_CRITICAL:
// err_NoneButton 

// UTL_ERR_FATAL:
// err_resetButton "Reset"


// For Legacy enVision Here's the map

// EVX_LEG_ERR_ADVISORY
// No Response

// EVX_LEG_ERR_NO_LOG
// No Response

// EVX_LEG_ERR_EVERROR
// err_Cont1Button  ?Continue", "Continue All"

// EVX_LEG_ERR_CONTInUE
// err_Cont1Button "Continue", "Continu All"

// EVX_LEG_ERR_YES_NO
// err_YesButton, "Yes", "Yes to All"
// err_NoButton,  "No" , "No to "All"

// EVX_LEG_ERR_SEVERE
// err_ResetButton  "Reset"
// err_ContButton  "Continue"
// err_AbortButton  "Abort"

// EVX_LEG_ERR_XSEVERE
// err_ResetButton  "Reset"
// err_AbortButton  "Abort"

// EVX_LEG_ERR_FATAL
// err_AckButton  "Acknowledge"

// EVX_LEG_ERR_SILENT_FATAL
// No resposne

// EVX_LEG_ERR_FORCED_FATAL
// err_AckButton  "Acknowledge"

// EVX_LEG_ERR_INTERRUPT
// err_Cont1Button  "Continue"  "Continue All"

// EVX_LEG_UNKOWN_SEVERITY
// err_Cont1Button  "Continue"  "Continue All"

// EVX_LEG_FIRST_SEVERITY
// err_Cont1Button  "Continue"  "Continue All"

// EVX_LEG_LAST_SEVERITY
// err_Cont1Button  "Continue"  "Continue All"


************************************************************************/
enum ErrorResponseType {
    err_NoneButton    = 0,
    err_YesButton,
    err_NoButton,
    err_AbortButton,
    err_ResetButton,
    err_Reset1Button,
    err_ContButton,
    err_Cont1Button,
    err_AckButton,
    err_MaxButton
};


#endif // EvxioErrorClientTypes_HXX


