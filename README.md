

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
