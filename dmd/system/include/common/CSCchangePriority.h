
#if !defined(_CSCCHANGEPRIORITY_H_)
#define _CSCCHANGEPRIORITY_H_

// Change the priority for a specified process.
// Must run as superuser (root) to increase the priority.
//                               BJW, 2005-apr-20


class CSCchangePriority {

public:
   virtual ~CSCchangePriority(void);


private:
   //## Singleton class constructor must be private.
   CSCchangePriority(void);

   unsigned int        m_pid;
   int                 m_priority;
   static CSCchangePriority  *m_pChangePriority;

};

#endif   // _CSCCHANGEPRIORITY_H_
