#ifndef ARM7_NETWORK_CONFIG_H
#define ARM7_NETWORK_CONFIG_H

typedef struct Arm7NetworkConfig {
    int arena;
    int heap;
    unsigned int priority;
    unsigned int receiver_priority;
    unsigned int clock;
} Arm7NetworkConfig;

#endif
