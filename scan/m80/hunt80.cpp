// Nos. 80, 91, 108 of bell_candidates (one table, three start states): level by level with exact numbers of any length, until a level halts.
//
// A level is  0^inf D> 0011111 100 (10111)^b T 0^inf  (words of no. 108), T a short tail.  Rules used (busy-beaver-explorer, LEVELS.md; all of them are
// re-learned or re-tested here by simulation, see "hunt80 test"):
//   * next b = b + number of visits of the left end;
//   * tail S = 100111101111001 starts a binary counter: b := 2b+4, and the binary digits of V (about b/4) are read once from the lowest one by an
//     automaton whose states are words;  every other tail: next b is linear in b for b fixed mod 48.
// This program is an own implementation with little memory: the states live in a table of fixed size, all others are simulated on the spot.
//
//   g++ -O3 -std=c++17 -march=native -pthread -o hunt80 hunt80.cpp
//   ./hunt80 test                      self tests against the plain machine (some minutes)
//   ./hunt80 108 [options]             run (80, 91 or 108); continues from hunt80_108.ckpt if that file is there.  Ctrl-C saves and stops.
//   ./hunt80 bench -s 120              speed on numbers with 48 million digits (the first minutes are slower: the tables fill up)
//        -t N   threads (default: all)      -r N   table rows in thousands, 1 MB per 1000 (default 1500)
//        -n N   states in millions, about 40 MB per million (default 24)     -l N   stop at level N     -s N  stop after N seconds
#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <csignal>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <map>
#include <mutex>
#include <random>
#include <string>
#include <thread>
#include <tuple>
#include <vector>
#include <sys/mman.h>
#include <unistd.h>
#ifdef __AVX512F__
#include <immintrin.h>
#endif
using std::map; using std::string; using std::vector;
typedef uint8_t u8; typedef uint16_t u16; typedef uint32_t u32; typedef uint64_t u64; typedef unsigned __int128 u128; typedef __int128 i128;
[[noreturn]] static void die(const string& s) { printf("STOPPED: %s\n", s.c_str()); fflush(stdout); _exit(9); }
static double now() { static const auto t0 = std::chrono::steady_clock::now(); return std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count(); }
static string rep(const string& w, long n) { string o; for (; n > 0; n--) o += w; return o; }

// ------------------------------------------------------------------ the machine (no. 108)
//                     A0      A1      B0       B1      C0       C1       D0      D1       E0      E1      F0      F1
static const int WR[12] = {1, 0, 0, 0, 1, 1, 1, 0, 0, 1, -1, 0}, MV[12] = {1, 1, -1, 1, -1, -1, 1, -1, 1, 1, 0, -1}, NX[12] = {1, 4, 2, 5, 3, 2, 0, 3, 3, 4, 0, 1};

// plain run from a word (head on its first cell in state s); calls f(step,b,tail) at every level start; returns the halting step or -1
static bool starts_with(const vector<u8>& t, size_t p, const char* w) { for (; *w; w++, p++) if (t[p] != *w - '0') return false; return true; }
static long plain(const string& word, int s, long steps, const std::function<bool(long, long, const string&)>& f, bool mirrored_input = false) {
  (void)mirrored_input; size_t half = 6000000; vector<u8> t(2 * half, 0); size_t p = half, lo = p, hi = p + word.size(); for (size_t i = 0; i < word.size(); i++) t[p + i] = word[i] - '0';
  for (long n = 0; n < steps; n++) { int k = 2 * s + t[p]; if (WR[k] < 0) return n; t[p] = WR[k]; p += MV[k]; s = NX[k]; if (p > hi) hi = p; if (p < 50 || p + 50 > t.size()) die("plain run: tape too short");
    if (p < lo) { lo = p; if (s == 3 && starts_with(t, p, "0011111100")) { size_t q = p + 10; long b = 0; while (starts_with(t, q, "10111")) q += 5, b++; string T; for (; q <= hi; q++) T += '0' + t[q]; while (!T.empty() && T.back() == '0') T.pop_back(); if (!f(n + 1, b, T)) return -1; } } }
  return -1; }

// one level from X = (100)^(b+1) T: visits of the left end until the next level starts.  Only two words (00111) of the zone on the left are kept.
struct Lev { long visits = 0; string tail; bool halt = false; };
static Lev level(const string& X, long maxv = 5000000) {
  Lev L; size_t off = 3000; vector<u8> t(off + X.size() + 3000, 0); size_t a = off, hi = a + X.size(); for (size_t i = 0; i < X.size(); i++) t[a + i] = X[i] - '0';
  static const char Z[] = "00111110011100111";
  for (;; L.visits++) { if (L.visits > maxv) die("level without end"); if (a < 400) { t.insert(t.begin(), 3000, 0); a += 3000; hi += 3000; } if (hi + 200 > t.size()) t.resize(t.size() * 3 / 2 + 400, 0);
    size_t s0 = a - 17; memset(&t[s0 - 150], 0, 150); for (int i = 0; i < 17; i++) t[s0 + i] = Z[i] - '0'; size_t p = s0, lo = p; int s = 3, seen = 0; bool done = false;
    while (!done) { int k = 2 * s + t[p]; if (WR[k] < 0) { L.halt = true; return L; } t[p] = WR[k]; p += MV[k]; s = NX[k]; if (p > hi) { hi = p; if (hi + 60 > t.size()) t.resize(t.size() * 3 / 2 + 400, 0); }
      if (p < lo) { lo = p; if (s != 3) continue; seen++; if (seen > 60) die("odd visit");
        if (starts_with(t, p, "0011111100")) { size_t q = p + 10; while (starts_with(t, q, "10111")) q += 5; for (; q <= hi; q++) L.tail += '0' + t[q]; while (!L.tail.empty() && L.tail.back() == '0') L.tail.pop_back(); return L; }
        if (seen >= 2 && starts_with(t, p, Z)) { a = p + 17; if (starts_with(t, a, "00111")) a += 5; done = true; } } } } }

