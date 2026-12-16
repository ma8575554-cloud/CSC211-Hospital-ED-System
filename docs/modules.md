# CSC211 Project - Module Distribution (4 Members)

## Project: Hospital Emergency Department Patient Flow System

### Member 1 (M1) - Patient Manager
- **Files:** `src/patient_manager.h`, `src/patient_manager.cpp`
- **Responsibilities:**
  - Patient add/remove from waiting list
  - Priority score calculation (severity + waiting time)
  - Priority update on patient deterioration
  - Excessive waiting detection (starvation mitigation)
  - Patient lookup by ID
- **Data Structures:**
  - Priority Queue (Binary Min-Heap) - for extracting highest-priority patient
  - Hash Table (unordered_map) - for O(1) patient lookup by ID

### Member 2 (M2) - Resource Manager
- **Files:** `src/resource_manager.h`, `src/resource_manager.cpp`
- **Responsibilities:**
  - Maintain doctors and rooms data
  - Track availability (free/busy)
  - Capability matching (compatible doctor/room for treatment type)
  - Resource release on treatment completion
  - Resource availability changes (e.g., room unavailable)
- **Data Structures:**
  - Linked List / Vector (list of doctors/rooms)
  - Hash Table (unordered_map) - for O(1) lookup by ID

### Member 3 (M3) - Allocation Engine (Core)
- **Files:** `src/allocation_engine.h`, `src/allocation_engine.cpp`
- **Responsibilities:**
  - Joint allocation: select best feasible patient + compatible doctor + compatible room
  - Compatibility checking (patient treatment requirement vs doctor/room capability)
  - Handle mandatory complex scenario (critical patient with unavailable specialist, general doctor free, deteriorating patient, room unavailable, long-waiting low-severity patients)
  - Release resources on treatment completion
- **Data Structures:**
  - Graph (compatibility) / BST (priority-sorted search) / Priority structures
  - Interacts with Patient Manager and Resource Manager

### Member 4 (M4) - Simulation & Evaluation Engine
- **Files:** `src/simulation_engine.h`, `src/simulation_engine.cpp`
- **Responsibilities:**
  - Event sequence execution (arrivals, deteriorations, completions, resource changes)
  - Metrics calculation: average/max waiting time, critical response time, doctor/room utilization, patients exceeding threshold
  - Alternative strategy (FIFO or severity-only) implementation for comparison
  - Generate test outputs and comparison reports
- **Data Structures:**
  - Queue (event queue)
  - Sorting/aggregation for metrics

## Integration
- `src/main.cpp` - Entry point: loads dataset, runs simulation, prints metrics, runs comparison.
- All modules share `src/types.h`.

## Note
- Each member must be able to independently explain their module, design choices, alternatives, complexity, test results, and integration.
- Each member must have Git commits as evidence of actual work.