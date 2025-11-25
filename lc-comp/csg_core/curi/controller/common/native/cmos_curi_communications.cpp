#include "cmos_curi_platform.h"
#include "cmos_curi_types.h"
#include "cmos_curi_communications.h"

using namespace curi::plugins;

/*!
 * \brief comms_controller
 * 
 * Add description comments
 * Use Extra Lines as needed
 * 
 * \remarks
 * Write remarks for comms_controller here.
 * 
 * \see
 * Enter list of references seperated by '|'
 * 
 * \todo Complete the comments for comms_controller or delete this reference.
 * 
 */

comms_controller::comms_controller()
{
}

/*!
 * \brief ~comms_controller
 * 
 * Add description comments
 * Use Extra Lines as needed
 * 
 * \remarks
 * Write remarks for ~comms_controller here.
 * 
 * \see
 * Enter list of references seperated by '|'
 * 
 * \todo Complete the comments for ~comms_controller or delete this reference.
 * 
 */

comms_controller::~comms_controller()
{
}

/*!
 * \brief comms
 * 
 * Add description comments
 * Use Extra Lines as needed
 * 
 * \remarks
 * Write remarks for comms here.
 * 
 * \see
 * Enter list of references seperated by '|'
 * 
 * \todo Complete the comments for comms or delete this reference.
 * 
 */

comms::comms()
{
}

/*!
 * \brief ~comms
 * 
 * Add description comments
 * Use Extra Lines as needed
 * 
 * \remarks
 * Write remarks for ~comms here.
 * 
 * \see
 * Enter list of references seperated by '|'
 * 
 * \todo Complete the comments for ~comms or delete this reference.
 * 
 */

comms::~comms()
{
}

/*!
 * \brief commsStatus
 * 
 * Add description comments
 * Use Extra Lines as needed
 * 
 * \param[in] token
 * Description of parameter token.
 * 
 * \param reply
 * Description of parameter reply.
 * 
 * \returns
 * \onTrue Write the true logic here
 * \onFalse Write the true logic here
 * 
 * \remarks
 * Write remarks for commsStatus here.
 * 
 * \see
 * Enter list of references seperated by '|'
 * 
 * \todo Complete the comments for commsStatus or delete this reference.
 * 
 */

bool comms::commsStatus(const std::string& token, std::string& reply)
{
	reply = "No Status Set";
	return true;
}


/*!
 * \brief commsRead
 * 
 * Add description comments
 * Use Extra Lines as needed
 * 
 * \param[in] buffer
 * Description of parameter buffer.
 * 
 * \param[in] bufferLength
 * Description of parameter bufferLength.
 * 
 * \returns
 * Write description of return value here.
 * 
 * \remarks
 * Write remarks for commsRead here.
 * 
 * \see
 * Enter list of references seperated by '|'
 * 
 * \todo Complete the comments for commsRead or delete this reference.
 * 
 */

int comms::commsRead(BYTE buffer[], unsigned bufferLength)
{
	return 0;
}

/*!
 * \brief commsWrite
 * 
 * Add description comments
 * Use Extra Lines as needed
 * 
 * \param[in] buffer
 * Description of parameter buffer.
 * 
 * \param[in] bufferLength
 * Description of parameter bufferLength.
 * 
 * \returns
 * Write description of return value here.
 * 
 * \remarks
 * Write remarks for commsWrite here.
 * 
 * \see
 * Enter list of references seperated by '|'
 * 
 * \todo Complete the comments for commsWrite or delete this reference.
 * 
 */

int  comms::commsWrite(const BYTE buffer[], unsigned bufferLength)
{
	return 0;
}

/*!
 * \brief commsQuery
 * 
 * Add description comments
 * Use Extra Lines as needed
 * 
 * \param[in] command
 * Description of parameter command.
 * 
 * \param reply
 * Description of parameter reply.
 * 
 * \returns
 * \onTrue Write the true logic here
 * \onFalse Write the true logic here
 * 
 * \remarks
 * Write remarks for commsQuery here.
 * 
 * \see
 * Enter list of references seperated by '|'
 * 
 * \todo Complete the comments for commsQuery or delete this reference.
 * 
 */