// ------------------------------------------------------------------ the automaton that reads the digits
// W: the cells right of the digits not read yet.  A visit enters W from the left twice (states A, B) and leaves it to the left twice (states D, C).
enum { V_OK, V_NEED, V_HALT };
static int visit(const string& W, string& R) {
  static thread_local vector<u8> t; int n = W.size(); if ((int)t.size() < n + 200) t.resize(2 * n + 400); for (int i = 0; i < n; i++) t[i] = W[i] - '0'; memset(&t[n], 0, 100); int p = 0, s = 0, hi = n, out = 0;
  for (;;) { int k = 2 * s + t[p]; if (WR[k] < 0) return V_HALT; t[p] = WR[k]; p += MV[k]; s = NX[k];
    if (p >= hi) { hi = p + 1; if (hi + 60 > (int)t.size()) { size_t o = t.size(); t.resize(2 * o); memset(&t[o], 0, o); } if (hi > n + 90) t[hi + 1] = 0; }
    if (p < 0) { if (!out && s == 3) { out = 1; s = 1; p = 0; continue; } if (out && s == 2) { while (hi && !t[hi - 1]) hi--; R.resize(hi); for (int i = 0; i < hi; i++) R[i] = '0' + t[i]; return V_OK; } return V_NEED; } } }
struct St { string W; bool wait = false; bool halt = false; };       // wait: the last visit ended with W not starting with 00: the next digit is used up
static long settle(St& a) { long v = 0; string R; while (!a.wait) { int r = visit(a.W, R); if (r == V_NEED) break; if (r == V_HALT) { a.halt = true; break; } v++; if (R.size() < 2 || R[0] != '0' || R[1] != '0') { a.W = R; a.wait = true; } else a.W = R.substr(2); } return v; }
static long feed(St& a, int d) { a.W = (a.wait ? (d ? "111" : "1") : (d ? "11100" : "100")) + a.W; a.wait = false; return settle(a); }

static const u32 NONE = ~0u; static int NT = 4; static u32 MAXN = 24000000u, MAXR = 1500000u;
template <class T> static T* room(size_t n, bool big) { void* p = mmap(0, n * sizeof(T), PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0); if (p == MAP_FAILED) die("no memory"); if (big) madvise(p, n * sizeof(T), MADV_HUGEPAGE); return (T*)p; }
struct Node { u32 e[2]; int16_t c[2]; u32 row; u64 at; u32 rep; int off; };   // e: next node + 1 (0: unknown), at: place of the word, rep: equal state + 1
static Node* node; static u32 *slot, *table, *rownode; static u8* arena; static u64 used = 0, arena_size, slotmask; static u32 nn = 0, nr = 0; static std::mutex mu; static std::atomic<long> cold{0};
static u64 hash_of(const St& a) { u64 h = a.wait ? 0x9E3779B97F4A7C15ull : 0xC2B2AE3D27D4EB4Full; u64 x = 0; int k = 0; for (char c : a.W) { x = x << 1 | (c & 1); if (++k == 56) { h = (h ^ x) * 0xD6E8FEB86659FD93ull; h ^= h >> 32; x = 0; k = 0; } } h = (h ^ x ^ (u64)a.W.size() << 57) * 0xD6E8FEB86659FD93ull; h ^= h >> 32; h *= 0xBF58476D1CE4E5B9ull; return h ^ h >> 29; }
static bool equal(u32 n, const St& a) { const u8* p = arena + node[n].at; size_t L = p[0] | (p[1] & 127) << 8; if (L != a.W.size() || (p[1] >> 7) != a.wait) return false; p += 2; for (size_t i = 0; i < L; i++) if ((p[i / 8] >> (i & 7) & 1) != a.W[i] - '0') return false; return true; }
static St word(u32 n) { const u8* p = arena + node[n].at; size_t L = p[0] | (p[1] & 127) << 8; St a; a.wait = p[1] >> 7; p += 2; a.W.resize(L); for (size_t i = 0; i < L; i++) a.W[i] = '0' + (p[i / 8] >> (i & 7) & 1); return a; }
static u32 find_or_add(const St& a) {                                      // the number of a state, NONE if it is not stored and there is no room
  u64 h = hash_of(a); for (u64 i = h & slotmask;; i = (i + 1) & slotmask) { u32 x = __atomic_load_n(&slot[i], __ATOMIC_ACQUIRE); if (!x) break; if (equal(x - 1, a)) return x - 1; }
  size_t len = 2 + (a.W.size() + 7) / 8; if (__atomic_load_n(&nn, __ATOMIC_RELAXED) >= MAXN || a.W.size() > 4000) return NONE;
  std::lock_guard<std::mutex> g(mu); if (nn >= MAXN || used + len > arena_size) return NONE; u64 i = h & slotmask; for (;; i = (i + 1) & slotmask) { u32 x = slot[i]; if (!x) break; if (equal(x - 1, a)) return x - 1; }
  u8* p = arena + used; memset(p, 0, len); p[0] = a.W.size() & 255; p[1] = a.W.size() >> 8 | a.wait << 7; for (size_t j = 0; j < a.W.size(); j++) if (a.W[j] == '1') p[2 + j / 8] |= 1 << (j & 7); node[nn] = Node(); node[nn].at = used; node[nn].row = 0; used += len; __atomic_store_n(&slot[i], nn + 1, __ATOMIC_RELEASE); return nn++; }
// Many words have the same future up to a constant number of visits.  For the first states this is looked for (proved by reading up to 6 more digits
// in all ways until the words are equal), and only one of them is used.
static const u32 MERGE = 12000; static map<string, vector<u32>> alike; static std::mutex mu2;
static bool eqv(const St& a, const St& b, long& off, int depth) { if (a.W == b.W && a.wait == b.wait) { off = 0; return true; } if (!depth) return false; long o[2]; for (int d = 0; d < 2; d++) { St x = a, y = b; long vx = feed(x, d), vy = feed(y, d), q; if (x.halt || y.halt || !eqv(x, y, q, depth - 1)) return false; o[d] = q + vy - vx; } off = o[0]; return o[0] == o[1]; }
static u32 number(const St& a, long& v) { u32 n = find_or_add(a); if (n == NONE) return n;
  if (n < MERGE) { u32 r = __atomic_load_n(&node[n].rep, __ATOMIC_ACQUIRE); if (!r) { std::lock_guard<std::mutex> g(mu2); r = node[n].rep; if (!r) { St p = a, q = a; long v1 = 0, v2 = 0; for (int d : {1, 0, 1, 1, 0, 0, 1}) v1 += feed(p, d); for (int d : {0, 1, 1, 0, 1, 0, 0}) v2 += feed(q, d); auto& L = alike[p.W + (p.wait ? "w" : "n") + q.W + (q.wait ? "w" : "n") + std::to_string(v1 - v2)]; r = n + 1; int tries = 0; for (u32 j : L) { if (++tries > 3) break; long o; if (eqv(word(j), a, o, 6)) { r = j + 1; node[n].off = o; break; } } if (r == n + 1) L.push_back(n); __atomic_store_n(&node[n].rep, r, __ATOMIC_RELEASE); } } v += node[n].off; return r - 1; }
  return n; }
