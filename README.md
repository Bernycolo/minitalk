_Este proyecto ha sido creado como parte del currículo de 42 por bconejo-._

## Descripción
El propósito de este proyecto es crear un pequeño programa de intercambio de datos utilizando señales UNIX.

## Instrucciones


## Recursos



# minitalk

Proyecto de 42 para comunicar procesos usando señales UNIX (`SIGUSR1` y `SIGUSR2`).

## Objetivo
Enviar un mensaje desde `client` a `server` bit a bit usando señales.

## Compilación
make

Genera dos ejecutables:
- `server`
- `client`

## Uso

1. Lanzar el servidor:
./server

2. Copiar el PID que muestra el servidor y enviar mensaje desde otro terminal:
./client <PID_DEL_SERVER> "Hola 42"

## Funcionamiento
- El cliente convierte cada carácter en bits y envía:
  - bit 1 -> `SIGUSR1`
  - bit 0 -> `SIGUSR2`
- El servidor reconstruye bytes y escribe el mensaje al recibir `'\0'`.

## Comandos Make
- `make` : compila todo
- `make clean` : borra objetos
- `make fclean` : borra objetos y binarios
- `make re` : recompila desde cero

## Autor
bconejo- (42 Málaga)