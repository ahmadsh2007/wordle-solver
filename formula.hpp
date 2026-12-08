#pragma once
#include <array>
#include <string>
#include <vector>

constexpr int kPatterns = 243;

// Returns a pattern code 0..242. Each letter is 0 gray, 1 yellow, 2 green,
// stored as a base-3 number (first letter = most significant digit).
int feedback(const std::string& guess, const std::string& answer);

struct Score {
    double H;  // expected bits gained (higher is better)
    double E;  // expected candidates remaining (lower is better)
    std::array<int, kPatterns> counts;
};

Score scoreGuess(const std::string& guess, const std::vector<std::string>& candidates);

std::string bestGuess(const std::vector<std::string>& pool, const std::vector<std::string>& candidates, Score& bestScore);