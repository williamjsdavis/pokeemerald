#include "global.h"
#include "battle.h"
#include "pokemon.h"
#include "random.h"
#include "test/test_log.h"
#include "test/ebf_state_dump.h"

#if EBF_RNG_TRACE

static u32 sEbfDecisionCounter = 0;

static const char sHexDigits[] = "0123456789abcdef";

/* One line: DUMP=<name>:<offset>:<hex of up to 64 bytes>. */
static void EbfDumpLine_(const char *name, u32 offset, const u8 *bytes, u32 len)
{
    s32 i = 0;
    u32 k;
    const char *prefix = "DUMP=";
    while (*prefix)
        MGBA_LOG_REG_DEBUG_STRING[i++] = *prefix++;
    while (*name && i < 40)
        MGBA_LOG_REG_DEBUG_STRING[i++] = *name++;
    MGBA_LOG_REG_DEBUG_STRING[i++] = ':';
    i = Mgba_LogPutIntAt_(i, offset);
    MGBA_LOG_REG_DEBUG_STRING[i++] = ':';
    for (k = 0; k < len && i < 253; k++)
    {
        MGBA_LOG_REG_DEBUG_STRING[i++] = sHexDigits[bytes[k] >> 4];
        MGBA_LOG_REG_DEBUG_STRING[i++] = sHexDigits[bytes[k] & 0xF];
    }
    MGBA_LOG_REG_DEBUG_STRING[i] = '\0';
    MGBA_LOG_REG_DEBUG_FLAGS = MGBA_LOG_INFO | 0x100;
}

static void EbfDumpRegion_(const char *name, const void *ptr, u32 size)
{
    const u8 *bytes = ptr;
    u32 off;
    for (off = 0; off < size; off += 64)
        EbfDumpLine_(name, off, bytes + off, (size - off) < 64 ? (size - off) : 64);
}

#define DUMP(var) EbfDumpRegion_(#var, &(var), sizeof(var))

void EbfDumpDecisionState(void)
{
    Mgba_LogLabelInt("DECISION", sEbfDecisionCounter++);
    DUMP(gRngValue);
    DUMP(gBattleTypeFlags);
    DUMP(gBattlersCount);
    DUMP(gBattlerPositions);
    DUMP(gBattlerPartyIndexes);
    DUMP(gBattleMons);
    DUMP(gPlayerParty);
    DUMP(gEnemyParty);
    DUMP(gBattleWeather);
    DUMP(gWishFutureKnock);
    DUMP(gSideStatuses);
    DUMP(gSideTimers);
    DUMP(gStatuses3);
    DUMP(gDisableStructs);
    DUMP(gProtectStructs);
    DUMP(gSpecialStatuses);
    DUMP(gLastMoves);
    EbfDumpRegion_("gBattleStruct", gBattleStruct, sizeof(*gBattleStruct));
    EbfDumpRegion_("gBattleResources.flags", gBattleResources->flags, sizeof(*gBattleResources->flags));
}

#endif /* EBF_RNG_TRACE */
