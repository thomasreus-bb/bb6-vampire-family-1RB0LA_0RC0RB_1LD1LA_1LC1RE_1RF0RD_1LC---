// grp124.cpp -- own group-level exact run of the trip map of no. 124 (1RB1RA_1RC0RE_0RD1LE_0LE---_1LF0LC_0RA1LC).
// Tokens: entry v ; A(r) = (1 3)^r not followed by a wall ; G(r,k) = ((1 3)^r 1 4)^k = k equal runs of r, each with its wall.
// Every "1 3" / "1 4" is folded, so the form is unique (and is compared with a plain simulation in chk2.py).
//  LEMMA 1 (pass)  the usual arrival W2 (a 1 just read, pending value 2) crosses "u 1", u = 3 or 4, unchanged and is W2 again.
//  JUMP 1          a prefix that ends inside a long run / long group and returns after `per` arrivals with counts changed by constants (checked twice).
//  JUMP 2          a front "3" in front of G(r,k): if  u 3 G(r,2) 1  --per arrivals W2-->  d  u 3 G(r,1) 1  with only W2 departures, repeat k-2 times.
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>
#include <algorithm>
#ifdef BIG
#include <gmpxx.h>
typedef mpz_class N;
static std::string str(const N &x) { return x.get_str(); }
static N parseN(const std::string &s) { return N(s); }
#else
typedef __int128 N;
static std::string str(N x) { if (x < 0) return "-" + str(-x); std::string s; do { s += char('0' + (int)(x % 10)); x /= 10; } while (x); return std::string(s.rbegin(), s.rend()); }
static N parseN(const std::string &s) { N m = 0; for (char c : s) m = 10 * m + (c - '0'); return m; }
#endif
enum { A = -1, G = -2, END = -3 };
struct T { int v; N r, k; };
static T L(int v) { return {v, 0, 1}; }
typedef std::vector<T> W;                       // back() = leftmost
enum { INIT, WW, SS, Z1, Z2, KK };
struct S { int k, p, x; bool operator==(const S &o) const { return k == o.k && p == o.p && x == o.x; } };
static const S W2 = {WW, 2, 0};
static const int MARGIN = 6, KEEP = 4, LONG = 14, MAXPER = 16;
static bool halted = false, flag = false, stop = false; static int quiet = 0;
static long litcap = 1L << 60, lits = 0, jumps = 0, jumps2 = 0, loopD = 0; static N trips = 0, evtrip = 0;
static long n10 = 0, n22 = 0, n62 = 0, neven = 0, evprint = 100;
static std::string show(const W &w, size_t most = 1000000) {
  std::string s; for (size_t i = w.size(); i-- > 0 && most--;) { const T &t = w[i];
    if (t.v == END) break; if (t.v == A) s += "[" + str(t.r) + "]"; else if (t.v == G) s += "(" + str(t.r) + (t.k > 1 ? "x" + str(t.k) : "") + ")"; else s += std::to_string(t.v) + " "; }
  return s; }
// append to a left-to-right list
static void add(W &o, T t) {
  if (t.v == A && t.r == 0) return; if (t.v == G && t.k == 0) return;
  if ((t.v == 3 || t.v == 4) && !o.empty() && o.back().v == 1) { o.pop_back(); if (t.v == 3) t = {A, 1, 1}; else t = {G, 0, 1}; }
  if (!o.empty() && o.back().v == A) {
    if (t.v == A) { o.back().r += t.r; return; }
    if (t.v == G) { T f = {G, o.back().r + t.r, 1}; o.pop_back(); add(o, f); add(o, {G, t.r, t.k - 1}); return; } }
  if (t.v == G && !o.empty() && o.back().v == G && o.back().r == t.r) { o.back().k += t.k; return; }
  o.push_back(t); }
static void lit(W &o, int v) { add(o, L(v)); }
static void front1(W &w, T t) {
  if (t.v == A && t.r == 0) return; if (t.v == G && t.k == 0) return;
  if (t.v == 1 && !w.empty() && (w.back().v == 3 || w.back().v == 4)) { int u = w.back().v; w.pop_back(); if (u == 3) t = {A, 1, 1}; else t = {G, 0, 1}; }
  if (t.v == A && !w.empty() && w.back().v == A) { w.back().r += t.r; return; }
  if (t.v == A && !w.empty() && w.back().v == G) { T g = w.back(); w.pop_back(); front1(w, {G, g.r, g.k - 1}); front1(w, {G, g.r + t.r, 1}); return; }
  if (t.v == G && !w.empty() && w.back().v == G && w.back().r == t.r) { w.back().k += t.k; return; }
  w.push_back(t); }
