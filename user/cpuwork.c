#include "kernel/types.h"
#include "kernel/procinfo.h"
#include "user/user.h"

#define CHILDREN    3
#define WORK_ROUNDS 2500000
int
main(void)
{
  int i;
  int pid;
  int status;
  int start;
  int end;

  start = uptime();
  for (i = 0; i < CHILDREN; i++) {
    pid = fork();
    if (pid < 0) {
      fprintf(2, "cpuwork: fork fallo\n");
      while (i-- > 0)
        wait(0);
      exit(1);
    }
    if (pid == 0) {
      volatile uint64 checksum = 0;
      uint64 n;
      printf("cpuwork hijo pid=%d iniciado\n", getpid());
      for (n = 0; n < WORK_ROUNDS; n++)
        checksum = checksum * 33 + n;
      printf("cpuwork hijo pid=%d checksum=%ld\n", getpid(), checksum);
      exit(0);
    }
  }

  for (i = 0; i < CHILDREN; i++) {
    if (wait(&status) < 0) {
      fprintf(2, "cpuwork: error esperando hijo\n");
      exit(1);
    }
  }
  end = uptime();
  printf("cpuwork: %d hijos, duracion total=%d ticks\n", CHILDREN, end - start);
  exit(0);
}
