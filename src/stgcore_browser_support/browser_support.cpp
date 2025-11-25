#include "browser_support.h"
#include <sstream>
#include <iostream>
#include <boost/filesystem.hpp>
namespace bfs = boost::filesystem;

namespace stgcore { 
    namespace Browser {
         // To open the help homepage, pass empty string to context and topic
        void OpenHelp(const std::string & context, const std::string & topic)
        {
            try
            {
            std::string browser = "/usr/bin/xdg-open";
            std::string customerDir = getenv("CUSTOMER_DIR")?:"";

            std::stringstream path;

            bfs::path venderXdgOpen = bfs::read_symlink("/proc/self/exe").parent_path().parent_path() / "vendor" / "xdg-open";
            if (bfs::exists(venderXdgOpen))
                browser = venderXdgOpen.string();

            path << "file://";
            bfs::path html;
            if (customerDir.empty())
                html = "/opt/ltx/ltx_os/../common/unison_doc/wwhelp/wwhimpl/js/html/wwhelp.htm";
            else
                html =  customerDir + "/../common/unison_doc/wwhelp/wwhimpl/js/html/wwhelp.htm";
            path  << boost::filesystem::canonical(html).string();
            std::stringstream cmd;
            cmd << browser << " \'";
            if (context.empty() || topic.empty())
                cmd << path.str();
            else
                cmd << path.str()  << "\?context=" << context << "&topic=" << topic;
            cmd << "\' &> /dev/null &";
            system(cmd.str().c_str());
            } catch(std::exception& e) 
            {
                std::cerr << e.what() << std::endl;
            }
        }
    }
}