static void prepend(W &w, const W &o) { for (size_t i = o.size(); i-- > 0;) front1(w, o[i]); }
static int emit(W &o, int x, int p) {
  if (x == 1) return p + 3;
  if (x % 2 == 0) { lit(o, 1 + p); for (int i = 1; i < x / 2; i++) lit(o, 1); }
  else { lit(o, 2 + p); for (int i = 0; i < (x - 3) / 2; i++) lit(o, 1); }
  return 2; }
static S rd(S s, int a, W &o) {
  switch (s.k) {
    case INIT: return {SS, 0, a};
    case WW: return {SS, s.p, a + 1};
    case SS:
      if (a == 1) { int q = emit(o, s.x, s.p); return {WW, q, 0}; }
      if (a >= 2) { int q = emit(o, s.x, s.p); lit(o, 1 + q); lit(o, a - 2); return {KK, 0, 0}; }
      return {Z1, s.p, s.x};
    case Z1:
      if (a >= 1) { emit(o, s.x + 3, s.p); lit(o, a); return {KK, 0, 0}; }
      return {Z2, s.p, s.x};
    case Z2:
      if (a >= 1) { halted = true; return {KK, 0, 0}; }
      { int q = emit(o, s.x + 1, s.p); lit(o, 1 + q); return {KK, 0, 0}; }
  }
  abort(); }
static long evmask = 0; static bool evword = false; static int curdepth = 0;
static void note(long &c, const char *s) { flag = true; if (quiet) return; c++; evmask |= (&c == &n10 ? 1 : &c == &n62 ? 2 : &c == &n22 ? 4 : 8); if (c <= evprint) printf("  event %s near trip %s\n", s, str(evtrip).c_str()); }
static S one(W &w, S s) {
  W o;
  while (!w.empty() && s.k != KK) {
    T t = w.back();
    if (t.v == END) { s = rd(s, 0, o); continue; }
    w.pop_back();
    if (s.k == SS && s.x == 1 && s.p >= 2) note(n10, "crosses 1 0");
    if (t.v >= 0) { s = rd(s, t.v, o); continue; }
    if (s.k == SS && s.p == 2 && (s.x == 4 || s.x == 5)) {   // steady: transparent
      lit(o, s.x - 1);
      if (t.v == A) { add(o, {A, t.r - 1, 1}); lit(o, 1); s = {SS, 2, 4}; }
      else { add(o, {G, t.r, t.k - 1}); add(o, {A, t.r, 1}); lit(o, 1); s = {SS, 2, 5}; }
      continue; }
    int u = (t.v == A || t.r > 0) ? 3 : 4;                    // peel one copy "1 u"
    if (t.v == A) front1(w, {A, t.r - 1, 1}); else { front1(w, {G, t.r, t.k - 1}); if (t.r > 0) front1(w, {G, t.r - 1, 1}); }
    S a = rd(s, 1, o); if (a.k == KK) { front1(w, L(u)); s = a; break; }
    s = rd(a, u, o);
  }
  if (halted) return s;
  if (s.k == KK && !o.empty()) {
    int b = o.back().v, a = o.size() > 1 ? o[o.size() - 2].v : -9, c = w.empty() ? -9 : w.back().v;
    if ((a == 2 && b == 2) || (b == 2 && c == 2)) note(n22, "2 2");
    if ((a == 6 && b == 2) || (b == 6 && c == 2)) note(n62, "6 2");
    if ((a >= 0 && b >= 0 && a % 2 == 0 && b % 2 == 0) || (b >= 0 && c >= 0 && b % 2 == 0 && c % 2 == 0)) note(neven, "even pair");
  }
  prepend(w, o); return s; }
static bool same(const W &a, const W &b) { if (a.size() != b.size()) return false; for (size_t i = 0; i < a.size(); i++) if (a[i].v != b[i].v) return false; return true; }
static bool eq(const W &a, const W &b) { if (!same(a, b)) return false; for (size_t i = 0; i < a.size(); i++) if (a[i].r != b[i].r || a[i].k != b[i].k) return false; return true; }
static bool strip(W &w, W &d) {                               // transparent part, without its last pending u
  size_t n = w.size(); if (n < 2 || (w[n - 1].v != 3 && w[n - 1].v != 4)) return false;
  size_t j = n - 1; while (j > 0 && (w[j - 1].v == A || w[j - 1].v == G)) j--;
  if (j == n - 1) return false;
  T l = w[j]; for (size_t i = n; i-- > j + 1;) add(d, w[i]);
  if (l.v == A) add(d, {A, l.r - 1, 1}); else { add(d, {G, l.r, l.k - 1}); add(d, {A, l.r, 1}); }
  lit(d, 1); w.resize(j); w.push_back(L(l.v == A ? 3 : 4)); return true; }
