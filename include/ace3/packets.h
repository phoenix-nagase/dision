#ifndef ACE3_PACKETS_H
#define ACE3_PACKETS_H

#include "types.h"

/* The game's own form of addPrims: the three address bytes of a tag moved
   with one lwl or swl, the length byte left alone. */
#define getaddr_l(p, t) __asm__ volatile("lwl %0, 2(%1)" : "=r"(t) : "r"(p))
#define setaddr_l(p, t) __asm__ volatile("swl %0, 2(%1)" : : "r"(t), "r"(p) : "memory")
/* SWL preserves the length byte of the existing ordering-table entry. */
#define linkOrderingEntry(p, t) __asm__ volatile("swl %0, 2(%1)" : : "r"(t), "r"(p), "m"(*(p)) : "memory")
#define addPrims_l(ot, p0, p1, t_) \
    { \
        u_long u_; \
        getaddr_l(ot, t_); \
        u_ = (u_long)(p0) << 8; \
        setaddr_l(p1, t_); \
        setaddr_l(ot, u_); \
    }

/* addPrims_l with its own temporary, declared after the shifted address. */
#define addPrims_lu(ot, p0, p1) \
    { \
        u_long u_; \
        u_long t_; \
        getaddr_l(ot, t_); \
        u_ = (u_long)(p0) << 8; \
        setaddr_l(p1, t_); \
        do { setaddr_l(ot, u_); } while (0); /* FAKE(block): a block of its own around the second swl gives retail's scheduling */ \
    }

/* Splice the chain with consecutive partial stores. Both links keep
   their high length bytes, including the OT entry's original length. */
#define linkPacketChainBlock_l(ot, first, last, old) \
    { \
        u_long next_; \
        getaddr_l(ot, old); \
        next_ = (u_long)(first) << 8; \
        __asm__ volatile("swl %1, 2(%0)\n\tswl %3, 2(%2)" \
                         : : "r"(last), "r"(old), "r"(ot), "r"(next_) : "memory"); \
    }

#define linkPacketChain_l(ot, first, last, old) \
    do linkPacketChainBlock_l(ot, first, last, old) while (0)

#endif
