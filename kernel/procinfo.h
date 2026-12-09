#ifndef XV6_PROCINFO_H
#define XV6_PROCINFO_H
#include "types.h"
#define PROCINFO_NAME_LEN  16
#define PROCINFO_MAX_PROCS 64
#define PROCINFO_UNUSED    0
#define PROCINFO_USED      1
#define PROCINFO_SLEEPING  2
#define PROCINFO_RUNNABLE  3
#define PROCINFO_RUNNING   4
#define PROCINFO_ZOMBIE    5
#ifndef __ASSEMBLER__
struct procinfo {
  int pid;
  int state;
  uint64 dispatches;
  char name[PROCINFO_NAME_LEN];
};
#endif
#endif
