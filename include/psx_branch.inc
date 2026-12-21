# GCC emits b for the unconditional branch in a variable 64-bit shift.
# jpn1 uses bgez zero for this pseudo-instruction. GNU as defaults to
# beq zero,zero. Preserve the label and the original delay slot.
.macro b target
    bgez $zero, \target
.endm
