#ifndef XV6_MEMINFO_H
#define XV6_MEMINFO_H

#include "types.h"

struct meminfo {
  uint64 page_size;
  uint64 free_frames;
  uint64 free_bytes;
  uint64 process_bytes;
};

#endif