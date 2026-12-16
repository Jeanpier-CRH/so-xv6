#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"

int
main(int argc, char *argv[])
{
  int fd;
  struct stat st;

  if (argc != 2) {
    fprintf(2, "Uso: fileinfo <nombre_archivo>\n");
    exit(1);
  }

  if ((fd = open(argv[1], 0)) < 0) {
    fprintf(2, "fileinfo: no se puede abrir %s\n", argv[1]);
    exit(1);
  }

  if (fstat(fd, &st) < 0) {
    fprintf(2, "fileinfo: no se puede obtener stat de %s\n", argv[1]);
    close(fd);
    exit(1);
  }

  char *tipo;
  switch (st.type) {
  case T_DIR:
    tipo = "Directorio";
    break;
  case T_FILE:
    tipo = "Archivo regular";
    break;
  case T_DEVICE:
    tipo = "Dispositivo";
    break;
  default:
    tipo = "Desconocido";
    break;
  }

  int bloques = (st.size + BSIZE - 1) / BSIZE;

  printf("Archivo          : %s\n", argv[1]);
  printf("Tipo             : %s\n", tipo);
  printf("Inodo            : %d\n", st.ino);
  printf("Tamano           : %ld bytes\n", st.size);
  printf("Enlaces          : %d\n", st.nlink);
  printf("Tamano de bloque : %d bytes\n", BSIZE);
  printf("Bloques de datos : %d (estimado)\n", bloques);

  close(fd);
  exit(0);
}
