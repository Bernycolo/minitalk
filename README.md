_Este proyecto ha sido creado como parte del currículo de 42 por bconejo-._

# minitalk

Proyecto de 42 para comunicar procesos usando señales UNIX (`SIGUSR1` y `SIGUSR2`).

## Descripción
Se envía un mensaje desde `client` a `server` bit a bit usando señales UNIX.

## Instrucciones
### Compilación
make

Genera dos ejecutables:
- `server`
- `client`

### Uso

1. Lanzar el servidor:

    `./server`

2. Copiar el PID que muestra el servidor y enviar mensaje desde otro terminal:

    `./client <PID_DEL_SERVER> "Hola 42"`

### Funcionamiento
- El cliente convierte cada carácter en bits y envía:
  - bit 1 -> `SIGUSR1`
  - bit 0 -> `SIGUSR2`
- El servidor reconstruye bytes y escribe el mensaje al recibir `'\0'`.

### Comandos Make
- `make` : compila todo
- `make clean` : borra objetos
- `make fclean` : borra objetos y binarios
- `make re` : recompila desde cero

## Recursos
En los siguientes artículos podemos ver una explicación sobre la generación y manejo de señales de Linux.

[Console-Linux](https://es.console-linux.com/?p=12707)

[DelftStack](https://www.delftstack.com/es/howto/c/send-signal-to-process-in-c/)

## Uso de IA
Durante la elaboración de este proyecto se ha utilizado GitHub Copilot como apoyo puntual.

La implementación del proyecto, la lógica principal y las decisiones técnicas han sido realizadas por el autor.

## Autor
bconejo- (42 Málaga)