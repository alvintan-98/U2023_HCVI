#ifndef _CURI_UTILS_STACK_HEADER_INCLUDED_
#define _CURI_UTILS_STACK_HEADER_INCLUDED_

#include <curi_utils_lock.h> // For semaphores.
#include <cmos_PrecisionTimer.h> // For pop timer in CDataStack


namespace curi {
	namespace utilities {

        typedef curi::utilities::EntryLock<curi::utilities::CmutexCtrl> LockData;

		template <typename T>
        class CStack {
        private:
			std::vector<T> m_stack;
			curi::utilities::CmutexCtrl m_stackDataAccess;
			curi::utilities::CsemaphoreCtrl m_waitForAvailableData;
        public:
			CStack() : m_waitForAvailableData(true) {
            }

            virtual ~CStack() {
            }

			// Overide this for complex stack types when using pop() without
			// passing a copy parameter.
			virtual bool cleanup(T& d) { return true; }

			bool push(const T & d) {
				LockData l(m_stackDataAccess, 0);
                bool ok = true;
				try { m_stack.push_back(d); } catch (...) {ok = false; }
				if (ok && m_waitForAvailableData.lockStatus()) m_waitForAvailableData.release();
				return ok;
			}

			bool pop(void) {
				T d;
				bool ok = process(d, 0, true);
				try {
					if (ok) ok = cleanup(d);
				} catch (...) {}
				return ok;
			}

			bool pop(T& d) {
				return process(d, 0, true);
			}

			bool pop(T& d, CURI_ULONG wait_ms) {
				return process(d, wait_ms, true);
			}

			bool peek(T& d) {
				return process(d, 0, false);
			}

			bool peek(T& d, CURI_ULONG wait_ms) {
				return process(d, wait_ms, false);
			}

			inline size_t size(void) { 
				LockData l(m_stackDataAccess, 0);
                return m_stack.size();
            }

			bool clear(CURI_ULONG wait_ms = 5000) {
				LockData l(m_stackDataAccess, 0);
                // No data on the stack, get out.
                if (m_waitForAvailableData.lockStatus()) return true;

				bool ok = false;

				if (m_stack.size() > 0) { // Should not get here with stack empty, but process condition anyway
					try {
                        m_stack.clear();
                        ok = m_waitForAvailableData.access(wait_ms);
                    } catch (...) { ok = false; }
				}
				return ok;
			}

		private:
			bool process(T& d, uint32_t wait_ms, bool remove) {
				bool ok = m_waitForAvailableData.access(wait_ms);

				if (ok) {
			        LockData l(m_stackDataAccess, 0);
					if (m_stack.size() > 0) { // Should not get here with stack empty, but process condition anyway
						d = m_stack[0];
						ok = true;
						if (remove) m_stack.erase(m_stack.begin());
					}
                    else ok = false; // No data available
				    if ((m_stack.size() != 0) && (m_waitForAvailableData.lockStatus())) m_waitForAvailableData.release();
				}
				return ok;
			}

		protected:
			std::vector<T>& stack(void) { return m_stack; }
			// Returns the first element on the stack, just like peek, except the data will be the
            // merged stack based on how mergeData operates from the calling class.
			virtual bool mergeData(std::vector<T>& dataStack) { return true; } // if not overloaded, just return true to let the stack operate as normal.

			bool mergePeek(T& d, CURI_ULONG wait_ms, bool needMoreData = false) {
				bool ok = m_waitForAvailableData.access(wait_ms);
				if (ok) {
				    LockData l(m_stackDataAccess, 0);
					if (m_stack.size() == 1) {
						d = m_stack[0];
						ok = true;
					}
					else if (m_stack.size() > 1) {
						ok = mergeData(m_stack);
						if (ok) {
							d = m_stack[0];
						}
					}
                    // if ((m_stack.size() != 0) && !needMoreData) m_waitForAvailableData.release();
                    if (m_stack.size() != 0) m_waitForAvailableData.release();
				}
				return ok;
			}
		};

		// A simple stack that contains lenght specified data and can easily be
		// converted to std::string type.
		class CDataStack : public CStack<std::pair<size_t, char * > > {
		private:
			unsigned char m_validTable[(sizeof(char) << 8)];
			std::string m_termination;
		public:
			CDataStack() {
				m_termination = ""; // Standard null termination, \r\n, \n, \r etc will be considered termination as they are not active.
				resetValidCharTable();
			}
			virtual ~CDataStack() {}

