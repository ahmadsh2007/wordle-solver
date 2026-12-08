// simulate.cpp
#include "formula.hpp"
#include "loadWords.hpp"

#include <algorithm>
#include <array>
#include <iomanip>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

constexpr int SOLVED = kPatterns - 1;  // 22222
constexpr int MAX_GUESSES = 6;

static void keepOnly(std::vector<std::string>& v, const std::string& guess, int f) {
    v.erase(std::remove_if(v.begin(), v.end(),
                           [&](const std::string& w) { return feedback(guess, w) != f; }),
            v.end());
}

int main(int argc, char** argv) {
    const auto answers = loadWords("answerWords.txt");
    const auto allowed = loadWords("allowedWords.txt");

    auto basePool = allowed;
    basePool.insert(basePool.end(), answers.begin(), answers.end());
    std::sort(basePool.begin(), basePool.end());
    basePool.erase(std::unique(basePool.begin(), basePool.end()), basePool.end());

    // Optional: ./simulate 200  tests only the first 200 answers (quick runs).
    size_t limit = answers.size();
    if (argc > 1) limit = std::min<size_t>(std::stoul(argv[1]), answers.size());

    // The first guess is the same every game, so compute it once.
    Score firstScore;
    const std::string firstGuess = bestGuess(basePool, answers, firstScore);
    std::cout << "First guess: " << firstGuess << "  (H = " << firstScore.H
              << ", E = " << firstScore.E << ")\n";
    std::cout << "Testing " << limit << " answers...\n";

    std::array<int, MAX_GUESSES + 1> solvedIn{};  // index 1..6
    std::vector<std::string> failedWords;
    int hardModeViolations = 0;
    long totalGuessesSolved = 0;

    for (size_t i = 0; i < limit; ++i) {
        const std::string& answer = answers[i];
        auto pool = basePool;
        auto cands = answers;
        std::vector<std::pair<std::string, int>> history;
        bool solved = false;

        for (int turn = 1; turn <= MAX_GUESSES; ++turn) {
            std::string g;
            if (turn == 1) {
                g = firstGuess;
            } else {
                Score sc;
                g = bestGuess(pool, cands, sc);
            }

            // Hard mode: this guess must agree with every earlier clue.
            for (const auto& [pg, pf] : history)
                if (feedback(pg, g) != pf) { ++hardModeViolations; break; }

            const int f = feedback(g, answer);
            if (f == SOLVED) {
                ++solvedIn[turn];
                totalGuessesSolved += turn;
                solved = true;
                break;
            }
            history.push_back({g, f});
            keepOnly(cands, g, f);
            keepOnly(pool, g, f);
        }
        if (!solved) failedWords.push_back(answer);

        if ((i + 1) % 200 == 0) std::cout << "  " << i + 1 << " / " << limit << '\r' << std::flush;
    }

    const int solvedCount = static_cast<int>(limit) - static_cast<int>(failedWords.size());
    std::cout << "\n\nResults over " << limit << " answers\n";
    for (int n = 1; n <= MAX_GUESSES; ++n)
        std::cout << "  solved in " << n << ": " << std::setw(5) << solvedIn[n] << '\n';
    std::cout << "  failed (>" << MAX_GUESSES << "):  " << std::setw(5) << failedWords.size() << '\n';
    if (solvedCount > 0)
        std::cout << "Average guesses (solved games only): "
                  << std::fixed << std::setprecision(3)
                  << double(totalGuessesSolved) / solvedCount << '\n';
    std::cout << "Hard-mode violations: " << hardModeViolations << '\n';

    if (!failedWords.empty()) {
        std::cout << "Failed words:";
        for (const auto& w : failedWords) std::cout << ' ' << w;
        std::cout << '\n';
    }
    return hardModeViolations ? 1 : 0;
}