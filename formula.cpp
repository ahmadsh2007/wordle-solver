#include "formula.hpp"

#include <stdexcept>
#include <algorithm>
#include <cmath>

int feedback(const std::string& guess, const std::string& answer) {
    int result[5] = {0, 0, 0, 0, 0};
    int remaining[26] = {0};

    // Pass 1: greens. Count the answer letters that are NOT green.
    for (int i = 0; i < 5; ++i) {
        if (guess[i] == answer[i]) {
            result[i] = 2;
        }
        else {
            ++remaining[answer[i] - 'a'];
        }
    }

    // Pass 2: yellows, left to right, using the unmatched letters.
    for (int i = 0; i < 5; ++i) {
        if (result[i] == 2) continue;
        int idx = guess[i] - 'a';
        if (remaining[idx] > 0) {
            result[i] = 1;
            --remaining[idx];
        }
    }

    int code = 0;
    for (int i = 0; i < 5; ++i) code = code * 3 + result[i];
    return code;
}

Score scoreGuess(const std::string& guess, const std::vector<std::string>& candidates) {
    Score s{};
    s.counts.fill(0);

    for (const auto& c : candidates) {
        ++s.counts[feedback(guess, c)];
    }

    const double N = static_cast<double>(candidates.size());
    s.H = s.E = 0.0;
    for (const int n : s.counts) {
        if (n == 0) continue;                   // skip: 0 * log2 0 treated as 0
        double p = n / N;
        s.H -= p * std::log2(p);                // H = -sum p log2 p
        s.E += static_cast<double>(n) * n / N;  // E = sum n ^ 2 / N
    }
    return s;
}

static double positionalScore(const std::string& guess, const std::vector<std::string>& candidates) {
    double total = 0.0;
    for (int p = 0; p < 5; ++p) {
        int hits = 0;
        for (const auto& c : candidates) {
            if (c[p] == guess[p]) ++hits;
        }
        total += static_cast<double>(hits) / candidates.size();
    }
    return total;
}

std::string bestGuess(const std::vector<std::string>& pool, const std::vector<std::string>& candidates, Score& bestScore) {
    if (candidates.empty()) throw std::invalid_argument("no candidates");

    if ((int) candidates.size() <= 2) {
        bestScore = scoreGuess(candidates[0], candidates);
        return candidates[0];
    }

    const double eps = 1e-9;
    std::string best;
    bool haveBest = false;
    bool bestIsCand = false;
    double bestPos = 0.0;

    for (const auto& g : pool) {
        Score s = scoreGuess(g, candidates);
        bool isCand = std::find(candidates.begin(), candidates.end(), g) != candidates.end();

        bool better = false;
        double pos = 0.0;
        if (!haveBest or s.H > bestScore.H + eps) {
            better = true;
        }
        else if (std::abs(s.H - bestScore.H) <= eps) {
            if (isCand and !bestIsCand) {
                better = true;
            }
            else if (isCand == bestIsCand) {
                pos = positionalScore(g, candidates);
                if (bestPos == 0.0) bestPos = positionalScore(best, candidates);
                if (pos > bestPos + eps) better = true;
            }
        }

        if (better) {
            best = g;
            bestScore = s;
            bestIsCand = isCand;
            bestPos = (pos != 0.0) ? pos : 0.0;
            haveBest = true;
        }
    }

    return best;
}