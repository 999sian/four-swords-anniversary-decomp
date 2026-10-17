/* Kind-0x84 tile patches selected by En_kind84_1 / En_kind84_2.
 * En_spawnKind84 stores 24*Actor_TileBlocked (a Boolean) in byte +0x0b.
 * Index = blocked*24 + (subtype&3)*6; En_patch6 reads six tile IDs.
 * En_patch6 rotates their six cell offsets for each of the four directions.
 * Selector1 means the global state byte +1 equals 1; Other means all other
 * values. Stage2 FlagSet/FlagClear selects actor subtype bit 2.
 * Dimension order is [blocked][direction]. Each patch preserves slot order
 * used by the six explicit func_02021c28 tile writes. */
typedef struct Kind84TilePatch { unsigned short tileId[6]; } Kind84TilePatch;
/* One object keeps the six adjacent branch tables in ROM order. */
typedef struct Kind84TilePatchTables {
    Kind84TilePatch Stage2Selector1FlagClear[2][4];
    Kind84TilePatch Stage2OtherFlagSet[2][4];
    Kind84TilePatch Stage1Other[2][4];
    Kind84TilePatch Stage2OtherFlagClear[2][4];
    Kind84TilePatch Stage1Selector1[2][4];
    Kind84TilePatch Stage2Selector1FlagSet[2][4];
} Kind84TilePatchTables;

#define gKind84TilePatchTables data_020db920
Kind84TilePatchTables gKind84TilePatchTables = {
    /* Stage2Selector1FlagClear */
{
    { /* neighboring tile unblocked */
        { { 794, 795, 796, 812, 813, 814 } },
        { { 881, 867, 883, 869, 885, 871 } },
        { { 833, 834, 835, 821, 822, 823 } },
        { { 842, 858, 844, 860, 846, 862 } },
    },
    { /* neighboring tile blocked */
        { { 890, 891, 892, 812, 813, 814 } },
        { { 881, 945, 883, 947, 885, 949 } },
        { { 833, 834, 835, 911, 912, 913 } },
        { { 926, 858, 928, 860, 930, 862 } },
    },
},
    /* Stage2OtherFlagSet */
{
    { /* neighboring tile unblocked */
        { { 512, 513, 514, 797, 798, 799 } },
        { { 866, 573, 868, 575, 870, 577 } },
        { { 818, 819, 820, 533, 534, 535 } },
        { { 548, 843, 550, 845, 552, 847 } },
    },
    { /* neighboring tile blocked */
        { { 512, 513, 514, 797, 798, 799 } },
        { { 866, 573, 868, 575, 870, 577 } },
        { { 818, 819, 820, 533, 534, 535 } },
        { { 548, 843, 550, 845, 552, 847 } },
    },
},
    /* Stage1Other */
{
    { /* neighboring tile unblocked */
        { { 512, 513, 514, 803, 804, 805 } },
        { { 872, 573, 874, 575, 876, 577 } },
        { { 824, 825, 826, 533, 534, 535 } },
        { { 548, 849, 550, 851, 552, 853 } },
    },
    { /* neighboring tile blocked */
        { { 512, 513, 514, 803, 804, 805 } },
        { { 872, 573, 874, 575, 876, 577 } },
        { { 824, 825, 826, 533, 534, 535 } },
        { { 548, 849, 550, 851, 552, 853 } },
    },
},
    /* Stage2OtherFlagClear */
{
    { /* neighboring tile unblocked */
        { { 512, 513, 514, 812, 813, 814 } },
        { { 881, 573, 883, 575, 885, 577 } },
        { { 833, 834, 835, 533, 534, 535 } },
        { { 548, 858, 550, 860, 552, 862 } },
    },
    { /* neighboring tile blocked */
        { { 512, 513, 514, 812, 813, 814 } },
        { { 881, 573, 883, 575, 885, 577 } },
        { { 833, 834, 835, 533, 534, 535 } },
        { { 548, 858, 550, 860, 552, 862 } },
    },
},
    /* Stage1Selector1 */
{
    { /* neighboring tile unblocked */
        { { 794, 795, 796, 803, 804, 805 } },
        { { 872, 867, 874, 869, 876, 871 } },
        { { 824, 825, 826, 821, 822, 823 } },
        { { 842, 849, 844, 851, 846, 853 } },
    },
    { /* neighboring tile blocked */
        { { 890, 891, 892, 803, 804, 805 } },
        { { 872, 945, 874, 947, 876, 949 } },
        { { 824, 825, 826, 911, 912, 913 } },
        { { 926, 849, 928, 851, 930, 853 } },
    },
},
    /* Stage2Selector1FlagSet */
{
    { /* neighboring tile unblocked */
        { { 794, 795, 796, 797, 798, 799 } },
        { { 866, 867, 868, 869, 870, 871 } },
        { { 818, 819, 820, 821, 822, 823 } },
        { { 842, 843, 844, 845, 846, 847 } },
    },
    { /* neighboring tile blocked */
        { { 890, 891, 892, 797, 798, 799 } },
        { { 866, 945, 868, 947, 870, 949 } },
        { { 818, 819, 820, 911, 912, 913 } },
        { { 926, 843, 928, 845, 930, 847 } },
    },
},
};
