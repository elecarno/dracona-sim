#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// faction tag characters: A-Z, 0-9, . - _ [] () {} & ^ ' <>
// total: 50 characters, thus 125000 possible factions

const int MAX_POP = 8096;

const char *FACTIONS[] = {
    "SNC", "NDR", "RGU",
    "ETC", "FHC", "DHP", "FSA"
};

struct Pop {
    int id;
    char *faction;
    int age;
    char *job;
};

int main() {
    srand((unsigned)time(NULL));

    int i = 0;
    while (i < MAX_POP) {
        int age = rand() % 116;

        int fac_size = sizeof(FACTIONS) / sizeof(FACTIONS[0]);
        int fac_idx = rand() % fac_size;

        struct Pop newPop = {
            i,
            FACTIONS[fac_idx],
            age,
            "speng"
        };

        printf("pop %d [%s]:\nage: %d\njob: %s\n\n", 
            newPop.id, 
            newPop.faction,
            newPop.age,
            newPop.job
        );
        i++;
    }

    return 0;
}