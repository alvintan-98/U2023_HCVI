#ifndef _H_EH_ERROR_DATA
#define _H_EH_ERROR_DATA
//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 20 $
//   $Date: 3/06/03 9:51a $
//   $Author: Hcai $
//
//****************************************************************************
//
//   $Workfile: CTestExecutive.cpp $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2003
//
//   Version: 1.0
//
//   Date: 3/13/03          
//
//   Author: dhoskin        
//
//   Description: Unit test error data handling mechanisms
//
//-----------------------------------------------------------------------------
//##ModelId=3E7BBFF5022D
enum EH_ErrorType
{
	EH_ERROR,
	EH_WARNING
};

//##ModelId=475446074113
class EH_ErrorData
{
public:
    //##ModelId=3E6F6A2F00A0
    EH_ErrorData();

    //##ModelId=3E6F6A2F00FA
    EH_ErrorData( const char *message );

    //##ModelId=3E70C1F30134
    EH_ErrorData( const char *message, int line, const char *const string );

    //##ModelId=3E70C1F30166
    EH_ErrorData( EH_ErrorType type, const char *const, int line, const char *const string );

    //##ModelId=3E7BBFF60350
    EH_ErrorData(const EH_ErrorData& right);

    //##ModelId=3E6F6A2F01FF
    ~EH_ErrorData();

    //##ModelId=3E6E74BB01E7
    void setErrorData( const char *message );
 
    //##ModelId=3E7116A000C5
    char * setErrorData( enum EH_ErrorType type, const char *message, int line, const char *file );

    //##ModelId=3E6FC77E0333
    void logError();

    //##ModelId=3E6FC78B01B5
    void displayError();
    
    //##ModelId=3E70C1F30184
    void handleError();

    //##ModelId=3E70C1F3018E
    void addToMessage( const char *message );

    //##ModelId=3E7116A0024C
    const char *getMessage();

    //##ModelId=3E7116A00288
    void setMessage( const char *message );

    //##ModelId=3EFB69EE037D
    void getErrno();

private:
    //##ModelId=3E70C1F30089
    char	*m_message;
};

#endif /* EH_ERRORDATA_H_HEADER_INCLUDED_C190A6B8 */
