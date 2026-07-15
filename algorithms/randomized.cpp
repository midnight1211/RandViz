#include "randomized.hpp"
#include "../rng.hpp"

#include <algorithm>
#include <climits>
#include <cmath>
#include <functional>
#include <numeric>
#include <random>

// ── 1. Fisher-Yates ──────────────────────────────────────────
void fisherYatesShuffle(std::vector<int>& arr) {
    for (int i = (int)arr.size() - 1; i > 0; --i) {
        std::uniform_int_distribution<int> dist(0, i);
        int j = dist(gRng);
        std::swap(arr[i], arr[j]);
    }
}

// ── 2. Randomized Quicksort ──────────────────────────────────
void randQS(std::vector<int>& a, int lo, int hi,
            std::vector<std::pair<int,int>>& swapLog) {
    if (lo >= hi) return;
    std::uniform_int_distribution<int> d(lo, hi);
    int pivot_idx = d(gRng);
    std::swap(a[pivot_idx], a[hi]);
    swapLog.push_back({pivot_idx, hi});
    int pivot = a[hi], store = lo;
    for (int i = lo; i < hi; ++i) {
        if (a[i] <= pivot) {
            std::swap(a[i], a[store]);
            swapLog.push_back({i, store});
            ++store;
        }
    }
    std::swap(a[store], a[hi]);
    swapLog.push_back({store, hi});
    randQS(a, lo, store - 1, swapLog);
    randQS(a, store + 1, hi, swapLog);
}

// ── 3. Randomized QuickSelect ────────────────────────────────
int randQuickSelect(std::vector<int> a, int k) {
    int lo = 0, hi = (int)a.size() - 1;
    while (lo < hi) {
        std::uniform_int_distribution<int> d(lo, hi);
        int pi = d(gRng);
        std::swap(a[pi], a[hi]);
        int pivot = a[hi], store = lo;
        for (int i = lo; i < hi; ++i)
            if (a[i] <= pivot) std::swap(a[i], a[store++]);
        std::swap(a[store], a[hi]);
        if (store == k)      return a[store];
        else if (k < store)  hi = store - 1;
        else                 lo = store + 1;
    }
    return a[lo];
}

// ── 4. Reservoir Sampling ────────────────────────────────────
std::vector<int> reservoirSample(const std::vector<int>& stream, int k) {
    std::vector<int> res(stream.begin(),
                         stream.begin() + std::min(k, (int)stream.size()));
    for (int i = k; i < (int)stream.size(); ++i) {
        std::uniform_int_distribution<int> d(0, i);
        int j = d(gRng);
        if (j < k) res[j] = stream[i];
    }
    return res;
}

// ── 5. Miller-Rabin ──────────────────────────────────────────
static uint64_t mulmod(uint64_t a, uint64_t b, uint64_t m) {
    return (__uint128_t)a * b % m;
}

static uint64_t powmod(uint64_t base, uint64_t exp, uint64_t m) {
    uint64_t r = 1;
    base %= m;
    for (; exp; exp >>= 1) {
        if (exp & 1) r = mulmod(r, base, m);
        base = mulmod(base, base, m);
    }
    return r;
}

bool millerRabin(uint64_t n, int rounds) {
    if (n < 2) return false;
    if (n == 2 || n == 3) return true;
    if (n % 2 == 0) return false;

    uint64_t d = n - 1;
    int r = 0;
    while (d % 2 == 0) { d >>= 1; ++r; }

    std::uniform_int_distribution<uint64_t> dist(2, n - 2);
    for (int i = 0; i < rounds; ++i) {
        uint64_t a = dist(gRng);
        uint64_t x = powmod(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool composite = true;
        for (int j = 0; j < r - 1; ++j) {
            x = mulmod(x, x, n);
            if (x == n - 1) { composite = false; break; }
        }
        if (composite) return false;
    }
    return true;
}

// ── 6. Karger's Min-Cut ──────────────────────────────────────
int kargerMinCut(KargerGraph g) {
    std::vector<int> parent(g.n);
    std::iota(parent.begin(), parent.end(), 0);

    std::function<int(int)> find = [&](int x) -> int {
        return parent[x] == x ? x : parent[x] = find(parent[x]);
    };

    int verts = g.n;
    auto edges = g.edges;
    std::shuffle(edges.begin(), edges.end(), gRng);

    int idx = 0;
    while (verts > 2 && idx < (int)edges.size()) {
        auto [u, v] = edges[idx++];
        int pu = find(u), pv = find(v);
        if (pu != pv) { parent[pu] = pv; --verts; }
    }

    int cut = 0;
    for (auto [u, v] : edges)
        if (find(u) != find(v)) ++cut;
    return cut;
}

int kargerRepeated(KargerGraph g, int iters) {
    int best = INT_MAX;
    for (int i = 0; i < iters; ++i)
        best = std::min(best, kargerMinCut(g));
    return best;
}

// ── 7. Freivalds' Algorithm ──────────────────────────────────
bool freivalds(const Matrix& A, const Matrix& B, const Matrix& C, int rounds) {
    int n = (int)A.size();
    for (int round = 0; round < rounds; ++round) {
        std::vector<int> x(n);
        for (auto& v : x) v = std::uniform_int_distribution<int>(0, 1)(gRng);

        std::vector<long long> Bx(n, 0);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                Bx[i] += (long long)B[i][j] * x[j];

        std::vector<long long> ABx(n, 0);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                ABx[i] += (long long)A[i][j] * Bx[j];

        std::vector<long long> Cx(n, 0);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                Cx[i] += (long long)C[i][j] * x[j];

        for (int i = 0; i < n; ++i)
            if (ABx[i] != Cx[i]) return false;
    }
    return true;
}

// ── 8. Morris Approximate Counting ──────────────────────────
void MorrisCounter::increment() {
    double prob = 1.0 / std::pow(2.0, v);
    if (std::uniform_real_distribution<double>(0, 1)(gRng) < prob)
        ++v;
}

double MorrisCounter::estimate() const {
    return std::pow(2.0, v) - 1.0;
}

// ── 9. Monte Carlo Pi ────────────────────────────────────────
MCPiResult monteCarloPi(int n) {
    std::uniform_real_distribution<double> d(-1, 1);
    MCPiResult res;
    res.total = n;
    int inside = 0;
    for (int i = 0; i < n; ++i) {
        double x = d(gRng), y = d(gRng);
        bool in = x * x + y * y <= 1.0;
        res.pts.push_back({x, y});
        res.inCircle.push_back(in);
        if (in) ++inside;
    }
    res.inside = inside;
    res.pi = 4.0 * inside / n;
    return res;
}

// ── 10. 2D Random Walk ───────────────────────────────────────
std::vector<std::pair<int,int>> randomWalk(int steps) {
    std::vector<std::pair<int,int>> path;
    int x = 0, y = 0;
    path.push_back({x, y});
    std::uniform_int_distribution<int> d(0, 3);
    const int dx[] = {0, 0, 1, -1};
    const int dy[] = {1, -1, 0, 0};
    for (int i = 0; i < steps; ++i) {
        int dir = d(gRng);
        x += dx[dir];
        y += dy[dir];
        path.push_back({x, y});
    }
    return path;
}

// ── 11. Las Vegas Bogosort ───────────────────────────────────
int bogosort(std::vector<int> arr) {
    int iters = 0;
    while (!std::is_sorted(arr.begin(), arr.end())) {
        fisherYatesShuffle(arr);
        ++iters;
        if (iters > 100000) break;
    }
    return iters;
}
