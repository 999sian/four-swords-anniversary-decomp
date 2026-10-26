#pragma once
#include "state.h"
static inline void Screen6_BuildObjects(Screen6Area* base)
{
    func_020a3570(base->id);
    { Screen6Work* work = (Screen6Work*)*(WorkArea* volatile*)&g_work;
      int id = ((volatile Screen6Area*)base)->id[0];
      func_020a6480(id, work->map); }
    { Screen6Work* work = (Screen6Work*)*(WorkArea* volatile*)&g_work;
      int id = ((volatile Screen6Area*)base)->id[1];
      func_020a64c8(id, work->map); }
    { int id = ((volatile Screen6Area*)base)->id[2];
      Screen6Work* work = (Screen6Work*)*(WorkArea* volatile*)&g_work;
      func_020a650c(id, work->map); }
    func_020a6658(base->id[3],((Screen6Work*)g_work)->map);
    func_020a66f0(base->id[4],((Screen6Work*)g_work)->map);
    func_020a6788(base->id[5],((Screen6Work*)g_work)->map);
    func_020a6830(base->id[6],((Screen6Work*)g_work)->map);
}