			bool push(const std::string& d)
			{
				std::pair<size_t, char *> p(d.length(), (char *)NULL);
				p.second = new char [p.first+2];
				if (!p.second) return false;
				if (m_termination.length() == 0) p.first++; // Include null termination
				memcpy(p.second, d.c_str(), p.first);
				p.second[p.first] = '\0'; // Make sure it is always null terminated, this will assist in later pops.
				return CStack<std::pair<size_t, char * > >::push(p);
			}

			bool push(const char* d, size_t len) {
				if (!d) return false; // Will not push a null string
				std::pair<size_t, char *> p(len, (char *)NULL);
				p.second = new char [p.first+2];
				if (!p.second) return false;
				memcpy(p.second, d, p.first);
				p.second[p.first] = '\0'; // Make sure it is always null terminated, this will assist in later pops.
				return CStack<std::pair<size_t, char * > >::push(p);
			}

			bool peek(std::string& d, CURI_LONG wait_ms = 0) {
				return pop(d, wait_ms, true);
			}

			bool peek(char* d, size_t dLen, size_t& popLen, CURI_LONG wait_ms = 0) {
				return pop(d, dLen, popLen, wait_ms, true);
			}

			bool pop(std::string& d, CURI_LONG wait_ms = 0, bool doPeek = false) {
				std::pair<size_t, char * > p(0, (char *)NULL);
				 // We could use pop data, but this way we always use the cleanup function.
				bool ok = false;
                cmos_PrecisionTimer l_waitTimer;
                CURI_LONG l_curWait = 0;
                do {
                    bool removedTerm = false;
                    if (m_termination.length()) ok = mergePeek(p, (wait_ms - l_curWait), (l_curWait > 0));
                    else ok = CStack<std::pair<size_t, char * > >::peek(p, (wait_ms - l_curWait));
                    if (ok) {
                        bool doPop = true;
                        try { // Pass back one string at a time,
                              // resizing stack buffer in the case of multiple strings on the same stack entry
                              // Strings are termninated with non ascii chars.
                              // As the stack buffer is always null terminated, we can use this as an indicator.
                            char *data = p.second;
                            size_t copySize = p.first;
                            bool b = false;
                            while ((copySize > 0) && (!validStrChar(*data) || 
                                   (m_termination.length() > 0 ? ( b = (memcmp(m_termination.c_str(), data, m_termination.length()) == 0)) : false))) {
                                if (b) {
                                    copySize -= m_termination.length();
                                    data += m_termination.length();
                                    removedTerm = true;
                                }
                                else {
                                    copySize--;
                                    data++;
                                }
                            }
                            char *endStr = data;
                            b = true;
                            if (m_termination.length()) {
                                size_t termCpySize = copySize;
                                while ((termCpySize > 0) && validStrChar(*endStr) &&
                                       (b = (memcmp(m_termination.c_str(), endStr, m_termination.length()) != 0))) {
                                    termCpySize--;
                                    endStr++;
                                }
                                if (b) { // No termination found
                                    d = "";
                                    copySize = 0; // Leave stack alone.
                                    if (!removedTerm) { doPop = false; ok = false; }
                                }
                                else {
                                    char ch = 0;
                                    if (doPeek) ch = *endStr;
                                    *endStr = '\0'; // Terminate
                                    d = data;
                                    data = endStr;
                                    if (termCpySize) {
                                        endStr+= m_termination.length();
                                        copySize = termCpySize - m_termination.length();
                                        removedTerm = true;
                                    }
                                    if (doPeek)  *data = ch; // restore during peeks

                                }
                            }
                            else {
                                while ((copySize > 0) && validStrChar(*endStr)) {
                                    copySize--;
                                    endStr++;
                                }
                                char ch = 0;
                                if (doPeek) ch = *endStr;
                                *endStr = '\0'; // Terminate
                                d = data;
                                                            data = endStr;
                                if (copySize) {
                                    endStr++;
                                    copySize--;
                                }
                                if (doPeek)  *data = ch; // restore during peeks

                            }
                            if (doPeek) return ((d.length() > 0) || (d.length() == 0 && removedTerm));

                            if (copySize) {
                                // Get the stack to modify data directly.
                                std::vector<std::pair<size_t, char * > >& s = stack();
                                // Move remainder back for next pass.
                                s[0].first = copySize;
                                memcpy(s[0].second, endStr, copySize);
                                s[0].second[copySize] = '\0';
                                doPop = false;
                            }

                            } catch (...) { ok = false; }
                            if (doPop && !doPeek) {
                                bool b = false;
                                b = CStack<std::pair<size_t, char * > >::pop(); // Will call the cleanup, so it is always using the same clean routine.
                                if (ok) ok = b; // Reset to pop settings.
                            }
                    }
                    if (ok) ok = ((d.length() > 0) || (d.length() == 0 && removedTerm));
                    if (!ok) {
                        l_waitTimer.mark();
                        l_curWait = l_waitTimer.getRunTime().tv_usec / 1000;
                        l_curWait += l_waitTimer.getRunTime().tv_sec * 1000;
                        
                    }
                } while (!ok && (l_curWait < wait_ms));
				return ok;
			}

