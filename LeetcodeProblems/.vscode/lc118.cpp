#include <iostream>
#include <vector>

std::vector<std::vector<int>> generate(int numRows) {
        std::vector<std::vector<int>> triangle;
        triangle.reserve(numRows);
        for (auto i {0}; i < numRows; i++) {
            if (i == 0) {
                triangle.push_back({1});
                continue;
            } else if (i == 1) {
                triangle.push_back({1,1});
                continue;
            } 
            for (auto j {0}; i < numRows; i++){
                if (j == 0 || j == numRows - 1) {
                    triangle[i].push_back(1);
                } else {
                    triangle[i].push_back(triangle[i-1][j-1] +
                                        triangle[i][j]);
                }

            }
            
        }
        return triangle;

}
int main () {
    std::vector<std::vector<int>> tri = generate(5);
    for (auto i {0}; i < 5; i++) {
        for (auto j {0}; j <= 5 - (5-i); j++) {
            std::cout << tri[i][j];
        }
    }
    return 0;
}