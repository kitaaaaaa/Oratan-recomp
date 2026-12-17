// Process settings that keep the game at full speed on laptops.

#pragma once

namespace oratan {

// Tells Windows not to power-throttle this process: no EcoQoS (efficiency
// cores, lower clocks) and timer resolution requests kept. Logs the result.
void ApplyProcessPerformanceSettings();

// Renderer settings that cost little on a desktop and a lot on a laptop. Each
// only replaces the built-in default: the config file and command line win.
void ApplyRendererDefaults();

}  // namespace oratan