bool comms::commsQuery(const std::string& command, std::string& reply)
{
	bool ok = false;

	ok = commsWrite(command);

	if (ok) ok = commsRead(reply);

	return ok;
}

/*!
 * \brief commsQuery
 * 
 * Add description comments
 * Use Extra Lines as needed
 * 
 * \param[in] inBuffer
 * Description of parameter inBuffer.
 * 
 * \param[in] inBufferSize
 * Description of parameter inBufferSize.
 * 
 * \param outBuffer
 * Description of parameter outBuffer.
 * 
 * \param outBufferSize
 * Description of parameter outBufferSize.
 * 
 * \param[out] actualRead
 * Description of parameter actualRead.
 * 
 * \returns
 * \onTrue Write the true logic here
 * \onFalse Write the true logic here
 * 
 * \remarks
 * Write remarks for commsQuery here.
 * 
 * \see
 * Enter list of references seperated by '|'
 * 
 * \todo Complete the comments for commsQuery or delete this reference.
 * 
 */

bool comms::commsQuery(const BYTE inBuffer[], unsigned inBufferSize,
                      BYTE outBuffer[], unsigned outBufferSize,
                      unsigned & actualRead)
{

	int len = commsWrite(inBuffer, inBufferSize);

        if (len != (int)inBufferSize) return false; // Did not write all the data.

	actualRead = commsRead(outBuffer, outBufferSize);

        if (actualRead >= 0) return true;
	return false;
}

/*!
 * \brief directCommand
 * 
 * Add description comments
 * Use Extra Lines as needed
 * 
 * \param[in] command
 * Description of parameter command.
 * 
 * \param reply
 * Description of parameter reply.
 * 
 * \returns
 * \onTrue Write the true logic here
 * \onFalse Write the true logic here
 * 
 * \remarks
 * Write remarks for directCommand here.
 * 
 * \see
 * Enter list of references seperated by '|'
 * 
 * \todo Complete the comments for directCommand or delete this reference.
 * 
 */

bool comms::directCommand(const std::string& command, CURI_LONG& reply)
{
	return false;
}

/*!
 * \brief directCommand
 * 
 * Add description comments
 * Use Extra Lines as needed
 * 
 * \param[in] command
 * Description of parameter command.
 * 
 * \param reply
 * Description of parameter reply.
 * 
 * \returns
 * \onTrue Write the true logic here
 * \onFalse Write the true logic here
 * 
 * \remarks
 * Write remarks for directCommand here.
 * 
 * \see
 * Enter list of references seperated by '|'
 * 
 * \todo Complete the comments for directCommand or delete this reference.
 * 
 */

bool comms::directCommand(const std::string& command, unsigned char& reply)
{
	return false;
}

/*!
 * \brief directCommand
 * 
 * Add description comments
 * Use Extra Lines as needed
 * 
 * \param[in] command
 * Description of parameter command.
 * 
 * \param reply
 * Description of parameter reply.
 * 
 * \returns
 * \onTrue Write the true logic here
 * \onFalse Write the true logic here
 * 
 * \remarks
 * Write remarks for directCommand here.
 * 
 * \see
 * Enter list of references seperated by '|'
 * 
 * \todo Complete the comments for directCommand or delete this reference.
 * 
 */

bool comms::directCommand(const std::string& command, std::string& reply)
{
	return false;
}


/*!
 * Add description comments
 * Use Extra Lines as needed
 * 
 * \param[in] token
 * Description of parameter token.
 * 
 * \returns
 * \onTrue Write the true logic here
 * \onFalse Write the true logic here
 * 
 * \remarks
 * Write remarks for settingUpdated here.
 * 
 * \see
 * Enter list of references seperated by '|'
 * 
 * \todo Complete the comments for settingUpdated or delete this reference.
 * 
 */

bool comms::settingUpdated(const std::string& token)
{
	return true;
}


