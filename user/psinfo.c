#include "kernel/types.h"
#include "kernel/procinfo.h"
#include "user/user.h"

static char *
state_name(int state)
{
  switch (state) {
  case PROCINFO_USED:
    return "USED";
  case PROCINFO_SLEEPING:
    return "SLEEPING";
  case PROCINFO_RUNNABLE:
    return "RUNNABLE";
  case PROCINFO_RUNNING:
    return "RUNNING";
  case PROCINFO_ZOMBIE:
    return "ZOMBIE";
  default:
    return "UNKNOWN";
  }
}

int
main(void)
{
  struct procinfo processes[64];
  struct procinfo temp;
  int count;
  int i;
  int j;
  int states[6] = {0};

  count = getprocs(processes, sizeof(processes) / sizeof(processes[0]));
  if (count < 0) {
    fprintf(2, "psinfo: no se pudo consultar la tabla de procesos\n");
    exit(1);
  }

  for (i = 0; i < count; i++) {
    for (j = i + 1; j < count; j++) {
      if (processes[j].pid < processes[i].pid) {
        temp = processes[i];
        processes[i] = processes[j];
        processes[j] = temp;
      }
    }
    if (processes[i].state >= PROCINFO_USED &&
        processes[i].state <= PROCINFO_ZOMBIE)
      states[processes[i].state]++;
  }

  printf("PID NOMBRE ESTADO DESPACHOS\n");
  for (i = 0; i < count; i++)
    printf("%d %s %s %ld\n", processes[i].pid, processes[i].name,
           state_name(processes[i].state), processes[i].dispatches);

  printf("Resumen: USED=%d SLEEPING=%d RUNNABLE=%d RUNNING=%d ZOMBIE=%d\n",
         states[PROCINFO_USED], states[PROCINFO_SLEEPING],
         states[PROCINFO_RUNNABLE], states[PROCINFO_RUNNING],
         states[PROCINFO_ZOMBIE]);
  exit(0);
}
