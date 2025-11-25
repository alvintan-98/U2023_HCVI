// ***************************************************************************** 
// dmd_digital_patdbg_capture.h
#ifndef _DMD_DIGITAL_PATDBG_CAPTURE_H
#define _DMD_DIGITAL_PATDBG_CAPTURE_H

class DMD_PAT_DBG_CP_SAVE : public UTL_PROPERTY_INT_PINML
{
    public:
        DMD_PAT_DBG_CP_SAVE ();
        void Write(const utl_IPinML& pins,  const int& value);
};

class DMD_PAT_DBG_CP_RESTORE : public UTL_PROPERTY_UNSIGNED_S
{
    public:
        DMD_PAT_DBG_CP_RESTORE ();
        void Write(const UnsignedS& value);
};

//class DMD_PAT_DBG_CP_VALIDATE: public UTL_PROPERTY_INT_PINML
//{
//    public:
//        DMD_PAT_DBG_CP_VALIDATE();
//        void Write(const utl_IPinML& pins, const int& value);
//};


class DMD_PAT_DBG_CP_TRI_LEVEL_EXEC : public UTL_PROPERTY_STRUCT_PINML
{
    public:
        DMD_PAT_DBG_CP_TRI_LEVEL_EXEC ();
        void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};
#if 0
class DMD_PAT_DBG_CP_SCOPE_EXEC : public UTL_PROPERTY_INT_PINML
{
    public:
        DMD_PAT_DBG_CP_SCOPE_EXEC ();
        void Write(const utl_IPinML& pins, const int& value);
};
#endif
class DMD_PAT_DBG_CP_PROGRESS_CALC : public UTL_PROPERTY_UNSIGNED_S
{
   public:
        DMD_PAT_DBG_CP_PROGRESS_CALC ();
        void Write(const UnsignedS& value);
};

#endif
