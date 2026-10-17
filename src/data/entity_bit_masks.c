/* Ent_Free masks (slot-1)&31 before loading this32-word table. Actor and
 * script consumers test, set or clear indexed bits in shared/entity flags.
 * Unsigned1u<<index supplies every32-bit one-hot mask, including bit31. */
#define ENTITY_BIT_MASK(index) (1u << (index))
unsigned int g_entSlots[32] = {
    ENTITY_BIT_MASK(0), ENTITY_BIT_MASK(1), ENTITY_BIT_MASK(2), ENTITY_BIT_MASK(3),
    ENTITY_BIT_MASK(4), ENTITY_BIT_MASK(5), ENTITY_BIT_MASK(6), ENTITY_BIT_MASK(7),
    ENTITY_BIT_MASK(8), ENTITY_BIT_MASK(9), ENTITY_BIT_MASK(10), ENTITY_BIT_MASK(11),
    ENTITY_BIT_MASK(12), ENTITY_BIT_MASK(13), ENTITY_BIT_MASK(14), ENTITY_BIT_MASK(15),
    ENTITY_BIT_MASK(16), ENTITY_BIT_MASK(17), ENTITY_BIT_MASK(18), ENTITY_BIT_MASK(19),
    ENTITY_BIT_MASK(20), ENTITY_BIT_MASK(21), ENTITY_BIT_MASK(22), ENTITY_BIT_MASK(23),
    ENTITY_BIT_MASK(24), ENTITY_BIT_MASK(25), ENTITY_BIT_MASK(26), ENTITY_BIT_MASK(27),
    ENTITY_BIT_MASK(28), ENTITY_BIT_MASK(29), ENTITY_BIT_MASK(30), ENTITY_BIT_MASK(31),
};
