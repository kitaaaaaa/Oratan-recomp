// Process settings that keep the game at full speed on laptops.

#pragma once

namespace oratan {

// Tells Windows not to power-throttle this process: no EcoQoS (efficiency
// cores, lower clocks) and timer resolution requests kept. Logs the result.
void ApplyProcessPerformanceSettings();

}  // namespace oratan
