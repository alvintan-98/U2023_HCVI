#ifndef _AWT2LED_HEADER_INCLUDED_

//==========================================================
//==========================================================
//==========================================================
#include <cmos_curi_platform.h>

#include <sockIpcComms.h>
//==========================================================

class SOCK_IPC;

class CawtConnection : public CipcServer {
private:

#ifndef ST_INTEGER


#define ST_BOOLEAN     0x00000001
#define ST_INTEGER     0x00000002
#define ST_SHORT       0x00000004
#define ST_WORD        0x00000008
#define ST_LWORD       0x00000010
#define ST_UNSIGNED    0x00000010   /* retained for compatibility */
#define ST_FLOAT       0x00000020
#define ST_DOUBLE      0x00000040

#endif


public:
	enum LedConnectionStatus {
		NO_UPDATE = 0,
		LED_CONNECT,
		LED_DISCONNECT,
		RW_ENABLE,
		RW_DISABLE,
		UPDATED_ARRAYS,
		LAST_STATUS = UPDATED_ARRAYS
	};

    public:

    class CledServicer  :  public curi::utilities::CThreadCallback {
    private:
        CawtConnection *m_awtConnection;
        curi::utilities::CThread m_ledServiceThread;
        curi::utilities::CStack<unsigned long> m_ledNotices;
    public:
        CledServicer() { commonInit(); }
        virtual ~CledServicer() { m_ledServiceThread.stop(); }

        void setAwt(CawtConnection *awt) {
            if (NULL != m_awtConnection) {
                m_ledServiceThread.stop();
                m_awtConnection = NULL;
            }
            if (NULL == awt) return; // Null can also be used to stop this service.
            m_awtConnection = awt;
            m_ledServiceThread.start();
        }

        void notify(unsigned long event) { m_ledNotices.push(event); }
    private:

        void commonInit(void) {
            m_awtConnection = NULL;
            m_ledServiceThread.setCallback(this);
            m_ledServiceThread.setUserData(0);
        }
 
        bool run(long userID, void *pUserData) {
            while(!stopRequested()) processLedServiceStack();
            return true;
        }
        bool processLedServiceStack(void);
    };

    class CtesterArray {
    public:
        union ArrayConvert {
            void *pVoid;

            short *pShort;
            int *pInt;
            long *pLong;
            char *pChar;
            float *pFloat;
            double *pDouble;

            unsigned short *puShort;
            unsigned int *puInt;
            unsigned long *puLong;
            unsigned char *puChar;
        };

    private:
        unsigned long m_arrayType;
        ArrayConvert m_arrayData;
        size_t m_sizeofSize;
        std::string m_arrayName;
        bool m_haveData;
        bool m_changed;
        long m_flags;
        bool m_notifyOnChange;
        bool m_activeArray;

        void clearArray(void) {
            if (NULL != m_arrayData.puChar) {
                delete [] m_arrayData.puChar;
                m_arrayData.puChar = NULL;
                m_sizeofSize = 0;
            }
            m_haveData = false;
            m_changed = true;
        }


        unsigned char *setSize(unsigned long dataArraySize, unsigned long dataType, bool clearMem = false, bool createIfMissing = true) {
            unsigned long newSize = dataArraySize;
            if (dataType != m_arrayType) {
                m_changed = true;
                m_arrayType = dataType;
            }

            if (ST_INTEGER == dataType)  newSize *= sizeof(int);
            else if (ST_LWORD == dataType)    newSize *= sizeof(LWORD);
            else if (ST_WORD == dataType)     newSize *= sizeof(WORD);
            else if (ST_UNSIGNED == dataType) newSize *= sizeof(unsigned int);
            else if (ST_FLOAT == dataType)    newSize *= sizeof(FLOAT);
            else if (ST_DOUBLE == dataType)   newSize *= sizeof(DOUBLE);

            bool newArray = false;
            if (newSize != m_sizeofSize) {
                clearArray();
                if (createIfMissing) {
                    m_arrayData.puChar = new unsigned char [newSize];
                    newArray = true;
                }
                m_sizeofSize = newSize;
            }

            if (newArray && (NULL != m_arrayData.puChar)) {
                if (clearMem) {
                    memset(m_arrayData.puChar, 0, m_sizeofSize);
                    m_haveData = false;
                    m_changed = true;
                }
            }

            return m_arrayData.puChar;
        }

        void init(void) {
            m_arrayType = 0;
            m_sizeofSize = 0;
            m_arrayData.pVoid = NULL;
            m_arrayName = "";
            m_haveData = false;
            m_changed = true;
            m_notifyOnChange = false;
            m_flags = 0;
            m_activeArray = true;
        }

