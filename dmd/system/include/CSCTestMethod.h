#ifndef  _CSC_TEST_METHOD_H_

#include <map>
#include <set>
#include <string>
#include <vector>
#include "CSCTestMethodArgs.h"

class CSCTestMethod;

#ifndef  DOXYGEN_SHOULD_SKIP_THIS

typedef CSCTestMethod *(*cscTestMethodConstructor)(void);

class CSCTestMethodClassInfo
{
public:
	CSCTestMethodClassInfo(const std::string& className,
	  cscTestMethodConstructor constructor);
	~CSCTestMethodClassInfo();

	const std::string& getClassName() const { return m_className; }


private:
	CSCTestMethodClassInfo(const CSCTestMethodClassInfo& source);
	CSCTestMethodClassInfo& operator=(const CSCTestMethodClassInfo& source);

	std::string m_className;
	cscTestMethodConstructor m_constructor;
	static std::map<std::string,CSCTestMethodClassInfo*>*m_classInfos;
};

#define DEFINE_TEST_METHOD_CLASS(name) \
	public: \
	static CSCTestMethod *create() { return new name; } \
	virtual CSCTestMethodArgs& getArgs() { return args; } \
	private: \
	static CSCTestMethodClassInfo m_classInfo##name;

#define IMPLEMENT_TEST_METHOD_CLASS(name) \
	CSCTestMethodClassInfo name::m_classInfo##name(#name, name::create);

#endif //DOXYGEN_SHOULD_SKIP_THIS

class CSCTestMethod
{
public:
	CSCTestMethod() {}
	virtual ~CSCTestMethod() {}

	/////////////////////////////////////////////////////////////////////////
	/// \brief Begin member function.
	///
	/// The \p begin() member function is called once per execution of the
	/// test object.  \p begin() is called immediately before \p main().
	/// Use this function for one time setup code.
	///
	/// \returns void.
	/////////////////////////////////////////////////////////////////////////
	virtual void begin() = 0;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Main member function.
	///
	/// The \p main() member function is the main body of the test object.
	///
	/// \returns void.
	/////////////////////////////////////////////////////////////////////////
	virtual void main() = 0;

	/////////////////////////////////////////////////////////////////////////
	/// \brief End member function.
	///
	/// The \p begin() member function is called once per execution of the
	/// test object.  \p end() is called immediately after \p main().
	/// Use this function for one time cleanup code.
	///
	/// \returns void.
	/////////////////////////////////////////////////////////////////////////
	virtual void end() = 0;

	/////////////////////////////////////////////////////////////////////////
	/// \brief Set the name of the concrete class for this C++ object.
	///
	/// \returns void.
	/////////////////////////////////////////////////////////////////////////
	void setClassName(const std::string &className) {
		m_className = className;
		getArgs().setClassName(className);
	}

	/////////////////////////////////////////////////////////////////////////
	/// \brief Get the name of the concrete class for this C++ object.
	///
	/// \retval std::string The class name.
	/////////////////////////////////////////////////////////////////////////
	const std::string& getClassName() const { return m_className; }

	/////////////////////////////////////////////////////////////////////////
	/// \brief Set the test object name.
	///
	/// \returns void.
	/////////////////////////////////////////////////////////////////////////
	void setObjectName(const std::string &objectName) {
		m_objectName = objectName;
		getArgs().setObjectName(objectName);
	}

	/////////////////////////////////////////////////////////////////////////
	/// \brief Get the test object name.
	///
	/// \retval std::string The test object name.
	/////////////////////////////////////////////////////////////////////////
	const std::string& getObjectName() const { return m_objectName; }

#ifndef  DOXYGEN_SHOULD_SKIP_THIS
	virtual CSCTestMethodArgs& getArgs() = 0;
#endif //DOXYGEN_SHOULD_SKIP_THIS

private:
#ifndef  DOXYGEN_SHOULD_SKIP_THIS
	CSCTestMethod(const CSCTestMethod& source);
	CSCTestMethod& operator=(const CSCTestMethod& source);

	std::string m_className;
	std::string m_objectName;
#endif //DOXYGEN_SHOULD_SKIP_THIS
};

#ifndef  DOXYGEN_SHOULD_SKIP_THIS
#define  _CSC_TEST_METHOD_H_
#endif //DOXYGEN_SHOULD_SKIP_THIS
#endif //_CSC_TEST_METHOD_H_
