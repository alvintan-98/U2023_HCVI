#ifndef INCLUDE_EXEUTIL_SHMOOPARAM_H_HEADER_INCLUDED_BFB06B66
#define INCLUDE_EXEUTIL_SHMOOPARAM_H_HEADER_INCLUDED_BFB06B66
#include <string>
#include "CscDmdApi.h"

// Description:
// This is the base class for shmoo parameters. The common paramsters like
// start/stop .. will defines here.
//##ModelId=404FA26002F1
class CSCShmooParam
{
  public:
    // set start location.
    //##ModelId=405748FD006C
    void setStart(
        // Direction: Pass in. 
        // Description: the start location for the shmoo parameter.
        double start)
    {
	    m_start = start;
    }

  
    // get the start location.
    //##ModelId=4057490801D0
    double getStart() const
    {
	    return m_start;
    }

  
    // Description: set the stop location.
    //##ModelId=405750590027
    void setStop(
        // Direction: Pass In.
        // The stop location to be set.
        double stop)
    {
	    m_stop = stop;
    }

  
    // return the current setting of stop location.
    //##ModelId=4057506003A2
    double getStop() const
    {
	    return m_stop;
    }

  
    // Description:
    // set the resolution for shmoo.
    //##ModelId=405777A00366
    void setResolution(double resol)
    {
	    m_resolution = resol;
    }

  
    // Description:
    // return the resolution for current parameter.
    //##ModelId=405777AE01AD
    double getResolution() const
    {
	    return m_resolution;
    }

    // set the signal name to member.
    //##ModelId=4074AFAA0198
    void setSignalName(const std::string &signalName)
    {
	    m_signalName = signalName;
    }

    // return the signal name for current setting.
    //##ModelId=4074AFAA0274
    std::string getSignalName() const
    {
	    return m_signalName;
    }

    //##ModelId=4074AFAA02BA
    void setParamName(const std::string &name) { m_paramName = name; }

    //##ModelId=4074AFAA0397
    std::string getParamName() const { return m_paramName; }
  
    // Description:
    // This function is to function to move the parameters for each cell. In
    // the base class, it is pure virtual. Each derived class need defines this
    // function. 
    //##ModelId=4057540F031F
    virtual void paramFunc(
        // The value to be set for the parameter at this step.
        double value) = 0;

    // set the param data pointer which defined in CmdDataModel.
    // This object has been filled when parsing the XML data.
    // so it can be referenced here. But for user customize shmoo,
    // the data is empty. Only start, stop, resolution and signal are
    // filled.
    // The parameter defined as void * and the reason is to avoid
    // XML depedency. Since the base shmoo parameter class CSCShmooParamData
    // has XML object defined.
    //##ModelId=4074AFAA03D3
    void setParamData(void *param) { m_param = param; }

    // return the parameter data pointer.
    //##ModelId=4074AFAB00C7
    void* getParamData() { return m_param; }

	// return the programmed value. It used in summary data.
	virtual double getProgValue() const { return CSC::DMD::UNUSED_DOUBLE; }

    // restore the data before shmoo.
    //##ModelId=4074AFAB010D
    virtual void restore() = 0;

    // save the current data, and will be restored after shmoo plot.
    //##ModelId=4074AFAB0171
    virtual void save() = 0;
  
    //##ModelId=4057AD8602D3
    CSCShmooParam() {}

	CSCShmooParam(const std::string &name) { m_paramName = name; }

    virtual ~CSCShmooParam() {}

  private:
    // the start ocation
    //##ModelId=4057510D027E
    double m_start;

    // the stop location.
    //##ModelId=40575229009F
    double m_stop;
    //##ModelId=4057AFCC0144
    double m_resolution;

    //##ModelId=4074AFA90363
    std::string m_paramName;

    //##ModelId=4074AFAA0093
    std::string m_signalName;

    // the param data pointer for storing additional information.
    //##ModelId=4074AFAA0116
    void *m_param;

};



#endif /* INCLUDE_EXEUTIL_SHMOOPARAM_H_HEADER_INCLUDED_BFB06B66 */

