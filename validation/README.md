# Validation record

Original 2024 footage is historical evidence, not validation of replacement software.

## Completed local checks
- Five target-selection unit tests.
- Python source syntax and dashboard JavaScript syntax.
- Embedded dashboard matches standalone HTML.
- Relative README links and ZIP integrity.

## Pending tests (record actual result, date and operator)

| Test | Acceptance criterion | Status |
|---|---|---|
| Arduino compile | Both sketches compile for intended boards and dependencies | Pending |
| Browser simulation | No network commands in simulation; controls and telemetry render | Pending |
| Boot/reset | Driver enable remains low until explicitly armed | Pending |
| Electrical inspection | Safe GPIO voltages, fused supplies, cutoff, common ground | Pending |
| HX711 | Known masses measured correctly; invalid or stale readings disarm | Pending |
| Ultrasonic | Near obstacle and missing echo disarm | Pending |
| Capacity | Threshold crossing disarms | Pending |
| Command timeout | Loss of command stream disables motors; measure actual latency | Pending |
| Camera loss | Target commands cease; controller stops | Pending |
| Manual/auto | Correct direction, mode transition and no unexpected restart | Pending |
| Physical cutoff | Removes motor power regardless of software | Pending |
| Mechanical bench | Guarded conveyor, correct polarity, no jams or unsafe current | Pending |
| Flotation | Stable with incremental loads, adequate freeboard, no leaks | Pending |

Start with motor power physically disconnected. Do not treat nominal software thresholds as measured safety guarantees. Do not operate in natural water or around wildlife without further assessment. The vibration concept is disabled and unvalidated.
