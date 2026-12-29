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

void match_word_pattern_bijection() {
    std::string pattern = "abba";
    std::vector<std::string> words = {"dog", "cat", "cat", "dog"};
    bool matches = pattern.size() == words.size();
    std::vector<std::string> letter_to_word(256);
    for (std::size_t i = 0; i < pattern.size() && matches; ++i) {
        std::size_t p = static_cast<unsigned char>(pattern[i]);
        if (letter_to_word[p].empty()) {
            for (std::size_t k = 0; k < 256; ++k)
                if (letter_to_word[k] == words[i]) matches = false;
            letter_to_word[p] = words[i];
        } else if (letter_to_word[p] != words[i]) {
            matches = false;
        }
    }
    (void)matches;
}

void dutch_flag_three_way() {
    int colors[10] = {2, 0, 1, 2, 1, 0, 0, 2, 1, 0};
    int low = 0, mid = 0, high = 9;
    while (mid <= high) {
        if (colors[mid] == 0) {
            int t = colors[low]; colors[low] = colors[mid]; colors[mid] = t;
            ++low; ++mid;
        } else if (colors[mid] == 1) {
            ++mid;
        } else {
            int t = colors[high]; colors[high] = colors[mid]; colors[mid] = t;
            --high;
        }
    }
    int zeros = low, twos = 9 - high;
    (void)zeros;
    (void)twos;
}

void cycle_sort_minimal_writes() {
    std::vector<int> perm = {4, 5, 2, 1, 3, 6, 8, 7};
    const std::size_t n = perm.size();
    int writes = 0;
    for (std::size_t start = 0; start + 1 < n; ++start) {
        int item = perm[start];
        std::size_t pos = start;
        for (std::size_t i = start + 1; i < n; ++i) if (perm[i] < item) ++pos;
        if (pos == start) continue;
        while (item == perm[pos]) ++pos;
        int t = perm[pos]; perm[pos] = item; item = t;
        ++writes;
        while (pos != start) {
            pos = start;
            for (std::size_t i = start + 1; i < n; ++i) if (perm[i] < item) ++pos;
            while (item == perm[pos]) ++pos;
            t = perm[pos]; perm[pos] = item; item = t;
            ++writes;
        }
    }
    (void)writes;
}

void search_nearly_sorted_array() {
    int arr[9] = {10, 3, 40, 20, 50, 80, 70, 90, 100};
    int target = 70;
    int lo = 0, hi = 8, found = -1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (arr[mid] == target) { found = mid; break; }
        if (mid - 1 >= lo && arr[mid - 1] == target) { found = mid - 1; break; }
        if (mid + 1 <= hi && arr[mid + 1] == target) { found = mid + 1; break; }
        if (arr[mid] > target) hi = mid - 2;
        else lo = mid + 2;
    }
    (void)found;
}

void count_twin_prime_pairs() {
    const int limit = 500;
    std::vector<char> sieve(limit + 3, 1);
    sieve[0] = sieve[1] = 0;
    for (int i = 2; i * i <= limit + 2; ++i)
        for (int j = i * i; j <= limit + 2; j += i) sieve[static_cast<std::size_t>(j)] = 0;
    int twins = 0;
    for (int p = 2; p <= limit; ++p) {
        if (sieve[static_cast<std::size_t>(p)] && sieve[static_cast<std::size_t>(p + 2)]) ++twins;
    }
    (void)twins;
}

void detect_cycle_directed_colors() {
    std::vector<std::vector<int>> adj = {{1}, {2, 4}, {3}, {1}, {5}, {}};
    std::vector<int> state(6, 0);
    bool has_cycle = false;
    for (int s = 0; s < 6 && !has_cycle; ++s) {
        if (state[s] != 0) continue;
        std::vector<std::pair<int, std::size_t>> stack = {{s, 0}};
        state[s] = 1;
        while (!stack.empty() && !has_cycle) {
            int u = stack.back().first;
            std::size_t& idx = stack.back().second;
            if (idx < adj[u].size()) {
                int v = adj[u][idx++];
                if (state[v] == 1) has_cycle = true;
                else if (state[v] == 0) { state[v] = 1; stack.push_back({v, 0}); }
            } else {
                state[u] = 2; stack.pop_back();
            }
        }
    }
    int result = has_cycle ? 1 : 0; (void)result;
}

void count_goldbach_pairs() {
    int even = 100;
    auto is_prime = [](int x) {
        for (int d = 2; d * d <= x; ++d) if (x % d == 0) return false;
        return x >= 2;
    };
    int pairs = 0;
    for (int p = 2; p <= even / 2; ++p) {
        if (is_prime(p) && is_prime(even - p)) ++pairs;
    }
    (void)pairs;
}

void goal_parser_interpretation() {
    std::string command = "G()(al)";
    std::string interpreted;
    for (std::size_t i = 0; i < command.size();) {
        if (command[i] == 'G') { interpreted.push_back('G'); ++i; }
        else if (i + 1 < command.size() && command[i + 1] == ')') { interpreted.push_back('o'); i += 2; }
        else { interpreted += "al"; i += 4; }
    }
    (void)interpreted;
}

}