static long dcap = 1L << 60;
static void addpow(W &done, const W &d1, const N &c) {       // done += d1^c ; d1 = u X 1
  W d; for (const T &t : d1) add(d, t);
  if (d.empty()) return;
  if (d.size() >= 2 && (d[0].v == 3 || d[0].v == 4) && d.back().v == 1) {
    W x(d.begin() + 1, d.end() - 1), y; for (T &t : x) add(y, t); lit(y, 1); lit(y, d[0].v);
    if (y.size() == 1) { add(done, d[0]); T z = y[0]; if (z.v == A) z.r *= c - 1; else z.k *= c - 1; add(done, z); for (T &t : x) add(done, t); lit(done, 1); return; }
    if (y.size() == 2 && y[0].v == G && y[0].k == 1 && y[1].v == A && c >= 2) {     // Y = (a)[b]:  Y^(c-1) = (a)(a+b)^(c-2)[b]
      add(done, d[0]); add(done, y[0]); add(done, {G, y[0].r + y[1].r, c - 2}); add(done, y[1]); for (T &t : x) add(done, t); lit(done, 1); return; } }
  if (c > 100000) { W z(d.rbegin(), d.rend()); fprintf(stderr, "addpow: long %s : %s\n", str(c).c_str(), show(z).c_str()); }
  if (c > dcap) { stop = true; return; }
  loopD++; for (N i = 0; i < c; i++) for (const T &t : d) add(done, t); }
typedef std::vector<std::pair<S, N>> Out;
static void feed(W &w, S q, N n, Out *out, int depth);
static bool births = false; static size_t bn = 40; static bool (*atbirth)(const W &) = nullptr;
static bool tryjump(W &w, S q, N &n, W &done, Out *out, int depth) {
  size_t lim = w.size() > 40 ? w.size() - 40 : 0;
  for (size_t i = w.size(); i-- > lim;) {
    T t = w[i]; if (t.v == END) return false;
    if (t.v >= 0) continue;
    bool byk = false; W P, R;                                 // both with back() = leftmost
    if (t.r >= LONG) { P = {L(1), {A, t.r - KEEP, 1}};
      if (t.v == A) R = {{A, KEEP - 1, 1}, L(3)}; else { W x; front1(x, {G, t.r, t.k - 1}); front1(x, {G, KEEP - 1, 1}); front1(x, L(3)); R = x; } }
    else if (t.v == G && t.k >= LONG) { byk = true; front1(P, L(1)); front1(P, {A, t.r, 1}); front1(P, {G, t.r, t.k - KEEP}); front1(R, {G, t.r, KEEP - 1}); front1(R, L(4)); }
    else continue;
    P.insert(P.end(), w.begin() + i + 1, w.end());
    W X = P, d1, d2; std::vector<S> o1, o2; int per = 0; flag = false; quiet++; bool bad = false;
    for (int j = 1; j <= (byk ? 40 : MAXPER) && j <= n; j++) {
      S s = one(X, q); if (halted) { bad = true; break; }
      if (s.k != KK) o1.push_back(s);
      if (q == W2) strip(X, d1);
      if (same(X, P)) { bool lk = true; for (size_t z = 0; z < P.size(); z++) if (P[z].v < 0 && ((X[z].r != P[z].r && P[z].r < MARGIN) || (X[z].k != P[z].k && P[z].k < MARGIN))) lk = false; if (lk) { per = j; break; } } }
    W Y = X;
    for (int j = 0; j < per && !bad; j++) { S s = one(Y, q); if (halted) { bad = true; break; } if (s.k != KK) o2.push_back(s); if (q == W2) strip(Y, d2); }
    quiet--; halted = false;
    if (bad || !per || flag || !same(Y, X) || !(o1 == o2) || !eq(d1, d2)) return false;
    for (S &s : o1) if (!(s == o1[0])) return false;
    N c = n / per;
    for (size_t j = 0; j < P.size(); j++) { N d = X[j].r - P[j].r, e = X[j].k - P[j].k; if (Y[j].r - X[j].r != d || Y[j].k - X[j].k != e) return false;
      if ((d != 0 || e != 0) && P[j].v >= 0) return false;
      if (d < 0) { N m = (P[j].r - MARGIN) / -d; c = m < c ? m : c; } if (e < 0) { N m = (P[j].k - MARGIN) / -e; c = m < c ? m : c; } }
    if (c < 2) return false;
    addpow(done, d1, c);
    jumps++;
    w.resize(i); w.insert(w.end(), R.begin(), R.end());
    for (size_t j = 0; j < P.size(); j++) { P[j].r += c * (X[j].r - P[j].r); P[j].k += c * (X[j].k - P[j].k); }
    if (!o1.empty()) feed(w, o1[0], c * (int)o1.size(), out, depth + 1);
    if (halted) return true;
    W l(P.rbegin(), P.rend()); prepend(w, l); n -= c * per; return true;
  }
  return false; }
