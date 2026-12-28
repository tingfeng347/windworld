#pragma once
#include "crane.hpp"
#include "lotus.hpp"
#include "koi.hpp"
#include "windray.hpp"

namespace windfigures {
inline void model(){
    Scope fine({X*16,Y*16,Z*16});
    hoops();
    if(region==0)crane();
    if(region==1)lotus();
    if(region==2)fish::koi();
    if(region==3)kite::ray();
}
}
