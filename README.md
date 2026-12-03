# Sistema de Turnos — Orquesta Virtual (C++)

**Materia:** Ingeniería de Software I (Analista de Sistemas, 2° año — HILET)  
**Dominio:** Gestión de turnos de audición para una orquesta virtual, vinculando **Músicos / Aspirantes** y **Directores / Evaluadores** mediante asignaciones de fecha, hora y sala virtual.

---

## Diagrama de Clases

```mermaid
classDiagram
    class SistemaOrquesta {
        -Lista~Musico~ musicos
        -Lista~Director~ directores
        -Lista~TurnoAudicion~ turnos
        +cargarDatos() void
        +guardarDatos() void
        +registrarMusico(...) void
        +bajaLogicaMusico(id) void
        +modificarMusico(...) void
        +registrarDirector(...) void
        +bajaDirector(id) void
        +agendarTurno(...) void
        +cancelarTurno(id) void
        +reprogramarTurno(id, fecha) void
    }

    class Musico {
        -int id
        -string nombre
        -string instrumento
        -string nivel
        -bool activo
        +darDeBaja() void
        +reactivar() void
        +operator==(otro) bool
        +toLineaArchivo() string
        +fromLineaArchivo(linea)$ Musico
        +operator<<(os, m)$ ostream
    }

    class Director {
        -int id
        -string nombre
        -string especialidad
        +operator==(otro) bool
        +toLineaArchivo() string
        +fromLineaArchivo(linea)$ Director
        +operator<<(os, d)$ ostream
    }

    class TurnoAudicion {
        -int id
        -int idMusico
        -int idDirector
        -FechaHora fechaHora
        -string salaVirtual
        -string estado
        +cancelar() void
        +reprogramar(nuevaFecha) void
        +operator==(otro) bool
        +toLineaArchivo() string
        +fromLineaArchivo(linea)$ TurnoAudicion
        +operator<<(os, t)$ ostream
    }

    class FechaHora {
        -int dia
        -int mes
        -int anio
        -int hora
        -int minuto
        +esValida(d, m, a, h, min)$ bool
        +operator==(otra) bool
        +operator&lt;(otra) bool
        +operator<<(os, fh)$ ostream
    }

    class Lista~T~ {
        -Nodo~T~* cabeza
        -int cantidad
        +agregar(dato) void
        +obtener(indice) T
        +eliminar(indice) bool
        +limpiar() void
        +operator[](indice) T
    }

    class Nodo~T~ {
        +T dato
        +Nodo~T~* siguiente
    }

    class GestorArchivos~T~ {
        +guardar(ruta, lista)$ void
        +cargar(ruta, lista)$ void
    }

    class InputHelper {
        +leerEntero(prompt, min, max)$ int
        +leerSoloLetras(prompt)$ string
        +leerSalaVirtual(prompt)$ string
        +leerFechaHora()$ FechaHora
        +imprimirMenu(...)$ void
        +imprimirFicha(...)$ void
        +limpiarPantalla()$ void
        +pausar()$ void
    }

    class ExcepcionOrquesta {
        #string mensaje
        +what() char*
    }

    SistemaOrquesta *-- "0..*" Musico
    SistemaOrquesta *-- "0..*" Director
    SistemaOrquesta *-- "0..*" TurnoAudicion
    SistemaOrquesta ..> Lista~T~ : usa
    SistemaOrquesta ..> GestorArchivos~T~ : persiste con
    Lista~T~ *-- "0..*" Nodo~T~
    TurnoAudicion *-- FechaHora
    TurnoAudicion --> Musico : idMusico
    TurnoAudicion --> Director : idDirector
    ExcepcionOrquesta <|-- EntidadNoEncontradaException
    ExcepcionOrquesta <|-- TurnoOcupadoException
    ExcepcionOrquesta <|-- DatoInvalidoException
    ExcepcionOrquesta <|-- ArchivoException
    ExcepcionOrquesta <|-- ReglaNegocioException
```

---

## Decisiones de Diseño

1. **Separación de responsabilidades (`.h` / `.cpp`)**:
   - **Entidades y Objeto de Valor (`include/Musico.h`, `Director.h`, `TurnoAudicion.h`, `FechaHora.h`)**: encapsulan estado, invariantes (como validación gregoriana con años bisiestos en `FechaHora`) y serialización delimitada por `;`.
   - **Controlador (`SistemaOrquesta`)**: centraliza la lógica en memoria, coordina la carga/guardado automático y valida las reglas de negocio: existencia de entidades, restricción de baja lógica para nuevos turnos, control de turnos pendientes al eliminar un director y detección de colisiones horarias para músico y director en turnos activos.
   - **Presentación e Ingreso (`main.cpp`, `InputHelper`)**: separa los submenús de la lógica de negocio, limpia pantalla entre transiciones, dibuja menús/fichas/tablas alineadas y blinda `std::cin` / consola.

2. **Estructura dinámica propia y Templates (`Lista<T>` y `GestorArchivos<T>`)**:
   - Se evitó usar contenedores de la STL (`std::vector` / `std::list`) implementando `Lista<T>` sobre nodos enlazados (`new` / `delete`) con destructor, constructor de copia y `operator=` (Regla de Tres).
   - `GestorArchivos<T>` reutiliza `Lista<T>` mediante templates para persistir cualquier entidad en `data/musicos.txt`, `data/directores.txt` y `data/turnos.txt`.

3. **POO, Sobrecarga de Operadores y Funciones `friend`**:
   - Sobrecarga de `==` en entidades y de `==`, `!=`, `<` en `FechaHora`.
   - Funciones `friend std::ostream& operator<<` en `FechaHora`, `Musico`, `Director` y `TurnoAudicion` para formatear salidas y fichas encuadradas manteniendo privados los atributos.

4. **Manejo de Errores con Excepciones Propias (`Excepciones.h`)**:
   - Jerarquía derivada de `std::exception` (`ExcepcionOrquesta` y sus especializaciones) lanzada desde dominio/estructuras y capturada con `try/catch` en cada submenú para informar al usuario sin abortar la ejecución.

5. **Baja Lógica y Validación Estricta de Entradas**:
   - `Musico` implementa baja lógica (`activo`) y reactivación para preservar la integridad histórica de turnos pasados o cancelados.
   - `InputHelper` valida tipos de datos en alta, edición y consulta: enteros acotados por rango (`ID >= 1`), bloqueo de `Enter` vacío y teclas no numéricas en consola Windows, texto alfabético puro (`leerSoloLetras`), identificador controlado para sala (`leerSalaVirtual`) y validación de respaldo en `SistemaOrquesta`.

---

## Estructura y Compilación

```text
├── include/            # Cabeceras (.h) y templates (Lista.h, GestorArchivos.h)
├── src/                # Implementación de clases (.cpp)
├── data/               # Datos de ejemplo y persistencia (musicos.txt, directores.txt, turnos.txt)
├── main.cpp            # Menú principal y submenús
├── SistemaOrquesta.cbp # Proyecto listo para Code::Blocks
└── Makefile            # Compilación alternativa por línea de comandos
```

- **Code::Blocks**: abrir `SistemaOrquesta.cbp` y presionar **F9** (el proyecto ya configura `-std=c++17`, `-Iinclude`, `-static` y `working_dir="."` para leer `data/`).
- **Línea de comandos**: ejecutar `make` (requiere `g++` con soporte C++17).
