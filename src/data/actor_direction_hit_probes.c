/* Ent_Aim writes direction flags&0x18 immediately before Ent_TestHit.
 * The hit consumer shifts flags right1 and reads offsets0,1 then2,3;
 * all four direction values select two signed XY coordinate probes.
 * The consumer adds these to entity X/Y, calls the collision query and
 * selects its quadrant bits from the resulting coordinates. */
typedef struct ActorDirectionHitProbes {
    signed char firstX;
    signed char firstY;
    signed char secondX;
    signed char secondY;
} ActorDirectionHitProbes;
typedef char ActorDirectionHitProbes_size_check[(sizeof(ActorDirectionHitProbes)==4)?1:-1];
ActorDirectionHitProbes data_020cfdfc[4] = {
    { 4, -9, -4, -9 },
    { 9, 4, 9, -4 },
    { 4, 9, -4, 9 },
    { -9, 4, -9, 4 },
};
