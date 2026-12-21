#include "branding.h"
#include "debug_tools.h"
#include "dual_monitor.h"
#include "relaunch.h"
#include <iostream>

namespace oratan {
void ShowError(const std::string& message) { std::cerr << message << '\n'; }

// Windows-only optional integrations are unavailable on macOS.
bool LaunchNewInstance(const RelaunchArgs&) { return false; }
void AttachDualMonitorWindow(rex::ui::Window*) {}
bool ApplyDualMonitorWindow(bool) { return false; }
bool DualMonitorActive() { return false; }
void ToggleDualMonitorWindowed() {}
bool DualMonitorSavedFullscreen() { return false; }
void DumpGuestImageIfRequested(rex::Runtime*) {}
void SaveSnapshot(const uint8_t*, const std::string&) {}
void InstallCrashReport() {}
void CaptureIfRequested(const uint8_t*) {}
void WriteMemoryExcerptIfRequested(const uint8_t*) {}
bool WriteMemoryExcerpt(const uint8_t*) { return false; }
void CheckWatches(const uint8_t*, uint32_t) {}
}
