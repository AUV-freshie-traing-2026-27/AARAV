#include <iostream>
#include "MatrixLib.hpp"
#include <chrono>



int main(){

LRUCache cache(3);
matrix_init kay({ {25,5,1} , {64,8,1} , {144,12,1} });
vector<double> rhs={106.8,177.2,279.2};

cout<<"input matrix: "<<endl;
kay.display();
cout<<endl;
//Run 1;
auto start = chrono::high_resolution_clock::now();
vector<double> answer = getX(kay.getMatrix(),rhs,cache);
auto stop = chrono::high_resolution_clock::now();
for(int i=0;i<3;i++){cout<<answer[i]<<endl;}
auto duration= duration_cast<chrono::microseconds>(stop-start);
cout<<endl<<"Run time1: "<< duration.count() <<"microseconds.\n";

//Run 2;
start = chrono::high_resolution_clock::now();
	 answer = getX(kay.getMatrix(),rhs,cache);
stop = chrono::high_resolution_clock::now();
	for(int i=0;i<3;i++){cout<<answer[i]<<endl;}
duration= duration_cast<chrono::microseconds>(stop-start);
cout<<endl<<"Run time2: "<< duration.count() <<"microseconds.\n";



return 0;
}