        void copy(const CtesterArray& rhs) {
            m_arrayType = rhs.m_arrayType;
            m_sizeofSize = rhs.m_sizeofSize;
            m_arrayData.pVoid = NULL;
            if (m_sizeofSize && (0 != m_arrayType)) { // only create if we really have data. sizeofSize can be used during getArrayNames to prep the size
                if (NULL != rhs.m_arrayData.pVoid) {
                    m_arrayData.puChar = new unsigned char [m_sizeofSize];
                    if (NULL != m_arrayData.pVoid) memcpy(m_arrayData.pVoid, rhs.m_arrayData.pVoid, m_sizeofSize);
                }
            }
            m_arrayName = rhs.m_arrayName;
            m_haveData = rhs.m_haveData;
            m_changed = rhs.m_changed;
        }

    public:
        CtesterArray() {
            init();
        }

        CtesterArray(const std::string& name) {
            init();
            m_arrayName = name;
        }

        CtesterArray(const std::string& name, long baseSize, long flags) {
            init();
            m_arrayName = name;
            update(baseSize, flags);
        }

        CtesterArray(const CtesterArray& rhs) {
            init();
            copy(rhs);
        }

        CtesterArray& operator=(const CtesterArray& rhs) {
            init();
            copy(rhs);
            return *this;
        }

        virtual ~CtesterArray() {
            clearArray();
        }

        bool update(long newSize, long flags) { 
            if (m_flags != flags) {
                m_changed = true;
                m_flags = flags;
            }
            setSize(newSize, m_arrayType, false, false);
            m_activeArray = true;
            return m_changed;
        }

        bool changed(void) { return m_changed;}
        bool exiternalChange(void) { m_changed = true; return m_changed;}
        const std::string& name(void) { return m_arrayName;}

        bool notifyOnChange(bool b) { m_notifyOnChange = b; return m_notifyOnChange;}
        bool notifyOnChange(void) { return m_notifyOnChange;}
        bool active(void) { return m_activeArray;}
        bool deactivate(void) { m_activeArray = false; m_changed = true; return m_activeArray;}

        ArrayConvert& getArrayConvert(void) { return m_arrayData; }

        bool testForUpdate(CtesterArray& rhs) {

            bool updated = false;
            if ((m_sizeofSize != rhs.m_sizeofSize) || (m_arrayType != rhs.m_arrayType) || (NULL == m_arrayData.pVoid)) {
                updated = true;
            }
            else { // Same size, need to scan through data.
                // this is 8 bit comparison, may change to 32bit later.
                unsigned char *tp = m_arrayData.puChar;
                unsigned char *rp = rhs.m_arrayData.puChar;
                size_t idx = 0;
                while (idx < m_sizeofSize) {
                    if (*tp != *rp) {
                        updated = true;
                        idx = m_sizeofSize;
                    }
                    else {
                        tp++; rp++; idx++;
                    }
                }
            }

            if (updated) setArray(rhs.m_arrayData.puChar, rhs.m_sizeofSize, rhs.m_arrayType);
            else m_changed = false; // same array.
            return updated;
        }


        unsigned long arrayType(void) { return m_arrayType;}

        size_t arraySize(void) {
            size_t retSize = m_sizeofSize;

            if (ST_INTEGER == m_arrayType)  retSize /= sizeof(int);
            else if (ST_LWORD == m_arrayType)    retSize /= sizeof(LWORD);
            else if (ST_WORD == m_arrayType)     retSize /= sizeof(WORD);
            else if (ST_UNSIGNED == m_arrayType) retSize /= sizeof(unsigned int);
            else if (ST_FLOAT == m_arrayType)    retSize /= sizeof(FLOAT);
            else if (ST_DOUBLE == m_arrayType)   retSize /= sizeof(DOUBLE);

            return retSize;
        }

        // [unsigned] char Arrays

        bool getArray(std::vector<unsigned char>& theArray) {
            if (!m_sizeofSize || !m_haveData) return false;

            if (theArray.size() != m_sizeofSize) theArray.resize(m_sizeofSize);
            if (m_sizeofSize) memcpy(&theArray[0], m_arrayData.pVoid, m_sizeofSize);
            return m_haveData;
        }

        bool getArray(std::vector<char>& theArray) {
            if (!m_sizeofSize || !m_haveData) return false;

            if (theArray.size() != m_sizeofSize) theArray.resize(m_sizeofSize);
            if (m_sizeofSize) memcpy(&theArray[0], m_arrayData.pVoid, m_sizeofSize);
            return m_haveData;
        }

