#ifndef _CURI_UTILS_STACK_HEADER_INCLUDED_

#include <cmos_curi_mutex.h> // For semaphores.

namespace curi {
	namespace utilities {

		template <typename T>
        class CStack {
        private:
			std::vector<T> m_stack;
			semaphoreCtrl m_waitForData;
			semaphoreCtrl m_accessStack;
        public:
			CStack() : m_waitForData(true), m_accessStack(false) {}

            virtual ~CStack() {}

			// Overide this for complex stack types when using pop() without
			// passing a copy parameter.
			virtual bool cleanup(T& d) { return true; }

			bool push(const T & d) {
                                bool ok = true;
				m_accessStack.access();
				try { m_stack.push_back(d); } catch (...) {ok = false; }
				if (m_waitForData.lockStatus()) m_waitForData.release();
				m_accessStack.release();
				return ok;
			}

			bool pop(void) {
				T d;
				bool ok = process(d, 0, true);
				try {
					ok = cleanup(d);
				} catch (...) {}
				return ok;
			}

			bool pop(T& d) {
				return process(d, 0, true);
			}

			bool pop(T& d, unsigned long wait_ms) {
				return process(d, wait_ms, true);
			}

			bool peek(T& d) {
				return process(d, 0, false);
			}

			bool peek(T& d, unsigned long wait_ms) {
				return process(d, wait_ms, false);
			}

			inline size_t size(void) const { return m_stack.size(); }

			bool clear(unsigned long wait_ms = 0) {
				bool ok = false;

				ok = m_waitForData.access(wait_ms);

				if (ok) {
					m_accessStack.access();
					if (m_stack.size() > 0) { // Should not get here with stack empty, but process condition anyway
						try { m_stack.clear(); } catch (...) { ok = false; }
					}
					if (m_stack.size() != 0) m_waitForData.release();
					m_accessStack.release();
				}
				return ok;
			}

		private:
			bool process(T& d, unsigned long wait_ms, bool remove) {
				bool ok = false;

				ok = m_waitForData.access(wait_ms);

				if (ok) {
					m_accessStack.access();
					if (m_stack.size() > 0) { // Should not get here with stack empty, but process condition anyway
						d = m_stack[0];
						ok = true;
						if (remove) m_stack.erase(m_stack.begin());
					}
					if (m_stack.size() != 0) m_waitForData.release();
					m_accessStack.release();
				}
				return ok;
			}

		protected:
			std::vector<T>& stack(void) { return m_stack; }
			// Returns the first element on the stack, just like peek, except the data will be the
            // merged stack based on how mergeData operates from the calling class.
			virtual bool mergeData(std::vector<T>& dataStack) { return true; } // if not overloaded, just return true to let the stack operate as normal.

			bool mergePeek(T& d, unsigned long wait_ms) {
				bool ok = m_waitForData.access(wait_ms);
				if (ok) {
					m_accessStack.access();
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
                    if (m_stack.size() != 0) m_waitForData.release();
					m_accessStack.release();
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
				std::pair<size_t, char *> p(d.length(), NULL);
				p.second = new char [p.first+1];
				if (!p.second) return false;
				if (m_termination.length() == 0) p.first++; // Include null termination
				memcpy(p.second, d.c_str(), p.first);
				p.second[p.first] = '\0'; // Make sure it is always null terminated, this will assist in later pops.
				return CStack<std::pair<size_t, char * > >::push(p);
			}

			bool push(const char* d, size_t len) {
				if (!d) return false; // Will not push a null string
				std::pair<size_t, char *> p(len, NULL);
				p.second = new char [p.first+1];
				if (!p.second) return false;
				memcpy(p.second, d, p.first);
				p.second[p.first] = '\0'; // Make sure it is always null terminated, this will assist in later pops.
				return CStack<std::pair<size_t, char * > >::push(p);
			}

			bool peek(std::string& d, long wait_ms = 0) {
				return pop(d, wait_ms, true);
			}

			bool peek(char* d, size_t dLen, size_t& popLen, long wait_ms = 0) {
				return pop(d, dLen, popLen, wait_ms, true);
			}

			bool pop(std::string& d, long wait_ms = 0, bool doPeek = false) {
				std::pair<size_t, char * > p(0, NULL);
				 // We could use pop data, but this way we always use the cleanup function.
				bool ok = false;
				if (m_termination.length()) ok = mergePeek(p, wait_ms);
				else ok = CStack<std::pair<size_t, char * > >::peek(p, wait_ms);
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
								doPop = false;
							}
							else {
								char ch;
								if (doPeek) ch = *endStr;
								*endStr = '\0'; // Terminate
								d = data;
								data = endStr;
								if (termCpySize) {
									endStr+= m_termination.length();
									copySize = termCpySize - m_termination.length();
								}
								if (doPeek)  *data = ch; // restore during peeks

							}
						}
						else {
							while ((copySize > 0) && validStrChar(*endStr)) {
								copySize--;
								endStr++;
							}
							char ch;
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
						if (doPeek) return (d.length() > 0);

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
				if (ok) ok = (d.length() > 0);
				return ok;
			}

			bool pop(char* d, size_t dLen, size_t& popLen, long wait_ms = 0, bool doPeek = false) {
				std::pair<size_t, char * > p(0, NULL);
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
					delete [] d.second;
					d.first = 0;
					return true;
				}

				bool mergeData(std::vector<std::pair <size_t, char *> >& dataStack) {
					size_t l_dataSize = 0;
					size_t idx = 0;
					for (idx = 0; idx < dataStack.size(); idx++) l_dataSize += dataStack[idx].first;
					char *l_mergedData = new char [l_dataSize+1];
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

#define _CURI_UTILS_STACK_HEADER_INCLUDED_
#endif // _CURI_UTILS_STACK_HEADER_INCLUDED_

