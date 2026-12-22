# C++ Module 00

Introducción a la Programación Orientada a Objetos en **C++98**: *namespaces*, clases, funciones miembro, flujos de entrada/salida (`iostream`), listas de inicialización, `static` y `const`.

---

## Reglas críticas del módulo

* **Compilación:** Compila siempre con `c++` y las *flags* `-Wall -Wextra -Werror -std=c++98`.
* **Nota 0 automática:**
  * Prohibido usar `*printf()`, `*alloc()`, `free()`, librerías externas (C++11+ o Boost).
  * Prohibido poner implementaciones de funciones dentro de archivos `.hpp` (salvo *templates*).
  * Todas las cabeceras deben incluir sus propias dependencias y llevar *include guards* (`#ifndef` / `#define` / `#endif`).
* **Nota -42 automática:**
  * Prohibido usar `using namespace <nombre>` (usa siempre `std::`).
  * Prohibido usar la palabra clave `friend`.
  * Prohibido usar la STL (`vector`, `list`, `map`, `<algorithm>`, etc.) hasta los módulos 08 y 09.
* **Estilo y convenciones:** Ya no hay Norminette. Las clases van en `UpperCamelCase` y sus archivos deben llevar el mismo nombre (`Contact.hpp`, `Contact.cpp`, `PhoneBook.hpp`, `PhoneBook.cpp`).
* **Forma Canónica Ortodoxa:** Solo es obligatoria a partir del Module 02.

---

## Estructura de entrega

Asegúrate de ejecutar `make fclean` en todas las carpetas y **no subir** ejecutables, archivos `.o` ni el archivo `.log` de `ex02`.

* **`ex00/`:** `Makefile`, `megaphone.cpp`
* **`ex01/`:** `Makefile`, `main.cpp`, `Contact.hpp`, `Contact.cpp`, `PhoneBook.hpp`, `PhoneBook.cpp`
* **`ex02/`:** `Makefile`, `Account.cpp`, `Account.hpp`, `tests.cpp`

---

## Ejercicios

### `ex00` — Megaphone
Convierte a mayúsculas los argumentos recibidos por línea de comandos y los imprime por salida estándar (concatenados sin espacios extra). Sin argumentos, imprime el mensaje de ruido por defecto.

```bash
cd ex00 && make
./megaphone "shhhhh... I think the students are asleep..."
./megaphone Damnit "! " "Sorry students, I thought this thing was off."
./megaphone
./megaphone ""
```

**Puntos clave para la evaluación:**
* Uso de `std::string::size_type` para evitar *warnings* de comparación con signo/sin signo.
* Doble `static_cast`: `static_cast<unsigned char>(c)` antes de `std::toupper` para evitar comportamiento indefinido, y `static_cast<char>(...)` para que `std::cout` imprima caracteres y no códigos ASCII.

---

### `ex01` — My Awesome PhoneBook
Agenda telefónica en consola que almacena hasta **8 contactos** sin asignación dinámica (`new`/`malloc` prohibidos). Al añadir el 9.º contacto se sobrescribe automáticamente el más antiguo mediante índice circular (`_nextIndex = (_nextIndex + 1) % 8`).

```bash
cd ex01 && make
./phonebook
```

**Comandos aceptados:**
* **`ADD`:** Pide los 5 campos (`first name`, `last name`, `nickname`, `phone number`, `darkest secret`). No permite campos vacíos ni solo con espacios/tabuladores.
* **`SEARCH`:** Muestra la tabla en 4 columnas de 10 caracteres alineadas a la derecha (`<iomanip>`), separadas por `|` y truncadas a 9 caracteres + `.` si exceden 10. Después pide el índice para mostrar los 5 campos completos.
* **`EXIT`:** Cierra el programa. Cualquier otro comando se ignora.

**Pruebas rápidas automatizadas:**
```bash
# SEARCH en vacío y comandos inválidos
printf "SEARCH\nadd\nhola\n\nEXIT\n" | ./phonebook

# Campos vacíos y solo con espacios en ADD
printf "ADD\n\n   \n\t\nJuan\nPerez\nJP\n123456\nSecreto\nSEARCH\n0\nEXIT\n" | ./phonebook

# Truncado (>10 caracteres) y alineación
printf "ADD\nMaximiliano\nDeLaConcepcion\nSuperApodo123\n600111222\nUn secreto muy largo\nSEARCH\n0\nEXIT\n" | ./phonebook

# Índices erróneos y fuera de rango
printf "ADD\nAna\nLopez\nAni\n600000000\nNinguno\nSEARCH\nabc\nSEARCH\n-1\nSEARCH\n5\nSEARCH\n\nSEARCH\n0\nEXIT\n" | ./phonebook

# Regla del 9.º contacto (sobrescribe al 1.º)
(
  for i in 1 2 3 4 5 6 7 8 9; do
    printf "ADD\nNombre%d\nApellido%d\nNick%d\n111%d\nSecreto%d\n" "$i" "$i" "$i" "$i" "$i"
  done
  printf "SEARCH\n0\nEXIT\n"
) | ./phonebook

# Control de Ctrl+D (EOF)
printf "" | ./phonebook
printf "ADD\nCarlos\n" | ./phonebook
```

**Puntos clave para la evaluación:**
* Encapsulación (`private` para atributos y métodos auxiliares; `public` para la interfaz).
* Diferencia entre parámetro `const std::string&` (evita copias) y `const` al final de un método (solo lectura).
* Lectura segura con `std::getline` y comprobación de `std::cin.eof()` para evitar bucles infinitos.

---

### `ex02` — The Job Of Your Dreams *(opcional)*
Reconstrucción de `Account.cpp` a partir de `Account.hpp`, `tests.cpp` y el archivo `.log` de referencia.

```bash
cd ex02 && make
./account
```

**Comparación con el archivo `.log`:**
```bash
diff <(cut -d' ' -f2- 19920104_091532.log) <(./account | cut -d' ' -f2-)
```
*(Si solo hay diferencias en el orden inverso de los destructores `closed` del `7` al `0`, es válido según el enunciado).*

**Puntos clave para la evaluación:**
* Atributos `static` declarados en `.hpp` y definidos/inicializados fuera de la clase en `.cpp`.
* Métodos `static` sin acceso al puntero `this`.
* Listas de inicialización en constructores.
* Formato de marca de tiempo `[YYYYMMDD_HHMMSS] ` con `<ctime>` (`std::time`, `std::localtime`, `std::strftime`).

---

## Limpieza antes de subir a Git

```bash
make -C ex00 fclean
make -C ex01 fclean
make -C ex02 fclean
git status
```