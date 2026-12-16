#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fcntl.h"

#define TOTAL_BYTES 2048 // 2 KiB

char buf[1024];

void
run_test(int buf_size)
{
  int fd, n, total;
  int start_ticks, write_ticks, read_ticks;
  int write_calls = 0, read_calls = 0;

  for (int i = 0; i < buf_size; i++) {
    buf[i] = 'A' + (i % 26);
  }

  fd = open("testio.dat", O_CREATE | O_WRONLY);
  if (fd < 0) {
    fprintf(2, "iotest: error al crear archivo\n");
    exit(1);
  }

  total = 0;
  start_ticks = uptime();
  while (total < TOTAL_BYTES) {
    int to_write =
      (TOTAL_BYTES - total < buf_size) ? (TOTAL_BYTES - total) : buf_size;
    n = write(fd, buf, to_write);
    if (n <= 0)
      break;
    total += n;
    write_calls++;
  }
  write_ticks = uptime() - start_ticks;
  close(fd);

  fd = open("testio.dat", O_RDONLY);
  if (fd < 0) {
    fprintf(2, "iotest: error al abrir archivo\n");
    exit(1);
  }

  total = 0;
  start_ticks = uptime();
  while (total < TOTAL_BYTES) {
    int to_read =
      (TOTAL_BYTES - total < buf_size) ? (TOTAL_BYTES - total) : buf_size;
    n = read(fd, buf, to_read);
    if (n <= 0)
      break;
    total += n;
    read_calls++;
  }
  read_ticks = uptime() - start_ticks;
  close(fd);

  unlink("testio.dat");

  printf(
    "Buffer: %d B | Write calls: %d, Ticks: %d | Read calls: %d, Ticks: %d\n",
    buf_size, write_calls, write_ticks, read_calls, read_ticks);
}

int
main(int argc, char *argv[])
{
  printf("=== Iniciando iotest (2 KiB) ===\n");
  run_test(1);
  run_test(128);
  run_test(1024);
  exit(0);
}