static void init_tables() { u64 s = 1; while (s < 2ull * MAXN) s *= 2; slotmask = s - 1; slot = room<u32>(s, true); node = room<Node>(MAXN, true); arena_size = 18ull * MAXN + 100000; arena = room<u8>(arena_size, false); table = room<u32>((size_t)MAXR * 256, true); rownode = room<u32>(MAXR, false); }
static u32 rowof(u32 n) { u32 r = __atomic_load_n(&node[n].row, __ATOMIC_ACQUIRE); if (r) return r - 1; if (__atomic_load_n(&nr, __ATOMIC_RELAXED) >= MAXR) return NONE; std::lock_guard<std::mutex> g(mu); if (node[n].row) return node[n].row - 1; if (nr >= MAXR) return NONE; rownode[nr] = n; memset(table + (size_t)nr * 256, 255, 1024); __atomic_store_n(&node[n].row, nr + 1, __ATOMIC_RELEASE); return __atomic_fetch_add(&nr, 1, __ATOMIC_RELAXED); }

// where a reader stands: a row of the table, or a node without row, or a word that is not stored
struct At { u32 row = NONE, n = NONE; St a; };
static bool same(const At& x, const At& y) { auto w = [](const At& z) { return z.row != NONE ? word(rownode[z.row]) : z.n != NONE ? word(z.n) : z.a; }; if (x.row != NONE && y.row != NONE) return x.row == y.row; St p = w(x), q = w(y); return p.W == q.W && p.wait == q.wait; }
static const long BIAS = 200; static std::atomic<long> gaps{0};
static void step8(At& x, int byte, long& sum) {                       // slow step over 8 digits; fills the table
  u32 r0 = x.row, n = x.row != NONE ? rownode[x.row] : x.n; long v = 0; St a; if (n == NONE) a = std::move(x.a); gaps.fetch_add(1, std::memory_order_relaxed);
  for (int i = 0; i < 8; i++) { int d = byte >> i & 1; if (n != NONE) { u32 e = __atomic_load_n(&node[n].e[d], __ATOMIC_ACQUIRE); if (e) { v += node[n].c[d]; n = e - 1; continue; } a = word(n); }
    long w = feed(a, d); if (a.halt) die("a visit halts while digits are read: word " + a.W); cold.fetch_add(1, std::memory_order_relaxed); u32 m = number(a, w); if (n != NONE && m != NONE && w < 32000 && w > -32000) { node[n].c[d] = w; __atomic_store_n(&node[n].e[d], m + 1, __ATOMIC_RELEASE); } v += w; n = m; }
  sum += v; x.n = n; x.row = NONE; if (n == NONE) { x.a = a; return; } u32 q = rowof(n); x.row = q; if (q != NONE && r0 != NONE && v + BIAS >= 0 && v + BIAS < 1023) __atomic_store_n(&table[(size_t)r0 * 256 + byte], q | (u32)(v + BIAS) << 22, __ATOMIC_RELEASE); }
static inline void step1(At& x, int byte, long& sum) { if (x.row != NONE) { u32 e = __atomic_load_n(&table[(size_t)x.row * 256 + byte], __ATOMIC_ACQUIRE); if (e != NONE) { sum += (long)(e >> 22) - BIAS; x.row = e & 0x3fffff; return; } } step8(x, byte, sum); }
static void scalar(const u8* p, const u8* z, At& x, long& sum) { for (; p < z; p++) step1(x, *p, sum); }

