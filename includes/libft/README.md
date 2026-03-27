<div align="center">

# Libft

**Mi primera librería**

(Primer proyecto del common core de 42)

</div>

**Resumen:** Este proyecto consiste en programar una librería en C.
Tu librería tendrá un montón de funciones de propósito general en las que se apoyarán tus programas.

Versión: 16.6

### Funciones de libc

Las funciones tienen los mismos prototipos e implementan los mismos comportamientos que las funciones originales, tal y como las describe el _man_.

> Algunas funciones tienen en sus prototipos la palabra “_restrict_”. Esta palabra forma parte del estándar de c99. Por lo tanto, está prohibido incluirla en tus propios prototipos.

Se implementan las siguientes funciones originales. No requieren de funciones autorizadas:

  - isalpha
  - isdigit
  - isalnum
  - isascii
  - isprint
  - strlen
  - memset
  - bzero
  - memcpy
  - memmove
  - strlcpy
  - strlcat
  - toupper
  - tolower
  - strchr
  - strrchr
  - strncmp
  - memchr
  - memcmp
  - strnstr
  - atoi

Para implementar estas otras dos funciones, se utilizará malloc():

  - calloc
  - strdup

### Funciones adicionales

En esta segunda parte se desarrolla un conjunto de funciones que, o no son parte de la librería _libc_, o lo son pero de una forma distinta.

| Nombre de la función      | ft_substr                                                                                                              |
| ------------------------- | ---------------------------------------------------------------------------------------------------------------------- |
| **Prototipo**             | _char *ft_substr(char const *s, unsigned int start, size_t len);_                                                      |
| **Parámetros**            | **s**: La string desde la que crear la substring. **start**: El índice del caracter en ’s’ desde el que empezar la substring. **len**: La longitud máxima de la substring. |
| **Valor devuelto**        | La substring resultante. **NULL** si falla la reserva de memoria.                                                      |
| **Funciones autorizadas** | _malloc_                                                                                                               |
| **Descripción**           | Reserva (con _malloc(3)_) y devuelve una substring de la string ’_s_’. La substring empieza desde el índice ’_start_’ y tiene una longitud máxima ’_len_’.                 |

---

| Nombre de la función      | ft_strjoin                                                                                              |
| ------------------------- | ------------------------------------------------------------------------------------------------------- |
| **Prototipo**             | _char *ft_strjoin(char const *s1, char const *s2);_                                                     |
| **Parámetros**            | **s1**: La primera string. **s2**: La string a añadir a ’_s1_’.                                         |
| **Valor devuelto**        | La nueva string. **NULL** si falla la reserva de memoria.                                               |
| **Funciones autorizadas** | _malloc_                                                                                                |
| **Descripción**           | Reserva (con _malloc(3)_) y devuelve una nueva string, formada por la concatenación de ’_s1_’ y ’_s2_’. |

---

| Nombre de la función      | ft_strtrim                                                                                              |
| ------------------------- | ------------------------------------------------------------------------------------------------------- |
| **Prototipo**             | _char *ft_strtrim(char const *s1, char const *set);_                                                    |
| **Parámetros**            | **s1**: La string que debe ser recortada. **set**: Los caracteres a eliminar de la string.              |
| **Valor devuelto**        | La string recortada. **NULL** si falla la reserva de memoria.                                           |
| **Funciones autorizadas** | _malloc_                                                                                                |
| **Descripción**           | Elimina todos los caracteres de la string ’set’ desde el principio y desde el final de ’s1’, hasta encontrar un caracter no perteneciente a ’set’. La string resultante se devuelve con una reserva de malloc(3) |

---

