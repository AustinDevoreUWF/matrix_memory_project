#include <array>
#include <ctime>
#include <iostream>

// Matrix dimensions: 20,480 rows x 4,096 bytes/row (1 page per row = 80 MB total)
constexpr size_t ROW{20480};
constexpr size_t COL{4096};
constexpr size_t iterations{10};

// Volatile sink prevents compiler from optimizing away read loops
volatile char special = 0;

// Global array avoids stack overflow for an 80 MB allocation
std::array<std::array<char, COL>, ROW> matrix{};

// Computes elapsed time in seconds from start and end timespec values
double calcTime(timespec start, timespec end) {
    double seconds = end.tv_sec - start.tv_sec;
    double nanoseconds = end.tv_nsec - start.tv_nsec;
    return seconds + nanoseconds / 1e9;
}

// 1. Write Row: write a character to every element in row-major order
void writeRowMajor(char a) {
    for (size_t r = 0; r < ROW; r++) {
        for (size_t c = 0; c < COL; c++) {
            matrix[r][c] = a;
        }
    }
}

// 2. Write Col: write a character to every element in column-major order
void writeColMajor(char val) {
    for (size_t c = 0; c < COL; ++c) {
        for (size_t r = 0; r < ROW; ++r) {
            matrix[r][c] = val;
        }
    }
}

// 3. Read Row: read every element in row-major order using local accumulator + volatile sink
void readRowMajor() {
    char accumulator = 0;
    for (size_t r = 0; r < ROW; ++r) {
        for (size_t c = 0; c < COL; ++c) {
            accumulator = matrix[r][c];
        }
    }
    special = accumulator;
}

// 4. Read Col: read every element in column-major order using local accumulator + volatile sink
void readColMajor() {
    char accumulator = 0;
    for (size_t c = 0; c < COL; ++c) {
        for (size_t r = 0; r < ROW; ++r) {
            accumulator = matrix[r][c];
        }
    }
    special = accumulator;
}

// Benchmarks a callable `func` over `runs` repetitions and returns average seconds
template <typename Func_t>
double benchmark(Func_t func, size_t runs) {
    timespec start{}, end{};
    clock_gettime(CLOCK_MONOTONIC, &start);
    for (size_t i = 0; i < runs; i++) {
        func();
    }
    clock_gettime(CLOCK_MONOTONIC, &end);

    return calcTime(start, end) / static_cast<double>(runs);
}

int main() {
    // Wrap parameterized calls in zero-argument lambdas to match benchmark()
    double avgWriteRow = benchmark([]() { writeRowMajor('a'); }, iterations);
    double avgWriteCol = benchmark([]() { writeColMajor('a'); }, iterations);
    double avgReadRow  = benchmark([]() { readRowMajor(); }, iterations);
    double avgReadCol  = benchmark([]() { readColMajor(); }, iterations);

    std::cout << "Avg Write Row (s): " << avgWriteRow << '\n';
    std::cout << "Avg Write Col (s): " << avgWriteCol << '\n';
    std::cout << "Avg Read Row  (s): " << avgReadRow  << '\n';
    std::cout << "Avg Read Col  (s): " << avgReadCol  << '\n';

    return 0;
}