static const int LANES = 32;
static void lanes(const u8** p, const u8* const* z, At* x, long* sum) {        // each lane reads p[l]..z[l] on its own
#ifdef __AVX512F__
  alignas(64) u32 R[LANES], w[LANES], A[LANES]; for (int l = 0; l < LANES; l++) { while (x[l].row == NONE && p[l] < z[l]) step1(x[l], *p[l]++, sum[l]); R[l] = x[l].row; }
  const __m512i ff = _mm512_set1_epi32(255), lo = _mm512_set1_epi32(0x3fffff), esc = _mm512_set1_epi32(-1);
  for (;;) { long n = 1 << 20; for (int l = 0; l < LANES; l++) n = std::min(n, (long)(z[l] - p[l])); n &= ~3L; if (n < 64) break;
    __m512i s0 = _mm512_load_si512(R), s1 = _mm512_load_si512(R + 16), a0 = _mm512_setzero_si512(), a1 = a0; long i = 0, skip[LANES] = {0}; bool broke = false;
    for (; i < n && !broke; i += 4) { for (int l = 0; l < LANES; l++) memcpy(&w[l], p[l] + i, 4); __m512i d0 = _mm512_load_si512(w), d1 = _mm512_load_si512(w + 16), o0 = s0, o1 = s1, b0 = a0, b1 = a1; __mmask16 m0 = 0, m1 = 0;
      for (int k = 0; k < 4; k++) { __m512i e0 = _mm512_i32gather_epi32(_mm512_or_si512(_mm512_slli_epi32(s0, 8), _mm512_and_si512(d0, ff)), table, 4), e1 = _mm512_i32gather_epi32(_mm512_or_si512(_mm512_slli_epi32(s1, 8), _mm512_and_si512(d1, ff)), table, 4);
        m0 |= _mm512_cmpeq_epi32_mask(e0, esc); m1 |= _mm512_cmpeq_epi32_mask(e1, esc); a0 = _mm512_add_epi32(a0, _mm512_srli_epi32(e0, 22)); a1 = _mm512_add_epi32(a1, _mm512_srli_epi32(e1, 22)); s0 = _mm512_and_si512(e0, lo); s1 = _mm512_and_si512(e1, lo); d0 = _mm512_srli_epi32(d0, 8); d1 = _mm512_srli_epi32(d1, 8);
        if (__builtin_expect(m0 | m1, 0)) { // the lanes with a gap keep their place: put them on a harmless row (0) for the rest of the group
          s0 = _mm512_maskz_mov_epi32((__mmask16)~m0, s0); s1 = _mm512_maskz_mov_epi32((__mmask16)~m1, s1); } }
      if (__builtin_expect(m0 | m1, 0)) { // redo these lanes from the start of the group, one by one, until they stand on a row again
        alignas(64) u32 O[LANES], S[LANES], B[LANES]; _mm512_store_si512(O, o0); _mm512_store_si512(O + 16, o1); _mm512_store_si512(S, s0); _mm512_store_si512(S + 16, s1); _mm512_store_si512(A, a0); _mm512_store_si512(A + 16, a1); _mm512_store_si512(B, b0); _mm512_store_si512(B + 16, b1); u32 bad = (u32)m0 | (u32)m1 << 16;
        for (int l = 0; l < LANES; l++) if (bad >> l & 1) { At y; y.row = O[l]; const u8* q = p[l] + i; const u8* g = q + 4; while (q < g || (y.row == NONE && q < z[l])) step1(y, *q++, sum[l]); A[l] = B[l]; skip[l]++; if (y.row == NONE) { // end of the lane inside a cold stretch
              x[l] = y; p[l] = q - (i + 4); S[l] = 0; broke = true; R[l] = NONE; continue; } S[l] = y.row; p[l] += q - g; }
        s0 = _mm512_load_si512(S); s1 = _mm512_load_si512(S + 16); a0 = _mm512_load_si512(A); a1 = _mm512_load_si512(A + 16); for (int l = 0; l < LANES; l++) n = std::min(n, (long)(z[l] - p[l]) & ~3L); } }
    alignas(64) u32 S[LANES]; _mm512_store_si512(S, s0); _mm512_store_si512(S + 16, s1); _mm512_store_si512(A, a0); _mm512_store_si512(A + 16, a1); bool end = false;
    for (int l = 0; l < LANES; l++) { sum[l] += (long)A[l] - 4 * BIAS * (i / 4 - skip[l]); p[l] += i; if (R[l] == NONE) end = true; else { x[l].row = S[l]; R[l] = S[l]; } } if (end) break; }
#endif
  for (int l = 0; l < LANES; l++) scalar(p[l], z[l], x[l], sum[l]); }

struct Pool { std::atomic<long> go{0}; std::atomic<int> left{0}; std::function<void(int)> f; vector<std::thread> t; std::atomic<bool> stop{false};
  Pool() { for (int i = 1; i < NT; i++) t.emplace_back([this, i] { long seen = 0; for (;;) { int k = 0; while (go.load(std::memory_order_acquire) == seen) { if (stop) return; if (++k > 4000) std::this_thread::yield(); if (k > 200000) usleep(50); } seen++; f(i); left--; } }); }
  void run(const std::function<void(int)>& g) { f = g; left = NT - 1; go++; g(0); while (left.load(std::memory_order_acquire)) ; }
  ~Pool() { stop = true; for (auto& x : t) x.join(); } };
static Pool* pool; static long redo = 0;
static void read_digits(const u8* p, size_t n, At& x, long& sum) {
  const size_t WARM = 160; if (n < 12000) { scalar(p, p + n, x, sum); return; } const int use = n < 60000 ? 1 : NT; int C = use * LANES; size_t len = n / C; vector<At> s(C), e(C); vector<long> v(C, 0);
  auto part = [&](int th) { const u8 *P[LANES], *Z[LANES]; for (int l = 0; l < LANES; l++) { int c = th * LANES + l; P[l] = p + c * len; Z[l] = P[l] + len; if (c) { long dummy = 0; At y; St w; w.W = rep("100111", 4); settle(w); y.n = number(w, dummy); if (y.n == NONE) y.a = w; else y.row = rowof(y.n); scalar(P[l] - WARM, P[l], y, dummy); s[c] = y; } else s[c] = x; e[c] = s[c]; } lanes(P, Z, &e[th * LANES], &v[th * LANES]); }; if (use > 1) pool->run(part); else part(0);
  for (int c = 0; c < C; c++) { if (c && !same(s[c], e[c - 1])) { redo++; v[c] = 0; e[c] = e[c - 1]; scalar(p + c * len, p + (c + 1) * len, e[c], v[c]); } sum += v[c]; }
  x = e[C - 1]; scalar(p + C * len, p + n, x, sum); }

// ------------------------------------------------------------------ the number b = (M U + A) / (2^s 3^e)
struct Num { vector<u64> U; size_t n = 0; int m9 = 0; long ones = 0; }; struct Map { u64 M = 1; i128 A = 0; int s = 0, e = 0; };
static int mod(i128 x, int m) { int r = (int)(x % m); return r < 0 ? r + m : r; }
static void reduce(Map& f) { while (f.s && !(f.M & 1) && !(f.A & 1)) f.M >>= 1, f.A /= 2, f.s--; while (f.e && f.M % 3 == 0 && f.A % 3 == 0) f.M /= 3, f.A /= 3, f.e--; }
static int mod48(const Num& N, const Map& f) { if (f.e > 1 || f.s > 100) die("map"); u128 u = N.U[0]; if (N.n > 1) u |= (u128)N.U[1] << 64; u128 t = u * f.M + (u128)f.A; if (f.e) t *= ((u128)0xAAAAAAAAAAAAAAAAull << 64) | 0xAAAAAAAAAAAAAAABull; if (f.s && (t & (((u128)1 << f.s) - 1))) die("value is not whole"); int l = (int)(t >> f.s) & 15;
  int r = mod((i128)(f.M % 9) * N.m9 + mod(f.A, 9), 9); if (f.e) { if (r % 3) die("value is not a multiple of 3"); r /= 3; } r %= 3; if (f.s & 1) r = r * 2 % 3; while (l % 3 != r) l += 16; return l; }
