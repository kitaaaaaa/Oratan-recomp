// Process settings that keep the game at full speed on laptops, and the D3D
// GPU waits that give the CPU back while they spin.

#include "performance.h"

#include <rex/cvar.h>
#include <rex/hook.h>
#include <rex/logging.h>

#include "generated/default/oratan_init.h"

#include <thread>

#ifdef _WIN32
#include <windows.h>
#endif

// Older SDK headers lack this flag (Windows 11).
#ifndef PROCESS_POWER_THROTTLING_IGNORE_TIMER_RESOLUTION
#define PROCESS_POWER_THROTTLING_IGNORE_TIMER_RESOLUTION 0x4
#endif

namespace oratan {

void ApplyProcessPerformanceSettings() {
#ifdef _WIN32
  PROCESS_POWER_THROTTLING_STATE state{};
  state.Version = PROCESS_POWER_THROTTLING_CURRENT_VERSION;
  // Control both behaviours and turn both off.
  state.ControlMask =
      PROCESS_POWER_THROTTLING_EXECUTION_SPEED | PROCESS_POWER_THROTTLING_IGNORE_TIMER_RESOLUTION;
  state.StateMask = 0;
  if (SetProcessInformation(GetCurrentProcess(), ProcessPowerThrottling, &state, sizeof(state))) {
    REXLOG_INFO("power throttling: off (no EcoQoS, timer resolution kept)");
    return;
  }
  // Windows 10 does not know the timer resolution flag and refuses the whole call.
  state.ControlMask = PROCESS_POWER_THROTTLING_EXECUTION_SPEED;
  if (SetProcessInformation(GetCurrentProcess(), ProcessPowerThrottling, &state, sizeof(state))) {
    REXLOG_INFO("power throttling: off (no EcoQoS)");
    return;
  }
  // Windows 10 before 1709 has no power throttling and refuses the call.
  REXLOG_INFO("power throttling: not changed (error {})", GetLastError());
#endif
}

void ApplyRendererDefaults() {
  // The D3D12 backend submits its command list to the GPU every time the
  // game's ring buffer runs empty. Loading (character select above all)
  // waits for the GPU thousands of times a second, so that meant thousands of
  // driver submissions a second, each costing the game time while it waits;
  // on laptops a submission costs much more. Submitting at the frame's end
  // (and whenever the game reads GPU results) loads character select about
  // 2.4 times faster, with battle unchanged. A value from the config file or
  // the command line still wins.
  constexpr const char* kSubmit = "d3d12_submit_on_primary_buffer_end";
  if (rex::cvar::GetFlagSource(kSubmit) != rex::cvar::Source::kDefault) return;
  if (rex::cvar::SetFlagByName(kSubmit, "false")) {
    REXLOG_INFO("renderer: submitting GPU work per frame ({}=false)", kSubmit);
  }
}

}  // namespace oratan

// The D3D runtime waits for the GPU (ring buffer space at present, and
// block-until-idle) by spinning on values the GPU command thread writes. The
// Xbox 360 code tells its hardware thread to step aside while spinning (thread
// priority hints the recompiler drops), so on the PC the spin holds a whole
// core while the command thread it waits for does the work. On laptops, where
// all cores share one power budget and some cores are slow efficiency cores,
// that core is better given back. Both spins now yield the CPU between checks;
// what they wait for is unchanged.

// One step of the GPU wait loop (sub_822D43C0 calls it until the GPU catches up).
REX_HOOK_RAW(sub_822D22C8) {
  __imp__sub_822D22C8(ctx, base);
  std::this_thread::yield();
}

// Block until the GPU is idle: queue WAIT_UNTIL, kick the ring buffer, then wait
// for the interrupt handler to clear device+11012. Same code as the game's,
// with a yield in the final wait loop.
REX_HOOK_RAW(sub_822D4F58) {
  uint32_t ea{};
  ctx.r12.u64 = ctx.lr;
  REX_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
  REX_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
  ea = -96 + ctx.r1.u32;
  REX_STORE_U32(ea, ctx.r1.u32);
  ctx.r1.u32 = ea;
  ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 56);
  ctx.r31.u64 = ctx.r3.u64;
  ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 48);
  ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
  if (ctx.cr6.gt) {
    ctx.lr = 0x822D4F80;
    sub_822D4CB0(ctx, base);
    ctx.r11.u64 = ctx.r3.u64;
  }
  ctx.r10.s64 = 1480;   // type-0 packet: WAIT_UNTIL (0x5C8)
  ctx.r9.s64 = 131072;  // wait for idle
  ea = 4 + ctx.r11.u32;
  REX_STORE_U32(ea, ctx.r10.u32);
  ctx.r11.u32 = ea;
  ctx.r7.s64 = 0;
  ctx.r6.s64 = 0;
  ctx.r5.s64 = 4;
  ctx.r3.u64 = ctx.r31.u64;
  ea = 4 + ctx.r11.u32;
  REX_STORE_U32(ea, ctx.r9.u32);
  ctx.r11.u32 = ea;
  ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 10908);
  REX_STORE_U32(ctx.r31.u32 + 48, ctx.r11.u32);
  ctx.lr = 0x822D4FB0;
  sub_822D43C0(ctx, base);
  for (;;) {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 11012);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (ctx.cr6.eq) break;
    std::this_thread::yield();
  }
  ctx.r1.s64 = ctx.r1.s64 + 96;
  ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 + -8);
  ctx.lr = ctx.r12.u64;
  ctx.r31.u64 = REX_LOAD_U64(ctx.r1.u32 + -16);
}
