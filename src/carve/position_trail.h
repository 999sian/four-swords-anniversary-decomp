#pragma once
// Names for the trail of an object's past positions (Solver and Record in c6d_02099f5c.cpp), a ring of the
// last 128 different ones:
//   oldest, newest   index of the ring's ends; `previous` follows `oldest`
//   active           how many points it holds
//   distance         length of the trail in pixels, 20.12 fixed point
//   accumulatedX/Y   how far the object was carried since the newest point, 24.8 fixed point; each point
//                    keeps the amount it was reached with
// A point's `first` and `second` are x and y in 16.16 fixed point.
// RecV is a point too, addressed from the start of the trail.

enum { TRAIL_POINTS = 128, TRAIL_POINT_SIZE = 24 };

// Between the fixed-point formats
#define TRAIL_CARRY_TO_POS(carry)   ((carry) << 8)      // 24.8 -> 16.16
#define TRAIL_CARRY_TO_FX32(carry)  ((carry) << 4)      // 24.8 -> 20.12
#define TRAIL_POS_TO_FX32(pos)      ((pos) / 16)        // 16.16 -> 20.12

#define TrailPoint_Set       func_02099fd8      // (point, x, y, kind, value, carriedX, carriedY)
#define TrailPoint_Differs   func_0209a008      // (point, x, y)
#define VEC_Distance         func_02012bc0      // (a, b)