static void stats(Num& N) { const int T = N.n > 20000 ? NT : 1; vector<long> o(T); vector<int> q(T); auto g = [&](int t) { if (t >= T) return; size_t a = N.n * t / T, z = N.n * (t + 1) / T; u128 S[3] = {0, 0, 0}; long c = 0; for (size_t i = a; i < z; i++) { c += __builtin_popcountll(N.U[i]); S[i % 3] += N.U[i]; } o[t] = c; q[t] = (int)((S[0] % 9 + 7 * (S[1] % 9) + 4 * (S[2] % 9)) % 9); }; if (T > 1) pool->run(g); else g(0); N.ones = 0; N.m9 = 0; for (int t = 0; t < T; t++) N.ones += o[t], N.m9 = (N.m9 + q[t]) % 9; }
static void apply(Num& N, const Map& f) {                              // U := (M U + A) / (2^s 3^e)
  if (f.s > 63 || f.e > 1 || f.M >> 60) die("map too big"); static vector<u64> X; size_t n = N.n, m = n + 2; if (X.size() < m + 2) X.resize(m + m / 8 + 64); if (N.U.size() < m + 2) N.U.resize(m + m / 8 + 64); N.U[n] = N.U[n + 1] = N.U[n + 2] = 0; const u64* u = N.U.data(); u64* o = X.data(); const int T = n > 20000 ? NT : 1; vector<size_t> cut(T + 1); for (int i = 0; i <= T; i++) cut[i] = m * i / T; vector<int> three(T); std::atomic<bool> bad{false};
  auto first = [&](int t) { if (t >= T) return; size_t a = cut[t], z = cut[t + 1]; i128 c = f.A; if (t) { u128 l = 0, h = f.M; for (size_t i = a - 8; i < a; i++) l = ((u128)f.M * u[i] + l) >> 64, h = ((u128)f.M * u[i] + h) >> 64; if (l != h) bad = true; c = (i128)l; }   // the carry from below, from 8 words
    u64 S = 0; u128 q = 0; for (size_t i = a; i < z; i++) { i128 x = (i128)((u128)f.M * u[i]) + c; o[i] = (u64)x; c = x >> 64; q += (u64)x; } (void)S; three[t] = (int)(q % 3); if (t == T - 1 && c) die("carry at the top"); };
  if (T > 1) pool->run(first); else first(0); if (bad) die("a carry ran through 8 words"); o[m] = 0;
  u64* r = N.U.data(); if (f.s && (o[0] & ((1ull << f.s) - 1))) die("not divisible by a power of 2"); int tot = 0; for (int x : three) tot += x; if (f.e && tot % 3) die("not divisible by 3");
  auto second = [&](int t) { if (t >= T) return; size_t a = cut[t], z = cut[t + 1]; const u64 INV = 0xAAAAAAAAAAAAAAABull; int s = f.s; u64 h = 0; u64 prev; auto div = [&](u64 x) { u64 y = x - h, b = x < h; x = y * INV; h = b + (x > 0x5555555555555555ull) + (x > 0xAAAAAAAAAAAAAAAAull); return x; };
    if (!f.e) { if (!s) for (size_t i = a; i < z; i++) r[i] = o[i]; else for (size_t i = a; i < z; i++) r[i] = o[i] >> s | o[i + 1] << (64 - s); return; }
    int below = 0; for (int j = 0; j < t; j++) below += three[j]; h = (3 - below % 3) % 3; prev = div(o[a]); for (size_t i = a; i < z; i++) { u64 x = i + 1 < m ? div(o[i + 1]) : 0; r[i] = s ? prev >> s | x << (64 - s) : prev; prev = x; } };
  if (T > 1) pool->run(second); else second(0); while (m > 1 && !r[m - 1]) m--; N.n = m; stats(N); }

static const u64 P = (1ull << 61) - 1; static u64 mulp(u64 a, u64 b) { return (u64)((u128)a * b % P); } static u64 modp(i128 x) { i128 r = x % (i128)P; return (u64)(r < 0 ? r + P : r); } static u64 powp(u64 a, u64 e) { u64 r = 1; for (; e; e >>= 1, a = mulp(a, a)) if (e & 1) r = mulp(r, a); return r; }
static u64 residue(const Num& N) { u64 r = 0; for (size_t i = N.n; i-- > 0;) r = (u64)((((u128)r << 64) + N.U[i]) % P); return r; }

// ------------------------------------------------------------------ rules for levels that are not counters: learned by simulation, b fixed mod 48
static const string TS = "100111101111001", TR = "10011110111110111", SEP = "11110011";
struct Rule { bool halt = false; int levels = 0; long num = 0, add = 0; string tail; };          // b' = (num b + add) / 48
static Rule learn(const string& T, int m) { Rule R; long b0 = 96 + 48 * (T.size() / 72) + m, b[4]; string t[4]; for (int i = 0; i < 4; i++) b[i] = b0 + 48 * i, t[i] = T;
  for (;;) { int h = 0; for (int i = 0; i < 4; i++) { Lev L = level(rep("100", b[i] + 1) + t[i]); h += L.halt; b[i] += L.visits; t[i] = L.tail; } R.levels++; if (h == 4) { R.halt = true; return R; } if (h) die("mixed halt after " + T); if (t[0] == t[1] && t[1] == t[2] && t[2] == t[3]) break; if (R.levels > 3) die("no common tail after " + T + ": " + t[0]); }
  long s = b[1] - b[0]; if (b[2] - b[1] != s || b[3] - b[2] != s) die("not linear after " + T); R.num = s; R.add = 48 * b[0] - s * b0; R.tail = t[0]; return R; }
