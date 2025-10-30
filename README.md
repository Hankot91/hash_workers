
# Búsqueda de Hash Multihilo en C

🧑‍💻 **Autor:** Andres Camilo Vanegas Pachon-160004621
🎓 Parcial 2 - Sistemas distrinuidos  
📍 Universidad de los lllanos

---

## Descripción

Este proyecto implementa un **buscador de hash paralelo** en lenguaje **C**, utilizando **pthreads** para dividir el espacio de búsqueda de combinaciones posibles.

El programa toma un texto base desde un archivo `archivo.txt` que contiene un patrón con signos de interrogación (`?`), los cuales serán reemplazados por letras minúsculas (`a`–`z`).  
Cada combinación se evalúa mediante una **función hash**, y los **workers** (hilos) buscan coincidencias según una condición específica (por ejemplo, que el hash termine con cierto número de ceros).

---

## Requisitos

- 🧠 **Compilador:** GCC  
- 🧵 **Biblioteca:** pthreads  
- 💻 **Sistemas compatibles:** Windows, Linux o macOS  
- 📄 Archivo `archivo.txt`

---

## Estructura del proyecto


proyecto_hash/
├── main.c
├── worker.c
├── worker.h
├── hash_utils.c
├── hash_utils.h
├── texto.txt
└── README.md

---

## Compilación

Ejecuta en la terminal:

```bash
gcc main.c worker.c hash_utils.c -lpthread -o hash_workers
```

---

## 🚀 Ejecución

Ejemplo con **4 hilos**:

```bash
./hash_workers 4
```

---

## 📄 Ejemplo de salida

```
Texto base: El código secreto es ?????? y debe generar el hash correcto.

Hash base: 1117337332

Fragmento de longitud: 6 (total combinaciones: 308915776)
Buscando hash que termine con 4 ceros...

✅ Worker 3 encontró coincidencia:
   Texto: El código secreto es kkkkue y debe generar el hash correcto.

   Hash: 2129320000

🔚 Búsqueda finalizada.
```

---

## 💡 Notas

* Cada `?` en el texto base representa un carácter que será reemplazado por letras del alfabeto (`a`–`z`).
* El número de hilos se pasa como argumento al ejecutar el programa.
* La condición del hash (por ejemplo, terminar en cierto número de ceros) puede modificar pasando como argunmento al ejecutar el programa.
* Se recomienda utilizar textos pequeños al inicio para pruebas, ya que el número de combinaciones crece exponencialmente.

---

## 🧾 Licencia

Este proyecto se desarrolla con fines **académicos y educativos**.
Puedes modificarlo y utilizarlo libremente citando al autor.

---
