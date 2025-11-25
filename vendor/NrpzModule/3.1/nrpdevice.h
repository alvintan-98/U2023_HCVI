/***************************************************************************
 *
 * Company: Rohde & Schwarz
 *
 * Project: NrpControl2.dll port for linux
 *
 * $Workfile: nrpdevice.h $
 *
 * Author: Stefani Seibold
 *
 * Date of creation: 26.05.2006
 *
 ***************************************************************************/

#ifndef	__NRPDEVICE_H__
#define	__NRPDEVICE_H__

#include <queue>

#include "autoalloc.h"
#include "container.h"
#include "usbdevice.h"
#include "condition.h"
#include "refcnt.h"

namespace nrplib
{

// forward declaration
class NrpDevListBase;

class NrpDevice : public RefObj,private noncopyable {
	friend class NrpDevListBase;
public:
 	/**
	 * Constructor
	 */
	explicit NrpDevice(NrpDevListBase * nrplist,session_t session,UsbDescriptor &usbdescr) :
		m_TriggerState(NRP_TRIGGER_UNKNOWN),
		m_tCollecting(DATA_NROF),
		m_Array(&m_sequence),
		m_Float(&m_sequence),
		m_Long(&m_sequence),
		m_Bitfield(&m_sequence),
		m_AuxArray(&m_sequence),
		m_String(&m_sequence),
		m_Binary(&m_sequence),
	 	m_usbdevice(usbdescr),
	 	m_nrplist(nrplist),
		m_IsAcknowledge(true),
		m_session(session)
	 {
	 }
 	/**
	 * Destructor
	 */
	~NrpDevice()
	{
	}

	long		GetFloatArrayResultSize();
	long		GetFloatArrayResult(float *pArray,long arraySize,long *pReadCount);

	long		GetAuxFloatArrayResult(float * pResult,float * pAux1,float * pAux2,long arraySize,long *pReadCount);
	long		GetAuxFloatArrayResultSize();

	long		GetFloatResult(float *pValue1,float *pValue2,float *pValue3);
	long		GetLongResult(long *pValue1,long *pValue2,long *pValue3);
	long		GetBitfieldResult(long *pValue1,long *pValue2,long *pValue3);

	long		GetStringResultSize();
	long		GetStringResult(char *pBuffer,long size);

	long		GetBinaryResultSize();
	long		GetBinaryResult(unsigned char *pBuffer,long size);

	int			GetTriggerState();
	ErrorInfo	GetError();

	void		ClearErrorQueue();
	void		ClearAllQueues();
	long		QueueSize();
	long		Peek(long *pBlockType,long *pGroupNr,long *pParamNr);

	long		Open();
	long		Close();

	long		SendVendorOutRequest(long, long, long);

	long		SendCommand(const char *command,long timeout);
	long		SendBinaryBlock( const char *command, void *pBuffer, long count, long timeout );

	void		SetAttribute(unsigned long attrName,long attrValue);
	void		GetAttribute(unsigned long attrName,void* pAttrValue);

	void		GetSensorInfo(char name[],char type[],char serial[]);
	/**
	 * internal dispatcher
	 */
	void	dispatch();
	/**
	 * return the usb device
	 */
	UsbDevice & GetUsbDevice() { return m_usbdevice; }
	/**
	 * return the usb desciptor
	 */
	UsbDescriptor & GetUsbDescr() { return m_usbdevice.GetUsbDescr(); }
	/**
	 * get the session id for of the usb device
	 */
	unsigned	GetSession() const { return m_session; }
	/**
	 * lock access to nrp device object
	 */
	void lock() { m_mutex.lock(); }
	/**
	 * unlock access to nrp device object
	 */
	void unlock() { m_mutex.unlock(); }
	/**
	 * return the mutex for the object
	 */
	Mutex &	mutex() { return m_mutex; }
private:
	/**
	 * update the trigger state
	 */
	bool	UpdateTriggerState(u8 newTriggerState);
	/**
	 * internal handler for 
	 */
	void	nrptype_array(Packet &p);
	void	nrptype_array_aux_peak(Packet &p);
	void	nrptype_single_value(Packet &p);
	void	nrptype_binary_data(Packet &p);
	void	nrptype_feature(Packet &p);
	void	nrptype_param_float(Packet &p);
	void	nrptype_param_integer(Packet &p);
	void	nrptype_param_bitfield(Packet &p);
	void	nrptype_receipt(Packet &p);
	void	nrptype_string_data(Packet &p);
	void	nrptype_limit_float(Packet &p);
	void	nrptype_limit_bitfield(Packet &p);
	void	nrptype_limit_integer(Packet &p);
	void	nrptype_state(Packet &p);
	void	nrptype_alive(Packet &p);
	void	nrptype_internal_error();
	void	nrptype_interim_value();
	void	nrptype_array_interim();
	void	nrptype_array_interim_aux_peak();

	void	nrp_error(long errCode);

	/**
	 * current trigger state
	 */
	int					m_TriggerState;
	/**
	 * current multi message data type
	 */
	EDataType			m_tCollecting;
	/**
	 * order queue
	 */
	Sequence			m_sequence;
	/**
	 * data queues
	 */
	NrpQueue<NrpArray>		m_Array;
	NrpQueue<NrpFloat>		m_Float;
	NrpQueue<NrpLong>		m_Long;
	NrpQueue<NrpBitfield>	m_Bitfield;
	NrpQueue<NrpAuxArray>	m_AuxArray;
	NrpQueue<NrpString>		m_String;
	NrpQueue<NrpBinary>		m_Binary;
	/**
	 * error queue
	 */
	std::queue<ErrorInfo>	m_ErrorQueue;
	/**
	 * container for float data collection 
	 */
	AutoAlloc<Real>		m_RealData;
	/**
	 * container for string data collection 
	 */
	AutoAlloc<String>	m_StringData;
	/**
	 * container for binary data collection 
	 */
	AutoAlloc<Binary>	m_BinaryData;
	/**
	 * usb device
	 */
	UsbDevice 			m_usbdevice;
	/**
	 * backward pointer to the nrp device list
	 */
	NrpDevListBase *	m_nrplist;
	/**
	 * mutex for sychronized access
	 */
	Mutex				m_mutex;
	/**
	 * condition for send command acknowledged
	 */
	Condition			m_IsAcknowledge;
	/**
	 * user data attribute
	 */
	unsigned long		m_UserData;
	/**
	 * session id attribute
	 */
	session_t			m_session;
};

typedef RefCntPtr<NrpDevice>	NrpDevicePtr; 

} // namespace nrplib

#endif

/* vi:set ts=4 sw=4: */