// after a counter: only digits 0 are left.  X = (100)^z W or (100)^c SEP (100)^z W; the visits are linear in z and c for z and c fixed mod 12
struct End { bool halt = false; long v = 0, sz = 0, sc = 0; string tail; }; static const int BASE = 72;
static End finish(const St& a0, int zr, int cr, bool nested) { End e; St a = a0; long v[6]; int h = 0, n = nested ? 6 : 3; static const int dz[] = {0, 1, 2, 0, 0, 1}, dc[] = {0, 0, 0, 1, 2, 1}; string t[6];
  // a waiting state: the last visit has already changed the next digit, a 0, from 100 to 1
  int eaten = 0; if (a.wait) a.W = "1" + a.W, a.wait = false, eaten = 1; int zz = (zr - eaten + 12) % 12;
  for (int i = 0; i < n; i++) { Lev L = level((nested ? rep("100", BASE + cr + 12 * dc[i]) + SEP : "") + rep("100", BASE + zz + 12 * dz[i]) + a.W); v[i] = L.visits; h += L.halt; t[i] = L.tail; }
  if (h == n) { e.halt = true; return e; } if (h) die("mixed halt after a counter, word " + a.W); e.sz = v[1] - v[0]; e.sc = nested ? v[3] - v[0] : 0; for (int i = 0; i < n; i++) if (t[i] != t[0] || v[i] != v[0] + dz[i] * e.sz + dc[i] * e.sc) die("not linear after a counter, word " + a.W);
  long z0 = BASE + zz + eaten; if ((z0 - zr) % 12) die("phase"); e.v = v[0] - e.sz * ((z0 - (BASE + zr)) / 12); e.tail = t[0]; return e; }   // visits = v + sz (z - BASE - zr)/12 + sc (c - BASE - cr)/12

// ------------------------------------------------------------------ the run
static volatile sig_atomic_t interrupted = 0; static void on_int(int) { interrupted = 1; }
// Near misses: after a counter the tail B(u) = 1001111011110 (111100)^u 1111000111 can come; the next level halts for (all tried) odd u >= 17.
static int near_u(const string& t) { static const string A = "1001111011110", Z = "1111000111"; if (t.size() < A.size() + Z.size() || t.compare(0, A.size(), A) || (t.size() - A.size() - Z.size()) % 6) return -1; int u = (t.size() - A.size() - Z.size()) / 6; for (int i = 0; i < u; i++) if (t.compare(A.size() + 6 * i, 6, "111100")) return -1; return t.compare(A.size() + 6 * u, Z.size(), Z) ? -1 : u; }
struct Run { map<int, long> near; long near_from = -1, best_level = 0; int best = -1; Num N; Map f; string tail; long level = 0, counters = 0; double digits = 0, spent = 0; u64 res = 0; map<std::pair<string, int>, Rule> rules; map<std::tuple<string, bool, int, int>, End> ends; double tr = 0, ta = 0;
  void start(long b, const string& T) { N.U.assign(16, 0); N.U[0] = b; N.n = 1; stats(N); tail = T; res = b % P; }
  void normal() { reduce(f); apply(N, f); f = Map(); }
  int go(long levels, double secs, const std::function<void(Run&)>& tick) {                       // 0: stopped, 1: HALT
    if (near_from < 0) near_from = level; double t0 = now(), end = t0 + secs; const u64 inv48 = powp(48, P - 2), inv4 = powp(4, P - 2), inv12 = powp(12, P - 2); St s1, s2; s1.W = rep("100111", 4); long v1 = settle(s1); s2.W = "111100" + rep("110011", 4) + "1"; long v2 = settle(s2);
    while (level < levels && now() < end && !interrupted) { tick(*this); reduce(f); if (f.M >> 44 || f.s > 40) normal(); int m = mod48(N, f);
      if (tail != TS) { auto k = std::make_pair(tail, m); auto it = rules.find(k); if (it == rules.end()) it = rules.emplace(k, learn(tail, m)).first; const Rule& R = it->second; if (R.halt) { printf("*** HALT after level %ld, tail %s, b mod 48 = %d\n", level, tail.c_str(), m); return 1; }
        long g = std::__gcd(std::__gcd(R.num, 48L), std::labs(R.add)), num = R.num / g, add = R.add / g, d = 48 / g; int s = 0, e = 0; while (d % 2 == 0) d /= 2, s++; while (d % 3 == 0) d /= 3, e++; if (d != 1) die("denominator");
        i128 unit = (i128)(f.e ? 3 : 1) << f.s; f.A = f.A * num + unit * add; f.M *= num; f.s += s; f.e += e; reduce(f); if (f.e > 1) die("two factors 3"); res = mulp((mulp(res, modp(R.num)) + modp(R.add)) % P, inv48); tail = R.tail; level += R.levels; continue; }
      // counter: b := 2b + 4, then U = V = (b-6)/4 (b was odd) or U = 2V = b/2 - 6 (b was even, one more digit 0)
      const bool nested = !(m & 1); i128 unit = (i128)(f.e ? 3 : 1) << f.s; Map g = f; if (nested) g.A -= 4 * unit; else { g.A -= unit; g.s++; } reduce(g); double q0 = now(); apply(N, g); ta += now() - q0; f = Map(); res = (2 * res + 4) % P; N.U[N.n] = N.U[N.n + 1] = 0; size_t bytes = 8 * N.n + 8; if (N.n < 2 && N.U[0] < (nested ? 125u : 64u)) die("b too small");
      At x; const St& s0 = nested ? s2 : s1; long sum = nested ? v2 : v1; x.n = number(s0, sum); if (x.n == NONE) x.a = s0; else x.row = rowof(x.n); q0 = now(); read_digits((const u8*)N.U.data(), bytes, x, sum); tr += now() - q0; long fed = 8 * (long)bytes; digits += fed; St a = x.row != NONE ? word(rownode[x.row]) : x.n != NONE ? word(x.n) : x.a;
      Map h; h.M = nested ? 2 : 4; h.A = nested ? 12 : 6; int b12 = mod48(N, h) % 12, zr = mod((i128)b12 + 1 - fed, 12), cr = nested ? b12 : 0; auto k = std::make_tuple(a.W, a.wait, zr, nested ? cr : -1); auto it = ends.find(k); if (it == ends.end()) it = ends.emplace(k, finish(a, zr, cr, nested)).first; const End& e = it->second;
      if (e.halt) { printf("*** HALT in counter level %ld, word %s\n", level, a.W.c_str()); return 1; }
      // 12 b' = 12 b + 12 (5V - ones - nested + sum + e.v) + sz (z - BASE - zr) + sc (b - BASE - cr),  z = b + 1 - fed
      long small = sum + e.v - N.ones - nested, B1 = 12 + e.sz + e.sc; f.M = nested ? 2 * B1 + 30 : 4 * B1 + 60; f.A = (i128)B1 * h.A + (i128)12 * small + (i128)e.sz * (1 - fed - BASE - zr) - (nested ? (i128)e.sc * (BASE + cr) : 0); f.s = 2; f.e = 1;
      { u64 V = mulp((res + P - (nested ? 12 : 6)) % P, inv4), y = (mulp(res, 12) + mulp(V, 60) + modp((i128)12 * small)) % P; y = (y + mulp(modp(e.sz), (res + modp((i128)1 - fed - BASE - zr)) % P)) % P; if (nested) y = (y + mulp(modp(e.sc), (res + modp(-(i128)BASE - cr)) % P)) % P; res = mulp(y, inv12); }
      tail = e.tail; level++; counters++; { int u = near_u(tail); if (u >= 0) { near[u]++; if (u > best) best = u, best_level = level; } } }
    spent += now() - t0; return 0; }
  bool save(const string& fn) { normal(); if (residue(N) != res) die("RESIDUE CHECK FAILED"); FILE* o = fopen((fn + ".tmp").c_str(), "wb"); if (!o) return false; fprintf(o, "hunt80 1\n%ld %ld %.0f %.0f %llu %zu\n%s\n", level, counters, digits, spent, (unsigned long long)res, N.n, tail.c_str()); bool ok = fwrite(N.U.data(), 8, N.n, o) == N.n; ok &= !fflush(o) && !fsync(fileno(o)); ok &= !fclose(o); if (ok) { rename(fn.c_str(), (fn + ".old").c_str()); ok = !rename((fn + ".tmp").c_str(), fn.c_str()); } return ok; }
  void near_save(const string& fn) { FILE* o = fopen((fn + ".near").c_str(), "w"); if (!o) return; fprintf(o, "%ld %ld %d %ld\n", level, near_from, best, best_level); for (auto& x : near) fprintf(o, "%d %ld\n", x.first, x.second); fclose(o); }
  void near_load(const string& fn) { FILE* i = fopen((fn + ".near").c_str(), "r"); if (!i) return; long l, f, bl, c; int b, u; if (fscanf(i, "%ld %ld %d %ld", &l, &f, &b, &bl) == 4 && l == level) { near_from = f; best = b; best_level = bl; while (fscanf(i, "%d %ld", &u, &c) == 2) near[u] = c; } fclose(i); }
  void near_show() { printf("   near misses since level %ld: ", near_from); for (auto& x : near) printf("u=%d: %ld  ", x.first, x.second); printf("| best u = %d at level %ld, a halt needs 17\n", best, best_level); }
  bool load(const string& fn) { FILE* i = fopen(fn.c_str(), "rb"); if (!i) return false; unsigned long long r; static char t[70000]; int ver; if (fscanf(i, "hunt80 %d\n%ld %ld %lf %lf %llu %zu\n%69999s", &ver, &level, &counters, &digits, &spent, &r, &N.n, t) != 8 || fgetc(i) != '\n') die("bad file " + fn); tail = t; res = r; N.U.assign(N.n + 64, 0); if (fread(N.U.data(), 8, N.n, i) != N.n) die("file too short: " + fn); fclose(i); stats(N); if (residue(N) != res) die("file damaged: " + fn); f = Map(); return true; }
  long bits() const { return 64 * (long)N.n - __builtin_clzll(N.U[N.n - 1]); } };

