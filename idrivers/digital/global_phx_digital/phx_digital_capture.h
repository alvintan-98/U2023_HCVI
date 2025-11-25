// ***************************************************************************** 
// phx_digital_capture.h
#ifndef _PHX_DIGITAL_CAPTURE_H
#define _PHX_DIGITAL_CAPTURE_H

#include "UTLPropertyPM1D.h"
#include "UTLPropertyS.h"

class PHX_WFCP_HEADER : public UTL_PROPERTY_UNSIGNED_S
{
    public:               
        PHX_WFCP_HEADER ();
	void Write(const UnsignedS & value);
};

class PHX_WFCP_SAVE : public UTL_PROPERTY_INT_PINML
{
    public:
        PHX_WFCP_SAVE ();
        void Write(const utl_IPinML& pins,  const int& value);
};

class PHX_WFCP_RESTORE : public UTL_PROPERTY_INT
{
    public:
        PHX_WFCP_RESTORE ();
        void Write(const int& value);
};

class PHX_WFCP_VALIDATE: public UTL_PROPERTY_INT_PINML
{
    public:
        PHX_WFCP_VALIDATE();
        void Write(const utl_IPinML& pins, const int& value);
};


class PHX_WFCP_TRI_LEVEL_EXEC : public UTL_PROPERTY_INT_PINML
{
    public:
        PHX_WFCP_TRI_LEVEL_EXEC ();
        void Write(const utl_IPinML& pins, const int& value);
};

class PHX_WFCP_SCOPE_EXEC : public UTL_PROPERTY_INT_PINML
{
    public:
        PHX_WFCP_SCOPE_EXEC ();
        void Write(const utl_IPinML& pins, const int& value);
};

class PHX_WFCP_PROGRESS_CALC : public UTL_PROPERTY_INT_PINML
{
   public:
        PHX_WFCP_PROGRESS_CALC ();
        void Write(const utl_IPinML& pins, const int& value);
};

#endif
