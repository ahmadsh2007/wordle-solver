#include "formula.hpp"
#include "loadWords.hpp"

#include <algorithm>
#include <functional>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

constexpr const char* ALLOWED_WORDS = "allowedWords.txt";
constexpr const char* ANSWER_WORDS  = "answerWords.txt";
constexpr int SOLVED = kPatterns - 1;  // "22222" in base 3 = 242

struct State {
    std::vector<std::string> pool;
    std::vector<std::string> candidates;
};

static std::string patternToString(int code) {
    std::string s(5, '0');
    for (int i = 4; i >= 0; --i) {
        s[i] = static_cast<char>('0' + code % 3);
        code /= 3;
    }
    return s;
}

static bool parseReply(const std::string& r, int& code) {
    code = 0;
    for (char ch : r) {
        if (ch < '0' or ch > '2') return false;
        code = code * 3 + (ch - '0');
    }
    return true;
}

static void printGuess(const std::string& guess, const Score& s, size_t n) {
    std::cout << "\nCandidates left: " << n << '\n'
              << "Best guess: " << guess << '\n'
              << "H = " << s.H << " bits, E = " << s.E << '\n';

    std::vector<std::pair<int, int>> dist;
    for (int f = 0; f < kPatterns; ++f)
        if (s.counts[f] > 0) dist.push_back({s.counts[f], f});
    std::sort(dist.begin(), dist.end(), std::greater<>());

    std::cout << "Pattern distribution:";
    const size_t shown = std::min<size_t>(dist.size(), 12);
    for (size_t i = 0; i < shown; ++i)
        std::cout << ' ' << patternToString(dist[i].second) << ':' << dist[i].first;
    if (dist.size() > shown) std::cout << " ... (" << dist.size() - shown << " more)";
    std::cout << '\n';
}

int main() {
    const auto allowedWords = loadWords(ALLOWED_WORDS);
    const auto answerWords  = loadWords(ANSWER_WORDS);

    auto pool = allowedWords;
    pool.insert(pool.end(), answerWords.begin(), answerWords.end());
    std::sort(pool.begin(), pool.end());
    pool.erase(std::unique(pool.begin(), pool.end()), pool.end());

    auto candidates = answerWords;
    std::vector<State> history; 

    auto restoreLast = [&]() {
        pool = std::move(history.back().pool);
        candidates = std::move(history.back().candidates);
        history.pop_back();
    };

    while (true) {
        if (candidates.empty()) {
            std::cout << "\nNo words match those clues; a reply was probably mistyped.\n";
            if (history.empty()) return 1;
            restoreLast();
            std::cout << "Undid the last round.\n";
            continue;
        }

        Score score;
        const std::string guess = bestGuess(pool, candidates, score);
        printGuess(guess, score, candidates.size());

        int code = 0;
        bool restart = false;
        while (true) {
            std::cout << "Reply (5 digits of 0/1/2, 'undo', or 'quit'): ";
            std::string line;
            if (!(std::cin >> line)) return 0;
            if (line == "quit") return 0;
            if (line == "undo") {
                if (history.empty()) {
                    std::cout << "Nothing to undo.\n";
                    continue;
                }
                restoreLast();
                restart = true;
                break;
            }
            if (parseReply(line, code)) break;
            std::cout << "Enter exactly five digits using 0, 1, 2.\n";
        }
        if (restart) continue;

        if (code == SOLVED) {
            std::cout << "Solved in " << history.size() + 1 << " guesses.\n";
            return 0;
        }

        history.push_back({pool, candidates});

        // Same filter for candidates and for the hard-mode guess pool.
        auto keep = [&](const std::string& w) { return feedback(guess, w) == code; };
        std::vector<std::string> nextCandidates, nextPool;
        std::copy_if(candidates.begin(), candidates.end(), std::back_inserter(nextCandidates), keep);
        std::copy_if(pool.begin(), pool.end(), std::back_inserter(nextPool), keep);
        candidates = std::move(nextCandidates);
        pool = std::move(nextPool);
    }
}