static bool tryjump2(W &w, N &n, W &done, Out *out, int depth) {
  size_t z = w.size(); if (z < 4 || (w[z - 1].v != 3 && w[z - 1].v != 4) || (w[z - 2].v != 3 && w[z - 2].v != 4) || w[z - 3].v != G) return false;
  size_t gi = z - 3; if (w[gi].k == 1 && gi > 0 && w[gi - 1].v == G && w[gi - 1].r == w[gi].r + 1) gi--;                 // u f (r-1)  before G(r,k)
  T g = w[gi]; if (g.k < 6 || g.r < 2) return false;
  if (n < 4 * g.r) return false;
  W H(w.begin() + gi + 1, w.end());                            // head, back() = leftmost
  auto mk = [&](int j) { W Q; front1(Q, L(1)); front1(Q, {A, g.r, 1}); front1(Q, {G, g.r, j}); for (const T &t : H) front1(Q, t); return Q; };
  for (int j = 1; j <= 1; j++) { W Q0 = mk(j), want = mk(0);
   for (int e = 0; e < 1; e++) {                       // front law (law.cpp): one wall costs 4(floor(r/2)+1) arrivals
    N per = 4 * (g.r / 2 + 1); if (n < per) break;
    W Q = Q0; Out o; bool f0 = flag; flag = false; quiet++; feed(Q, W2, per, &o, depth + 1000); quiet--; bool h = halted, ff = flag; halted = false; flag = f0; W d; strip(Q, d);
    if (h || ff || !eq(Q, want)) continue;
    N dep = 0; bool ok = true; for (auto &x : o) { if (!(x.first == W2)) ok = false; dep += x.second; }
    if (!ok) return false;
    N c = n / per, cc = (g.k - 2) / j; if (cc < c) c = cc; if (c < 1) return false;
    jumps2++; addpow(done, d, c);
    w.resize(gi); front1(w, {G, g.r, g.k - c * j});
    // the departures cross the untouched copies unchanged (lemma 1): cut the rest after its first 1
    { T h0 = w.back(); w.pop_back(); front1(w, {G, h0.r, h0.k - 1}); front1(w, {G, h0.r - 1, 1}); w.push_back(L(3)); }
    if (dep > 0) feed(w, W2, c * dep, out, depth + 1);
    if (halted) return true;
    front1(w, L(1)); for (const T &t : H) front1(w, t);
    n -= c * per; return true; } }
  return false; }
static bool spans = false; static N ms[64][3]; static bool msi = false; static int decade(N x) { int d = 0; while (x >= 10) { x /= 10; d++; } return d; }
static std::string mw[64];
static void span(const W &w) {     // copies + walls between the first front of w and the second / third / fourth
  if (!msi) { msi = true; for (auto &a : ms) for (auto &b : a) b = -1; }
  int f = 0; N sum = 0; bool in = false; int d = decade(evtrip + 1);
  for (size_t i = w.size() - 1; i-- > 0;) { const T &t = w[i]; if (t.v == END) break;
    if (t.v >= 0) { if (!in) { in = true; f++; if (f >= 2) { N &m = ms[d][f - 2]; if (m < 0 || sum < m) { m = sum; if (f == 3) mw[d] = show(w, 14); } if (f == 4) return; } } }
    else { in = false; if (t.v == A) sum += t.r; else sum += (t.r + 1) * t.k; } } }
