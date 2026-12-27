// fr.cpp -- f fronts (phases 3, 1, 3 1, 1 1) in a list with random small runs and groups; n usual arrivals W2 until all are gone.
//   fr SEED MINUTES f G tail : gaps 0..G copies, tail 1 = many touching walls at the end
#define LIB
#include "grp124.cpp"
#include <random>
#include <chrono>
static int D[20];
int main(int c, char **v) { std::mt19937_64 g(atoi(v[1])); double mins = atof(v[2]); int f = atoi(v[3]), Gp = atoi(v[4]), tail = atoi(v[5]); evprint = 0;
  auto t0 = std::chrono::steady_clock::now(); long runs = 0, halts = 0, r10 = 0, re = 0, r62 = 0, r22 = 0; std::string ex, exh; auto R = [&](int n) { return (int)(g() % n); };
  while (runs % 64 || std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count() < 60 * mins) {
    W o; lit(o, 3 + R(2)); { int d = 1 + R(12); for (int i = f; i >= 0; i--) { D[i] = d; d = 4 * d + R(9) - 4; if (d < 0) d = 0; } } 
    auto runsl = [&](int maxn) { int n = R(maxn + 1); int m = R(4) ? (2 << R(5)) - 2 + (R(3) ? 0 : R(3) - 1) : R(40); if (m < 0) m = 0; for (int i = 0; i < n; i++) { add(o, {A, R(6) ? m : R(m + 2), 1}); add(o, {G, 0, 1}); } };
    for (int i = 0; i < f; i++) { if (i) { add(o, {A, D[i], 1}); } else add(o, {A, R(20), 1}); switch (R(4)) { case 0: lit(o, 3); break; case 1: lit(o, 1); break; case 2: lit(o, 3); lit(o, 1); break; default: lit(o, 1); lit(o, 1); } }
    add(o, {A, D[f], 1}); if (R(2)) runsl(3); if (tail) add(o, {G, 0, 1 + R(300)}); add(o, {A, 1 + R(3), 1}); lit(o, 1);
    W w; prepend(w, o); std::string s0 = show(w); halted = false; n10 = n62 = n22 = neven = 0; feed(w, W2, 1000000000LL, nullptr, 1);
    runs++; r10 += n10 > 0; re += neven > 0; r62 += n62 > 0; r22 += n22 > 0; if (halted) { halts++; exh = s0; } if (n22 && ex.empty()) ex = s0; }
  printf("fronts %d gaps<=%d tail %d : words %ld ; '1 0' %.2e ; even pair %.2e ; '6 2' %ld ; '2 2' %ld ; HALT %ld %s %s\n", f, Gp, tail, runs, r10 / (double)runs, re / (double)runs, r62, r22, halts, ex.c_str(), exh.c_str()); }
