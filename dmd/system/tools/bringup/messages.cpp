//
#include "Parser.h"

//
///////////////////// Messages //////////////////////////////
//

typedef const char *tpCharPtrArr[];


static tpCharPtrArr pchFatalMsg = {
    /*FATAL_ERROR                                   */ "Fatal error",
    /*FATAL_INVALID_NUMBER                          */
        "\'%s\' : invalid number",
    /*FATAL_INVALID_STRING_DEFINITION               */
        "A string did not contained on a single line",
    /*FATAL_END_OF_STRING_NOT_FOUND                 */
        "End of string not found",
    /*FATAL_INVALID_NUMBER_DEFINITION               */
        "Invalid number definition",
    /*FATAL_INVALID_REAL_NUMBER_E_DEFINITION        */
        "Digits|+|- must follow 'E' character in real",
    /*FATAL_INVALID_REAL_NUMBER_E_SIGN_DEFINITION   */
        "Digits must follow 'E+|-' characters in real"
};

static tpCharPtrArr pchErrorMsg = {
    /*ERR_UNDEFINED_COMMAND                   */ "\'%s\' : undefined command",
    /*ERR_UNDEFINED_IDENTIFIER                */
        "\'%s\' : undefined identifier",
    /*ERR_INVALID_OFFSET                      */ "\'%s\' : invalid offset",
    /*ERR_INVALID_DATA                        */ "\'%s\' : invalid data",
    /*ERR_UNEXPECTED_OPERATOR                 */
        "\'%s\' : unexpected operator",
    /*ERR_INCOMPLETE_COMMAND                  */ " incomplete command",
    /*ERR_UNEXPECTED_TOKEN                    */ "\'%s\' : unexpected token",
    /*ERR_INVALID_MASK                        */
        "\'%s\' : mask must be a singl contiguous region",
    /*ERR_UNEXPECTED_MASK                     */
        "\'%s\' : does not required for bitfield register",
    /*ERR_NOT_CHANNEL_REG                     */
        "\'%s\' : is not channel mapped register",
    /*ERR_EXCEED_VPIN_MAX                     */
        "\'%s\' : out of vpins range",
    /*ERR_UNDEFINED_VPINS                     */ " \"vpins\" is not defined",
    /*ERR_INCORRECT_ADDR                      */ " incorrect address",
    /*ERR_READ_ONLY_REG                       */
        "\'%s\' : is Read-Only register",
    /*ERR_WRITE_ONLY_REG                      */
        "\'%s\' : is Write-Only register",
    /*ERR_SEND_MESSAGE_NOT_SUPPLIED           */
        "\"Send Message\" is not supplied by selected instrument.",
    /*ERR_TOO_MANY_OPERANDS                   */ "Too many operands.",
    /*ERR_TOO_MANY_BITS                       */ "\'%s\' : has too many bits",
    /*ERR_UNDEFINED_BOARD                     */ "Undefined board \'%s\'",
    /*ERR_INSTRUMENT_DO_NOT_MATCH             */ "Instrument do not match.\'%s\'",
    /*ERR_READING_PLX_REG                     */ "ERROR: Reading from PLX register.",
	/*ERR_WRITING_PLX_REG                     */ "ERROR: Writing to PLX register."
};


static tpCharPtrArr pchWarningMsg = {
    /*WNG_WARNING                          */ "warning",
};

const static char **pchMessages[3] =
    { pchFatalMsg, pchErrorMsg, pchWarningMsg };



void
CSCParser::MessageType(int iMsgCode)
{
    const char *type = NULL;

    switch (iMsgCode / 1000) {
     case 0:
         type = "fatal error";
         m_nErrors++;
         break;
     case 1:
         type =  "error";
         m_nErrors++;
         break;
     case 2:
         type =  "warning";
         m_Warnings++;
         break;
    }
    sprintf(m_msgType, "%s %s %s", type, "B%i:",
            pchMessages[iMsgCode / 1000][iMsgCode % 1000 - 1]);
}


void
CSCParser::Message(int iMsgCode, const char *strMsg1)
{
    MessageType(iMsgCode);
    sprintf(m_msgNum, m_msgType, iMsgCode + 1000, strMsg1);
    snprintf(m_Message, sizeof(m_Message), "%s(%li): %s\n", m_strDocName.c_str(), m_lParseLine,
            m_msgNum);
}