| Nombre de la función      | ft_split                                                                                                |
| ------------------------- | ------------------------------------------------------------------------------------------------------- |
| **Prototipo**             | _char **ft_split(char const *s, char c);_                                                               |
| **Parámetros**            | **s**: La string a separar. **c**: El caracter delimitador.                                             |
| **Valor devuelto**        | El array de nuevas strings resultante de la separación. **NULL** si falla la reserva de memoria.        |
| **Funciones autorizadas** | _malloc, free_                                                                                          |
| **Descripción**           | Reserva (utilizando malloc(3)) un array de strings resultante de separar la string ’_s_’ en substrings utilizando el caracter ’_c_’ como delimitador. El array debe terminar con un puntero **NULL**. |

---

| Nombre de la función      | ft_itoa                                                                                                |
| ------------------------- | ------------------------------------------------------------------------------------------------------- |
| **Prototipo**             | _char *ft_itoa(int n);_                                                                                 |
| **Parámetros**            | **n**: el entero a convertir.                                                                           |
| **Valor devuelto**        | La string que represente el número. **NULL** si falla la reserva de memoria.                            |
| **Funciones autorizadas** | _malloc_                                                                                                |
| **Descripción**           | Utilizando _malloc(3)_, genera una string que represente el valor entero recibido como argumento. Los números negativos tienen que gestionarse. |

---

| Nombre de la función      | ft_strmapi                                                                                              |
| ------------------------- | ------------------------------------------------------------------------------------------------------- |
| **Prototipo**             | _char *ft_strmapi(char const *s, char (*f)(unsigned int, char));_                                       |
| **Parámetros**            | **s**: La string que iterar. **f**: La función a aplicar sobre cada carácter.                           |
| **Valor devuelto**        | La string creada tras el correcto uso de ’**f**’ sobre cada carácter. **NULL** si falla la reserva de memoria.   |
| **Funciones autorizadas** | _malloc_                                                                                                |
| **Descripción**           | Aplica la función ’**f**’ a cada carácter de la cadena ’**s**’, pasando su índice como primer argumento y el propio carácter como segundo argumento. Se crea una nueva cadena (utilizando _malloc(3)_) para recoger los resultados de las sucesivas aplicaciones de ’**f**’. |

---

| Nombre de la función      | ft_striteri                                                                                             |
| ------------------------- | ------------------------------------------------------------------------------------------------------- |
| **Prototipo**             | _void ft_striteri(char *s, void (*f)(unsigned int, char*));_                                            |
| **Parámetros**            | **s**: La string que iterar. **f**: La función a aplicar sobre cada carácter.                           |
| **Valor devuelto**        | La string creada tras el correcto uso de ’**f**’ sobre cada carácter. **NULL** si falla la reserva de memoria.   |
| **Funciones autorizadas** | Ninguna                                                                                                |
| **Descripción**           | A cada carácter de la string ’**s**’, aplica la función ’**f**’ dando como parámetros el índice de cada carácter dentro de ’**s**’ y la dirección del propio carácter, que podrá modificarse si es necesario. |

---

| Nombre de la función      | ft_putchar_fd                                                                                           |
| ------------------------- | ------------------------------------------------------------------------------------------------------- |
| **Prototipo**             | _void ft_putchar_fd(char c, int fd);_                                                                   |
| **Parámetros**            | **c**: El carácter a enviar. **fd**: El file descriptor sobre el que escribir.                          |
| **Valor devuelto**        | Nada.                                                                                                   |
| **Funciones autorizadas** | _write_                                                                                                 |
| **Descripción**           | Envía el carácter ’**c**’ al file descriptor especificado.                                              |

---

| Nombre de la función      | ft_putstr_fd                                                                                            |
| ------------------------- | ------------------------------------------------------------------------------------------------------- |
| **Prototipo**             | _void ft_putstr_fd(char *s, int fd);_                                                                   |
| **Parámetros**            | **c**: La string a enviar. **fd**: El file descriptor sobre el que escribir.                            |
| **Valor devuelto**        | Nada.                                                                                                   |
| **Funciones autorizadas** | _write_                                                                                                 |
| **Descripción**           | Envía el string ’**s**’ al file descriptor especificado.                                                |

