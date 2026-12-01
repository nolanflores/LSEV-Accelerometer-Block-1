#include "config.h"
#include "filter.h"


void filterReset(LowPass3& f){
    f.x = f.y = f.z = 0.0f;
    f.seeded = false;
}


void filterUpdate(LowPass3& f, float ax, float ay, float az){
    if(!f.seeded){
        f.x = ax;
        f.y = ay;
        f.z = az;
        f.seeded = true;
        return;
    }
    f.x += ALPHA * (ax - f.x);
    f.y += ALPHA * (ay - f.y);
    f.z += ALPHA * (az - f.z);
}