        size_t setArray(char *theArray, size_t arraySize) {
            return setArray((unsigned char *) theArray, arraySize);
        }

        size_t setArray(unsigned char *theArray, size_t arraySize, unsigned long arrayType = 0) {
            m_changed = true;
            m_arrayType = arrayType;

            // We allow delayed creation of data, at this point it must be created.
            if (NULL == m_arrayData.puChar) m_arrayData.puChar = new unsigned char [arraySize];
            if (NULL == m_arrayData.puChar) return 0;

            if (arraySize != m_sizeofSize) {
                clearArray();
                m_arrayData.puChar = new unsigned char [arraySize];
                if (NULL != m_arrayData.puChar) m_sizeofSize = arraySize;
            }

            if (m_sizeofSize) {
                memcpy(m_arrayData.pVoid, theArray, m_sizeofSize);
                m_haveData = true;
            }

            return m_sizeofSize;
        }

        bool setArray(const std::vector<unsigned char>& theArray) {
            return setArray((unsigned char *)(&theArray[0]), theArray.size());
        }

        bool setArray(const std::vector<char>& theArray) {
            return setArray((unsigned char *) &theArray[0], theArray.size());
        }

        size_t getArray(unsigned char **theArray) {
            theArray = &m_arrayData.puChar;
            return m_sizeofSize;
        }

        size_t getArray(char **theArray) {
            theArray = &m_arrayData.pChar;
            return m_sizeofSize;
        }

        // Integer Arrays

        bool getArray(std::vector<int>& theArray) {
            if (!m_sizeofSize || !m_haveData) return false;

            if (theArray.size() != (m_sizeofSize/sizeof(int))) theArray.resize(m_sizeofSize/sizeof(int));
            if (m_sizeofSize) memcpy(&theArray[0], m_arrayData.pVoid, m_sizeofSize);

            return m_haveData;
        }

        bool setArray(const std::vector<int>& theArray) {
            return setArray((unsigned char *)(&theArray[0]), theArray.size()*sizeof(int), ST_INTEGER);
        }

        size_t getArray(int **theArray) {
            if (!m_arrayType || (ST_FLOAT == m_arrayType) || (ST_DOUBLE == m_arrayType)) {
                return 0;
            }

            theArray = &m_arrayData.pInt;

            return(m_sizeofSize/sizeof(int));
        }

        size_t setArray(int *theArray, size_t arraySize) {
            return setArray((unsigned char *) theArray, (arraySize*sizeof(int)), ST_INTEGER);
        }

        // short Arrays

        bool getArray(std::vector<short>& theArray) {
            if (!m_sizeofSize || !m_haveData) return false;

            if (theArray.size() != (m_sizeofSize/sizeof(short))) theArray.resize(m_sizeofSize/sizeof(short));
            if (m_sizeofSize) memcpy(&theArray[0], m_arrayData.pVoid, m_sizeofSize);

            return m_haveData;
        }

        bool setArray(const std::vector<short>& theArray) {
            return setArray((unsigned char *)(&theArray[0]), theArray.size()*sizeof(short), ST_WORD);
        }

        size_t getArray(short **theArray) {
            if (!m_arrayType || (ST_FLOAT == m_arrayType) || (ST_DOUBLE == m_arrayType)) {
                return 0;
            }

            theArray = &m_arrayData.pShort;

            return(m_sizeofSize/sizeof(short));
        }

        size_t setArray(short *theArray, size_t arraySize) {
            return setArray((unsigned char *) theArray, (arraySize*sizeof(short)), ST_WORD);
        }

        // unsigned Integer Arrays

        bool getArray(std::vector<unsigned int>& theArray) {
            if (!m_sizeofSize || !m_haveData) return false;

            if (theArray.size() != (m_sizeofSize/sizeof(unsigned int))) theArray.resize(m_sizeofSize/sizeof(unsigned int));
            if (m_sizeofSize) memcpy(&theArray[0], m_arrayData.pVoid, m_sizeofSize);

            return m_haveData;
        }

        bool setArray(const std::vector<unsigned int>& theArray) {
            return setArray((unsigned char *)(&theArray[0]), theArray.size()*sizeof(unsigned int), ST_UNSIGNED);
        }

        size_t getArray(unsigned int **theArray) {
            if (!m_arrayType || (ST_FLOAT == m_arrayType) || (ST_DOUBLE == m_arrayType)) {
                return 0;
            }

            theArray = &m_arrayData.puInt;

            return(m_sizeofSize/sizeof(unsigned int));
        }