---

| Nombre de la función      | ft_putendl_fd                                                                                           |
| ------------------------- | ------------------------------------------------------------------------------------------------------- |
| **Prototipo**             | _void ft_putendl_fd(char *s, int fd);_                                                                  |
| **Parámetros**            | **c**: La string a enviar. **fd**: El file descriptor sobre el que escribir.                            |
| **Valor devuelto**        | Nada.                                                                                                   |
| **Funciones autorizadas** | _write_                                                                                                 |
| **Descripción**           | Envía el string ’**s**’ al file descriptor dado, seguido de un salto de línea.                          |

---

| Nombre de la función      | ft_putnbr_fd                                                                                            |
| ------------------------- | ------------------------------------------------------------------------------------------------------- |
| **Prototipo**             | _void ft_putnbr_fd(int n, int fd);_                                                                     |
| **Parámetros**            | **n**: El número a enviar. **fd**: El file descriptor sobre el que escribir.                            |
| **Valor devuelto**        | Nada.                                                                                                   |
| **Funciones autorizadas** | _write_                                                                                                 |
| **Descripción**           | Envía el número ’**n**’ al file descriptor dado.                                                        |

---

### Parte bonus

Funciones para manipulación de listas.

Se añade la declaración de la siguiente estructura:

```C
typedef struct  s_list
{
  void            *content;
  struct s_list   *next;
}                 t_list;
```

Los miembros de esta estructura son:

- **content**: la información contenida por el nodo.
- **void***: permite guardar cualquier tipo de información.
- **next**: la dirección del siguiente nodo, o **NULL** si es el último.


| Nombre de la función      | ft_lstnew                                                                                               |
| ------------------------- | ------------------------------------------------------------------------------------------------------- |
| **Prototipo**             | _t_list *ft_lstnew(void *content);_                                                                     |
| **Parámetros**            | **content**: el contenido con el que crear el nodo.                                                     |
| **Valor devuelto**        | El nuevo nodo.                                                                                          |
| **Funciones autorizadas** | _malloc_                                                                                                |
| **Descripción**           | Crea un nuevo nodo utilizando _malloc(3)_. La variable miembro ’**content**’ se inicializa con el contenido del parámetro ’**content**’. La variable
’**next**’, con **NULL**.      |

---

| Nombre de la función      | ft_lstadd_front                                                                                         |
| ------------------------- | ------------------------------------------------------------------------------------------------------- |
| **Prototipo**             | _void ft_lstadd_front(t_list **lst, t_list *new);_                                                      |
| **Parámetros**            | **lst**: la dirección de un puntero al primer nodo de una lista. **new**: un puntero al nodo que añadir al principio de la lista.     |
| **Valor devuelto**        | Nada.                                                                                                   |
| **Funciones autorizadas** | Ninguna                                                                                                 |
| **Descripción**           | Añade el nodo ’**new**’ al principio de la lista ’**lst**’.                                             |

---

| Nombre de la función      | ft_lstsize                                                                                              |
| ------------------------- | ------------------------------------------------------------------------------------------------------- |
| **Prototipo**             | _int ft_lstsize(t_list *lst);_                                                                          |
| **Parámetros**            | **lst**: el principio de la lista.                                                                      |
| **Valor devuelto**        | La longitud de la lista.                                                                                |
| **Funciones autorizadas** | Ninguna                                                                                                 |
| **Descripción**           | Cuenta el número de nodos de una lista.                                                                 |

---

| Nombre de la función      | ft_lstlast                                                                                              |
| ------------------------- | ------------------------------------------------------------------------------------------------------- |
| **Prototipo**             | _t_list *ft_lstlast(t_list *lst);_                                                                      |
| **Parámetros**            | **lst**: el principio de la lista.                                                                      |
| **Valor devuelto**        | Último nodo de la lista.                                                                                |
| **Funciones autorizadas** | Ninguna                                                                                                 |
| **Descripción**           | Devuelve el último nodo de la lista.                                                                    |

