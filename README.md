# Multi-Source-Capacitated-Facility-Location-Problem-with-Customer-Incompatibilities-MS-CFLP-CI-

Implementación y evaluación experimental de algoritmos constructivos, metaheurísticas basadas en búsquedas por entornos y aprendizaje por refuerzo para resolver el **Multi-Source Capacitated Facility Location Problem with Customer Incompatibilities (MS-CFLP-CI)**.

Proyecto desarrollado para la asignatura de **Diseño y Análisis de Algoritmos** del Grado en Ingeniería Informática (Universidad de La Laguna, curso 2025-2026).

---

## Descripción del Problema

El **MS-CFLP-CI** es una variante **NP-dificil** del problema clásico de localización de instalaciones capacitadas, con aplicación directa en logística y gestión de residuos. El objetivo es decidir simultáneamente:

1. **Localización de instalaciones:** Qué subconjunto de instalaciones potenciales abrir, asumiendo su coste fijo de apertura ($f_j$) y respetando su capacidad máxima ($s_j$).
2. **Asignación de flujo (*Multi-source*):** Qué fracción de la demanda ($d_i$) de cada cliente se satisface desde cada instalación abierta para minimizar el coste total (apertura + transporte).

El problema incorpora dos restricciones clave:
* **Multi-suministro:** Un mismo cliente puede ser abastecido de forma fraccionada por múltiples instalaciones abiertas.
* **Incompatibilidades entre clientes:** Existen pares de clientes que no pueden ser atendidos por la misma instalación, lo que convierte incluso el subproblema de asignación en NP-dificil.

---

## Algoritmos Implementados

* **Algoritmo Constructivo Voraz (Greedy):** Selección inicial de instalaciones por coste fijo con holgura para incompatibilidades y asignación voraz de clientes por coste unitario de transporte.
* **GRASP (Greedy Randomized Adaptive Search Procedure):** Fase constructiva aleatorizada y adaptativa mediante Lista Restringida de Candidatos (LRC), combinada con fase de mejora por búsqueda local.
* **Operadores de Entorno (Búsquedas Locales):**
  * `Shift` (Reinserción de demanda entre instalaciones).
  * `Swap-Clientes` (Intercambio de asignaciones entre dos clientes).
  * `Swap-Instalaciones` (Cierre de una instalación activa y apertura de una inactiva con reasignación).
  * `Eliminación de Incompatibilidad` (Reubicación de clientes conflictivos en plantas de alto coste).
* **RVND (Random Variable Neighborhood Descent):** Exploración sistemática y aleatoria de las distintas estructuras de vecindad.
* **GVNS (General Variable Neighborhood Search):** Perturbación mediante reinserción de clientes y fase de mejora guiada por un VND.

---

## Tecnologías y Herramientas

* **Lenguaje:** `C++`
* **Documentación:** Memoria técnica y análisis experimental redactados en **LaTeX**.

---

## Compilación y Ejecución

```bash
# Clonar el repositorio
git clone https://github.com/saullorenzoarmas4/Multi-Source-Capacitated-Facility-Location-Problem-with-Customer-Incompatibilities-MS-CFLP-CI-.git
cd Multi-Source-Capacitated-Facility-Location-Problem-with-Customer-Incompatibilities-MS-CFLP-CI-

# Compilar
make

# Ejecutar sobre una instancia de ejemplo
./p05_MS_CFLP_CI  
```

---

## Referencias

* Gjergji, I., et al. (2025). *Large Neighborhood Search for Capacitated Facility Location with Customer Incompatibilities*. GECCO '25, Association for Computing Machinery, pp. 213–221. DOI: `10.1145/3712256.3726355`.

---

## Autor

**Saúl Lorenzo Armas** — Estudiante de Ingeniería Informática, Universidad de La Laguna.
