#ifndef __ISG_HELPER_ERR_DBG_PLUGINS__

#include <iostream>
#include <fstream>
#include <sstream>

namespace isg {
        namespace platform_interface {

                namespace plugins {
                        class CPluginError {
                        private:
                                std::string m__errorStr;
                                std::string& m_errorStr;
                                long m__errorCode;
                                long& m_errorCode;
                        public:
                                CPluginError() : m__errorStr(""), m_errorStr(m__errorStr), m__errorCode(0), m_errorCode(m__errorCode) {}
                                CPluginError(std::string& erStr, long& erCode) : m__errorStr(""), m_errorStr(erStr), m__errorCode(0), m_errorCode(erCode) {}

                                inline const std::string& errorStr(void) { return m_errorStr; }
                                inline const std::string& errorStr(const std::string& es) { m_errorStr = es; return m_errorStr; }

                                inline long errorCode(void) { return m_errorCode; }
                                inline long errorCode(long ec) { m_errorCode = ec; return m_errorCode; }

                                inline bool error(void) { return (m_errorCode < 0); }
                                inline bool error(const std::string& eStr, long eL) { m_errorStr = eStr; m_errorCode = eL; return (m_errorCode < 0); }
                                inline bool getError(std::string& eStr, long& eL) { eStr = m_errorStr; eL = m_errorCode; return (m_errorCode < 0); }

                        protected:
                                std::string& getErrorStringReference(void) { return m_errorStr; }
                                long& getErrorCodeReference(void) { return m_errorCode; }
                        };

						class CPluginDebugOut {
						private:
							bool m_debugOut;
							bool m_toCerr;
							std:: ofstream m_debugFile;
							std:: ostringstream m_debugSink;
							std::string m_debugFileName;

						public:
							CPluginDebugOut() : m_debugOut(false), m_toCerr(true), m_debugFileName("") {
							}
							CPluginDebugOut(const std::string& filename) : m_debugOut(true), m_toCerr(true), m_debugFileName(filename) {
							}
							CPluginDebugOut(bool isCerr) : m_debugOut(true), m_toCerr(isCerr), m_debugFileName("") {
							}

							virtual ~CPluginDebugOut() {}

							bool debugData(void) { return m_debugOut; }
							bool debugData(bool b) { m_debugOut = b; return m_debugOut; }

							const std::string debugFilename(void) { return m_debugFileName; }

							const std::string debugFilename(const std::string& fname) {
								if (fname.compare(m_debugFileName) == 0) return m_debugFileName;
								if (m_debugFile.is_open()) m_debugFile.close();
								m_debugFileName = fname;
								m_debugOut = true;
								return m_debugFileName;
							}

							inline std::ostream& debugOut(void) {
								if (m_debugOut) {
									if (!m_debugFile.is_open() && m_debugFileName.length())	m_debugFile.open(m_debugFileName.c_str(), std::ios_base::out | std::ios_base::trunc);
									if (m_debugFile.is_open()) return m_debugFile;
									else return (m_toCerr ? std::cerr : std::cout);
								}
								else m_debugSink.clear(); // Clear the sink in case any calls put data in there directly.
								return m_debugSink;
							}

							inline std::ostream& debugOut(const std::string& text, bool eos = false) {
								std::ostream& l_os = debugOut();
								if (m_debugOut) {
									l_os << text;
									if (eos) l_os << std::endl;
								}
								return l_os;
							}
						};


                };
		};
};

#define __ISG_HELPER_ERR_DBG_PLUGINS__
#endif // __ISG_HELPER_ERR_DBG_PLUGINS__

