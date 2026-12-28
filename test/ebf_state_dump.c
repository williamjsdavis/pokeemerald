#include "global.h"
#include "battle.h"
#include "pokemon.h"
#include "random.h"
#include "battle_ai_script_commands.h"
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
    while (*name && i < 80)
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

static void EbfDumpRegions_(void);

void EbfDumpDecisionState(void)
{
    Mgba_LogLabelInt("DECISION", sEbfDecisionCounter++);
    EbfDumpRegions_();
}

void EbfDumpIntroState(void)
{
    Mgba_LogLabelInt("INTRO", 0);
    EbfDumpRegions_();
}

static void EbfDumpRegions_(void)
{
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
    /* Added 2026-12-26 for the M2 turn engine. */
    DUMP(gBattleScripting);
    DUMP(gHitMarker);
    DUMP(gBattleOutcome);
    DUMP(gAbsentBattlerFlags);
    DUMP(gChosenActionByBattler);
    DUMP(gChosenMoveByBattler);
    DUMP(gActionsByTurnOrder);
    DUMP(gBattlerByTurnOrder);
    DUMP(gCurrentTurnActionNumber);
    DUMP(gCurrentActionFuncId);
    DUMP(gCurrMovePos);
    DUMP(gChosenMovePos);
    DUMP(gCurrentMove);
    DUMP(gChosenMove);
    DUMP(gCalledMove);
    DUMP(gBattleMoveDamage);
    DUMP(gHpDealt);
    DUMP(gBideDmg);
    DUMP(gLastUsedItem);
    DUMP(gLastUsedAbility);
    DUMP(gBattlerAttacker);
    DUMP(gBattlerTarget);
    DUMP(gBattlerFainted);
    DUMP(gEffectBattler);
    DUMP(gPotentialItemEffectBattler);
    DUMP(gCritMultiplier);
    DUMP(gMultiHitCounter);
    DUMP(gLastPrintedMoves);
    DUMP(gLastLandedMoves);
    DUMP(gLastHitByType);
    DUMP(gLastResultingMoves);
    DUMP(gLockedMoves);
    DUMP(gLastHitBy);
    DUMP(gMoveResultFlags);
    DUMP(gBideTarget);
    DUMP(gRandomTurnNumber);
    DUMP(gBattleCommunication);
    DUMP(gDynamicBasePower);
    DUMP(gBattleMovePower);
    DUMP(gBattleResults);
    DUMP(gTransformedPersonalities);
    DUMP(gSentPokesToOpponent);
    DUMP(gPlayerPartyCount);
    DUMP(gEnemyPartyCount);
    DUMP(gActiveBattler);
    DUMP(gBattleEnvironment);
    EbfDumpRegion_("gBattleResources.battleScriptsStack", gBattleResources->battleScriptsStack, sizeof(*gBattleResources->battleScriptsStack));
    EbfDumpRegion_("gBattleResources.battleCallbackStack", gBattleResources->battleCallbackStack, sizeof(*gBattleResources->battleCallbackStack));
    EbfDumpRegion_("gBattleResources.ai", gBattleResources->ai, sizeof(*gBattleResources->ai));
    EbfDumpRegion_("gBattleResources.battleHistory", gBattleResources->battleHistory, sizeof(*gBattleResources->battleHistory));
    EbfDumpRegion_("gBattleResources.AI_ScriptsStack", gBattleResources->AI_ScriptsStack, sizeof(*gBattleResources->AI_ScriptsStack));
    /* Decisions in the middle of a battle script (send-out choices,
     * docs/12 S18) need the script position and the main function. */
    DUMP(gBattlescriptCurrInstr);
    DUMP(gBattleMainFunc);
}

#endif /* EBF_RNG_TRACE */
