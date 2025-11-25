#ifndef _CURI_MX_CTRL_TIMED_SEQUENCER_HEADER_INCLUDED_
#define _CURI_MX_CTRL_TIMED_SEQUENCER_HEADER_INCLUDED_

#include <string>
#include <vector>
#include <list>
#include <map>
#include <list>
#include <ostream>
#include "mxCtrlTask.h"

#include <curi_utils_lock.h>

namespace curi {
	namespace plugins {
		namespace helperApps {
			class CmxTimedSequencer {
			private:
			curi::plugins::helperApps::Str2CmxTaskNodePtr m_tasks;
			curi::plugins::helperApps::Str2CmxTaskSequencePtr m_taskSeqs;

			curi::plugins::helperApps::CmxTaskSequence *m_defaultRead;
			curi::plugins::helperApps::CmxTaskSequence *m_defaultWrite;
			curi::plugins::helperApps::CmxTaskSequence *m_defaultQuery;
			curi::plugins::helperApps::CmxTaskSequence *m_currentWriter;

			std::vector<curi::plugins::helperApps::CmxTaskSequence *> m_readerSeqs, m_changeDetectSeq;
			bool m_usingChangeDetect;

			cmos_PrecisionTimer m_writeTimer;

			bool m_scannedReaders;
			curi::utilities::CmutexCtrl m_ReadAccess;
			curi::utilities::CsemaphoreCtrl m_WriteAccess;


		    int32_t  m_lerror;
		    std::string m_lerrorStr;

			int32_t&  m_error;
		    std::string& m_errorStr;

			void common_init(void);
			public:
				CmxTimedSequencer() : m_error(m_lerror), m_errorStr(m_lerrorStr) { common_init(); }
				CmxTimedSequencer(int32_t& e, std::string& es) : m_error(e), m_errorStr(es) { common_init(); }
				virtual ~CmxTimedSequencer();

				bool shutdownAndReset(const std::string& device);
				bool clearTasksAndSequences(void);
				bool initOutputLevels(void);
				bool showAll(std::ostream& os, const std::string& indent);

				curi::plugins::helperApps::Str2CmxTaskNodePtr&  tasks(void) { return m_tasks; }
				curi::plugins::helperApps::Str2CmxTaskSequencePtr&  taskSeqs(void) { return m_taskSeqs; }

				bool defaultRead(const std::string& s);
				bool defaultWrite(const std::string& s);
				bool defaultQuery(const std::string& s);


				int32_t error(void) { return m_error; }
				const std::string& errorStr(void) { return m_errorStr; }

				bool haveReaders(bool isChangeDetectCard);
				bool haveWriters(void);

				bool readPoll(double& pollTime);
				bool writePoll(double& pollTime);
				bool delay(double& pollTime);

				bool serialize(const std::string& seqName);
				bool write(const std::string& seqName, const std::string& data, bool& isWriting);
				bool isWriter(const std::string& seqName);


				curi::utilities::CmutexCtrl& readAccess(void)  { return m_ReadAccess; }
				curi::utilities::CsemaphoreCtrl& writeAccess(void) { return m_WriteAccess; }


				curi::plugins::helperApps::CmxTaskSequence *getReader(const std::string& whichReader);

			private:
				bool setDefaultSequence(const std::string& s, curi::plugins::helperApps::CmxTaskSequence *def);
				curi::plugins::helperApps::CmxTaskSequence *getWriter(const std::string& whichWriter);

				bool readChangeDetect(void);
			};
		};
	};
};



#endif // _CURI_MX_CTRL_TIMED_SEQUENCER_HEADER_INCLUDED_
