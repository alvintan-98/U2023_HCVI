#ifndef	_DSPEXCEPTION_H_
#define	_DSPEXCEPTION_H_

#include <stdexcept>

class DspException : public std::exception
{
  public:
    DspException(const std::string& errMsg) throw();
    virtual ~DspException() throw();

    virtual const char* what() const throw();

  protected:
    std::string m_errMsg;
};

#endif // _DSPEXCEPTION_H_