static int test() { int good = 0, bad = 0;
  // 1. the starts of the three machines from the blank tape (the table is no. 108; no. 80 starts in C with left and right exchanged, no. 91 in D)
  struct { int no, s; bool mir; long step, b; } S[] = {{108, 0, false, 4433865, 670}, {80, 2, false, 8052191, 904}, {91, 3, false, 54698596, 2361}};
  for (auto& q : S) { bool ok = false; plain("", q.s, q.step + 10, [&](long n, long b, const string& T) { if (n == q.step && b == q.b && T == TR) ok = true; return true; }); printf("no. %d: level start b = %ld with tail R at step %ld of the plain machine: %s\n", q.no, q.b, q.step, ok ? "yes" : "NO"); (ok ? good : bad)++; }
  // 2. the visits (function level) against the plain machine, then the program against the visits
  std::mt19937_64 g(7); const char* TT[] = {"10011110111100111", "1001111011110111", "10011110111110111", "100111101111001"};
  { int same = 0, diff = 0; for (int k = 0; k < 16; k++) { long b = 60 + g() % 60; string T = TT[k % 4]; long b1 = -1; string t1; plain("0011111100" + rep("10111", b) + T, 3, 2000000000, [&](long, long x, const string& t) { b1 = x; t1 = t; return false; }); Lev L = level(rep("100", b + 1) + T); (b1 == b + L.visits && t1 == L.tail ? same : diff)++; } printf("next level by visits and by the plain machine: %d equal, %d different\n", same, diff); (diff ? bad : good)++; }
  { long same = 0; int diff = 0; double end = now() + 45; for (int k = 0; k < 4000 && now() < end; k++) { long b = 260 + g() % 300; string T = TT[k % 4]; Run r; r.start(b, T); map<long, string> seen; long x = b; string t = T; for (int j = 0; j < 4; j++) { Lev L = level(rep("100", x + 1) + t); x += L.visits; t = L.tail; seen[x] = t; if (x > 9000) break; }
      for (int j = 0; j < 4; j++) { r.go(r.level + 1, 1e9, [](Run&) {}); r.normal(); if (r.N.n > 1 || (long)r.N.U[0] > x) break; auto it = seen.find(r.N.U[0]); if (it == seen.end() || it->second != r.tail) { diff++; printf("  different: start %ld %s\n", b, T.c_str()); break; } same++; } } printf("the program against the visits: %ld levels equal, %d different\n", same, diff); (diff ? bad : good)++; }
  // 3. a level that is known to halt (counter with 38 digits)
  { Run r; r.start(309237640565, TS); bool h = false; for (int j = 0; j < 40 && !h; j++) h = r.go(r.level + 1, 1e9, [](Run&) {}) == 1; printf("the known halting level is %s\n", h ? "found" : "MISSED"); (h ? good : bad)++; }
  // 4. fast reader against the slow one on random digits, many lengths; and the slow one against words alone
  { bool ok = true; long tot = 0; for (int k = 0; k < 300 && ok; k++) { size_t n = k < 250 ? 12000 + g() % 60000 : 1000000 + g() % 1000000; vector<u8> d(n); for (auto& c : d) c = g(); St w; w.W = rep("100111", 4); settle(w); long o = 0; At x, y; x.n = number(w, o); x.row = rowof(x.n); y = x; long a = o, b = o; read_digits(d.data(), n, x, a); scalar(d.data(), d.data() + n, y, b); ok = a == b && same(x, y); tot += n;
      if (k % 50 == 0) { St z = w; long c = 0, c2 = o; At q; q.n = number(w, c); c = 0; q.row = rowof(q.n); for (size_t i = 0; i < 12000; i++) for (int j = 0; j < 8; j++) c += feed(z, d[i] >> j & 1); scalar(d.data(), d.data() + 12000, q, c2); St f = q.row != NONE ? word(rownode[q.row]) : q.n != NONE ? word(q.n) : q.a; long of; if (!eqv(f, z, of, 8) || c2 - of != c) ok = false; } } printf("reader: 300 random numbers, %ld digits: %s\n", 8 * tot, ok ? "ok" : "DIFFERENT"); (ok ? good : bad)++; }
  printf("%s (%d good, %d bad)\n", bad ? "FAILED" : "ALL OK", good, bad); return bad != 0; }