static void feed(W &w, S q, N n, Out *out, int depth) {
  W done;
  while (n > 0 && !halted && !stop) {
    if (depth == 0) evtrip = trips - n;
    if (q == W2) strip(w, done);
    if (q == W2 && w.size() == 2 && w[0].v == 1 && (w[1].v == 3 || w[1].v == 4)) { add(done, w[1]); add(done, w[0]); w.clear(); }      // only "u 1" left
    if (w.empty()) { if (out) { if (!out->empty() && out->back().first == q) out->back().second += n; else out->push_back({q, n}); } n = 0; break; }
    if (q == W2 && w.size() == 2 && w[0].v == END && w[1].v == 3) { lit(done, 4); add(done, {G, 0, n - 1}); lit(done, 1); n = 0; break; }  // blank end: 3 -> 4 1 3
    if (n >= 3 && q == W2 && tryjump2(w, n, done, out, depth)) continue;
    if (halted) break;
    if (n >= 3 && tryjump(w, q, n, done, out, depth)) continue;
    if (halted) break;
    if (++lits > litcap) { stop = true; break; } evmask = 0; if (spans && !quiet && q == W2 && !w.empty()) span(w); W before; if (evword && !quiet && w.size() < 100000) before = W(w.end() - std::min<size_t>(w.size(), 14), w.end());
    S s = one(w, q); if (evword && !quiet && evmask) printf("  ^ depth %d arrival %d,%d,%d before %s after %s\n", depth, q.k, q.p, q.x, show(before).c_str(), show(w, 14).c_str());
    if (halted) { if (!quiet) printf("HALT near trip %s\n", str(evtrip).c_str()); break; }
    if (s.k != KK && out) out->push_back({s, 1});
    n--;
    if (depth == 0 && births && w.back().v == 5) { evtrip = trips - n; if (atbirth && !atbirth(w)) stop = true; }
  }
  prepend(w, done); }
static W parse(const char *q) { W o;
  for (; *q; q++) { if (*q == '[' || *q == '(') { std::string a, b; bool x = false; char e = *q == '[' ? ']' : ')'; bool g = *q == '('; for (q++; *q != e; q++) if (*q == 'x') x = true; else (x ? b : a) += *q;
      if (g) add(o, {G, parseN(a), x ? parseN(b) : N(1)}); else add(o, {A, parseN(a), 1}); } else if (*q >= '0' && *q <= '9') lit(o, *q - '0'); }
  W w; w.push_back({END, 0, 1}); prepend(w, o); return w; }
#ifndef LIB
static long nb = 0, maxb = 0, every = 1;
static bool pr(const W &w) { nb++; if (nb % every == 0) { printf("B %ld trip %s tokens %zu lits %ld j %ld j2 %ld : %s\n", nb, str(evtrip).c_str(), w.size(), lits, jumps, jumps2, show(w, bn).c_str()); fflush(stdout); } return nb < maxb; }
int main(int c, char **v) {
  std::string m = v[1];
  if (m == "words") { evprint = 0; for (int i = 2; i < c; i++) { W w = parse("213"); trips = parseN(v[i]); feed(w, {INIT, 0, 0}, trips, nullptr, 0); printf("%s %s\n", v[i], show(w).c_str()); } }
  if (m == "from") { W w = parse(v[3]); trips = parseN(v[2]); feed(w, {INIT, 0, 0}, trips, nullptr, 0); if (!halted) printf("%s\n", show(w).c_str()); }
  if (m == "ens") {     // ens word T : one line of statistics
    W w = parse(v[2]); evprint = 0; trips = parseN(v[3]); feed(w, {INIT, 0, 0}, trips, nullptr, 0);
    printf("%s n10 %ld n62 %ld n22 %ld even %ld at %s lits %ld\n", halted ? "HALT" : "runs", n10, n62, n22, neven, str(evtrip).c_str(), lits); return 0; }
  if (m == "spans") { W w = parse(v[2]); evprint = 0; spans = true; trips = parseN(v[3]); feed(w, {INIT, 0, 0}, trips, nullptr, 0);
    puts("decade: smallest distance (copies of 13 + walls) from a front to the 1st / 2nd / 3rd next front ; word at the triple minimum");
    if (halted) puts("(this word halts)"); for (int d = 0; d < 40; d++) if (msi && ms[d][0] >= 0) printf("10^%d: %s / %s / %s ; %s\n", d, str(ms[d][0]).c_str(), str(ms[d][1]).c_str(), str(ms[d][2]).c_str(), mw[d].substr(0, 200).c_str()); return 0; }
  if (m == "births") { evword = c > 5;   // births max ntokens every
    maxb = atol(v[2]); bn = atoi(v[3]); every = c > 4 ? atol(v[4]) : 1; births = true; atbirth = pr; W w = parse("213");
#ifdef BIG
    trips = 1; trips <<= 200000;
#else
    trips = (N)1 << 125;
#endif
    feed(w, {INIT, 0, 0}, trips, nullptr, 0);
    printf("births %ld lits %ld jumps %ld jumps2 %ld loopD %ld; crosses10 %ld 62: %ld 22: %ld even pairs %ld\n", nb, lits, jumps, jumps2, loopD, n10, n62, n22, neven); }
}
#endif
