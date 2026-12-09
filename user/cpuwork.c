#include "kernel/types.h"
#include "user/user.h"

#define CHILDREN 3
#define DEFAULT_ROUNDS 10000000
int
main(int argc, char *argv[])
{
  int i;
  int pid;
  int status;
  int start;
  int end;
  uint64 rounds = DEFAULT_ROUNDS;

  if (argc > 1) {
    int requested = atoi(argv[1]);
    if (requested < 1) {
      fprintf(2, "uso: cpuwork [iteraciones]\n");
      exit(1);
    }
    rounds = requested;
  }

  start = uptime();
  printf("cpuwork: iniciando %d hijos, iteraciones=%ld\n", CHILDREN, rounds);
  // Let the shell return before creating workers so `cpuwork &` can be
  // followed immediately by `psinfo` without a race against process setup.
  pause(20);
  // Fork all workers together so all three can be RUNNABLE/RUNNING at once.
  // Keep the parent waiting below until every worker has finished.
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
      for (n = 0; n < rounds; n++) {
        uint64 inner;
        for (inner = 0; inner < 100; inner++)
          checksum = checksum * 33 + n + inner;
      }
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
  printf("cpuwork: %d hijos, iteraciones=%ld, duracion total=%d ticks\n",
         CHILDREN, rounds, end - start);
  exit(0);
}
