#ifndef EVM_EXCEPTION_H
#define EVM_EXCEPTION_H
#include <exception>

#define EXCEPTION_TEXT_BUFFER_SIZE 256

#define MSD_TRY try {

#define MSD_CATCH(_funcname) }        \
    catch (msd_abort const&) {               \
        return MSD_ERROR;             \
    }                                 \
    catch (msd_user_exception& e) {   \
        strcpy(traceBuf, e.Msg());    \
        TraceError(traceBuf);         \
        return MSD_ERROR;             \
    }                                 \
    catch (msd_internal_error& e) {   \
        sprintf(traceBuf, "Internal error in MSD driver: \"%s\", in file %s line %d", e.Msg(), e.fileName(), e.line()); \
        TraceError(traceBuf);         \
        return MSD_ERROR;             \
    }                                 \
    catch (base_msd_exception& e) {   \
        sprintf(traceBuf, "Error in MSD driver: \"%s\", in file %s line %d", e.Msg(), e.fileName(), e.line()); \
        TraceError(traceBuf);         \
        return MSD_ERROR;             \
    }                                 \
    catch (...) {                     \
        TraceError("Unknown error in function _funcname()"); \
        return MSD_ERROR;             \
    }

class msd_abort: public std::exception {
	msd_abort() : std::exception() {};
};

class base_msd_exception: public std::exception {
public:
    base_msd_exception(const char* msg, const char* fileName, int line);
    const char* fileName() const {return m_fileName;}
    int line() const {return m_line;}
    virtual const char* Msg() const {return m_msg;}
protected:
    char m_fileName[EXCEPTION_TEXT_BUFFER_SIZE];
    char m_msg[EXCEPTION_TEXT_BUFFER_SIZE];
    int m_line;
};

// Used to report an error that can be corrected by user,
// such as incorrect file name, etc.
class msd_user_exception: public base_msd_exception {
public:
	msd_user_exception(const char* msg) : base_msd_exception(msg, 0, 0) {};
};

// Used to signal fatal internal error
class msd_internal_error: public base_msd_exception { 
public:
    msd_internal_error(const char* msg, const char* fileName, int line) :
		base_msd_exception(msg, fileName, line) {};
};

class e_invalid_addr: public base_msd_exception {
public:
    e_invalid_addr(unsigned int addr, const char* fileName = 0, int line = 0);
    unsigned int addr() const {return m_addr;}
protected:
    unsigned int m_addr;
};


#endif //EVM_EXCEPTION_H
