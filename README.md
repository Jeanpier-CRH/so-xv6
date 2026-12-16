# xv6-RISC-V | Gestión e inspección de recursos del sistema operativo

![C](https://img.shields.io/badge/Lenguaje-C-00599C?logo=c&logoColor=white)
![RISC-V](https://img.shields.io/badge/Arquitectura-RISC--V-283272)
![QEMU](https://img.shields.io/badge/Emulador-QEMU-FF6600?logo=qemu&logoColor=white)
![Ubuntu](https://img.shields.io/badge/Sistema-Ubuntu-E95420?logo=ubuntu&logoColor=white)

## Información académica

| | |
| --- | --- |
| **Universidad** | Universidad Nacional Jorge Basadre Grohmann |
| **Facultad** | Facultad de Ingeniería |
| **Escuela Profesional** | Ingeniería en Informática y Sistemas |
| **Asignatura** | Sistemas Operativos |
| **Ciclo** | VI |
| **Semestre académico** | 2026-II |
| **Evaluación** | Producto de la Unidad II |

## Descripción del proyecto

El proyecto consiste en el análisis, modificación e implementación
de funcionalidades en el sistema operativo educativo xv6 para
la arquitectura RISC-V, desarrollado por el Massachusetts
Institute of Technology (MIT).

Mediante nuevas llamadas al sistema, comandos de usuario
y programas de experimentación, se busca comprender el funcionamiento
interno del sistema operativo y analizar la administración
de sus recursos.

El desarrollo comprende la gestión de memoria física y virtual,
la planificación de procesos, la gestión de archivos, las operaciones
de entrada y salida, y los mecanismos de seguridad y protección
entre el núcleo y el espacio de usuario.

## Integrantes del equipo

**Grupo 04 — Sistemas Operativos 2026-II**

| N.º | Integrante | Entregable | Responsabilidad principal |
|:---:|---|:---:|---|
| 01 | Luis David Cruz Llica | 1 | Inspección y gestión de memoria física y virtual |
| 02 | Alex Jeanpier Chata Chino | 2 | Inspección y planificación de procesos |
| 03 | Angel David Catari Paccoricuna | 3 | Gestión de archivos y operaciones de entrada/salida |

El Entregable 4, correspondiente a seguridad, protección
y sistemas distribuidos, se desarrolla de manera colaborativa
entre los tres integrantes del equipo.

## Alcance del proyecto

| Módulo | Comandos implementados | Funcionalidad |
|---|---|---|
| Gestión de memoria | `meminfo`, `memtest` | Inspección, asignación y liberación de memoria |
| Planificación de procesos | `psinfo`, `cpuwork` | Monitoreo de procesos y análisis de despachos |
| Archivos y entrada/salida | `fileinfo`, `iotest` | Inspección de archivos y rendimiento de E/S |
| Seguridad y protección | `memcheck`, `usertests procinfo` | Validación de parámetros y manejo de errores |

## Requisitos de software

| Herramienta | Versión o especificación | Finalidad |
|---|---|---|
| Ubuntu | 24.04 LTS o entorno compatible | Entorno de desarrollo |
| GCC RISC-V | gcc-riscv64-linux-gnu | Compilación cruzada |
| Binutils RISC-V | binutils-riscv64-linux-gnu | Ensamblado y enlazado |
| QEMU | 7.2 o superior | Emulación de RISC-V |
| Git | 2.x | Control de versiones |
| GNU Make | build-essential | Automatización de compilación |
| GDB Multiarch | gdb-multiarch | Depuración |
| Perl | perl | Generación de interfaces de llamadas al sistema |
| Python | 3.x | Ejecución de pruebas automatizadas |
| clang-format | Compatible con el entorno del proyecto | Formato de código |
| Visual Studio Code | Opcional | Edición de código fuente |

## Instalación y configuración

### 1. Instalación de dependencias

Para Ubuntu 24.04 LTS:

```bash
sudo apt update
sudo apt install -y git build-essential gdb-multiarch \
  qemu-system-misc gcc-riscv64-linux-gnu \
  binutils-riscv64-linux-gnu bc perl python3 clang-format
```

Para Ubuntu 26.04 LTS:

```bash
sudo apt update
sudo apt install -y git build-essential gdb-multiarch \
  qemu-system-riscv gcc-riscv64-linux-gnu \
  binutils-riscv64-linux-gnu bc perl python3 clang-format
```

### 2. Clonación del repositorio

```bash
git clone https://github.com/Jeanpier-CRH/so-xv6.git
cd so-xv6
```

### 3. Compilación del sistema operativo

```bash
make
```

### 4. Ejecución mediante QEMU

```bash
make qemu
```

También es posible establecer la cantidad de procesadores virtuales.

Ejecución con un procesador:

```bash
make qemu CPUS=1
```

Ejecución con tres procesadores:

```bash
make qemu CPUS=3
```

Una vez iniciado xv6, se mostrará el intérprete de comandos `$`.

### 5. Ejemplos de ejecución

Los siguientes comandos se ejecutan dentro de xv6.

#### Gestión de memoria

```sh
meminfo
memtest
memcheck
```

#### Planificación de procesos

```sh
cpuwork &
psinfo
```

#### Gestión de archivos y entrada/salida

```sh
echo Sistemas Operativos > datos.txt
fileinfo datos.txt
iotest
```

#### Validación de llamadas al sistema

```sh
memcheck
usertests procinfo
```

### 6. Finalización del emulador

Para salir de QEMU, presionar `Ctrl + A` y posteriormente `X`.

## Informe técnico

El informe técnico contiene la descripción de las funcionalidades
implementadas, fragmentos del código fuente, pruebas experimentales,
evidencias, análisis de resultados y conclusiones del proyecto.

- [Informe técnico en PDF](docs/Informe_Tecnico_SO_U02.pdf)

---

## Código fuente original

El proyecto utiliza como base el sistema operativo educativo
xv6 desarrollado por el MIT.

- **Repositorio original:** [MIT xv6-RISC-V](https://github.com/mit-pdos/xv6-riscv)
- **Arquitectura:** RISC-V de 64 bits.
- **Commit original utilizado:** [`fa2ddcb`](https://github.com/mit-pdos/xv6-riscv/commit/fa2ddcb7ca87a77af579380a6eafd5aff163b44f)
- **Licencia:** [LICENSE](LICENSE)

---


## Entregable 1: Inspección de la memoria

Se implementó el comando `meminfo`, una nueva llamada al sistema
para consultar información sobre la administración de memoria de xv6,
junto con los programas de prueba `memtest` y `memcheck`.

### Funcionalidades implementadas

- Consulta del tamaño de página.
- Conteo de marcos de memoria física disponibles.
- Cálculo de la memoria física libre.
- Consulta del tamaño de memoria virtual del proceso actual.
- Experimentación con asignación y liberación de memoria.
- Validación de parámetros y manejo de errores.

### Implementación en el kernel

Se incorporó la función `kfreepages()` en `kernel/kalloc.c`,
encargada de recorrer la lista enlazada `kmem.freelist`
para contabilizar los marcos de memoria física disponibles.

Durante el recorrido se utilizan `acquire()` y `release()`
sobre `kmem.lock` para proteger la estructura compartida
frente a accesos concurrentes.

Se implementó la llamada al sistema `meminfo`, identificada
mediante `SYS_meminfo` con el número 24.

La interfaz disponible para los programas de usuario es:

```c
int meminfo(struct meminfo *info, int size);
```

La estructura definida en `kernel/meminfo.h` contiene
los siguientes campos:

| Campo | Descripción |
| --- | --- |
| page_size | Tamaño de página en bytes |
| free_frames | Cantidad de marcos físicos libres |
| free_bytes | Memoria física libre en bytes |
| process_bytes | Tamaño virtual del proceso actual |

Los valores se obtienen dinámicamente mediante `PGSIZE`,
`kfreepages()` y `myproc()->sz`.

La transferencia de información desde el kernel hacia
el espacio de usuario se realiza mediante `copyout()`.

La llamada devuelve `0` cuando la consulta es exitosa
y `-1` cuando se detectan parámetros inválidos
o errores durante la transferencia.

### Archivos modificados y creados

| Archivo | Modificación |
| --- | --- |
| kernel/kalloc.c | Conteo de marcos libres |
| kernel/defs.h | Declaración de kfreepages() |
| kernel/meminfo.h | Estructura de información de memoria |
| kernel/sysproc.c | Implementación de sys_meminfo() |
| kernel/syscall.h | Identificador de la llamada al sistema |
| kernel/syscall.c | Registro en la tabla de llamadas |
| user/user.h | Declaración de la interfaz de usuario |
| user/usys.pl | Generación de la interfaz de llamada al sistema |
| user/meminfo.c | Comando de inspección de memoria |
| user/memtest.c | Pruebas de asignación y liberación |
| user/memcheck.c | Pruebas de validación de parámetros |
| Makefile | Incorporación de los nuevos programas |

### Compilación y ejecución

Desde la terminal de Ubuntu:

```sh
make
make qemu
```

Dentro de xv6:

```sh
meminfo
memtest
memcheck
```

Para salir del emulador QEMU, presionar Ctrl + A
y posteriormente X.

### Comando meminfo

Permite consultar el estado de la memoria física
y el tamaño virtual del proceso que realiza la consulta.

Resultado obtenido durante las pruebas:

```text
$ meminfo
Tamano de pagina: 4096 bytes
Marcos libres: 32532
Memoria fisica libre: 133251072 bytes
Tamano virtual del proceso: 16384 bytes
```

La memoria física libre se calcula multiplicando
la cantidad de marcos disponibles por el tamaño de página.

32532 × 4096 = 133251072 bytes.

### Programa de experimentación memtest

El programa `memtest` realiza las siguientes operaciones:

1. Consulta el estado inicial de la memoria.
2. Solicita ocho páginas mediante `sbrk()`.
3. Escribe un dato en cada página solicitada.
4. Consulta nuevamente el estado de la memoria.
5. Libera la memoria mediante `sbrk()` con un argumento negativo.
6. Comprueba la recuperación de los recursos.

La cantidad de memoria solicitada corresponde a:

8 × 4096 = 32768 bytes (32 KiB).

#### Resultados experimentales

Pruebas realizadas mediante QEMU con 128 MiB de memoria
y tres procesadores virtuales.

| Estado | Marcos libres | Memoria física libre (bytes) | Memoria virtual (bytes) |
| --- | ---: | ---: | ---: |
| Inicial | 32531 | 133246976 | 20480 |
| Después de reservar y escribir | 32523 | 133214208 | 53248 |
| Después de liberar | 32531 | 133246976 | 20480 |

#### Análisis de resultados

Durante la asignación de memoria se observó una disminución
de ocho marcos físicos disponibles, equivalente a 32768 bytes.

El tamaño virtual del proceso aumentó de 20480 a 53248 bytes,
coincidiendo con la cantidad de memoria solicitada.

Después de liberar la memoria, los tres indicadores
recuperaron sus valores iniciales, evidenciando la recuperación
de los recursos asignados durante esta prueba.

Los valores obtenidos pueden variar entre ejecuciones
dependiendo del estado del sistema y los procesos activos.

### Seguridad y protección

Se incorporaron mecanismos de validación para evitar
que las solicitudes incorrectas comprometan el funcionamiento
del sistema operativo.

Las medidas implementadas incluyen:

- Validación de punteros nulos.
- Validación de direcciones fuera del espacio del proceso.
- Verificación del tamaño del búfer.
- Rechazo de tamaños negativos.
- Transferencia de información mediante copyout().
- Protección de la lista de memoria libre mediante spinlock.

#### Programa de validación memcheck

Se desarrolló el programa `memcheck` para verificar
el comportamiento de la llamada al sistema ante diferentes
parámetros de entrada.

| Prueba | Resultado esperado | Resultado obtenido | Estado |
| --- | ---: | ---: | --- |
| Parámetros correctos | 0 | 0 | OK |
| Puntero nulo | -1 | -1 | OK |
| Dirección inválida | -1 | -1 | OK |
| Búfer insuficiente | -1 | -1 | OK |
| Tamaño negativo | -1 | -1 | OK |

Resultado: 5 de 5 pruebas superadas.

Posteriormente se ejecutaron los comandos `meminfo` y `ls`,
comprobando que xv6 continuó funcionando después de recibir
las solicitudes incorrectas.

### Commits de la implementación

- `a64ddee` — Implementación de la consulta meminfo.
- `0afa24b` — Implementación de memtest y pruebas de memoria.
- `dd1d899` — Validación de parámetros y manejo de errores.

---


## Entregable 2: inspección y planificación de procesos
Esta versión agrega `psinfo`, la llamada al sistema `getprocs` y el programa de prueba `cpuwork`.
El kernel cuenta un despacho cada vez que `scheduler()` selecciona un proceso `RUNNABLE`, incluida su primera ejecución. El contador se inicializa a cero para cada proceso (también los hijos) y se limpia cuando se libera la estructura; no representa ticks ni tiempo de CPU.

`getprocs(struct procinfo *buffer, int capacity)` recibe la capacidad en cantidad de registros (entre 1 y 64), omite procesos `UNUSED` y devuelve la cantidad copiada o `-1` ante argumentos inválidos o error de copia. Cada registro se obtiene bajo el lock del proceso y se transfiere mediante `copyout`; por ello la vista es consistente por registro, pero no es una instantánea atómica de toda la tabla. El formato público está definido en `kernel/procinfo.h`. `psinfo` ordena por PID, traduce los estados a nombres y resume sus cantidades.

`cpuwork` crea tres hijos con cargas equivalentes, calcula una suma de comprobación observable e informa los ticks globales transcurridos con `uptime()`. El argumento opcional controla las iteraciones por hijo; el valor predeterminado es 10 000 000. Entre la creación de hijos se cede el procesador para que puedan aparecer como `RUNNABLE`/`RUNNING` durante la consulta.

Para inspeccionar durante la carga desde el shell de xv6:

```sh
cpuwork &
psinfo
```

Si el muestreo se demora, repetir `psinfo` mientras `cpuwork` sigue activo. Para hacer una carga deliberadamente más larga, se puede pasar un valor mayor (por ejemplo `cpuwork 50000000 &`).

Compilar y probar con uno y tres procesadores virtuales desde el host:

```sh
make qemu CPUS=1
make qemu CPUS=3
```

#### Evidencia de procesos activos
Transcripciones de consultas realizadas mientras corría `cpuwork` con el valor predeterminado. Los PID y contadores cambian entre ejecuciones; se muestran el proceso padre y los tres trabajadores. En una CPU los hijos esperan en la cola del planificador, mientras que con tres CPU pueden verse simultáneamente en `RUNNING`:

```text
CPUS=1
PID NOMBRE ESTADO DESPACHOS
4 cpuwork SLEEPING 5
5 cpuwork RUNNABLE 8
6 cpuwork RUNNABLE 8
7 cpuwork RUNNABLE 7
8 psinfo RUNNING 1
Resumen: USED=0 SLEEPING=3 RUNNABLE=3 RUNNING=1 ZOMBIE=0
CPUS=3
PID NOMBRE ESTADO DESPACHOS
4 cpuwork SLEEPING 21
5 cpuwork RUNNING 22
6 cpuwork RUNNING 20
7 cpuwork RUNNABLE 18
8 psinfo RUNNING 2
Resumen: USED=0 SLEEPING=3 RUNNABLE=1 RUNNING=3 ZOMBIE=0
```

#### Mediciones
Tres ejecuciones consecutivas de `cpuwork` por configuración, en el mismo entorno QEMU:

| CPU virtuales | Ejecución 1 (ticks) | Ejecución 2 (ticks) | Ejecución 3 (ticks) | Promedio (ticks) |
| ---: | ---: | ---: | ---: | ---: |
| 1 | 76 | 73 | 73 | 74.0 |
| 3 | 52 | 49 | 50 | 50.3 |

En estas ejecuciones, la configuración con tres CPU reportó menos ticks globales. Es un resultado observado, no una conclusión general de rendimiento: `uptime()` es un contador global de ticks y no tiempo de CPU individual; además, los despachos solo contabilizan selecciones del scheduler. Las métricas no determinan por sí solas equidad ni rendimiento concluyente. Para comparar experimentalmente, repetir en el mismo entorno y considerar variabilidad y carga del emulador.

#### Commits de la implementación
La funcionalidad se dividió para que el historial muestre cada etapa:

- `feat(kernel): contar despachos por proceso`
- `feat(syscall): consultar procesos activos de forma segura`
- `feat(user): agregar utilidades psinfo y cpuwork`
- `test(user): cubrir consulta getprocs`
- `feat(user): prolongar cpuwork para observar trabajadores`
- `fix(user): hacer visibles los hijos de cpuwork al muestrear`
- `docs(entregable2): registrar evidencia y mediciones de planificación`

### Commits de la implementación
La funcionalidad se dividió para que el historial muestre cada etapa:

- `feat(kernel): contar despachos por proceso`
- `feat(syscall): consultar procesos activos de forma segura`
- `feat(user): agregar utilidades psinfo y cpuwork`

---

## Entregable 3: Gestión de archivos y entrada/salida

Esta versión agrega las utilidades de usuario `fileinfo` e `iotest` para inspeccionar metadatos de inodos mediante `fstat()` y medir el rendimiento de las operaciones de entrada/salida secuencial según el tamaño del búfer y la caché de bloques (`kernel/bio.c`).

`fileinfo <archivo>` abre la ruta indicada, consulta `struct stat` y muestra el tipo de entrada, número de inodo, tamaño en bytes, enlaces físicos (`nlink`) y bloques estimados (`BSIZE = 1024` bytes). `iotest` transfiere 2 KiB (2048 bytes) sobre un archivo temporal (`testio.dat`) con búferes de 1 B, 128 B y 1024 B, contabilizando llamadas al sistema (`write()`/`read()`) y ticks globales con `uptime()`.

Compilar y ejecutar dentro del shell de xv6:

```sh
make fs.img
make CPUS=1 qemu

```

```sh
echo Sistemas Operativos > datos.txt
fileinfo datos.txt
ln datos.txt copia.txt
fileinfo copia.txt
rm copia.txt
fileinfo inexistente.txt
iotest

```

#### Evidencia de inspección de inodos y enlaces

Salida de `fileinfo` al crear un archivo, enlazarlo físicamente con `ln` y eliminar el enlace con `rm`:

```text
$ fileinfo datos.txt
Archivo          : datos.txt
Tipo             : Archivo regular
Inodo            : 26
Tamano           : 20 bytes
Enlaces          : 1
Tamano de bloque : 1024 bytes
Bloques de datos : 1 (estimado)

```

#### Mediciones de E/S

Tres ejecuciones consecutivas de `iotest` (2 KiB) en QEMU (`CPUS=1`):

| Tamaño de Búfer | Operación | Llamadas | Ejecución 1 (ticks) | Ejecución 2 (ticks) | Ejecución 3 (ticks) | Promedio (ticks) |
| --- | --- | --- | --- | --- | --- | --- |
| 1 B | `write()` | 2048 | 1094 | 1442 | 941 | 1159.0 |
| 1 B | `read()` | 2048 | 3 | 3 | 0 | 2.0 |
| 128 B | `write()` | 16 | 5 | 4 | 6 | 5.0 |
| 128 B | `read()` | 16 | 0 | 0 | 0 | 0.0 |
| 1024 B | `write()` | 2 | 0 | 1 | 1 | 0.67 |
| 1024 B | `read()` | 2 | 0 | 0 | 0 | 0.0 |

En estas ejecuciones, reducir las llamadas de 2048 (búfer de 1 B) a 2 (búfer de 1024 B) disminuyó el tiempo promedio de escritura de 1159.0 a 0.67 ticks al evitar cambios de contexto y escrituras parciales. Las lecturas promediaron entre 0.0 y 2.0 ticks debido a que los bloques recién escritos permanecían en la caché global LRU (`bcache`), sirviéndose desde memoria sin acudir nuevamente al disco virtual.

#### Commits de la implementación

* `feat(fs): implementar comando fileinfo`
* `feat(user): implementar programa iotest para medicion de E/S`
* `docs(entregable3): registrar evidencia y mediciones de archivos y E/S`

---

## Validación final de las integraciones

Validaciones ejecutadas el 16 de diciembre de 2026 sobre la rama `riscv`.
La tabla relaciona cada módulo con su commit real de integración; el
Entregable 4 es colaborativo y no tiene un merge independiente.

| Módulo | Integración existente | Pruebas ejecutadas | Resultado |
|---|---|---|---|
| Entregable 1 — memoria | Merge #3: `6caa0c2` | `meminfo`, `memtest` (reserva y liberación de 8 páginas) y `memcheck` (argumentos válidos e inválidos) | Correcto; memoria recuperada y `memcheck` 5/5 |
| Entregable 2 — procesos | Merge #2: `8064672` | `cpuwork 10000` y `psinfo` con `CPUS=1` y `CPUS=3`; `usertests procinfo` | Correcto; se crearon 3 hijos y `procinfo` pasó |
| Entregable 3 — archivos/E/S | Merge #4: `9f84cfb` | Creación de archivo, `fileinfo` e `iotest` con búferes de 1, 128 y 1024 bytes | Correcto; lectura/escritura y metadatos completados |
| Entregable 4 — protección y validación | Colaborativo; probado sobre las integraciones #2 y #3 | `memcheck`, `usertests procinfo` y suite completa `usertests` | Correcto; puntero nulo, dirección inválida, búfer insuficiente y tamaño negativo devuelven `-1` |

### Validaciones automatizadas y de ejecución

| Comando/configuración | Evidencia | Resultado |
|---|---|---|
| `make fmt && git diff --exit-code` | Comprobación de formato reproducible después de `0112f7a` | Correcto; sin diferencias |
| `make kernel/kernel fs.img` | Compilación del kernel y creación de la imagen de usuario | Correcto |
| `./test-xv6.py usertests` | Incluye `procinfo`, validación de memoria y pruebas estándar de xv6 | `ALL TESTS PASSED` |
| `./test-xv6.py crash` | Recuperación del log y de archivos huérfanos | Correcto |
| QEMU, `CPUS=3` | `meminfo`, `memtest`, `memcheck`, `cpuwork`, `psinfo`, `fileinfo`, `iotest` y `usertests procinfo` | Todos completados; `memcheck` 5/5 |
| QEMU, `CPUS=1` | `cpuwork` y `psinfo` | Ambos completados |

Los ticks de `iotest` y `cpuwork` dependen de la ejecución y de la
configuración de QEMU; las pruebas verifican la operación y la salida,
no fijan un valor temporal esperado.

### Incidencia de GitHub Actions

El workflow [#16, commit `9c61d64`](https://github.com/Jeanpier-CRH/so-xv6/actions/runs/49755399595)
marcó fallo en Linux en el paso `make fmt && git diff --exit-code`. El
formateador reescribía el estilo de `user/fileinfo.c` y `user/iotest.c`;
por ello el job se detenía antes de ejecutar la compilación y las pruebas
de Linux. No fue un fallo funcional del kernel. El job de macOS del mismo
workflow compiló correctamente. El workflow [#14, merge #4](https://github.com/Jeanpier-CRH/so-xv6/actions/runs/49735666851)
presentó el mismo problema de formato.

Se aplicó el formato esperado en el commit `0112f7a` (`style(e3): aplicar
formato requerido por CI`) y se repitió localmente
`make fmt && git diff --exit-code`, que terminó correctamente. La ejecución
de Actions de estos commits de validación aún está pendiente de publicarse
en GitHub; los resultados locales anteriores sí completaron compilación,
`usertests`, pruebas de recuperación y smoke tests de los módulos.
