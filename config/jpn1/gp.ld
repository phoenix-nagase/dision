/* The boot program's small-data anchor: crt0 loads $gp with this value, and
 * the link needs it to resolve the split assembly's %gp_rel references. The
 * other programs' is in their yaml's gp_value, which splat writes into their
 * linker scripts. */
_gp = 0x80194F40;
