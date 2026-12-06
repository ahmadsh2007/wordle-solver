#include "loadWords.hpp"

constexpr const char* ALLOWED_WORDS = "allowedWords.txt";
constexpr const char* ANSWER_WORDS  = "answerWords.txt";

int main() {
    auto allowedWords = loadWords(ALLOWED_WORDS);
    auto answerWords  = loadWords(ANSWER_WORDS);
}