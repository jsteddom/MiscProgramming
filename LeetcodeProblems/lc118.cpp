#include <iostream>
#include <vector>

std::vector<std::vector<int>> generate(int numRows) {
        std::vector<std::vector<int>> triangle(numRows);
        //triangle.reserve(numRows);
        for (auto i {0}; i < numRows; i++) {
            if (i == 0) {
                triangle[i].push_back(1);
                continue;
            } else if (i == 1) {
                triangle[i].push_back(1);
                triangle[i].push_back(1);
                continue;
            } 
            for (auto j {0}; j <= numRows - (numRows - i); j++){
                //std::cout << "(" << i << ", " << j << ")\n";
                if (j == 0 || j == numRows - (numRows - i)) {
                    //std::cout << "push 1\n";
                    triangle[i].push_back(1);
                } else {
                    //std::cout << "push " << triangle[i-1][j-1] << " + " << triangle[i-1][j] << "\n";
                    triangle[i].push_back(triangle[i-1][j-1] + triangle[i-1][j]);
                }

            }
            
        }
        return triangle;

}

/*
Claude Optimization
vector<vector<int>> generate(int numRows) {
    vector<vector<int>> triangle(numRows);
    for (int i = 0; i < numRows; i++) {
        triangle[i].assign(i + 1, 1);          // one allocation, edges already 1
        for (int j = 1; j < i; j++) {          // interior only
            triangle[i][j] = triangle[i-1][j-1] + triangle[i-1][j];
        }
    }
    return triangle;
}

*/



int main () {
    std::vector<std::vector<int>> tri = generate(5);
    for (auto i {0}; i < 5; i++) {
        for (auto j {0}; j <= 5 - (5-i); j++) {
            std::cout << tri[i][j] << " ";
        }
        std::cout << "\n";
    }
    return 0;
}