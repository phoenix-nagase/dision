#ifndef OVL2_GROUND_COMMANDS_H
#define OVL2_GROUND_COMMANDS_H

/* Only opcode 1 reads the signed frame argument. The other handlers
 * are no-argument functions. The array view preserves the PSX call. */
typedef union {
    struct {
        void (*empty)(void);
        void (*create)(int);
        void (*remaining[8])(void);
    } steps;
    void (*dispatch[10])(short);
} GroundCommandSteps;

extern GroundCommandSteps groundCommandSteps;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(GroundCommandSteps) == 0x28, "ten ground commands");
#endif

#endif
