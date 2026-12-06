#ifndef METER_H
#define METER_H

namespace nk {

class Meter {
public:
    
    static constexpr float length_m = 1.0f;
    static void draw(float x, float y, float z);
    static bool verify(float measured_m, float real_m, float tolerance_m = 0.02f);
};

}

#endif 
