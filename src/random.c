#include "global.h"
#include "random.h"

/*
 * ebf-ai: optional RNG trace for lockstep testing of the fast simulator
 * (docs/20 in the parent repo). Build with `gmake test EBF_RNG_TRACE=1`.
 * Each call logs RNG=<caller>:<new state>:<call count>, where <caller> is
 * the return address (LR) of the call, so Python can map it to a function
 * through the ELF symbol table. Off by default: the default test ROM and
 * every recorded analysis are unaffected.
 */
#if TESTING && EBF_RNG_TRACE
#include "test/test_log.h"
#endif

EWRAM_DATA static u8 sUnknown = 0;
EWRAM_DATA static u32 sRandCount = 0;

// IWRAM common
COMMON_DATA u32 gRngValue = 0;
COMMON_DATA u32 gRng2Value = 0;

u16 Random(void)
{
    gRngValue = ISO_RANDOMIZE1(gRngValue);
    sRandCount++;
#if TESTING && EBF_RNG_TRACE
    Mgba_LogLabel3Int("RNG", (u32)__builtin_return_address(0), gRngValue, sRandCount);
#endif
    return gRngValue >> 16;
}

void SeedRng(u16 seed)
{
    gRngValue = seed;
    sUnknown = 0;
}

void SeedRng2(u16 seed)
{
    gRng2Value = seed;
}

u16 Random2(void)
{
    gRng2Value = ISO_RANDOMIZE1(gRng2Value);
#if TESTING && EBF_RNG_TRACE
    Mgba_LogLabel3Int("RNG2", (u32)__builtin_return_address(0), gRng2Value, 0);
#endif
    return gRng2Value >> 16;
}
