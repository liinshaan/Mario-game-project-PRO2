/**
 * @file colors.hh
 * @brief Definició de colors utilitzats en el projecte.
 */
#ifndef COLORS_HH
#define COLORS_HH
#include <cstdint>

namespace pro2 {
    
/**
 * @enum Colors
 *
 * Enumeració de colors amb els colors utilitzats en el projecte.
 */
 typedef uint32_t Color;

const Color black = 0x00000000;
const Color red = 0x00ff0000;
const Color green = 0x0000ff00;
const Color blue = 0x000000ff;
const Color yellow = 0x00ffff00;
const Color magenta = 0x00ff00ff;
const Color cyan = 0x0000ffff;
const Color white = 0x00ffffff;
const Color orange = 0x00ffa500;
const Color intense_red = 0xa20000;
const Color cloud_blue = 0x58C3EC;
const Color mountain_green = 0x43b71a; 
const Color pipes_green = 0x03aa00; 
const Color pipes_green2 = 0x84d312; 

const int _ = -1;
const int r = pro2::red;
const int s = 0xecc49b;
const int b = 0x5e6ddc;
const int y = pro2::yellow;
const int h = pro2::black;
const int g = 0xaaaaaa;
const int m = 0x8d573c;
const int v = pro2::green;
const int w = white;   
const int c = cloud_blue;  
const int i = intense_red;
const int p = mountain_green;
const int o = orange;  
const int q = pipes_green;
const int f = pipes_green2;
const int u = 0xff9201;
const int n = 0xd74410;
const int k = 0x7c0700;
const int t = 0xffeb3e;  
const int l = 0xfcbf0a; 

const int ñ = 0xa2522b;
const int e = 0x8800d7;
const int j = 0xd516e7;

}

#endif