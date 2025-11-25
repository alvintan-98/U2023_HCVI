#include <cmos_curi_platform.h>
#include <cmos_PrecisionTimer.h>
#include <cmos_curi_types.h>


class curi_mocked
{
    public:
        static curi_mocked* GetInstance();
        ~curi_mocked();
        bool Mocking() { return m_active; }
        strArray GetRobotNames() { return m_RobotNames;}
    private:
       curi_mocked();
       curi_mocked(curi_mocked const&);
       curi_mocked& operator=(const curi_mocked&);
       static curi_mocked* instance;
       bool m_active;
       strArray m_RobotNames;
};
