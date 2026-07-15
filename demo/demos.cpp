#include "demos.hpp"
#include "../rng.hpp"
 
#include "../algorithms/randomized.hpp"
#include "../algorithms/treap.hpp"
#include "../algorithms/skiplist.hpp"
#include "../ds/bloomfilter.hpp"
#include "../ds/count_min_sketch.hpp"
#include "../ds/hyper_log_log.hpp"
#include "../ds/minhash.hpp"
#include "../ds/cuckoo_filter.hpp"
#include "../ds/flajolet_martin.hpp"
#include "../ds/count_sketch.hpp"
#include "../ds/quotient_filter.hpp"
 
#include <algorithm>
#include <iomanip>
#include <map>
#include <numeric>
#include <set>
#include <sstream>
 
std::vector<DemoResult> gDemos;
int                     gSelected = 0;
 
// ─────────────────────────────────────────────────────────────
//  Helpers
// ─────────────────────────────────────────────────────────────
static std::string fmt(double v, int prec = 4) {
    std::ostringstream ss;
    ss << std::fixed << std::setprecision(prec) << v;
    return ss.str();
}
 
// ─────────────────────────────────────────────────────────────
void buildDemos() {
    gDemos.clear();
 
    // ── 1. Fisher-Yates ──────────────────────────────────────
    {
        DemoResult d;
        d.title = "1. Fisher-Yates Shuffle";
 
        std::vector<int> arr(20);
        std::iota(arr.begin(), arr.end(), 1);
        d.lines.push_back("Original: [1 2 3 ... 20]");
 
        fisherYatesShuffle(arr);
 
        std::ostringstream ss;
        for (int v : arr) ss << v << " ";
        d.lines.push_back("Shuffled: " + ss.str());
        d.lines.push_back("Each permutation is equally likely.");
        d.lines.push_back("Time: O(n)   Space: O(1)");
        d.arr = arr;
        gDemos.push_back(d);
    }
 
    // ── 2. Randomized Quicksort ──────────────────────────────
    {
        DemoResult d;
        d.title = "2. Randomized Quicksort";
 
        std::vector<int> arr(18);
        std::iota(arr.begin(), arr.end(), 1);
        std::shuffle(arr.begin(), arr.end(), gRng);
        std::vector<std::pair<int,int>> swapLog;
        std::vector<int> before = arr;
 
        randQS(arr, 0, (int)arr.size() - 1, swapLog);
 
        std::ostringstream ss, ss2;
        for (int v : before) ss  << v << " ";
        for (int v : arr)    ss2 << v << " ";
        d.lines.push_back("Before: " + ss.str());
        d.lines.push_back("After:  " + ss2.str());
        d.lines.push_back("Swaps:  " + std::to_string(swapLog.size()));
        d.lines.push_back("Expected O(n log n), worst O(n²) with prob O(1/n!)");
        d.arr = arr;
        gDemos.push_back(d);
    }
 
    // ── 3. Randomized QuickSelect ────────────────────────────
    {
        DemoResult d;
        d.title = "3. Randomized QuickSelect";
 
        std::vector<int> arr = {42,17,3,99,56,8,71,35,24,88};
        for (int k = 0; k < (int)arr.size(); ++k) {
            int res = randQuickSelect(arr, k);
            d.bars.push_back({"k=" + std::to_string(k + 1), (double)res});
        }
        d.lines.push_back("Array: {42,17,3,99,56,8,71,35,24,88}");
        d.lines.push_back("Finds k-th smallest in expected O(n) time");
        d.lines.push_back("Uses random pivot selection — Las Vegas algo");
        d.arr = arr;
        gDemos.push_back(d);
    }
 
    // ── 4. Reservoir Sampling ────────────────────────────────
    {
        DemoResult d;
        d.title = "4. Reservoir Sampling (k=5 from 50)";
 
        std::vector<int> stream(50);
        std::iota(stream.begin(), stream.end(), 1);
        auto res = reservoirSample(stream, 5);
 
        std::ostringstream ss;
        for (int v : res) ss << v << " ";
        d.lines.push_back("Stream: [1..50]   k = 5");
        d.lines.push_back("Sample: " + ss.str());
        d.lines.push_back("Each item has equal k/n probability of selection.");
        d.lines.push_back("Works in a single pass — O(k) space.");
 
        // Frequency histogram over 1000 trials (items 1-20)
        std::vector<int> freq(51, 0);
        for (int t = 0; t < 1000; ++t)
            for (int v : reservoirSample(stream, 5)) freq[v]++;
 
        for (int i = 1; i <= 20; ++i)
            d.bars.push_back({std::to_string(i), (double)freq[i]});
        d.lines.push_back("Bar chart: frequency of items 1-20 in 1000 trials");
        gDemos.push_back(d);
    }
 
    // ── 5. Miller-Rabin ──────────────────────────────────────
    {
        DemoResult d;
        d.title = "5. Miller-Rabin Primality Test";
 
        std::vector<uint64_t> tests = {
            2, 3, 7, 97, 561, 1000003, 104729,
            15485863, 982451653, 1000000007,
            999999999999999989ULL
        };
        for (uint64_t n : tests) {
            bool prime = millerRabin(n, 20);
            d.lines.push_back(std::to_string(n) +
                " → " + (prime ? "PRIME" : "COMPOSITE"));
            d.bars.push_back({std::to_string(n % 100000), prime ? 1.0 : 0.5});
        }
        d.lines.push_back("Error probability ≤ 4^-k per round (k=20 rounds)");
        gDemos.push_back(d);
    }
 
    // ── 6. Karger's Min-Cut ──────────────────────────────────
    {
        DemoResult d;
        d.title = "6. Karger's Min-Cut (Petersen graph)";
 
        // Petersen graph: n=10, m=15, true min-cut=3
        KargerGraph g;
        g.n = 10;
        g.edges = {
            {0,1},{1,2},{2,3},{3,4},{4,0},       // outer pentagon
            {5,7},{7,9},{9,6},{6,8},{8,5},        // inner pentagram
            {0,5},{1,6},{2,7},{3,8},{4,9}         // spokes
        };
 
        int best = kargerRepeated(g, 200);
        d.lines.push_back("Petersen graph: n=10, m=15, true min-cut=3");
        d.lines.push_back("Karger (200 trials) found min-cut = " +
                          std::to_string(best));
        d.lines.push_back("Success prob per trial: Ω(2/(n(n-1)))");
        d.lines.push_back("With n² log n trials, failure prob → 0");
 
        // Distribution over 100 single runs
        std::map<int,int> hist;
        for (int i = 0; i < 100; ++i) hist[kargerMinCut(g)]++;
        for (auto& [cut, cnt] : hist)
            d.bars.push_back({"cut=" + std::to_string(cut), (double)cnt});
        gDemos.push_back(d);
    }
 
    // ── 7. Freivalds' Algorithm ──────────────────────────────
    {
        DemoResult d;
        d.title = "7. Freivalds' Algorithm";
 
        Matrix A = {{1,2,3,4},{5,6,7,8},{9,10,11,12},{13,14,15,16}};
        Matrix B = {{1,0,0,0},{0,1,0,0},{0,0,1,0},{0,0,0,1}};  // identity
        Matrix C      = A;                 // A × I = A  — correct
        Matrix Cwrong = A; Cwrong[0][0]++; // off by one — wrong
 
        bool okC = freivalds(A, B, C,      20);
        bool okW = freivalds(A, B, Cwrong, 20);
 
        d.lines.push_back("A × I = A  →  Freivalds says: " +
                          std::string(okC ? "CORRECT" : "WRONG"));
        d.lines.push_back("A × I ≠ C' →  Freivalds says: " +
                          std::string(!okW ? "CAUGHT" : "MISSED (rare)"));
        d.lines.push_back("Rounds=20  Error prob ≤ 2^-20 ≈ 9.5×10⁻⁷");
        d.lines.push_back("Verifies n×n product in O(kn²) vs O(n³) multiply");
        d.lines.push_back("Las Vegas variant: re-run until confident");
        gDemos.push_back(d);
    }
 
    // ── 8. Morris Approximate Counting ──────────────────────
    {
        DemoResult d;
        d.title = "8. Morris Approximate Counting";
 
        for (int actual : {100, 1000, 10000, 100000}) {
            MorrisCounter mc;
            for (int i = 0; i < actual; ++i) mc.increment();
            double est = mc.estimate();
            double err = std::abs(est - actual) / actual * 100.0;
            d.lines.push_back("n=" + std::to_string(actual) +
                "  est=" + std::to_string((int)est) +
                "  err=" + std::to_string((int)err) + "%");
            d.bars.push_back({std::to_string(actual), err});
        }
        d.lines.push_back("Uses O(log log n) bits — vs O(log n) exact");
        d.lines.push_back("Expected error: O(√n) — but tiny memory!");
        gDemos.push_back(d);
    }
 
    // ── 9. Monte Carlo Pi ────────────────────────────────────
    {
        DemoResult d;
        d.title = "9. Monte Carlo π Estimation";
 
        auto res = monteCarloPi(3000);
        d.lines.push_back("n = 3000 random points in [-1,1]²");
        d.lines.push_back("Inside unit circle: " + std::to_string(res.inside));
        d.lines.push_back("π ≈ 4 × inside/n = " + fmt(res.pi, 6));
        d.lines.push_back("True π ≈ 3.141592653589793");
        d.lines.push_back("Error = O(1/√n) by CLT");
        d.pts    = res.pts;
        d.ptsIn  = res.inCircle;
        gDemos.push_back(d);
    }
 
    // ── 10. 2D Random Walk ───────────────────────────────────
    {
        DemoResult d;
        d.title = "10. 2D Random Walk";
 
        d.walk = randomWalk(500);
        auto [fx, fy] = d.walk.back();
        d.lines.push_back("500 steps on ℤ²  (N/S/E/W equally likely)");
        d.lines.push_back("End pos: (" + std::to_string(fx) +
                          ", " + std::to_string(fy) + ")");
        d.lines.push_back("Expected displacement: O(√n)");
        d.lines.push_back("Recurrent in 2D: returns to origin almost surely");
        gDemos.push_back(d);
    }
 
    // ── 11. Las Vegas Bogosort ───────────────────────────────
    {
        DemoResult d;
        d.title = "11. Las Vegas Bogosort";
 
        for (int sz = 2; sz <= 7; ++sz) {
            std::vector<int> arr(sz);
            std::iota(arr.begin(), arr.end(), 1);
            std::shuffle(arr.begin(), arr.end(), gRng);
            int iters = bogosort(arr);
            // expected = n! shuffles
            int expected = 1;
            for (int i = 1; i <= sz; ++i) expected *= i;
            d.lines.push_back("n=" + std::to_string(sz) +
                " → " + std::to_string(iters) +
                " shuffles  (expected: " + std::to_string(expected) + " = n!)");
            d.bars.push_back({std::to_string(sz), (double)iters});
        }
        d.lines.push_back("Expected: O(n·n!) shuffles per sort");
        d.lines.push_back("Classic Las Vegas: always correct, random runtime");
        gDemos.push_back(d);
    }
 
    // ── 12. Treap ────────────────────────────────────────────
    {
        DemoResult d;
        d.title = "12. Treap (Randomized BST)";
 
        Treap t;
        for (int k : {50,25,75,12,37,62,88,6,18,31,43}) t.insert(k);
 
        std::vector<int> inord;
        t.inorder(t.root, inord);
 
        std::ostringstream ss;
        for (int v : inord) ss << v << " ";
        d.lines.push_back("Inserted: {50,25,75,12,37,62,88,6,18,31,43}");
        d.lines.push_back("Inorder:  " + ss.str());
        d.lines.push_back("find(37): " + std::string(t.find(37) ? "YES" : "NO"));
        d.lines.push_back("find(99): " + std::string(t.find(99) ? "YES" : "NO"));
        d.lines.push_back("Random priorities → balanced w.h.p.");
        d.lines.push_back("O(log n) expected for insert/delete/find");
        d.arr = inord;
        gDemos.push_back(d);
    }
 
    // ── 13. Skip List ────────────────────────────────────────
    {
        DemoResult d;
        d.title = "13. Skip List";
 
        SkipList sl;
        for (int v : {3,6,7,9,12,19,21,25,26}) sl.insert(v);
 
        d.skipLanes = sl.lanes();
        d.lines.push_back("Inserted: {3,6,7,9,12,19,21,25,26}");
        d.lines.push_back("find(19): " + std::string(sl.find(19) ? "YES" : "NO"));
        d.lines.push_back("find(15): " + std::string(sl.find(15) ? "YES" : "NO"));
        d.lines.push_back("Each element promoted with prob 0.5");
        d.lines.push_back("Expected O(log n) search/insert/delete");
        gDemos.push_back(d);
    }
 
    // ── 15. Bloom Filter ─────────────────────────────────────
    {
        DemoResult d;
        d.title = "15. Bloom Filter";
 
        BloomFilter bf(256, 5);
        for (auto& w : {"apple","banana","cherry","date","elderberry",
                        "fig","grape","honeydew","kiwi","lemon"})
            bf.add(w);
 
        d.lines.push_back("m=256 bits, k=5 hash functions");
        d.lines.push_back("Inserted 10 fruits");
        for (auto& w : {"apple","mango","cherry","papaya","lemon","orange"}) {
            bool r = bf.contains(w);
            d.lines.push_back("contains(\"" + std::string(w) + "\"): " +
                              (r ? "YES (may be FP)" : "NO (definite)"));
        }
        d.lines.push_back("Est. false-positive rate: " + fmt(bf.fpRate()));
        d.bits = bf.bits;
        gDemos.push_back(d);
    }
 
    // ── 16. Count-Min Sketch ─────────────────────────────────
    {
        DemoResult d;
        d.title = "16. Count-Min Sketch";
 
        CountMinSketch cms(32, 4);
        std::vector<std::pair<std::string,int>> inserts = {
            {"foo",10},{"bar",5},{"baz",3},{"foo",7},{"qux",1},{"bar",2}
        };
        for (auto& [k,v] : inserts) cms.add(k, v);
 
        d.lines.push_back("w=32 cols, d=4 rows");
 
        std::map<std::string,int> truth;
        for (auto& [k,v] : inserts) truth[k] += v;
        for (auto& [k,v] : truth) {
            int est = cms.estimate(k);
            d.lines.push_back("\"" + k + "\": true=" + std::to_string(v) +
                              "  est=" + std::to_string(est));
            d.bars.push_back({k, (double)est});
        }
        d.lines.push_back("Never underestimates — may overcount by ε·n");
        d.lines.push_back("Space: O(1/ε · log 1/δ) — sub-linear!");
 
        // Expose the raw table (first 12 cols) as a heat-map
        d.grid.resize(cms.table.size());
        for (int r = 0; r < (int)cms.table.size(); ++r)
            d.grid[r] = std::vector<int>(cms.table[r].begin(),
                                         cms.table[r].begin() +
                                         std::min(12, (int)cms.table[r].size()));
        d.gridLabel = "CMS Table (4×32, first 12 cols shown)";
        gDemos.push_back(d);
    }
 
    // ── 17. HyperLogLog ──────────────────────────────────────
    {
        DemoResult d;
        d.title = "17. HyperLogLog";
 
        HyperLogLog hll(8);
        constexpr int actual = 5000;
        for (int i = 0; i < actual; ++i)
            hll.addStr("item_" + std::to_string(i));
 
        double est = hll.estimate();
        double err = std::abs(est - actual) / actual * 100.0;
 
        d.lines.push_back("Added " + std::to_string(actual) + " unique strings");
        d.lines.push_back("HyperLogLog estimate: " + fmt(est, 1));
        d.lines.push_back("Error: " + fmt(err, 2) + "%  (expected ≈1.04/√m)");
        d.lines.push_back("b=8, m=256 registers — uses only 256 bytes!");
 
        // Register value frequency histogram
        std::vector<int> rfreq(20, 0);
        for (uint8_t r : hll.regs) rfreq[std::min((int)r, 19)]++;
        for (int i = 0; i < 20; ++i)
            d.bars.push_back({"r=" + std::to_string(i), (double)rfreq[i]});
        gDemos.push_back(d);
    }
 
    // ── 18. MinHash ──────────────────────────────────────────
    {
        DemoResult d;
        d.title = "18. MinHash (Jaccard Similarity)";
 
        // A = {1..50},  B = {25..75}
        // |A∩B| = 26,  |A∪B| = 75,  true J ≈ 0.3467
        MinHash mA(128), mB(128);
        std::set<int> A, B;
        for (int i = 1;  i <= 50; ++i) { mA.add(i); A.insert(i); }
        for (int i = 25; i <= 75; ++i) { mB.add(i); B.insert(i); }
 
        std::set<int> inter, uni;
        for (int v : A) { if (B.count(v)) inter.insert(v); uni.insert(v); }
        for (int v : B)  uni.insert(v);
 
        double trueJ = (double)inter.size() / uni.size();
        double estJ  = MinHash::jaccard(mA, mB);
 
        d.lines.push_back("A = {1..50},  B = {25..75}");
        d.lines.push_back("|A∩B|=" + std::to_string(inter.size()) +
                          "  |A∪B|=" + std::to_string(uni.size()));
        d.lines.push_back("True Jaccard:   " + fmt(trueJ));
        d.lines.push_back("MinHash est:    " + fmt(estJ));
        d.lines.push_back("Error: " + fmt(std::abs(estJ - trueJ) * 100, 2) +
                          "%  (k=128 permutations)");
        d.lines.push_back("Std error: 1/√k = " + fmt(1.0 / std::sqrt(128)));
        gDemos.push_back(d);
    }
 
    // ── 19. Cuckoo Filter ────────────────────────────────────
    {
        DemoResult d;
        d.title = "19. Cuckoo Filter";
 
        CuckooFilter cf(64);
        constexpr int n = 80;
        std::vector<std::string> items;
        for (int i = 0; i < n; ++i) {
            std::string s = "elem_" + std::to_string(i);
            cf.insert(s);
            items.push_back(s);
        }
 
        d.lines.push_back("64 buckets × 4 slots, 8-bit fingerprints");
        d.lines.push_back("Inserted " + std::to_string(n) + " items");
 
        int hits = 0;
        for (auto& s : items) if (cf.contains(s)) ++hits;
        d.lines.push_back("Membership checks: " + std::to_string(hits) +
                          "/" + std::to_string(n) + " correct");
 
        int fp = 0;
        for (int i = n; i < n + 200; ++i)
            if (cf.contains("elem_" + std::to_string(i))) ++fp;
 
        d.lines.push_back("Load factor: " + fmt(cf.loadFactor() * 100, 1) + "%");
        d.lines.push_back("False positives: " + std::to_string(fp) +
                          "/200 non-members");
        d.lines.push_back("Supports deletion (unlike Bloom filter)!");
        gDemos.push_back(d);
    }
 
    // ── 20. Flajolet-Martin ──────────────────────────────────
    {
        DemoResult d;
        d.title = "20. Flajolet-Martin Distinct Count";
 
        FlajoletMartin fm(16);
        constexpr int actual = 2000;
        for (int i = 0; i < actual; ++i) fm.add(gRng());
 
        double est = fm.estimate();
        double err = std::abs(est - actual) / actual * 100.0;
 
        d.lines.push_back("Added " + std::to_string(actual) +
                          " unique 64-bit values");
        d.lines.push_back("FM estimate: " + fmt(est, 0) +
                          "  (true: " + std::to_string(actual) + ")");
        d.lines.push_back("Error: " + fmt(err, 1) + "%");
        d.lines.push_back("Uses only O(log n) bits per hash function");
        d.lines.push_back("Predecessor of HyperLogLog");
        gDemos.push_back(d);
    }
 
    // ── 21. Count Sketch ─────────────────────────────────────
    {
        DemoResult d;
        d.title = "21. Count Sketch";
 
        CountSketch cs(32, 5);
        std::map<std::string,long long> truth;
        for (auto& [k,v] : std::vector<std::pair<std::string,int>>{
                {"x",100},{"y",50},{"z",25},{"x",200},{"w",10},{"y",30}}) {
            cs.add(k, v);
            truth[k] += v;
        }
 
        d.lines.push_back("w=32, d=5, ±sign hash for unbiased estimates");
        for (auto& [k,v] : truth) {
            auto est = cs.estimate(k);
            d.lines.push_back("\"" + k + "\": true=" + std::to_string(v) +
                              "  est=" + std::to_string(est));
            d.bars.push_back({k, (double)est});
        }
        d.lines.push_back("Unbiased — can estimate negative frequencies");
        d.lines.push_back("O(1/ε² · log 1/δ) space, median trick for accuracy");
        gDemos.push_back(d);
    }
 
    // ── 22. Quotient Filter ──────────────────────────────────
    {
        DemoResult d;
        d.title = "22. Quotient Filter";
 
        QuotientFilter qf(6, 8);
        std::vector<std::string> words = {"alpha","beta","gamma","delta","epsilon"};
        for (auto& w : words) qf.insert(w);
 
        d.lines.push_back("q=6 quotient bits, r=8 remainder bits");
        d.lines.push_back("64 slots total");
        for (auto& w : words)
            d.lines.push_back("contains(\"" + w + "\"): " +
                              std::string(qf.contains(w) ? "YES" : "NO"));
        d.lines.push_back("Used: " + std::to_string(qf.countUsed()) + "/64 slots");
        d.lines.push_back("Cache-friendly — better locality than Bloom filter");
        d.lines.push_back("Supports deletion and merging of filters");
        gDemos.push_back(d);
    }
}
