#include <iostream>
#include <array>
#include <ctime>

//declare it as a global variable
constexpr size_t ROW{20480};
constexpr size_t COL{4096};
constexpr size_t iterations{10};

//special volital char
volatile char special = 0;

std::array<std::array<char,COL>,ROW> matrix{};

//need to write a function so i can call the loop with the provided times, function needs to return the resulting time in double
double calcTime(timespec start, timespec end) {
    double seconds = end.tv_sec - start.tv_sec;
    double nanoseconds = end.tv_nsec - start.tv_nsec;
    return seconds + nanoseconds / 1e9;
}
//Writes
void writeRowMajor(char a){
    for(size_t r=0;r<ROW;r++){
        for(size_t c=0;c<COL;c++){
            matrix[r][c] = a;
        }
    }
}
void writeColMajor(char val) {
    for (size_t c = 0; c < COL; ++c) {
        for (size_t r = 0; r < ROW; ++r) {
            matrix[r][c] = val;
        }
    }
}

//Reads: Uses accumulator and volitile, in order to stop compiler optimizations
void readRowMajor() {
    char accumulator = 0;
    for (size_t r = 0; r < ROW; ++r) {
        for (size_t c = 0; c < COL; ++c) {
            accumulator = matrix[r][c];
        }
    }
    special = accumulator;
}

void readColMajor() {
    char accumulator = 0;
    for (size_t c = 0; c < COL; ++c) {
        for (size_t r = 0; r < ROW; ++r) {
            accumulator = matrix[r][c];
        }
    }
    special = accumulator;
}

//Benchmark function: Takes a function and a changable num of runs
template <typename Func_t>
double benchmark(Func_t func,size_t iterations){
    timespec start{}, end{};
    clock_gettime(CLOCK_MONOTONIC, &start);
        for(size_t i = 0; i < iterations; i++){
            func();
        }
    clock_gettime(CLOCK_MONOTONIC, &end);    

    return calcTime(start,end) / static_cast<double>(iterations);
}

int main(){
//Call a lambda to get an anonymous function to pass params into func in benchmark
    double avgWriteRow = benchmark([] () {writeRowMajor('a');}, iterations);
    double avgWriteCol = benchmark([] () {writeColMajor('a');}, iterations);
    double avgReadRow = benchmark([] () {readRowMajor();}, iterations);
    double avgReadCol = benchmark([](){readColMajor();}, iterations);
//Print out
    std::cout<<"Avg Write Row (s): "<<avgWriteRow<<'\n';
    std::cout<<"Avg Write Col (s): "<<avgWriteCol<<'\n';
    std::cout<<"Avg Read Row (s): "<<avgReadRow<<'\n';
    std::cout<<"Avg Read Col (s): "<<avgReadCol<<'\n';

    return 0;
}
