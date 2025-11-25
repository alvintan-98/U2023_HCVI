#ifndef _RAVEN_GLOBALS_H
#define _RAVEN_GLOBALS_H

namespace LTXC 
{
  int const MAX_CHANNELS_PER_RAVEN_BRICK(8);
  int const MAX_RAVEN_BRICK_PER_BUCKET(1);
  int const MAX_RESOURCES_PER_BOARD_RAVEN(MAX_CHANNELS_PER_RAVEN_BRICK * MAX_RAVEN_BRICK_PER_BUCKET);

  char const IU_NAME_RAVEN[] = "raven";

  char const *const UTL_HWTYPE_RAVEN = "RAVEN";
}

#endif
