#include "kernel/meminfo.h"
#include "user/user.h"

int
main(void)
{
  struct meminfo info;

  if (meminfo(&info, sizeof(info)) < 0) {
    fprintf(2, "meminfo: no se pudo consultar la memoria\n");
    exit(1);
  }

  printf("Tamano de pagina: %lu bytes\n", info.page_size);
  printf("Marcos libres: %lu\n", info.free_frames);
  printf("Memoria fisica libre: %lu bytes\n", info.free_bytes);
  printf("Tamano virtual del proceso: %lu bytes\n", info.process_bytes);
  exit(0);
}