        size_t setArray(unsigned int *theArray, size_t arraySize) {
            return setArray((unsigned char *) theArray, (arraySize*sizeof(unsigned int)), ST_UNSIGNED);
        }

        // Float Arrays

        bool getArray(std::vector<float>& theArray) {
            if (!m_sizeofSize || !m_haveData) return false;

            if (theArray.size() != (m_sizeofSize/sizeof(float))) theArray.resize(m_sizeofSize/sizeof(float));
            if (m_sizeofSize) memcpy(&theArray[0], m_arrayData.pVoid, m_sizeofSize);

            return m_haveData;
        }

        bool setArray(const std::vector<float>& theArray) {
            return setArray((unsigned char *)(&theArray[0]), theArray.size()*sizeof(float), ST_FLOAT);
        }

        size_t getArray(float **theArray) {
            if (ST_FLOAT != m_arrayType) return 0;


            theArray = &m_arrayData.pFloat;

            return(m_sizeofSize/sizeof(float));
        }

        size_t setArray(float *theArray, size_t arraySize) {
            return setArray((unsigned char *) theArray, (arraySize*sizeof(float)), ST_FLOAT);
        }

        // Double Arrays

        bool getArray(std::vector<double>& theArray) {
            if (!m_sizeofSize || !m_haveData) return false;

            if (theArray.size() != (m_sizeofSize/sizeof(double))) theArray.resize(m_sizeofSize/sizeof(double));
            if (m_sizeofSize) memcpy(&theArray[0], m_arrayData.pVoid, m_sizeofSize);

            return m_haveData;
        }

        bool setArray(const std::vector<double>& theArray) {
            return setArray((unsigned char *)(&theArray[0]), theArray.size()*sizeof(double), ST_DOUBLE);
        }

        size_t getArray(double **theArray) {
            if (ST_FLOAT != m_arrayType) return 0;


            theArray = &m_arrayData.pDouble;

            return(m_sizeofSize/sizeof(double));
        }

        size_t setArray(double *theArray, size_t arraySize) {
            return setArray((unsigned char *) theArray, (arraySize*sizeof(double)), ST_DOUBLE);
        }


        friend class CawtConnection;
    };

private:
    SOCK_IPC *m_socket;
    std::string m_testerName;
    std::string m_host;
    int m_port;
    std::string m_statusStr;
    bool m_haveAutoUpdates;

    std::map<std::string, CtesterArray> m_testerArrays;
    CtesterArray m_emptyArray;
    curi::utilities::CsemaphoreCtrl m_ledCommsAllowed;
    CledServicer m_ledNotices;

//    JavaVM  *m_jvm;

    void commonInit(void);
public:
    CawtConnection();
    CawtConnection(const std::string& testerName);
    CawtConnection(const std::string& host, int port);
    virtual ~CawtConnection();

// =====================================================

    // Listening server callback function. Place holders for the moment.
    void listeningState(bool isEnabled, const std::string& ipAddr, const std::string& FQN, const std::string& hostname, unsigned long port, bool isPublished, const std::string& testerName, LTXService whichService) {}
    bool processServiceCommand(SOCK_IPC *theSocket, bool publishedService, LTXService whichService);

    virtual bool onServerEvent(LedConnectionStatus event) { return true; }
// =====================================================

//    JavaVM *JVM(void) { return m_jvm;}
//    JavaVM *JVM(JavaVM *vm) { m_jvm = vm; return m_jvm;}



    bool connect(void);
    bool connect(const std::string& testerName);
    bool connect(const std::string& host, int port);
    bool isConnected(void);
    bool disconnect(void);
    bool getArrayNames(std::vector<std::string>& arrNames, const std::string& pathSeed);
    bool numberOfArrays(void) { return m_testerArrays.size();}
    const std::string& getDefaultArrayName(void);
    bool getUpdatedArrayNames(std::vector<std::string>& arrNames, const std::string& pathSeed);
    CtesterArray& get(const std::string& arrayName);

    bool put(const std::string& arrayName);
    bool putMyServer(void);

    bool processNextiLedEvent(unsigned long event);
private:
    bool get(const std::string& arrayName, CawtConnection::CtesterArray& target);
//    bool testForUpdates(void);

    bool onEnableBreakPoint(void);
    bool onDisableBreakPoint(void);

};

//==========================================================
    #define _AWT2LED_HEADER_INCLUDED_
#endif // _AWT2LED_HEADER_INCLUDED_
