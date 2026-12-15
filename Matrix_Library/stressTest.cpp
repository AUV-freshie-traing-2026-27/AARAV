#include "MatrixLib.hpp"
#include <iostream>


int main(){
        matrix_init A1({{2,3},{1,4}});
        matrix_init A2({{1,0,0},{2,2,0},{-1,1,3}});
        matrix_init A3({{5,1},{-2,3}});
        matrix_init A4({{4,-2},{3,1}});
        matrix_init A5({{2,1,0},{0,3,-1},{1,0,2}});

        vector<double> B11 = {5,10};  //{2,1}
        vector<double> B12 = {1,9};   //{-1,3}
        vector<double> B13 = {4,11};  //{1,2}
        vector<double> B14 = {0,5};   //{-1,2}
        vector<double> B15 = {7,8};   //{4,-1}
        
        vector<double> B21 = {3,5,3}; //{0,2,1}
        vector<double> B22 = {4,0,6}; //{8,-1,2}
        
        vector<double> B31 = {1,7};   //{1,2}
        vector<double> B41 = {11,-3}; //{2,1}
        vector<double> B51 = {5,7,4}; //{1,2,3}


matrix_init Kay1 = A1 + A3;
matrix_init Kay2(addMatrix(A1.getMatrix(),A3.getMatrix()));
Kay1.display();
Kay2.display();


return 0;
}

