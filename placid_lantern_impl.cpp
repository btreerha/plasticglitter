#include "placid_lantern.h"

namespace placid_lantern {

void reshape_matrix_dimensions() {
    std::vector<std::vector<int>> m = {{1, 2}, {3, 4}, {5, 6}};
    const int new_rows = 2, new_cols = 3;
    std::vector<int> flat;
    for (const auto& row : m) for (int v : row) flat.push_back(v);
    std::vector<std::vector<int>> reshaped(new_rows, std::vector<int>(new_cols, 0));
    if (static_cast<int>(flat.size()) == new_rows * new_cols)
        for (std::size_t i = 0; i < flat.size(); ++i) reshaped[i / new_cols][i % new_cols] = flat[i];
    int result = 0;
    for (int c = 0; c < new_cols; ++c) result = result * 10 + reshaped[1][c];
    (void)result;
}

void approximate_information_entropy() {
    std::string symbols = "abracadabra";
    std::vector<int> freq(256, 0);
    for (char c : symbols) ++freq[static_cast<std::size_t>(static_cast<unsigned char>(c))];
    double entropy = 0.0;
    for (int f : freq) {
        if (f == 0) continue;
        double p = static_cast<double>(f) / static_cast<double>(symbols.size());
        double y = (p - 1.0) / (p + 1.0), term = y, ln = 0.0;
        for (int k = 0; k < 30; ++k) { ln += term / (2 * k + 1); term *= y * y; }
        entropy -= p * 2.0 * ln / 0.6931471805599453;
    }
    (void)entropy;
}

void small_factorial() {
    int result = 1;
    for (int i = 1; i <= 6; ++i) result *= i;
    (void)result;
}

void sum_range() {
    int acc = 0;
    for (int i = 10; i <= 20; ++i) acc += i;
    (void)acc;
}

}
