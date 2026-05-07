# SSOOIIGLE - Práctica 3 (Sistemas Operativos II)

## 📌 Descripción

Este proyecto implementa un sistema de búsqueda concurrente multiusuario inspirado en un motor de búsqueda.

Cada cliente es representado como un hilo independiente que realiza búsquedas sobre múltiples fuentes (libros).

---

## ⚙️ Características principales

* Creación dinámica de clientes
* Tres tipos de clientes:

  * FREE (limitados)
  * PREMIUM con saldo
  * PREMIUM ilimitado
* Sistema de prioridades 80/20
* Límite de concurrencia (N búsquedas simultáneas)
* Sistema de pago exclusivo
* Búsqueda concurrente en múltiples archivos
* Medición de tiempo por cliente

---

## 🧵 Concurrencia

Se utilizan:

* std::thread
* std::mutex
* std::condition_variable

---

## 🧠 Diseño

El sistema se compone de:

* `Client`: representa un usuario
* `SearchEngine`: controla acceso y concurrencia
* `Buscador`: realiza la búsqueda
* `PaymentSystem`: gestiona pagos

---

## ▶️ Compilación

```bash
make
```

---

## ▶️ Ejecución

```bash
./buscador
```

---

## 📊 Evaluación

Se han implementado todos los requisitos de la autoevaluación:

* ✔ Concurrencia entre clientes
* ✔ Sistema de prioridades
* ✔ Control de saldo
* ✔ Sistema de pago exclusivo
* ✔ Búsqueda en múltiples fuentes
* ✔ Control de errores y excepciones
* ✔ Modularidad y diseño orientado a objetos

---

## 👩‍💻 Autores

Marta Roiloa Garcia
Sergio Alcaide Nieto
