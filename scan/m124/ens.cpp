// ens.cpp -- statistics over many start words of the blank run's kind.
//   ens SEED MINUTES DECADES NBASE < base words (one per line): first run and one random later long run changed; run to first*10^DECADES trips
#define LIB
#include "grp124.cpp"
#include <random>
#include <chrono>
#include <iostream>
#include <cmath>
int main(int c, char **v) { std::mt19937_64 rng(atoi(v[1])); double mins = atof(v[2]), dec = atof(v[3]); std::vector<W> base; std::string l;
  while (std::getline(std::cin, l)) { l.erase(std::remove(l.begin(), l.end(), ' '), l.end()); base.push_back(parse(l.c_str())); }
  auto t0 = std::chrono::steady_clock::now(); long runs = 0, halts = 0, a10 = 0, a62 = 0, a22 = 0, ae = 0, re = 0, r62 = 0, r22 = 0; evprint = 0;
  while (std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count() < 60 * mins) {
    W w = base[rng() % base.size()]; size_t z = w.size() - 2;                 // token after the leading 5
    double sz = 0; for (auto &t : w) if (t.v < 0 && t.v != END) sz += (double)t.r * (double)t.k + (double)t.k;
    w[z].r += (long)(rng() % (unsigned long)(2 * (long)w[z].r)) ; for (int j = 0; j < 3; j++) { size_t y = z - rng() % std::min<size_t>(z, 12); if (w[y].v < 0 && w[y].v != END && w[y].r > 8) w[y].r += (long)(rng() % 9) - 4; }
    W o(w.rbegin(), w.rend() - 1), w1; w1.push_back({END, 0, 1}); prepend(w1, o); W st = w1;      // normal form again
    halted = false; n10 = n62 = n22 = neven = 0; trips = (N)(sz * pow(10, dec)); feed(w1, {INIT, 0, 0}, trips, nullptr, 0);
    runs++; a10 += n10; a62 += n62; a22 += n22; ae += neven; re += neven > 0; r62 += n62 > 0; r22 += n22 > 0;
    if (halted || n22 || n62) { halts += halted; printf("%s even %ld 62 %ld 22 %ld near trip %s of %s : %s\n", halted ? "HALTED" : "event", neven, n62, n22, str(evtrip).c_str(), str(trips).c_str(), show(st).c_str()); fflush(stdout); } }
  printf("TOTAL runs %ld decades %.1f each: halts %ld ; '1 0' %ld ; even pairs %ld in %ld runs ; '6 2' %ld in %ld runs ; '2 2' %ld in %ld runs\n", runs, dec, halts, a10, ae, re, a62, r62, a22, r22); }
