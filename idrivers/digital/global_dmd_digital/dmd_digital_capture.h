// ***************************************************************************** 
// dpin96_digital_capture.h
#ifndef _DMD_DIGITAL_CAPTURE_H
#define _DMD_DIGITAL_CAPTURE_H

#include "UTLPropertyPM1D.h"
#include "UTLPropertyS.h"

class DMD_WFCP_SAVE : public UTL_PROPERTY_INT_PINML
{
    public:
        DMD_WFCP_SAVE ();
        void Write(const utl_IPinML& pins, const int& value);
};

class DMD_WFCP_RESTORE : public UTL_PROPERTY_INT
{
    public:
        DMD_WFCP_RESTORE ();
        void Write(const int& value);
};

class DMD_WFCP_TRI_LEVEL_EXEC : public UTL_PROPERTY_INT_PINML
{
    public:
        DMD_WFCP_TRI_LEVEL_EXEC ();
        void Write(const utl_IPinML& pins, const int& value);
};

class DMD_WFCP_SCOPE_EXEC : public UTL_PROPERTY_INT_PINML
{
    public:
        DMD_WFCP_SCOPE_EXEC ();
        void Write(const utl_IPinML& pins, const int& value);
};

class DMD_WFCP_PROGRESS_CALC : public UTL_PROPERTY_INT_PINML
{
   public:
        DMD_WFCP_PROGRESS_CALC ();
        void Write(const utl_IPinML& pins, const int& value);
};

#endif