			bool pop(char* d, size_t dLen, size_t& popLen, CURI_LONG wait_ms = 0, bool doPeek = false) {
				std::pair<size_t, char * > p(0, (char *)NULL);
				 // We could use pop data, but this way we always use the cleanup function.
				bool ok = CStack<std::pair<size_t, char * > >::peek(p, wait_ms);
				bool doPop = true;
				if (ok) {
					// Make sure we are null terminated.
					try {
						memset(d, 0, dLen);
						if (dLen < p.first) { // no pop condition
							// Get the stack to modify data directly.
							std::vector<std::pair<size_t, char * > >& s = stack();
							memcpy(d, s[0].second, dLen); // Copy max buffer size.
							if (!doPeek) {
							// Move remainder back for next pass.
								s[0].first -= dLen;
								memcpy(s[0].second, s[0].second+dLen, p.first);
								s[0].second[s[0].first] = '\0';
							}
							doPop = false;
							popLen = dLen;
						}
						else { 
							popLen = p.first;
							memcpy(d, p.second, p.first); // Only copy the data block size
						}
					} catch (...) { ok = false; }
					if (doPop && !doPeek) {
						bool b = false;
						b = CStack<std::pair<size_t, char * > >::pop(); // Will call the cleanup, so it is always using the same clean routine.
						if (ok) ok = b; // Reset to pop settings.
					}
				}
				return ok;
			}

			bool validStrChar(char ch) {
				try {
					return (m_validTable[((unsigned) ch)] ? true : false);
				} catch (...) {}
				return false;
			}

			bool validateStrChar(char ch, bool v = true) {
				if (ch == '\0') return false; // Cannot mark as valid.
				try {
					m_validTable[((unsigned) ch)] = (unsigned char) ch;
					return (m_validTable[((unsigned) ch)] ? true : false);
				} catch (...) {}
				return false;
			}

			const std::string& termination(void) { return m_termination; }

			const std::string& termination(char term) {
				char buffer[2];
				buffer[0] = term; buffer[1] = '\0';
				return termination(buffer);
			}

			const std::string& termination(const std::string& term) {
				if (m_termination.compare(term) != 0) {
					resetValidCharTable();
					m_termination = term;
					validateTermination();
				}
				return m_termination;
			}

		private:
			void resetValidCharTable(void) {
				// Mark all invalid to start.
				memset(m_validTable, 0, sizeof(m_validTable));

				// Validate the ASCII region, it is up to the user of the stack to validate
				// any other characters.
				// During pop strings, the valid chars will be used to identify a full terminated
				// string.
				for (size_t i = ' '; i < 127; i++) m_validTable[i] = (unsigned char) i;
			}

			void validateTermination(void) {
				for (size_t idx = 0; idx < m_termination.size(); idx++) validateStrChar(m_termination[idx]);
			}


		protected:
				bool cleanup(std::pair <size_t, char *>& d) {
					if (d.second) {
                                            delete [] d.second;
                                            d.second = NULL;
                                        }
					d.first = 0;
					return true;
				}

				bool mergeData(std::vector<std::pair <size_t, char *> >& dataStack) {
					size_t l_dataSize = 0;
					size_t idx = 0;
					for (idx = 0; idx < dataStack.size(); idx++) l_dataSize += dataStack[idx].first;
					char *l_mergedData = new char [l_dataSize+2];
					if (l_mergedData != NULL) {
						char *l_cpPos = l_mergedData;
						for (idx = 0; idx < dataStack.size(); idx++) {
							memcpy(l_cpPos, dataStack[idx].second, dataStack[idx].first);
							// Now cleanup the current position, we will be replacing it
							// DO NOT USE THE STACK PUSH/POP routines here as we are already in the access section of the data.
							delete [] dataStack[idx].second;
							l_cpPos += dataStack[idx].first;
							dataStack[idx].first = 0;
						}
						l_mergedData[l_dataSize] = '\0';
						// we have copied over all the data and deleted the intrim memory, rebuild the stack.
						try { dataStack.clear(); } catch (...) {}
						std::pair <size_t, char *> l_data(l_dataSize, l_mergedData);
						dataStack.push_back(l_data);
					}
					return true;
				}
			};
    };
};

#endif // _CURI_UTILS_STACK_HEADER_INCLUDED_

