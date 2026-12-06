#include <iostream>
#include <array>

//declare it as a global variable
constexpr size_t ROW{20480};
constexpr size_t COL{4096};
std::array<std::array<char,COL>,ROW> matrix{};

//need to write a function so i can call the loop with the provided times, function needs to return the resulting time in double
const double calcTime(double start, double end){
    const double duration = static_cast<double>(start - end);
    return end-start;
}

int main(){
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