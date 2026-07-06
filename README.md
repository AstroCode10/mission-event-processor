# Mission Event Processor

A high-performance, memory-safe telemetry data management pipeline built in modern **C++20**. This system parses, deduplicates, chronologically sorts, and prioritizes critical system events dynamically, utilizing non-owning abstractions (`std::reference_wrapper`) to eliminate unnecessary memory allocation overhead.

---

## Features

* **Data Deduplication:** Filters out duplicate tracking records on-the-fly using a high-performance hash set (`std::unordered_set`).
* **Chronological Sorting:** Organizes the mission timeline sequentially via efficient standard sorting algorithms.
* **Zero-Copy Filtering:** Implements an abstract predicate filter utilizing `std::reference_wrapper` to query any attribute without duplicating data or relying on unsafe raw pointers.
* **Prioritized Alerting:** Automatically ranks critical errors by urgency using a customized heap structure (`std::priority_queue`).

---

## Telemetry Data Format

The pipeline expects data to be pipe-delimited (`|`) matching the structural blueprint below:

| Index | Field Name | Description | Example |
| :--- | :--- | :--- | :--- |
| **0** | `Timestamp` | Integer string tracking Unix epoch or mission time | `102` |
| **1** | `Event_Id` | Unique alpha-numeric tracking identifier | `E_ID_03` |
| **2** | `Type` | High-level subsystem category | `THERMAL` |
| **3** | `Severity` | Alert status level | `CRITICAL` |
| **4** | `Message` | Detailed status payload or system log | `Overheating hazard` |

---

## Project Structure

* `Event.h` — Object definition wrapping vector storage allocations and telemetry mappings.
* `Event.cpp` — Class method implementations and data parsers.
* `main.cpp` — Ingestion driver, generic algorithms, and pipeline orchestrator.

---

## Compilation & Usage

This project utilizes advanced C++20 features (such as `.contains()` for associative containers). Ensure your compiler toolchain is up to date before compiling.

### Linux / macOS / MinGW
```bash
g++ -std=c++20 main.cpp Event.cpp -o mission_event_processor
./mission_event_processor
```

### Windows (MSVC)

1. Open the directory within Visual Studio.
2. Ensure the language standard property is configured to ISO C++20 Standard (/std:c++20).
3. Compile and execute using the Local Windows Debugger.

## Sample Output

When executed with valid telemetry logs, the processor generates clean, structured console outputs tracking the timeline lifecycle:

```
--- 1. FULL DEDUPLICATED & SORTED TIMELINE ---
Time: 100 | ID: E_ID_01 | Type: THERMAL | Severity: INFO | Msg: Temp nominal
Time: 101 | ID: E_ID_04 | Type: NAV | Severity: INFO | Msg: Course locked
Time: 102 | ID: E_ID_03 | Type: THERMAL | Severity: CRITICAL | Msg: Overheating hazard

--- 2. FILTERED EVENTS (TYPE: THERMAL) ---
Time: 100 | Msg: Temp nominal
Time: 102 | Msg: Overheating hazard

--- 3. CRITICAL ALERTS FROM PRIORITY QUEUE ---
[ALERT] Time: 102 | Severity: CRITICAL | Msg: Overheating hazard
[ALERT] Time: 105 | Severity: CRITICAL | Msg: Pitch deviation
```

## License

This project is open-source and available under the MIT License.