#include <stdio.h>

// counts
int c_planets = 0;

struct Planet {
    int id;
    char name[16];
    int radius; // in meters
    float grav; // gravity in g
    int pop;    // population
};

int main() {
    struct Planet pVenture = {
        c_planets,
        "Venture",
        120000,
        1.0,
        280000
    };

    c_planets++;
    
    printf("%d: %s", pVenture.id, pVenture.name);
    return 0;
}