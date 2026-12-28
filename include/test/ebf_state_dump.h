#ifndef GUARD_EBF_STATE_DUMP_H
#define GUARD_EBF_STATE_DUMP_H

/*
 * ebf-ai: battle-state dump for lockstep tests of the fast simulator
 * (docs/20 § 4 in the parent repo). Only in RNG-trace builds
 * (`gmake test EBF_RNG_TRACE=1`); callers guard with
 * `#if TESTING && EBF_RNG_TRACE`, so the default test ROM is unchanged.
 *
 * At every player move decision, logs
 *     DECISION=<n>
 *     DUMP=<name>:<offset>:<hex bytes>      (64 bytes per line)
 * for the battle globals the simulator mirrors. Parsed by
 * ebf_ai.lockstep in the parent repo.
 */
void EbfDumpDecisionState(void);

/*
 * Once per battle, at the first call of TryDoEventsBeforeFirstTurn (the
 * end of the intro, before the switch-in abilities), logs
 *     INTRO=0
 * followed by the same DUMP= lines.
 */
void EbfDumpIntroState(void);

#endif // GUARD_EBF_STATE_DUMP_H
