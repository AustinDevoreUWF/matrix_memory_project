#include <iostream>
#include <array>
#include <ctime>

//declare it as a global variable
constexpr size_t ROW{20480};
constexpr size_t COL{4096};
constexpr size_t iterations{10};

volatile char special =0;

std::array<std::array<char,COL>,ROW> matrix{};

//need to write a function so i can call the loop with the provided times, function needs to return the resulting time in double
const double calcTime(timespec start, timespec end){
    return static_cast<double>(end.tv_sec - start.tv_sec) + static_cast<double>(end.tv_nsec-start.tv_nsec);
}

void writeCol(char a){
    for(size_t i=0;i<ROW;i++){
        for(size_t j=0;j<COL;j++){
            matrix[i][i] = a;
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

void readRowMajor() {
    char acc = 0;
    for (size_t r = 0; r < ROW; ++r) {
        for (size_t c = 0; c < COL; ++c) {
            acc = matrix[r][c];
        }
    }
    special = acc;
}

void readColMajor() {
    char acc = 0;
    for (size_t c = 0; c < COL; ++c) {
        for (size_t r = 0; r < ROW; ++r) {
            acc = matrix[r][c];
        }
    }
    special = acc;
}

int main(){
 
    struct timespec start, end;
clock_gettime(CLOCK_MONOTONIC, &start);
for(size_t i =0;i<10;i++){
        //writeRow
        matrix[i][i] = 'x';
}
clock_gettime(CLOCK_MONOTONIC, &end);    
std::cout<<calcTime(start,end);


    const auto startWriteRow = 
        std::cout<<"BLAH";
    const auto endWriteRow = 
    calcTime(startWriteRow,endWriteRow);

    const auto rowWriteTime = endWriteRow - startWriteRow;

    const auto startReadRow = 
        //Read row
    const auto endReadRow =  
    const auto rowReadTime = endReadRow - startReadRow;
    std::cout<<"So I know it ran i print!";
}