/*!
 * The function allows to provide communication module with equipment specific functionality.
 * 
 * \param[in] what
 * Tells what callback is provided. The value from the list: "EQUIP_CMDS_FILTER"
 *
 * \param[in] funcPtr
 * The pointer to callback function. For type and description see table below:
 *     Key ('what')           Type					   Description
 * "EQUIP_CMDS_FILTER"  bool FUNC(const char* str)  returns TRUE if 'str' is recognized as unsolicited command for the equipment. FALSE overwise. (GPIB, RS232)
 *
 * \returns
 * \onTrue  Returns TRUE if the callback is successfully accepted for use.
 * \onFalse Returns FALSE if 'what' callback key was not recognized by the communication module or given callback is not applicable for this type of communication.
 * 
 * \remarks
 * Note, that there is no way for communication module to verify the given function pointer to be of proper type. This is responcibility of the developer.
 * 
 * \see
 * Enter list of references seperated by '|'
 * 
 * \todo Complete the comments for settingUpdated or delete this reference.
 * 
 */

bool comms::setEquipCallback(const std::string& what, void* funcPtr)
{
	return false;
}

/* ------------------------ Add rereference doxygen comments below here ------------- */

/*!
 *
 * \fn virtual bool comms_controller::setS(const std::string& token, const std::string& value) = 0;
 *
 * \brief setS
 * 
 * Add description comments
 * Use Extra Lines as needed
 * 
 * \param[in] token
 * Description of parameter token.
 * 
 * \param[in] value
 * Description of parameter value.
 * 
 * \returns
 * \onTrue Write the true logic here
 * \onFalse Write the true logic here
 * 
 * \remarks
 * Write remarks for setS here.
 * 
 * \see
 * Enter list of references seperated by '|'
 * 
 * \todo Complete the comments for setS or delete this reference.
 * 
 */

/*!
 *
 * \fn virtual bool comms_controller::getS(const std::string& token, std::string& value) = 0;
 *
 * \brief getS
 * 
 * Add description comments
 * Use Extra Lines as needed
 * 
 * \param[in] token
 * Description of parameter token.
 * 
 * \param value
 * Description of parameter value.
 * 
 * \returns
 * \onTrue Write the true logic here
 * \onFalse Write the true logic here
 * 
 * \remarks
 * Write remarks for getS here.
 * 
 * \see
 * Enter list of references seperated by '|'
 * 
 * \todo Complete the comments for getS or delete this reference.
 * 
 */

/*!
 *
 * \fn virtual long comms_controller::getValue(const std::string& token, long value) = 0;
 *
 * Add description comments
 * Use Extra Lines as needed
 * 
 * \param[in] token
 * Description of parameter token.
 * 
 * \param[in] value
 * Description of parameter value.
 * 
 * \returns
 * Write description of return value here.
 * 
 * \remarks
 * Write remarks for getValue here.
 * 
 * \see
 * Enter list of references seperated by '|'
 * 
 * \todo Complete the comments for getValue or delete this reference.
 * 
 */

/*!
 *
 * \fn virtual std::string& comms_controller::getValue(const std::string& token, std::string& value) = 0;
 *
 * Add description comments
 * Use Extra Lines as needed
 * 
 * \param[in] token
 * Description of parameter token.
 * 
 * \param value
 * Description of parameter value.
 * 
 * \returns
 * Write description of return value here.
 * 
 * \remarks
 * Write remarks for getValue here.
 * 
 * \see
 * Enter list of references seperated by '|'
 * 
 * \todo Complete the comments for getValue or delete this reference.
 * 
 */

/*!
 *
 * \fn virtual bool comms::initComms(void) = 0;
 *
 * Add description comments
 * Use Extra Lines as needed
 * 
 * \returns
 * \onTrue Write the true logic here
 * \onFalse Write the true logic here
 * 
 * \remarks
 * Write remarks for initComms here.
 * 
 * \see
 * Enter list of references seperated by '|'
 * 
 * \todo Complete the comments for initComms or delete this reference.
 * 
 */

/*!
 *
 * \fn virtual bool comms::clearComms(bool fullClear = false) = 0;
 *
 * \brief clearComms
 * 
 * Add description comments
 * Use Extra Lines as needed
 * 
 * \param[in] fullClear
 * Description of parameter fullClear.
 * 
 * \returns
 * \onTrue Write the true logic here
 * \onFalse Write the true logic here
 * 
 * \remarks
 * Write remarks for clearComms here.
 * 
 * \see
 * Enter list of references seperated by '|'
 * 
 * \todo Complete the comments for clearComms or delete this reference.
 * 
 */


