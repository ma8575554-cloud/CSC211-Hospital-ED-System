# Hospital Emergency Department - Synthetic Rules

## 1. Severity Scale (1 = Most Critical)
| Severity | Meaning | Waiting Threshold (minutes) |
|---|---|---|
| 1 | Critical | 5 |
| 2 | Severe | 15 |
| 3 | Moderate | 30 |
| 4 | Mild | 60 |
| 5 | Minor | 120 |

## 2. Treatment Types
- T_GENERAL: General treatment
- T_CARDIAC: Cardiac (heart/chest)
- T_TRAUMA: Trauma (accident/injury)
- T_NEURO: Neuro (brain)
- T_ISOLATION: Infectious disease

## 3. Doctor Capabilities
| Doctor ID | Capability | Can Treat |
|---|---|---|
| D1, D2 | General | T_GENERAL, T_ISOLATION |
| D3 | Cardiac Specialist | T_CARDIAC, T_GENERAL (fallback) |
| D4 | Trauma Specialist | T_TRAUMA, T_GENERAL (fallback) |
| D5 | Neuro Specialist | T_NEURO, T_GENERAL (fallback) |

## 4. Room Capabilities
| Room ID | Type | Can Support |
|---|---|---|
| R1, R2 | General Room | T_GENERAL |
| R3 | ICU Room | T_CARDIAC, T_NEURO |
| R4 | Trauma Room | T_TRAUMA |
| R5 | Isolation Room | T_ISOLATION |

## 5. Treatment Duration (Synthetic)
| Severity | Duration (minutes) |
|---|---|
| 1 | 30 |
| 2 | 20 |
| 3 | 15 |
| 4 | 10 |
| 5 | 5 |

## 6. Hard Constraints
- Severity 1 is most critical.
- Never double-book a doctor or room.
- Never allocate incompatible resources.
- Treatment is non-preemptive (cannot be interrupted).
- Mitigate starvation where capacity permits.
- Do not promise bounded waits under overload; report excessive waits.

## 7. Priority Score Formula (Proposed)
Lower score = treated earlier.

score = severity * 100 + (waiting_time / threshold) * 20

If waiting_time > threshold:
    score = score - 30  (starvation mitigation boost)

## 8. Compatibility Rule
A patient can be treated ONLY IF a compatible doctor AND a compatible room are BOTH free at the same time (joint allocation).