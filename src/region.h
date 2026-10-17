#ifndef REGION_H
#define REGION_H

#if defined(REGION_USA)
#define REGW(pal, usa, jpn) usa
#elif defined(REGION_JPN)
#define REGW(pal, usa, jpn) jpn
#else
#define REGW(pal, usa, jpn) pal
#endif

#endif
