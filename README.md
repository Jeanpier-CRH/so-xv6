

## Entregable 2: inspección y planificación de procesos
Esta versión agrega `psinfo`, la llamada al sistema `getprocs` y el programa de prueba `cpuwork`.
El kernel cuenta un despacho cada vez que `scheduler()` selecciona un proceso `RUNNABLE`, incluida su primera ejecución. El contador se inicializa a cero para cada proceso (también los hijos) y se limpia cuando se libera la estructura; no representa ticks ni tiempo de CPU.

`getprocs(struct procinfo *buffer, int capacity)` recibe la capacidad en cantidad de registros (entre 1 y 64), omite procesos `UNUSED` y devuelve la cantidad copiada o `-1` ante argumentos inválidos o error de copia. Cada registro se obtiene bajo el lock del proceso y se transfiere mediante `copyout`; por ello la vista es consistente por registro, pero no es una instantánea atómica de toda la tabla. El formato público está definido en `kernel/procinfo.h`. `psinfo` ordena por PID, traduce los estados a nombres y resume sus cantidades.

`cpuwork` crea tres hijos con cargas equivalentes, calcula una suma de comprobación observable e informa los ticks globales transcurridos con `uptime()`. Para inspeccionar durante la carga, ejecutar desde el shell de xv6:

```sh
cpuwork &
psinfo
```

Compilar y probar con uno y tres procesadores virtuales desde el host:

```sh
make qemu CPUS=1
make qemu CPUS=3
```

Para el análisis experimental, repetir al menos tres veces en cada configuración. Los ticks de `uptime()` son globales; los despachos cuentan selecciones del scheduler. Ninguna de las dos métricas, por sí sola, representa tiempo de CPU individual, equidad ni una comparación concluyente de rendimiento.

### Commits de la implementación
La funcionalidad se dividió para que el historial muestre cada etapa:

- `feat(kernel): contar despachos por proceso`
- `feat(syscall): consultar procesos activos de forma segura`
- `feat(user): agregar utilidades psinfo y cpuwork`