int main(int argc, char** argv) {
  setvbuf(stdout, 0, _IOLBF, 0); if (argc < 2) { printf("usage: hunt80 test | 80 | 91 | 108 [-t threads] [-r rows/1000] [-n states/million] [-l level] [-s seconds]\n"); return 2; } NT = std::max(1u, std::thread::hardware_concurrency()); long lev = 1L << 60; double secs = 1e18; string what = argv[1], fn;
  for (int i = 2; i + 1 < argc; i += 2) { string o = argv[i]; double v = atof(argv[i + 1]); if (o == "-t") NT = v; else if (o == "-r") MAXR = v * 1000; else if (o == "-n") MAXN = v * 1e6; else if (o == "-l") lev = v; else if (o == "-s") secs = v; else if (o == "-f") fn = argv[i + 1]; else die("option " + o); }
  if (MAXR > 4000000u) MAXR = 4000000u; init_tables(); Pool pl; pool = &pl; if (what == "test") return test();
  if (what == "speed") { std::mt19937_64 g(1); vector<u8> d(80000000); St w; w.W = rep("100111", 4); settle(w); long o = 0; At x; x.n = number(w, o); x.row = rowof(x.n); double t0 = now(), all = 0; while (now() - t0 < std::min(secs, 1e4)) { for (size_t i = 0; i < d.size(); i += 8) { u64 q = g(); memcpy(&d[i], &q, 8); } long c = cold, gp = gaps, sum = 0; double t = now(); read_digits(d.data(), d.size(), x, sum); t = now() - t; At y = x; double t2 = now(); read_digits(d.data(), d.size(), y, sum); double again = 8.0 * d.size() / (now() - t2) / 1e9; all += 8.0 * d.size(); printf("%.2e digits read; %.2f billion digits per second; states %u rows %u, digits by simulation: 1 in %.0f, gaps 1 in %.0f bytes, redo %ld; the same digits again: %.2f\n", all, 8.0 * d.size() / t / 1e9, nn, nr, 8.0 * d.size() / std::max(1L, cold - c), (double)d.size() / std::max(1L, gaps - gp), redo, again); } return 0; } if (what == "bench") { std::mt19937_64 g(5); Run r; size_t n = 750000; r.N.U.assign(n + 64, 0); for (size_t i = 0; i < n; i++) r.N.U[i] = g(); r.N.n = n; stats(r.N); r.tail = TR; r.res = residue(r.N); double line = now() + 10, t1 = now(), d1 = 0; secs = std::min(secs, 1e5);
    r.go(1L << 60, secs, [&](Run& q) { if (now() > line) { printf("numbers with %ld digits: %.2f billion digits per second (last 10 s); states %u rows %u memory about %.1f GB; number work %.0f %%\n", q.bits(), (q.digits - d1) / (now() - t1) / 1e9, nn, nr, (nr * 1024.0 + nn * 58.0) / 1e9 + 0.2, 100 * q.ta / (q.ta + q.tr)); d1 = q.digits; t1 = now(); line = t1 + 10; } }); return 0; }
  long b0 = what == "108" ? 670 : what == "80" ? 904 : what == "91" ? 2361 : 0; if (!b0) die("80, 91 or 108"); if (fn.empty()) fn = "hunt80_" + what + ".ckpt"; signal(SIGINT, on_int); signal(SIGTERM, on_int);
  Run r; if (r.load(fn)) r.near_load(fn), printf("continues from level %ld (%s)\n", r.level, fn.c_str()); else r.start(b0, TR), printf("starts at b = %ld\n", b0); double t0 = now(), before = r.spent, line = 0, ck = now() + 600;
  auto show = [&](Run& q) { double t = before + now() - t0; printf("no. %s level %ld  counters %ld  digits of b %ld  read %.3e  time %.2f h  states %u  rows %u  cold %.2e  redo %ld  (read %.0f s, number %.0f s)  check %llu\n", what.c_str(), q.level, q.counters, q.bits(), q.digits, t / 3600, nn, nr, (double)cold.load(), redo, q.tr, q.ta, (unsigned long long)q.res); q.near_show(); };
  auto tick = [&](Run& q) { double t = now(); if (t > line) { show(q); line = t + 60; } if (t > ck) { q.spent = before + t - t0; if (!q.save(fn)) printf("checkpoint could not be written\n"); q.near_save(fn); ck = now() + 600; } };
  int h = r.go(lev, secs, tick); r.spent = before + now() - t0; if (h == 0) { r.save(fn); r.near_save(fn); show(r); printf("no halt so far; saved in %s\n", fn.c_str()); } else show(r); return h ? 0 : 3; }
