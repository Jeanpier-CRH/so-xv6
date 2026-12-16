#include "kernel/meminfo.h"
#include "user/user.h"

#define NUM_PAGES 8

// Consultar y mostrar el estado de la memoria.
static struct meminfo
medir(const char *etapa)
{
  struct meminfo info;

  if (meminfo(&info, sizeof(info)) < 0) {
    fprintf(2, "Error al consultar la memoria\n");
    exit(1);
  }

  printf("\n%s\n", etapa);
  printf("Marcos libres: %lu\n", info.free_frames);
  printf("Memoria fisica libre: %lu bytes\n", info.free_bytes);
  printf("Memoria virtual: %lu bytes\n", info.process_bytes);

  return info;
}

int
main(void)
{
  printf("===== PRUEBA DE MEMORIA =====\n");

  // 1. Consultar el estado inicial.
  struct meminfo inicial = medir("1. ESTADO INICIAL");

  int pagina = (int)inicial.page_size;
  int bytes = NUM_PAGES * pagina;

  // 2. Solicitar memoria al sistema operativo.
  volatile char *memoria = sbrk(bytes);

  if (memoria == SBRK_ERROR) {
    fprintf(2, "Error al reservar memoria\n");
    exit(1);
  }

  printf("\nMemoria solicitada: %d bytes\n", bytes);

  // 3. Escribir un dato en cada pagina.
  for (int i = 0; i < NUM_PAGES; i++) {
    memoria[i * pagina] = i + 1;
  }

  // 4. Consultar la memoria despues de utilizarla.
  medir("2. DESPUES DE RESERVAR Y ESCRIBIR");

  // 5. Liberar la memoria solicitada.
  if (sbrk(-bytes) == SBRK_ERROR) {
    fprintf(2, "Error al liberar memoria\n");
    exit(1);
  }

  // 6. Comprobar la recuperacion de recursos.
  medir("3. DESPUES DE LIBERAR");

  printf("\n===== FIN DE LA PRUEBA =====\n");

  exit(0);
}