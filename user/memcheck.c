#include "kernel/meminfo.h"
#include "user/user.h"

// Verificar el resultado de cada prueba.
static int
verificar(const char *nombre, int resultado, int esperado)
{
  if (resultado == esperado) {
    printf("[OK] %s | Resultado: %d\n", nombre, resultado);
    return 1;
  }

  printf("[ERROR] %s | Resultado: %d | Esperado: %d\n",
         nombre, resultado, esperado);
  return 0;
}

int
main(void)
{
  struct meminfo info;
  int correctas = 0;

  printf("===== PRUEBAS DE SEGURIDAD =====\n\n");

  // 1. Consulta valida.
  correctas += verificar(
    "Parametros correctos",
    meminfo(&info, sizeof(info)),
    0);

  // 2. Puntero nulo.
  correctas += verificar(
    "Puntero nulo",
    meminfo(0, sizeof(info)),
    -1);

  // 3. Direccion fuera del espacio del proceso.
  correctas += verificar(
    "Direccion invalida",
    meminfo((struct meminfo *)-1, sizeof(info)),
    -1);

  // 4. Espacio insuficiente.
  correctas += verificar(
    "Buffer insuficiente",
    meminfo(&info, sizeof(info) - 1),
    -1);

  // 5. Tamano negativo.
  correctas += verificar(
    "Tamano negativo",
    meminfo(&info, -1),
    -1);

  printf("\nPruebas superadas: %d/5\n", correctas);
  printf("===== FIN DE LAS PRUEBAS =====\n");

  exit(correctas == 5 ? 0 : 1);
}