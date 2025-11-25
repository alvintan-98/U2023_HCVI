#include "/vobs/source/plugins/include/dev/Plugin.h"

class MyPlugin : public LTXC::RunTime::Plugin
{
public:
  MyPlugin();
  void ProcessEvent(LTXC::RunTime::PluginEvent event);
};
