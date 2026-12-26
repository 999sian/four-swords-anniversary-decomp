#ifndef C6D_SOLVER_STEP_H
#define C6D_SOLVER_STEP_H

// Distance between one record (rebased by its accumulated offset) and the one before it.
// (A template: the header is included before the file defines its point and record views.)
template <class P, class R>
inline int SolverStepDistance(const R* r, const R* q)
{
    P p0 = {0, 0, 0};
    p0.x = r->x / 16 - (r->ax << 4);
    p0.y = r->y / 16 - (r->ay << 4);
    P p1 = {0, 0, 0};
    p1.x = q->x / 16;
    p1.y = q->y / 16;
    return func_02012bc0(&p0, &p1);
}

// Ring index of the record before `i` (the solver keeps 128 records).
inline int SolverPrevIndex(int i)
{
    return ((i + 127) % 128) & 0xff;
}

#endif