---

| Nombre de la función      | ft_lstadd_back                                                                                          |
| ------------------------- | ------------------------------------------------------------------------------------------------------- |
| **Prototipo**             | _void ft_lstadd_back(t_list **lst, t_list *new);_                                                       |
| **Parámetros**            | **lst**: el puntero al primer nodo de una lista. **new**: el puntero a un nodo que añadir a la lista.   |
| **Valor devuelto**        | Nada.                                                                                                   |
| **Funciones autorizadas** | Ninguna                                                                                                 |
| **Descripción**           | Añade el nodo ’**new**’ al final de la lista ’**lst**’.                                                 |

---

| Nombre de la función      | ft_lstdelone                                                                                            |
| ------------------------- | ------------------------------------------------------------------------------------------------------- |
| **Prototipo**             | _void ft_lstdelone(t_list *lst, void (*del)(void *));_                                                  |
| **Parámetros**            | **lst**: el nodo a liberar. **del**: un puntero a la función utilizada para liberar el contenido del nodo.  |
| **Valor devuelto**        | Nada.                                                                                                   |
| **Funciones autorizadas** | _free_                                                                                                  |
| **Descripción**           | Toma como parámetro un nodo ’**lst**’ y libera la memoria del contenido utilizando la función ’**del**’ dada como parámetro, además de liberar el nodo. La memoria de ’**next**’ no debe liberarse.    |

---

| Nombre de la función      | ft_lstclear                                                                                             |
| ------------------------- | ------------------------------------------------------------------------------------------------------- |
| **Prototipo**             | _void ft_lstclear(t_list **lst, void (*del)(void *));_                                                  |
| **Parámetros**            | **lst**: la dirección de un puntero a un nodo. **del**: un puntero a función utilizado para eliminar el contenido de un nodo.  |
| **Valor devuelto**        | Nada.                                                                                                   |
| **Funciones autorizadas** | _free_                                                                                                  |
| **Descripción**           | Elimina y libera el nodo ’**lst**’ dado y todos los consecutivos de ese nodo, utilizando la función ’**del**’ y _free(3)_. Al final, el puntero a la lista debe ser **NULL**.    |

---

| Nombre de la función      | ft_lstiter                                                                                              |
| ------------------------- | ------------------------------------------------------------------------------------------------------- |
| **Prototipo**             | _void ft_lstiter(t_list *lst, void (*f)(void *));_                                                      |
| **Parámetros**            | **lst**: un puntero al primer nodo. **f**: un puntero a la función que utilizará cada nodo.             |
| **Valor devuelto**        | Nada.                                                                                                   |
| **Funciones autorizadas** | Ninguna                                                                                                 |
| **Descripción**           | Itera la lista ’**lst**’ y aplica la función ’**f**’ en el contenido de cada nodo.                      |

---

| Nombre de la función      | ft_lstmap                                                                                               |
| ------------------------- | ------------------------------------------------------------------------------------------------------- |
| **Prototipo**             | _t_list *ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *));_                              |
| **Parámetros**            | **lst**: un puntero a un nodo. **f**: la dirección de un puntero a una función usada en la iteración de cada elemento de la lista. **del**: un puntero a función utilizado para eliminar el contenido de un nodo, si es necesario.                                                   |
| **Valor devuelto**        | La nueva lista. **NULL** si falla la reserva de memoria.                                                |
| **Funciones autorizadas** | _malloc, free_                                                                                          |
| **Descripción**           | Itera la lista ’**lst**’ y aplica la función ’**f**’ al contenido de cada nodo. Crea una lista resultante de la aplicación correcta y sucesiva de la función ’**f**’ sobre cada nodo. La función ’**del**’ se utiliza para eliminar el contenido de un nodo, si hace falta.                |























